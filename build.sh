#!/bin/bash
#
# build.sh — Build Drum X firmware
# Usage: ./build.sh [clean]
#
# Outputs:
#   build/drumx-stem.elf   — ELF with debug symbols
#   build/drumx-stem.bin   — raw binary for packaging
#   build/drumx-stem.fwsc  — installable firmware package
#

set -e

PROJECT="drumx-stem"
BUILD_DIR="build"
IDENTITY="FM-1_980"
VERSION=$(grep 'VERSION' CMakeLists.txt | head -1 | grep -oP '\d+\.\d+\.\d+')

echo "═══════════════════════════════════════"
echo "  Drum X Stem v${VERSION}"
echo "  Building firmware for M-VAVE FM-1"
echo "═══════════════════════════════════════"

# Clean
if [ "$1" = "clean" ]; then
    echo "Cleaning build directory..."
    rm -rf "${BUILD_DIR}"
    echo "Done."
    exit 0
fi

# Check toolchain
if ! command -v arm-none-eabi-gcc &>/dev/null; then
    echo "ERROR: arm-none-eabi-gcc not found!"
    echo ""
    echo "Install the ARM toolchain:"
    echo "  Ubuntu/Debian: sudo apt install gcc-arm-none-eabi"
    echo "  macOS:         brew install arm-none-eabi-gcc"
    echo "  Windows:       download from developer.arm.com"
    echo ""
    echo "Or set ARM_TOOLCHAIN_PATH to your toolchain's bin/ directory."
    exit 1
fi

# Check BSP submodule
if [ ! -f "firmware/bsp/CMakeLists.txt" ]; then
    echo "WARNING: felucca-bsp submodule not found."
    echo "  Run: git submodule update --init --recursive"
    echo "  Building with HAL stubs (won't run on real FM-1)."
    echo ""
fi

# Configure
echo "Configuring..."
cmake -B "${BUILD_DIR}" \
    -DCMAKE_BUILD_TYPE=Release \
    -G "Unix Makefiles" \
    .

# Build
echo "Compiling..."
cmake --build "${BUILD_DIR}" -j$(nproc 2>/dev/null || echo 4)

# Check binary size
if [ -f "${BUILD_DIR}/${PROJECT}.bin" ]; then
    SIZE=$(stat -f%z "${BUILD_DIR}/${PROJECT}.bin" 2>/dev/null || stat -c%s "${BUILD_DIR}/${PROJECT}.bin" 2>/dev/null || echo "?")
    echo ""
    echo "Binary: ${BUILD_DIR}/${PROJECT}.bin (${SIZE} bytes)"

    # Size check: must fit in ~448 KB
    if [ "${SIZE}" != "?" ] && [ "${SIZE}" -gt 458752 ]; then
        echo "WARNING: Binary exceeds 448 KB! Won't fit in FM-1 flash."
    fi
fi

# Package as .fwsc (if packaging tool is available)
if [ -f "tools/fm1_package.py" ]; then
    echo "Packaging..."
    python3 tools/fm1_package.py \
        --input "${BUILD_DIR}/${PROJECT}.bin" \
        --output "${BUILD_DIR}/${PROJECT}.fwsc" \
        --identity "${IDENTITY}" \
        --version "v${VERSION}"
    echo "Package: ${BUILD_DIR}/${PROJECT}.fwsc"
elif [ -f "firmware/bsp/tools/publish.sh" ]; then
    echo "Packaging with BSP tools..."
    bash firmware/bsp/tools/publish.sh \
        "${BUILD_DIR}/${PROJECT}.bin" \
        "${BUILD_DIR}/${PROJECT}.fwsc" \
        "${IDENTITY}"
    echo "Package: ${BUILD_DIR}/${PROJECT}.fwsc"
else
    echo ""
    echo "NOTE: No packaging tool found."
    echo "  The .bin is ready but needs packaging to .fwsc"
    echo "  to install on the FM-1."
    echo "  Use GitHub Actions (zvenson/fm1-build) for automated builds."
fi

echo ""
echo "═══════════════════════════════════════"
echo "  Build complete!"
echo "═══════════════════════════════════════"
