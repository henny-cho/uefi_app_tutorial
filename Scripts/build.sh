#!/bin/bash

# UEFI application build script
# Assumes EDK2 environment is set up

set -e

echo "Starting UEFI application build..."

# EDK2 environment setup (using venv)
source Scripts/setup_env.sh

# Add packages to PACKAGES_PATH
export PACKAGES_PATH=$PACKAGES_PATH:$EDK2_PATH/MdeModulePkg:$(pwd)/UefiAppPkg

# Architecture selection (default: X64)
ARCH=${1:-X64}
TARGET=${2:-DEBUG}

echo "Build target: $ARCH $TARGET"

# Execute build
build -a $ARCH -t GCC -p UefiAppPkg/UefiAppPkg.dsc

echo "Build completed!"
echo "Output file: Build/UefiAppPkg/DEBUG_GCC/${ARCH}/Application/Main/Main.efi"

# Copy EFI file (for convenience)
mkdir -p output
cp Build/UefiAppPkg/DEBUG_GCC/${ARCH}/Application/Main/Main.efi output/Main.efi

echo "EFI file copied to output/Main.efi."

