#!/bin/bash

# UEFI development toolchain installation script
# For Ubuntu/Debian based systems

set -e

echo "=========================================="
echo "Starting UEFI development toolchain installation"
echo "=========================================="

# Update system packages
echo "Updating system packages..."
sudo apt update

# Install basic development tools
echo "Installing basic development tools..."
sudo apt install -y \
    git \
    build-essential \
    python3 \
    python3-pip \
    uuid-dev \
    nasm \
    acpica-tools \
    gcc-multilib \
    g++-multilib

# Install additional packages for EDK2 building
echo "Installing additional packages for EDK2 building..."
sudo apt install -y \
    bison \
    flex \
    libssl-dev \
    bc \
    iasl \
    gcc-aarch64-linux-gnu \
    gcc-arm-linux-gnueabi

# Install Python modules (for EDK2 build system)
echo "Installing Python modules..."
pip3 install --user edk2-pytool-library

# Install QEMU and OVMF (for testing)
echo "Installing QEMU (for testing)..."
sudo apt install -y \
    qemu-system-x86 \
    qemu-system-arm \
    qemu-efi

echo "Installing OVMF firmware (for UEFI emulation)..."
sudo apt install -y \
    ovmf

# Download and setup EDK2
echo "Downloading EDK2..."
if [ ! -d "$HOME/edk2" ]; then
    cd $HOME
    git clone https://github.com/tianocore/edk2.git
    cd edk2
    git submodule update --init --recursive

    # Build BaseTools
    echo "Building BaseTools..."
    make -C BaseTools
else
    echo "EDK2 already exists. Please check for updates."
fi

# Create environment setup script
echo "Creating environment setup script..."
cat > $HOME/setup_edk2_env.sh << 'EOF'
#!/bin/bash
# EDK2 environment setup script

export EDK2_PATH=$HOME/edk2
export WORKSPACE=$(pwd)
export PACKAGES_PATH=$WORKSPACE:$EDK2_PATH

# PYTHONPATH setup (if needed)
export PYTHONPATH=$PYTHONPATH:$EDK2_PATH/BaseTools/Source/Python

# Initialize EDK2 environment
cd $EDK2_PATH
source edksetup.sh

# Return to working directory
cd $WORKSPACE

echo "EDK2 environment has been set up."
echo "EDK2_PATH: $EDK2_PATH"
echo "WORKSPACE: $WORKSPACE"
EOF

chmod +x $HOME/setup_edk2_env.sh

# Add EDK2 environment setup to .bashrc (optional)
echo "Adding EDK2 environment setup to bashrc..."
if ! grep -q "setup_edk2_env.sh" $HOME/.bashrc; then
    echo "# EDK2 environment auto setup" >> $HOME/.bashrc
    echo "source \$HOME/setup_edk2_env.sh" >> $HOME/.bashrc
fi

# Installation complete message
echo "=========================================="
echo "UEFI development toolchain installation completed!"
echo ""
echo "Setup methods:"
echo "1. source \$HOME/setup_edk2_env.sh"
echo "2. Or it will be set up automatically in the next terminal."
echo ""
echo "Build test:"
echo "cd /home/hyun/works/uefi_app"
echo "./Scripts/build.sh"
echo ""
echo "Installed main tools:"
echo "- EDK2: $HOME/edk2"
echo "- GCC, NASM, Python3"
echo "- QEMU (for testing)"
echo "- OVMF firmware (for UEFI emulation)"
echo "- ACPICA Tools (for ACPI)"
echo "=========================================="

