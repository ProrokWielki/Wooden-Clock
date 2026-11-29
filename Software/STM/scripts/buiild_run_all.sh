#! /bin/sh -e

cd /workspaces/Wooden-Clock/Software/STM

rm -rf  /workspaces/Wooden-Clock/Software/STM/build

# arm gcc
cmake --preset arm-gcc-debug
cmake --build --preset arm-gcc-debug

cmake --preset arm-gcc-size
cmake --build --preset arm-gcc-size

cmake --preset arm-gcc-speed
cmake --build --preset arm-gcc-speed

cmake --preset arm-gcc-release
cmake --build --preset arm-gcc-release

cmake --preset arm-gcc-hil
cmake --build --preset arm-gcc-hil
ctest --preset arm-gcc-hil

# arm clang
cmake --preset arm-clang-debug
cmake --build --preset arm-clang-debug

cmake --preset arm-clang-size
cmake --build --preset arm-clang-size

cmake --preset arm-clang-speed
cmake --build --preset arm-clang-speed

cmake --preset arm-clang-release
cmake --build --preset arm-clang-release

cmake --preset arm-clang-hil
cmake --build --preset arm-clang-hil
ctest --preset arm-clang-hil

# pc gcc
cmake --preset pc-gcc-debug
cmake --build --preset pc-gcc-debug
ctest --preset pc-gcc-debug

cmake --preset pc-gcc-size
cmake --build --preset pc-gcc-size
ctest --preset pc-gcc-size

cmake --preset pc-gcc-speed
cmake --build --preset pc-gcc-speed
ctest --preset pc-gcc-speed

cmake --preset pc-gcc-release
cmake --build --preset pc-gcc-release
ctest --preset pc-gcc-release

# pc clang
cmake --preset pc-clang-debug
cmake --build --preset pc-clang-debug
ctest --preset pc-clang-debug

cmake --preset pc-clang-size
cmake --build --preset pc-clang-size
ctest --preset pc-clang-size

cmake --preset pc-clang-speed
cmake --build --preset pc-clang-speed
ctest --preset pc-clang-speed

cmake --preset pc-clang-release
cmake --build --preset pc-clang-release
ctest --preset pc-clang-release

