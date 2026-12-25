# CosmOS on Raspberry Pi 3 (ARM64)

This is the first ARM64 hardware bring-up for the original CosmOS. It is separate from the existing x86-64 Limine/UEFI build, so the PC/VM target remains unchanged.

## Current milestone
- Builds an AArch64 kernel image for the Pi 3 Cortex-A53.
- Starts on core 0 and parks the other cores.
- Initializes PL011 UART on GPIO14/GPIO15 and prints a boot banner.
- Packages config.txt and kernel8.img as a GitHub Actions artifact.

## Not implemented yet
This is not yet the full CosmOS desktop. The current desktop kernel is x86-64 and contains x86-specific instructions and PC hardware drivers. The ARM port still needs framebuffer/mailbox support, memory management, interrupts/timer, USB input, and then the desktop/apps must be ported.

## Build
Install gcc-aarch64-linux-gnu, binutils-aarch64-linux-gnu, and zip on Ubuntu, then run:
bash raspberry-pi3/build.sh

## Hardware
The Pi firmware files must also be present on the FAT32 boot partition. Keep your existing Raspberry Pi OS card unchanged and use a separate spare microSD card for experiments. UART is 3.3V TTL, 115200 baud, 8 data bits, no parity, 1 stop bit. Never connect 5V to GPIO UART pins.
