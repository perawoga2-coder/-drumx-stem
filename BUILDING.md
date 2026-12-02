# Building Drum X Firmware

## Quick Start (GitHub Actions — recommended)

Push a tag to trigger automatic build:

```bash
git tag v1.0.0
git push origin v1.0.0
```

GitHub Actions builds the .fwsc using the shared FM-1 workflow.
Download the artifact from the Actions tab or the Release page.

## Local Build

### Prerequisites

1. **ARM cross-compiler:**
   ```bash
   # Ubuntu/Debian
   sudo apt install gcc-arm-none-eabi cmake

   # macOS
   brew install arm-none-eabi-gcc cmake

   # Windows: download from developer.arm.com
   ```

2. **felucca-bsp submodule:**
   ```bash
   git submodule update --init --recursive
   ```

### Build

```bash
chmod +x build.sh
./build.sh
```

Output files in `build/`:
- `drumx-stem.elf` — ELF with debug symbols
- `drumx-stem.bin` — raw binary
- `drumx-stem.fwsc` — installable package (if packaging tool available)

### Install on FM-1

1. Open `web/installer/index.html` in Chrome or Edge
2. Connect FM-1 by USB
3. Click "Install Drum X"

Or use the command-line installer:
```bash
python3 tools/fm1_install.py build/drumx-stem.fwsc
```

## Project Structure

```
drumx-stem/
├── src/              C firmware source
│   ├── main.c        entry point + audio callback
│   ├── engine/       6 drum synth engines
│   ├── seq/          sequencer + clock + hi-hat helper
│   ├── fx/           reverb, delay, drive, filter, compressor
│   ├── mixer/        8-channel mixer
│   └── hal/          HAL stubs (replaced by BSP on real FM-1)
├── firmware/
│   ├── bsp/          felucca-bsp submodule (MPL-2.0)
│   └── fm1_app.ld    linker script
├── web/
│   └── installer/    browser-based firmware installer
├── CMakeLists.txt    build configuration
├── build.sh          build script
└── .github/workflows/  GitHub Actions CI
```

## License

MPL-2.0 — written fresh, no GPL code copied.
