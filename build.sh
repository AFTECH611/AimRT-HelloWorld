#!/bin/bash

set -ex

# Force GCC 13 (giống x1_infer)
export CC=/usr/bin/gcc-13
export CXX=/usr/bin/g++-13

# cmake configure
cmake -B build \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX=./build/install \
    -DHELLO_WORLD_BUILD_TESTS=OFF \
    -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
    "$@"

if [ -d ./build/install ]; then
    rm -rf ./build/install
fi

# build + install
cmake --build build --config Release --target install --parallel "$(nproc)"