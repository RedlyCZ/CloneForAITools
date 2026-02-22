#!/bin/bash

# 1. Make sure build directory exists
mkdir -p build

# 2. Configure project
echo "--- Configuring project ---"
echo ""
cmake --preset linux-debug
if [ $? -ne 0 ]; then
	echo "Configuration failed"
	exit 1
fi
echo ""

# 3. Build project
echo "--- Building project ---"
echo ""
cmake --build --preset linux-debug
if [ $? -ne 0 ]; then
	echo "Build failed"
	exit 1
fi
echo ""

echo "Installation successfull"
exit 0