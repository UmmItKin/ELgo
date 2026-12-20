set shell := ["bash", "-euo", "pipefail", "-c"]

default:
    just --list

build type="Release":
    cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE={{type}}
    cmake --build build --parallel

run: build
    ./build/elgo

clean:
    rm -rf build
