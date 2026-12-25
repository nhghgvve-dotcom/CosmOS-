# CosmOS on Raspberry Pi 3 (ARM64)

This is the first ARM64 hardware bring-up for the original CosmOS. It is separate from the existing x86-64 Limine/UEFI build, so the PC/VM target remains unchanged.

## Current milestone
- Builds an AArch64 kernel image for the Pi 3 Cortex-A53.
- Starts on core 0 and parks the other cores.
- Initializes PL011 UART on GPIO14/GPIO15 and prints a boot banner.
- Builds a raw, partitioned SD-card `.img` with a FAT32 boot partition.
- Includes the Raspberry Pi firmware files, device tree, configuration, and `kernel8.img`.

## Important: this is not the full desktop yet
The current image is a UART proof-of-life bring-up build. It is **not yet the graphical CosmOS desktop** and will not provide a desktop/browser experience. The ARM port still needs framebuffer/mailbox support, memory management, interrupts/timer, USB input, and then the desktop/apps must be ported.

## Build
Install the AArch64 cross compiler, binutils, Git, dosfstools, fdisk, and util-linux on Ubuntu, then run:
```bash
bash raspberry-pi3/build.sh
```
The raw image is written to `build/raspberry-pi3/CosmOS-RaspberryPi3-ARM64.img`.

## Flashing
1. Download the `CosmOS-RaspberryPi3-ARM64-SD-Image` artifact from the successful GitHub Actions run.
2. Extract the `.img` file if GitHub downloads it in an archive.
3. Open Raspberry Pi Imager, choose **Use custom**, and select the `.img`.
4. Select the **spare** microSD card and verify the selected drive before writing. Writing erases that card.
5. Eject it safely, insert it into the Pi 3, and power on.

The image is intentionally small (257 MB); it does not fill a 32 GB card. The unused capacity is normal for this early boot-only image.

## Hardware
Keep your working Raspberry Pi OS card unchanged and use a separate spare microSD card for experiments. UART is 3.3V TTL, 115200 baud, 8 data bits, no parity, 1 stop bit. Never connect 5V to GPIO UART pins.
