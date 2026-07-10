#!/bin/sh
set -eu

ROOT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
BUILD_DIR="$ROOT_DIR/build/dev"
BIN="$BUILD_DIR/bin/simulator"

usage() {
    echo "Uso: $0 {build|remake|run}" >&2
    exit 1
}

link_compile_commands() {
    ln -sfn "$BUILD_DIR/compile_commands.json" "$ROOT_DIR/compile_commands.json"
}

build() {
    echo "Building the project..."
    cd "$ROOT_DIR"
    cmake --preset dev
    link_compile_commands
    cmake --build --preset dev
    echo "Done"
}
build-imgui() {
    echo "Building the project..."
    cd "$ROOT_DIR"
    cmake --preset dev-imgui
    link_compile_commands
    cmake --build --preset dev-imgui
    echo "Done"
}

remake() {
    echo "Clean-building the project..."
    cd "$ROOT_DIR"
    cmake --preset dev
    link_compile_commands
    cmake --build --preset dev --clean-first
    echo "Done"
}

run() {
    echo "Running the project..."

    if [ ! -x "$BIN" ]; then
        echo "Error: binary not found or not executable: $BIN" >&2
        echo "Run '$0 build' first." >&2
        exit 1
    fi

    cd "$BUILD_DIR/bin"
    ./simulator
    echo "Finished"
}

case "${1:-}" in
    build)
        build
        ;;
    remake)
        remake
        ;;
    run)
        run
        ;;
    build-imgui)
                build-imgui
        ;;
    *)
        usage
        ;;
esac
