#pragma once

#include <stddef.h>
#include <stdint.h>

extern "C" {

// ---- Forge 1.x / 2.0.0 Plugin ABI (AArch32) ----

enum LogLevel : int {
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO  = 1,
    LOG_LEVEL_WARN  = 2,
    LOG_LEVEL_ERROR = 3,
};

struct ForgeVersion {
    uint16_t major;
    uint16_t minor;
    uint16_t patch;
};

struct PluginInitParam {
    ForgeVersion required_ver;
    char name[64];
};

struct Hook {
    void* target;
    void* detour;
    void* original;
    void* context;
    void** ctx_cell;
    bool has_ctx;
};

uint32_t forge_mem_getMainTextAddr(void);
Hook forge_hook_create(void* target, void* detour, void** original);
void forge_log(LogLevel level, const char* format, ...);

bool forge_fs_mountSaveData(void);
void forge_fs_unmountSaveData(void);

// ---- cimgui (Forge Dear ImGui C bindings) ----

bool igTreeNode_Str(const char* label);
void igTreePop(void);
bool igCheckbox(const char* label, bool* v);
void igTextDisabled(const char* fmt, ...);

// ---- Nintendo SDK nn::fs (exact mangled symbols per modmaker-guidance.md) ----

struct FsFile {
    void* h;
};

uint32_t fs_create(const char* path, int64_t size)
    __asm__("_ZN2nn2fs10CreateFileEPKcx");
uint32_t fs_open(FsFile* out, const char* path, int mode)
    __asm__("_ZN2nn2fs8OpenFileEPNS0_10FileHandleEPKci");
uint32_t fs_get_size(int64_t* out, FsFile f)
    __asm__("_ZN2nn2fs11GetFileSizeEPxNS0_10FileHandleE");
uint32_t fs_set_size(FsFile f, int64_t size)
    __asm__("_ZN2nn2fs11SetFileSizeENS0_10FileHandleEx");
uint32_t fs_read(FsFile f, int64_t off, void* buf, size_t n)
    __asm__("_ZN2nn2fs8ReadFileENS0_10FileHandleExPvj");
uint32_t fs_write(FsFile f, int64_t off, const void* buf, size_t n, const int* option)
    __asm__("_ZN2nn2fs9WriteFileENS0_10FileHandleExPKvjRKNS0_11WriteOptionE");
void fs_close(FsFile f)
    __asm__("_ZN2nn2fs9CloseFileENS0_10FileHandleE");

} // extern "C"
