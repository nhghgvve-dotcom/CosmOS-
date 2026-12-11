#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT"

for tool in git make gcc ld xorriso autoconf automake python3; do
    command -v "$tool" >/dev/null 2>&1 || { echo "Missing tool: $tool"; exit 1; }
done

if [ ! -d limine-src/.git ]; then
    git clone --depth=1 --branch=v12.x https://github.com/limine-bootloader/limine.git limine-src
fi

if [ ! -d limine-protocol/.git ]; then
    git clone --depth=1 https://github.com/limine-bootloader/limine-protocol.git limine-protocol
fi

if [ ! -x limine-src/configure ]; then
    (cd limine-src && ./bootstrap)
fi
(cd limine-src && ./configure --enable-uefi-x86-64 --enable-uefi-cd)
make -C limine-src

# The bootloader repository no longer contains the kernel protocol header.
# Keep the protocol definitions separate and select the official header
# explicitly instead of accidentally finding Limine's internal protos/limine.h.
HEADER="$ROOT/limine-protocol/include/limine.h"
[ -f "$HEADER" ] || { echo "Could not find official Limine protocol header: $HEADER"; exit 1; }

mkdir -p build iso_root/boot/limine iso_root/EFI/BOOT
python3 tools/gen_font.py build/font.h
gcc -std=gnu11 -O2 -Wall -Wextra -ffreestanding -fno-stack-protector \
    -fno-pic -fno-pie -fno-tree-vectorize -mgeneral-regs-only \
    -mno-red-zone -mcmodel=kernel -m64 \
    -I"$(dirname "$HEADER")" -I"$ROOT/build" -c kernel/kernel.c -o build/kernel.o
ld -nostdlib -static -z max-page-size=0x1000 -T linker.ld \
    -o build/cosmos.elf build/kernel.o

cp build/cosmos.elf iso_root/boot/cosmos.elf
cp boot/limine.conf iso_root/limine.conf
cp limine-src/bin/limine-uefi-cd.bin iso_root/boot/limine/
cp limine-src/bin/BOOTX64.EFI iso_root/EFI/BOOT/BOOTX64.EFI

xorriso -as mkisofs -R -r -J \
    --efi-boot boot/limine/limine-uefi-cd.bin -efi-boot-part --efi-boot-image \
    --protective-msdos-label iso_root -o build/CosmOS.iso

echo
echo "Build complete: $ROOT/build/CosmOS.iso"
