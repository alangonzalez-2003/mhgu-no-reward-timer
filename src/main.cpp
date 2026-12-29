// No Reward Timer - Standalone Forge Plugin for MHGU v1.4.0 (Title ID 0100770008DD8000)
// Compatible with MHGU Recomp (Forge 2.0.0) and Switch / Ryujinx (MHGU Forge).
//
// Freezes uUIResult's countdown timer (+0x154, f32 seconds) across timed post-quest states
// (rewards 2..5, talisman appraisal 6, and post-reward summary screens 8..15, 17) with a
// live Dear ImGui toggle in Forge's Plugin UI and persistence in savedata:/no_reward_timer.ini.

#include "forge_min.h"

#define FORGE_EXPORT extern "C" __attribute__((visibility("default")))

namespace {

// Offsets relative to main's .text base (MHGU 1.4.0, Build ID fb08f1d20fd1204f)
constexpr uint32_t OFF_RESULT_UPDATE = 0x384848u; // uUIResult::update (0x00584848 @ base 0x00200000)

// Expected prologue instructions at uUIResult::update (or an existing Forge hook jump)
constexpr uint32_t PROLOGUE_W0      = 0xE92D4010u; // push {r4, lr}
constexpr uint32_t PROLOGUE_W1      = 0xE1A04000u; // mov  r4, r0
constexpr uint32_t FORGE_LDR_PC     = 0xE51FF004u; // ldr  pc, [pc, #-4] (chained Forge hook)

// uUIResult layout & timed-state bitmask (states 2..6, 8..15, 17)
constexpr uint32_t RES_STATE_OFF    = 0x3Cu;
constexpr uint32_t RES_LEFT_OFF     = 0x154u;
constexpr uint32_t TIMED_STATES     = (0x7Cu | 0xFF00u | 0x20000u); // 0x2FF7Cu

// IEEE-754 binary32 positive range (0.0f, 1000.0f): rejects <= 0, negatives, Inf and NaN without libm
constexpr uint32_t F32_BITS_ZERO    = 0x00000000u; // 0.0f
constexpr uint32_t F32_BITS_1000    = 0x447A0000u; // 1000.0f

constexpr const char* PLUGIN_NAME   = "No Reward Timer";
constexpr const char* SETTINGS_PATH = "savedata:/no_reward_timer.ini";

using ResultUpdateFn = uint32_t (*)(uint32_t res);

ResultUpdateFn g_orig_result_update = nullptr;
Hook           g_result_hook        = {};
bool           g_enabled            = true;  // Enabled by default on first run
bool           g_settings_loaded    = false; // True once savedata:/ has been checked
bool           g_user_toggled       = false; // Prevents late load from overwriting a manual click
uint32_t       g_held_state         = 0;
float          g_held_at            = 0.0f;

inline void copy_cstr(char* dst, size_t cap, const char* src) {
    if (!dst || cap == 0) return;
    size_t i = 0;
    for (; i + 1 < cap && src[i] != '\0'; ++i) {
        dst[i] = src[i];
    }
    dst[i] = '\0';
}

inline bool is_valid_guest_ptr(uint32_t addr) {
    return addr >= 0x00010000u && addr < 0xF0000000u && ((addr & 3u) == 0u);
}

inline bool is_space(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

inline char to_lower(char c) {
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c + ('a' - 'A')) : c;
}

// Minimal parser for "enabled = 0|1|true|false|on|off" without libc dependencies.
void parse_settings_ini(const char* buf, size_t len) {
    size_t i = 0;
    while (i < len) {
        while (i < len && is_space(buf[i])) ++i;
        if (i >= len) break;

        if (buf[i] == ';' || buf[i] == '#' || buf[i] == '[') {
            while (i < len && buf[i] != '\n') ++i;
            continue;
        }

        // Match key "enabled"
        const char key[] = "enabled";
        size_t k = 0;
        while (k < 7 && (i + k) < len && to_lower(buf[i + k]) == key[k]) {
            ++k;
        }
        if (k == 7) {
            i += 7;
            while (i < len && (buf[i] == ' ' || buf[i] == '\t')) ++i;
            if (i < len && buf[i] == '=') {
                ++i;
                while (i < len && (buf[i] == ' ' || buf[i] == '\t')) ++i;
                if (i < len) {
                    const char v = to_lower(buf[i]);
                    if (v == '0' || v == 'f') {
                        g_enabled = false;
                    } else if (v == '1' || v == 't') {
                        g_enabled = true;
                    } else if (v == 'o' && (i + 1) < len) {
                        const char v2 = to_lower(buf[i + 1]);
                        if (v2 == 'f') g_enabled = false;
                        else if (v2 == 'n') g_enabled = true;
                    }
                }
            }
        }

        while (i < len && buf[i] != '\n') ++i;
    }
}

void settings_try_load() {
    if (g_settings_loaded) return;
    if (!forge_fs_mountSaveData()) return; // Save not mounted yet; retry in forge_onUpdate

    g_settings_loaded = true;
    FsFile f = { nullptr };
    char buf[128];
    int64_t size = 0;
    size_t read_len = 0;

    if (fs_open(&f, SETTINGS_PATH, 1) == 0) { // 1 = OpenMode_Read
        if (fs_get_size(&size, f) == 0 && size > 0) {
            const size_t to_read = (size < static_cast<int64_t>(sizeof(buf)))
                                       ? static_cast<size_t>(size)
                                       : sizeof(buf);
            if (fs_read(f, 0, buf, to_read) == 0) {
                read_len = to_read;
            }
        }
        fs_close(f); // Always close before unmounting
    }
    forge_fs_unmountSaveData();

    if (read_len > 0 && !g_user_toggled) {
        parse_settings_ini(buf, read_len);
        forge_log(LOG_LEVEL_INFO, "[NoRewardTimer] Loaded %s (enabled=%d)",
                  SETTINGS_PATH, g_enabled ? 1 : 0);
    }
}

void settings_save(bool enabled) {
    if (!forge_fs_mountSaveData()) {
        forge_log(LOG_LEVEL_WARN, "[NoRewardTimer] Save data unavailable; could not save %s",
                  SETTINGS_PATH);
        return;
    }

    const char* text = enabled ? "[Settings]\nenabled = 1\n"
                               : "[Settings]\nenabled = 0\n";
    constexpr size_t len = 23; // Exact byte length of both strings

    FsFile f = { nullptr };
    bool ok = false;
    const int flush = 1;

    fs_create(SETTINGS_PATH, static_cast<int64_t>(len)); // Fails harmlessly if file already exists
    if (fs_open(&f, SETTINGS_PATH, 2) == 0) {            // 2 = OpenMode_Write
        ok = (fs_set_size(f, static_cast<int64_t>(len)) == 0) &&
             (fs_write(f, 0, text, len, &flush) == 0);
        fs_close(f); // Always close before unmounting
    }
    forge_fs_unmountSaveData();

    if (!ok) {
        forge_log(LOG_LEVEL_WARN, "[NoRewardTimer] Failed to write %s", SETTINGS_PATH);
    }
}

uint32_t hook_result_update(uint32_t res) {
    if (g_enabled && is_valid_guest_ptr(res)) {
        const uint32_t state = *reinterpret_cast<const volatile uint32_t*>(res + RES_STATE_OFF);
        if (state < 32u && ((TIMED_STATES >> state) & 1u) != 0u) {
            const uint32_t bits = *reinterpret_cast<const volatile uint32_t*>(res + RES_LEFT_OFF);
            if (bits > F32_BITS_ZERO && bits < F32_BITS_1000) {
                const float left = __builtin_bit_cast(float, bits);
                if (state != g_held_state || left > (g_held_at + 1.0f)) {
                    const float clamped = (left < 1.0f) ? 1.0f : left;
                    const int whole_sec = static_cast<int>(clamped); // Pure VFP vcvt.s32.f32
                    g_held_at = static_cast<float>(whole_sec) + 0.9f;
                    g_held_state = state;
                }
                const uint32_t held_bits = __builtin_bit_cast(uint32_t, g_held_at);
                *reinterpret_cast<volatile uint32_t*>(res + RES_LEFT_OFF) = held_bits;
            }
        } else {
            g_held_state = 0u;
        }
    } else {
        g_held_state = 0u;
    }

    return g_orig_result_update ? g_orig_result_update(res) : res;
}

} // namespace

