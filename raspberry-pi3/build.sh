#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
CROSS="${CROSS_COMPILE:-aarch64-linux-gnu-}"
for tool in "${CROSS}gcc" "${CROSS}objcopy"; do
 command -v "$tool" >/dev/null 2>&1 || { echo "Missing tool: $tool"; exit 1; }
done
mkdir -p build/raspberry-pi3/image
"${CROSS}gcc" -mcpu=cortex-a53 -march=armv8-a -ffreestanding -fno-stack-protector -fno-pic -fno-pie -nostdlib -nostartfiles -O2 -Wall -Wextra -c raspberry-pi3/boot.S -o build/raspberry-pi3/boot.o
"${CROSS}gcc" -mcpu=cortex-a53 -march=armv8-a -ffreestanding -fno-stack-protector -fno-pic -fno-pie -nostdlib -nostartfiles -O2 -Wall -Wextra -c raspberry-pi3/kernel.c -o build/raspberry-pi3/kernel.o
"${CROSS}gcc" -nostdlib -nostartfiles -Wl,-T,raspberry-pi3/linker.ld -Wl,--build-id=none build/raspberry-pi3/boot.o build/raspberry-pi3/kernel.o -o build/raspberry-pi3/kernel8.elf
"${CROSS}objcopy" build/raspberry-pi3/kernel8.elf -O binary build/raspberry-pi3/kernel8.img
cp raspberry-pi3/config.txt build/raspberry-pi3/image/config.txt
cp build/raspberry-pi3/kernel8.img build/raspberry-pi3/image/kernel8.img
printf '%s\n' 'CosmOS Pi 3 ARM64 early bring-up.' 'Copy config.txt and kernel8.img to a FAT32 boot partition containing the Pi firmware files.' 'UART console: GPIO14 TX, GPIO15 RX, GND; 115200 8N1, 3.3V TTL only.' 'This is not the full graphical CosmOS desktop.' > build/raspberry-pi3/image/README.txt
(cd build/raspberry-pi3/image && zip -qr ../CosmOS-RaspberryPi3-ARM64.zip .)
echo "Built build/raspberry-pi3/CosmOS-RaspberryPi3-ARM64.zip"
