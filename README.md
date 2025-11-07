# UEFI Application Template

This project is a UEFI application template for practicing x86 baremetal programming.

## Project Structure

```
uefi_app/
├── UefiAppPkg/                      # UEFI Package (EDK2 standard)
│   ├── UefiAppPkg.dsc              # Package build configuration
│   ├── Include/
│   │   └── Library/                # Public header files
│   │       ├── UefiCpuInfoLib.h    # CPU information library header
│   │       ├── UefiMemoryMapLib.h  # Memory map library header
│   │       ├── UefiPciLib.h        # PCI bus library header
│   │       └── UefiIoLib.h         # I/O port library header
│   ├── Library/                    # Library implementations
│   │   ├── UefiCpuInfoLib/         # CPU information library
│   │   │   ├── UefiCpuInfoLib.inf
│   │   │   └── UefiCpuInfoLib.c
│   │   ├── UefiMemoryMapLib/       # Memory map library
│   │   │   ├── UefiMemoryMapLib.inf
│   │   │   └── UefiMemoryMapLib.c
│   │   ├── UefiPciLib/             # PCI bus library
│   │   │   ├── UefiPciLib.inf
│   │   │   └── UefiPciLib.c
│   │   └── UefiIoLib/              # I/O port library
│   │       ├── UefiIoLib.inf
│   │       └── UefiIoLib.c
│   └── Application/                # Applications
│       └── Main/                   # Main application
│           ├── Main.inf
│           └── Main.c
├── Scripts/                        # Build and test scripts
│   ├── build.sh                    # Build script
│   ├── install_toolchain.sh        # Toolchain installer
│   ├── check_env.sh                # Environment checker
│   ├── test_qemu.sh                # QEMU test script
│   └── setup_env.sh                # Environment setup
├── Build/                          # Build outputs
├── output/                         # Final outputs
├── venv/                           # Python virtual environment
├── ovmf/                           # OVMF BIOS files
├── .gitignore                      # Git ignore file
└── README.md                       # This documentation
```

## 🚀 Quick Start

1. **Install Toolchain**:
   ```bash
   ./Scripts/install_toolchain.sh
   ```

2. **Check Environment**:
   ```bash
   ./Scripts/check_env.sh
   ```

3. **Build and Test**:
   ```bash
   ./Scripts/build.sh
   ./Scripts/test_qemu.sh
   ```

## Build Requirements

1. **Automatic Installation (Recommended)**:
   ```bash
   ./Scripts/install_toolchain.sh
   ```
   This script installs EDK2, GCC, NASM, Python3, QEMU, OVMF, and other necessary tools.

2. **Manual Installation (EDK2)**:
   ```bash
   git clone https://github.com/tianocore/edk2.git
   cd edk2
   git submodule update --init --recursive
   make -C BaseTools
   ```

3. **Build Environment Setup**:
   ```bash
   source ./Scripts/setup_env.sh
   ```

4. **Install OVMF (for QEMU testing, if not using automatic installation)**:
   ```bash
   sudo apt install ovmf  # Ubuntu/Debian
   # Or download OVMF files to ovmf/ directory
   ```

## Build Instructions

```bash
# Grant execution permissions
chmod +x Scripts/build.sh

# Build execution (architecture and target can be specified)
./Scripts/build.sh X64 DEBUG    # X64 debug build (default)
./Scripts/build.sh IA32 RELEASE # IA32 release build
```

The build process now uses the EDK2 standard package structure with `UefiAppPkg/UefiAppPkg.dsc`.

## Execution Instructions

Copy the built EFI file to a FAT32 formatted USB drive and execute it from the UEFI boot menu.

```
USB Drive/
├── EFI/
│   └── BOOT/
│       └── BOOTX64.EFI  # Copy Main.efi as BOOTX64.EFI
└── Main.efi             # Or execute directly
```

## Main Features

The current template includes the following features:

- **Basic Output**: Hello World message
- **System Information**: UEFI version display
- **CPU Information Explorer**: Processor details, features, and capabilities
- **Memory Map Analysis**: System memory layout with statistics
- **PCI Bus Scanner**: Device enumeration and information display
- **I/O Port Control**: Keyboard LED control, PIT timer, and serial port initialization
- **User Input**: Key input waiting with hardware control demonstrations

## Extension Ideas

Based on this template, you can practice the following x86 baremetal programming:

1. **CPUID Programming**: Processor information exploration
2. **I/O Port Control**: Direct hardware control
3. **Interrupt Handling**: IDT setup and exception processing
4. **PCI Bus Programming**: Device discovery and configuration
5. **Graphics Programming**: VGA/framebuffer control
6. **Timer Programming**: PIT/HPET usage
7. **Disk I/O**: BIOS interface utilization

## Debugging and Testing

- **DEBUG builds** include more detailed debug information.
- **Testing with QEMU**:

```bash
# Automatic testing (recommended)
./Scripts/test_qemu.sh

# Manual QEMU execution
qemu-system-x86_64 \
  -m 512 \
  -drive if=pflash,format=raw,unit=0,file=ovmf/OVMF_CODE_4M.fd,readonly=on \
  -drive if=pflash,format=raw,unit=1,file=ovmf/OVMF_VARS_4M.fd \
  -drive file=fat:rw:output,format=raw \
  -net none \
  -serial stdio
```

The script automatically detects OVMF files in the local `ovmf/` directory or system paths (`/usr/share/OVMF/`, `/usr/share/edk2/ovmf/`, etc.).

- **Testing on real hardware**: Copy EFI files to a FAT32 USB drive.

## References

- [UEFI Specification](https://uefi.org/specifications)
- [EDK2 Documentation](https://github.com/tianocore/edk2/tree/master/BaseTools)
- [OSDev Wiki UEFI](https://wiki.osdev.org/UEFI)