// Compiler-synthesized memory helpers kept hidden & freestanding (zero libc imports).
extern "C" __attribute__((visibility("hidden"), used))
void* memset(void* dst, int val, size_t n) {
    auto* p = static_cast<uint8_t*>(dst);
    const auto b = static_cast<uint8_t>(val);
    for (size_t i = 0; i < n; ++i) p[i] = b;
    return dst;
}

extern "C" __attribute__((visibility("hidden"), used))
void* memcpy(void* dst, const void* src, size_t n) {
    auto* d = static_cast<uint8_t*>(dst);
    const auto* s = static_cast<const uint8_t*>(src);
    for (size_t i = 0; i < n; ++i) d[i] = s[i];
    return dst;
}

FORGE_EXPORT void forge_onLoad(PluginInitParam* info) {
    if (!info) return;
    info->required_ver.major = 1;
    info->required_ver.minor = 0;
    info->required_ver.patch = 0;
    copy_cstr(info->name, sizeof(info->name), PLUGIN_NAME);
}

FORGE_EXPORT void forge_onInit(void) {
    settings_try_load();

    const uint32_t main_text = forge_mem_getMainTextAddr();
    if (!main_text) {
        forge_log(LOG_LEVEL_ERROR, "[NoRewardTimer] forge_mem_getMainTextAddr() returned 0");
        return;
    }

    const uint32_t target = main_text + OFF_RESULT_UPDATE;
    const auto* code = reinterpret_cast<const uint32_t*>(target);
    const bool valid_prologue = (code[0] == PROLOGUE_W0 && code[1] == PROLOGUE_W1) ||
                                (code[0] == FORGE_LDR_PC);
    if (!valid_prologue) {
        forge_log(LOG_LEVEL_ERROR,
                  "[NoRewardTimer] Unexpected instructions at main+0x%X (0x%08X 0x%08X), skipping hook",
                  OFF_RESULT_UPDATE, code[0], code[1]);
        return;
    }

    g_result_hook = forge_hook_create(
        reinterpret_cast<void*>(target),
        reinterpret_cast<void*>(&hook_result_update),
        reinterpret_cast<void**>(&g_orig_result_update));

    if (!g_orig_result_update) {
        forge_log(LOG_LEVEL_ERROR, "[NoRewardTimer] Failed to hook uUIResult::update at 0x%08X", target);
        return;
    }

    forge_log(LOG_LEVEL_INFO,
              "[NoRewardTimer] Hooked uUIResult::update @ 0x%08X (main+0x%X), enabled=%d",
              target, OFF_RESULT_UPDATE, g_enabled ? 1 : 0);
}

FORGE_EXPORT void forge_onUpdate(float /*dt*/) {
    if (!g_settings_loaded) {
        settings_try_load();
    }
}

FORGE_EXPORT void forge_onImGuiRender(void) {
    if (igTreeNode_Str("Sin tiempo limite en recompensas")) {
        if (igCheckbox("Congelar temporizador de recompensas y talismanes", &g_enabled)) {
            g_user_toggled = true;
            if (!g_enabled) {
                g_held_state = 0u;
            }
            settings_save(g_enabled);
        }
        igTextDisabled("Desactiva la cuenta regresiva (180s/120s) al terminar una mision.");
        igTreePop();
    }
}
