#!/bin/bash
# CIT211 OS Kernel Build Script
set -e

ROOT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
KERNEL_DIR="$ROOT_DIR/src"
BUILD_DIR="$ROOT_DIR/build"
INC_DIR="$ROOT_DIR/include"

mkdir -p "$BUILD_DIR"

# Compile all kernel source files
echo "Compiling kernel sources..."
for source in memory process io fs kernel syscalls appstore libc; do
    gcc -m32 -std=gnu11 -ffreestanding -fno-stack-protector -fno-pie \
        -I"$INC_DIR" -I"$ROOT_DIR" -c "$KERNEL_DIR/$source.c" \
        -o "$BUILD_DIR/$source.o"
done

gcc -m32 -I"$INC_DIR" -c "$ROOT_DIR/boot/entry.S" -o "$BUILD_DIR/entry.o"

echo "Linking kernel..."
ld -m elf_i386 -T "$ROOT_DIR/boot/linker.ld" \
    -o $BUILD_DIR/kernel.elf \
    $BUILD_DIR/entry.o \
    $BUILD_DIR/libc.o \
    $BUILD_DIR/memory.o \
    $BUILD_DIR/process.o \
    $BUILD_DIR/io.o \
    $BUILD_DIR/fs.o \
    $BUILD_DIR/kernel.o \
    $BUILD_DIR/syscalls.o \
    $BUILD_DIR/appstore.o

echo "Kernel built: $BUILD_DIR/kernel.elf"
ls -la $BUILD_DIR/kernel.elf
