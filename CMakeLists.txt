cmake_minimum_required(VERSION 3.20)

project(no_reward_timer LANGUAGES C CXX ASM)

set(MOD_FOLDER_NAME "No Reward Timer")
set(PLUGIN_BASENAME "no_reward_timer")

find_package(Python3 REQUIRED COMPONENTS Interpreter)

add_executable(${PLUGIN_BASENAME}.elf
    src/crt0.S
    src/main.cpp
)

target_include_directories(${PLUGIN_BASENAME}.elf PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

set(COMMON_ARM32_FLAGS
    -marm
    -march=armv8-a
    -mtune=cortex-a57
    -mfpu=neon-fp-armv8
    -mfloat-abi=hard
    -mtp=soft
    -ftls-model=initial-exec
    -fPIC
    -fvisibility=hidden
    -ffunction-sections
    -fdata-sections
    -fno-builtin
    -fno-unwind-tables
    -fno-asynchronous-unwind-tables
    -O2
    -Wall
    -Wextra
)

target_compile_options(${PLUGIN_BASENAME}.elf PRIVATE
    $<$<COMPILE_LANGUAGE:ASM>:-marm -march=armv8-a -mfpu=neon-fp-armv8 -mfloat-abi=hard>
    $<$<COMPILE_LANGUAGE:C>:${COMMON_ARM32_FLAGS}>
    $<$<COMPILE_LANGUAGE:CXX>:${COMMON_ARM32_FLAGS} -std=c++20 -fno-exceptions -fno-rtti -fno-threadsafe-statics -fno-use-cxa-atexit>
)

set(LINKER_SCRIPT  "${CMAKE_CURRENT_SOURCE_DIR}/linker/nro32.ld")
set(VERSION_SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/linker/exports.ver")

target_link_options(${PLUGIN_BASENAME}.elf PRIVATE
    -fuse-ld=lld
    -nostdlib
    -Wl,-shared
    -Wl,-Bsymbolic
    -Wl,--hash-style=sysv
    -Wl,-z,rel
    -Wl,--pack-dyn-relocs=none
    -Wl,--build-id=sha1
    -Wl,--gc-sections
    -Wl,-T,${LINKER_SCRIPT}
    -Wl,--version-script=${VERSION_SCRIPT}
)

set_target_properties(${PLUGIN_BASENAME}.elf PROPERTIES
    LINK_DEPENDS "${LINKER_SCRIPT};${VERSION_SCRIPT}"
)

set(DIST_MOD_DIR    "${CMAKE_CURRENT_SOURCE_DIR}/dist/${MOD_FOLDER_NAME}")
set(DIST_PLUGIN_DIR "${DIST_MOD_DIR}/romfs/nativeNX/plugins")
set(OUTPUT_NRO      "${DIST_PLUGIN_DIR}/${PLUGIN_BASENAME}.nro")

add_custom_command(TARGET ${PLUGIN_BASENAME}.elf POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${DIST_PLUGIN_DIR}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/elf2nro.py"
            "$<TARGET_FILE:${PLUGIN_BASENAME}.elf>"
            "${OUTPUT_NRO}"
    COMMENT "Packaging ${PLUGIN_BASENAME}.nro into dist/${MOD_FOLDER_NAME}/romfs/nativeNX/plugins/"
    VERBATIM
)
