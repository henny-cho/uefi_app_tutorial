#!/bin/bash

# UEFI development environment check script

echo "=========================================="
echo "UEFI Development Environment Check"
echo "=========================================="

# Check basic tools
check_tool() {
    if command -v $1 &> /dev/null; then
        echo "✓ $1: $(which $1)"
        if [ $# -eq 2 ]; then
            $1 --version | head -1
        fi
    else
        echo "✗ $1: not installed"
    fi
}

echo "Basic tools:"
check_tool git
check_tool gcc "version"
check_tool python3 "version"
check_tool nasm "version"
check_tool iasl

echo ""
echo "EDK2 environment:"
if [ -d "$HOME/edk2" ]; then
    echo "✓ EDK2 directory: $HOME/edk2"
    if [ -d "$HOME/edk2/BaseTools" ]; then
        echo "✓ BaseTools exists"
    else
        echo "✗ BaseTools missing"
    fi
else
    echo "✗ EDK2 directory not found"
fi

echo ""
echo "Environment variables:"
echo "EDK2_PATH: ${EDK2_PATH:-not set}"
echo "WORKSPACE: ${WORKSPACE:-not set}"
echo "PACKAGES_PATH: ${PACKAGES_PATH:-not set}"

echo ""
echo "Python modules:"
if [ -d "./venv" ]; then
    if source ./venv/bin/activate 2>/dev/null && ./venv/bin/python3 -c "import edk2toollib" &> /dev/null; then
        echo "✓ edk2-pytool-library installed (venv)"
        echo "  venv path: $(pwd)/venv"
    else
        echo "✗ edk2-pytool-library not installed (venv)"
    fi
else
    if python3 -c "import edk2toollib" &> /dev/null; then
        echo "✓ edk2-pytool-library installed (system)"
    else
        echo "✗ edk2-pytool-library not installed"
    fi
fi

echo ""
echo "QEMU (for testing):"
check_tool qemu-system-x86_64

echo "=========================================="

