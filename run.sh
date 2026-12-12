#!/bin/bash
set -xue 

#qemu-file-path 
QEMU=qemu-system-riscv32

# Compiler 
CC=clang
FLAGS="-std=c11 -O2 -g3 -Wall -Wextra --target=riscv32-unknown-elf -fuse-ld=lld -fno-stack-protector -ffreestanding -nostdlib"

#Build the Kernel 
$CC $FLAGS -Wl,-Tkernel.ld -Wl,-Map=kernel.map -o kernel.elf \
        kernel.c common.c

# Start qemu
$QEMU -machine virt -bios default -nographic -serial mon:stdio --no-reboot -kernel kernel.elf
