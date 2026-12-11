# CosmOS Tablet Edition

**Product:** Cosmo Tab  
**Operating system:** CosmOS Tablet Edition  
**Development branch:** `tablet-edition`

This directory tracks the tablet-specific work while preserving the existing CosmOS desktop prototype.

## Development strategy

1. **VM-first preview:** keep building and booting the current freestanding x86-64 kernel in a UEFI virtual machine. This is the safe development target while the tablet UI and input stack are built.
2. **Tablet shell:** add a responsive landscape/portrait home screen, touch-sized controls, app launcher, quick settings, on-screen keyboard, and tablet window/navigation behavior.
3. **Input and device services:** implement and test pointer/touch input, display modes, storage, Wi-Fi, audio, battery and power services behind hardware-independent interfaces.
4. **Hardware port:** identify the exact Cosmo Tab donor model and its SoC, boot chain, display, touch controller, Wi-Fi and power hardware before selecting an ARM target and writing device support.
5. **Installable image:** only produce a physical-device image after the boot path, drivers, recovery method and data-safety checks are verified.

## First dashboard implementation

The first native Tablet Edition home dashboard is now in `kernel/tablet_ui.h` and is launched by the VM kernel on startup. It follows the uploaded reference with a left navigation rail, music/weather/task cards, a notebook/projects workspace, and a quick-share panel. The sidebar routes to the existing built-in windows.

This is a framebuffer-rendered first pass for mouse/keyboard VM testing. It does not yet provide real touchscreen input, live weather, streaming music, device discovery, or persistent notebook/task data.

## Current reality

The inherited kernel is a freestanding **x86-64 UEFI prototype**. It draws a graphical CosmOS shell in a VM, but it is not yet a complete tablet OS. The current VM ISO is not an Android replacement and is not expected to boot on a Samsung tablet.

The existing browser window is a UI placeholder, not a functioning web browser. Persistent app installation, a complete filesystem, touchscreen drivers, Wi-Fi, audio, battery reporting and a tablet-ready installer still need implementation.

## VM preview

The `Build CosmOS Tablet Edition VM Preview` GitHub Actions workflow builds the current x86-64 UEFI ISO and uploads it as an artifact named `CosmoTab-VM-Preview`. Attach that ISO to a fresh UEFI VM for testing. Do not write it to the tablet or a computer's internal drive.

## Hardware target decision

Before the physical port, record the exact Samsung model number (Settings → About tablet) and hardware revision. A model name alone may cover different chipsets. Keep the VM build independent of that future hardware-specific work.
