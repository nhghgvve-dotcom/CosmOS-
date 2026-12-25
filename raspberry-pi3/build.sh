#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
CROSS="${CROSS_COMPILE:-aarch64-linux-gnu-}"
OUT="$ROOT/build/raspberry-pi3"
IMAGE="$OUT/CosmOS-RaspberryPi3-ARM64.img"
STAGE="$OUT/stage"
MOUNT="$OUT/mnt"
FIRMWARE="$OUT/firmware"

for tool in "${CROSS}gcc" "${CROSS}objcopy" git sfdisk losetup mkfs.vfat mount umount; do
  command -v "$tool" >/dev/null 2>&1 || { echo "Missing tool: $tool"; exit 1; }
done

mkdir -p "$OUT" "$STAGE" "$MOUNT"
rm -rf "$STAGE" "$FIRMWARE"
mkdir -p "$STAGE"

"${CROSS}gcc" -mcpu=cortex-a53 -march=armv8-a -ffreestanding -fno-stack-protector -fno-pic -fno-pie -nostdlib -nostartfiles -O2 -Wall -Wextra -c raspberry-pi3/boot.S -o "$OUT/boot.o"
"${CROSS}gcc" -mcpu=cortex-a53 -march=armv8-a -ffreestanding -fno-stack-protector -fno-pic -fno-pie -nostdlib -nostartfiles -O2 -Wall -Wextra -c raspberry-pi3/kernel.c -o "$OUT/kernel.o"
"${CROSS}gcc" -nostdlib -nostartfiles -Wl,-T,raspberry-pi3/linker.ld -Wl,--build-id=none "$OUT/boot.o" "$OUT/kernel.o" -o "$OUT/kernel8.elf"
"${CROSS}objcopy" "$OUT/kernel8.elf" -O binary "$OUT/kernel8.img"

# Fetch the Raspberry Pi 3 firmware files needed by the Pi's boot ROM/firmware.
git clone --depth 1 https://github.com/raspberrypi/firmware.git "$FIRMWARE"
for file in bootcode.bin start.elf fixup.dat bcm2710-rpi-3-b.dtb; do
  test -f "$FIRMWARE/boot/$file" || { echo "Missing firmware file: $file"; exit 1; }
  cp "$FIRMWARE/boot/$file" "$STAGE/$file"
done
if [ -d "$FIRMWARE/boot/overlays" ]; then
  cp -r "$FIRMWARE/boot/overlays" "$STAGE/overlays"
fi
cp raspberry-pi3/config.txt "$STAGE/config.txt"
cp "$OUT/kernel8.img" "$STAGE/kernel8.img"
cat > "$STAGE/README.txt" <<'EOF'
CosmOS Raspberry Pi 3 ARM64 early hardware bring-up image.
This build currently boots a UART proof-of-life kernel, not the full graphical CosmOS desktop.
The image contains a FAT32 boot partition with Raspberry Pi firmware and kernel8.img.
UART console: GPIO14 TX, GPIO15 RX, GND; 115200 8N1, 3.3V TTL only.
EOF

# Create a small raw SD-card image. Raspberry Pi Imager writes it to the full card;
# the remaining card capacity is intentionally left unused for this bring-up build.
rm -f "$IMAGE"
truncate -s 257M "$IMAGE"
sfdisk "$IMAGE" <<'EOF'
label: dos
unit: sectors

start=2048, size=524288, type=c
EOF

LOOP=""
cleanup() {
  if mountpoint -q "$MOUNT"; then sudo umount "$MOUNT"; fi
  if [ -n "$LOOP" ]; then sudo losetup -d "$LOOP" || true; fi
}
trap cleanup EXIT
LOOP="$(sudo losetup --find --show --partscan "$IMAGE")"
PART="${LOOP}p1"
for _ in $(seq 1 20); do
  [ -b "$PART" ] && break
  sleep 0.25
done
[ -b "$PART" ] || { echo "Partition device did not appear: $PART"; exit 1; }
sudo mkfs.vfat -F 32 -n COSMOS "$PART"
sudo mount "$PART" "$MOUNT"
sudo cp -r "$STAGE/." "$MOUNT/"
sync
sudo umount "$MOUNT"
sudo losetup -d "$LOOP"
LOOP=""
trap - EXIT

# Keep a ZIP of the boot files as a secondary debugging artifact.
(cd "$STAGE" && zip -qr "$OUT/CosmOS-RaspberryPi3-ARM64.zip" .)
echo "Built $IMAGE"
