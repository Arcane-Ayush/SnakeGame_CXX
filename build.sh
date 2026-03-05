#!/bin/bash
# rm -rf build
# mkdir build
# cd build
# cmake ..
# make
# mv snake_cli ..
#!/bin/bash
set -e

#The optional parameter is clean after build.sh
if [ "$1" == "clean" ]; then
    echo "Cleaning build directory..."
    rm -rf build
    exit 0
fi

cmake -S . -B build
cmake --build build

echo "Done."
