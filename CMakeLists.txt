cmake_minimum_required(VERSION 3.20)

# ── Toolchain (ARM cross-compiler) ──────────────────
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

# Try env var first, then standard paths
if(DEFINED ENV{ARM_TOOLCHAIN_PATH})
    set(TOOLCHAIN_PREFIX "$ENV{ARM_TOOLCHAIN_PATH}/arm-none-eabi-")
else()
    set(TOOLCHAIN_PREFIX "arm-none-eabi-")
endif()

set(CMAKE_C_COMPILER   "${TOOLCHAIN_PREFIX}gcc")
set(CMAKE_ASM_COMPILER "${TOOLCHAIN_PREFIX}gcc")
set(CMAKE_OBJCOPY      "${TOOLCHAIN_PREFIX}objcopy")
set(CMAKE_OBJDUMP      "${TOOLCHAIN_PREFIX}objdump")
set(CMAKE_SIZE         "${TOOLCHAIN_PREFIX}size")

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# ── Project ─────────────────────────────────────────
project(drumx-stem
    VERSION 1.0.0
    LANGUAGES C ASM
    DESCRIPTION "Drum X — drum machine firmware for M-VAVE FM-1"
)

# ── FM-1 target config ─────────────────────────────
set(FM1_IDENTITY "FM-1_980")  # Drum X firmware identity
set(FM1_APP_NAME "drumx-stem")

# ── Compiler flags ──────────────────────────────────
set(COMMON_FLAGS
    "-mcpu=cortex-m33"
    "-mthumb"
    "-mfloat-abi=hard"
    "-mfpu=fpv5-sp-d16"
    "-ffunction-sections"
    "-fdata-sections"
    "-fno-common"
    "-fno-exceptions"
    "-Wall"
    "-Wextra"
    "-Wno-unused-parameter"
    "-Os"
)

string(JOIN " " COMMON_FLAGS_STR ${COMMON_FLAGS})
set(CMAKE_C_FLAGS "${COMMON_FLAGS_STR} -std=gnu11")
set(CMAKE_ASM_FLAGS "${COMMON_FLAGS_STR}")

# ── Linker flags ────────────────────────────────────
set(LINKER_SCRIPT "${CMAKE_SOURCE_DIR}/firmware/fm1_app.ld")

set(CMAKE_EXE_LINKER_FLAGS
    "-mcpu=cortex-m33 -mthumb -mfloat-abi=hard -mfpu=fpv5-sp-d16 \
     -T${LINKER_SCRIPT} \
     -Wl,--gc-sections \
     -Wl,-Map=${FM1_APP_NAME}.map \
     -nostartfiles \
     --specs=nosys.specs \
     --specs=nano.specs"
)

# ── BSP (felucca-bsp submodule) ─────────────────────
set(BSP_DIR "${CMAKE_SOURCE_DIR}/firmware/bsp")

# BSP sources (if submodule is present)
if(EXISTS "${BSP_DIR}/CMakeLists.txt")
    add_subdirectory(${BSP_DIR} bsp_build)
    set(BSP_AVAILABLE TRUE)
else()
    message(WARNING "felucca-bsp not found at ${BSP_DIR} — using HAL stubs")
    set(BSP_AVAILABLE FALSE)
endif()

# ── Source files ────────────────────────────────────
set(DRUMX_SOURCES
    # Core
    src/main.c

    # Engines
    src/engine/engine.c
    src/engine/analog.c
    src/engine/fm_drum.c
    src/engine/noise.c
    src/engine/physical.c
    src/engine/sample.c
    src/engine/texture.c

    # Sequencer
    src/seq/clock.c
    src/seq/sequencer.c
    src/seq/hihat_helper.c

    # FX
    src/fx/reverb.c
    src/fx/delay.c
    src/fx/drive.c
    src/fx/filter.c
    src/fx/compressor.c

    # Mixer
    src/mixer/mixer.c
)

# HAL stubs (when no BSP)
if(NOT BSP_AVAILABLE)
    list(APPEND DRUMX_SOURCES src/hal/hal_stub.c)
endif()

# ── Include paths ───────────────────────────────────
set(DRUMX_INCLUDES
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/engine
    ${CMAKE_SOURCE_DIR}/src/seq
    ${CMAKE_SOURCE_DIR}/src/fx
    ${CMAKE_SOURCE_DIR}/src/mixer
)

if(BSP_AVAILABLE)
    list(APPEND DRUMX_INCLUDES ${BSP_DIR}/include)
endif()

# ── Executable ──────────────────────────────────────
add_executable(${FM1_APP_NAME} ${DRUMX_SOURCES})
target_include_directories(${FM1_APP_NAME} PRIVATE ${DRUMX_INCLUDES})

if(BSP_AVAILABLE)
    target_link_libraries(${FM1_APP_NAME} PRIVATE felucca_bsp)
endif()

# ── Post-build: .elf → .bin ─────────────────────────
add_custom_command(TARGET ${FM1_APP_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary
        $<TARGET_FILE:${FM1_APP_NAME}>
        ${CMAKE_BINARY_DIR}/${FM1_APP_NAME}.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${FM1_APP_NAME}>
    COMMENT "Generating ${FM1_APP_NAME}.bin"
)

# ── Info ────────────────────────────────────────────
message(STATUS "")
message(STATUS "  Drum X Stem v${PROJECT_VERSION}")
message(STATUS "  Identity: ${FM1_IDENTITY}")
message(STATUS "  BSP: ${BSP_AVAILABLE}")
message(STATUS "")
