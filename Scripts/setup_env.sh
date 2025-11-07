#!/bin/bash
# EDK2 environment setup script (using venv)

export EDK2_PATH=$HOME/edk2
export WORKSPACE=$(pwd)
export PACKAGES_PATH=$WORKSPACE:$EDK2_PATH

# PYTHONPATH setup (using venv)
export PYTHONPATH="${PYTHONPATH:+$PYTHONPATH:}$EDK2_PATH/BaseTools/Source/Python"

# Activate venv
if [ -d "./venv" ]; then
    source ./venv/bin/activate
    echo "UEFI venv activated"
else
    echo "Warning: venv not found. Please create it first."
fi

# Initialize EDK2 environment
cd $EDK2_PATH
source edksetup.sh

# Return to working directory
cd $WORKSPACE

echo "=========================================="
echo "EDK2 environment setup completed"
echo "EDK2_PATH: $EDK2_PATH"
echo "WORKSPACE: $WORKSPACE"
echo "Python venv: $(which python3)"
echo "=========================================="
