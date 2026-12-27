#!/usr/bin/env bash

build() {
    set -e
    cmake --preset debug
    cmake --build --preset debug

    printf "\n\n"
    ./build/game/app.exe
}

clean() {
    rm -rf build
    rm ./game/shaders/*.spv
}

shaders() {
    ./game/shaders/compile.sh
}

case $1 in
    "build")
        build
        exit;;
    "clean")
        clean
        exit;;
    "shaders")
        shaders
        exit;;
    "all")
        clean
        shaders
        build
        exit;;
    *)
        build
        exit;;
esac