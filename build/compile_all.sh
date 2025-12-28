#!/bin/bash
#For Linux 
# Exit immediately if a command fails
set -e

echo "Starting compilation of all image filters..."

# Move to filters directory relative to build/
cd "$(dirname "$0")/../src/filters"

# Loop through each filter directory
for dir in */; do
    echo "Compiling $dir"
    cd "$dir"

    # Compile all C files in the directory
    gcc *.c -o "${dir%/}" -lm

    cd ..
done

echo "All filters compiled successfully."
