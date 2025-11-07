#!/bin/bash

# UEFI app test script with QEMU

set -e

echo "=========================================="
echo "Starting UEFI app QEMU test"
echo "=========================================="

# EFI file path setup
EFI_FILE="output/Main.efi"
BOOT_DIR="qemu_boot"

if [ ! -f "$EFI_FILE" ]; then
    echo "EFI file not found. Please build first."
    echo "Usage: ./Scripts/build.sh && ./Scripts/test_qemu.sh"
    exit 1
fi

# Create QEMU boot directory
echo "Preparing QEMU boot directory..."
mkdir -p $BOOT_DIR/EFI/BOOT
cp $EFI_FILE $BOOT_DIR/EFI/BOOT/BOOTX64.EFI

# Find OVMF BIOS files
OVMF_VARS=""
OVMF_CODE=""

# Prefer local OVMF files
if [ -f "ovmf/OVMF_CODE_4M.fd" ]; then
    OVMF_CODE="ovmf/OVMF_CODE_4M.fd"
    OVMF_VARS="ovmf/OVMF_VARS_4M.fd"
elif [ -f "ovmf/OVMF_CODE.fd" ]; then
    OVMF_CODE="ovmf/OVMF_CODE.fd"
    OVMF_VARS="ovmf/OVMF_VARS.fd"
# System paths
elif [ -f "/usr/share/OVMF/OVMF_CODE_4M.fd" ]; then
    OVMF_CODE="/usr/share/OVMF/OVMF_CODE_4M.fd"
    OVMF_VARS="/usr/share/OVMF/OVMF_VARS_4M.fd"
elif [ -f "/usr/share/OVMF/OVMF_CODE.fd" ]; then
    OVMF_CODE="/usr/share/OVMF/OVMF_CODE.fd"
    OVMF_VARS="/usr/share/OVMF/OVMF_VARS.fd"
elif [ -f "/usr/share/qemu/OVMF.fd" ]; then
    OVMF_CODE="/usr/share/qemu/OVMF.fd"
    # Use CODE file only if VARS file is not available
    OVMF_VARS=""
elif [ -f "/usr/share/edk2/ovmf/OVMF_CODE.fd" ]; then
    OVMF_CODE="/usr/share/edk2/ovmf/OVMF_CODE.fd"
    OVMF_VARS="/usr/share/edk2/ovmf/OVMF_VARS.fd"
else
    echo "OVMF BIOS files not found."
    echo "Please install OVMF: sudo apt install ovmf"
    exit 1
fi

echo "OVMF_CODE: $OVMF_CODE"
echo "OVMF_VARS: $OVMF_VARS"

# Execute QEMU
echo "Starting QEMU..."
echo "To exit: Ctrl+A, X"
echo ""

# Build QEMU command
QEMU_CMD="qemu-system-x86_64 \
    -m 512 \
    -drive if=pflash,format=raw,unit=0,file=\"$OVMF_CODE\",readonly=on"

# Add OVMF_VARS if available
if [ -n "$OVMF_VARS" ] && [ -f "$OVMF_VARS" ]; then
    QEMU_CMD="$QEMU_CMD -drive if=pflash,format=raw,unit=1,file=\"$OVMF_VARS\""
fi

# Add remaining options
QEMU_CMD="$QEMU_CMD \
    -drive file=fat:rw:\"$BOOT_DIR\",format=raw \
    -net none \
    -nographic"

# Execute QEMU
eval $QEMU_CMD

# Cleanup
echo "Test completed. Cleaning up temporary files..."
rm -rf $BOOT_DIR

echo "=========================================="

