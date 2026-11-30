# rpi4-baremetal-os

Repository for developing a bare-metal OS for Raspberry Pi (ARM v8).

## Getting Started

Get start4.elf, fixup4.dat, and bcm2711-rpi-4-b.dtb from the following
link: https://github.com/raspberrypi/firmware/tree/master/boot, and 
place them in firmware/ directory.

Make sure aarch64-linux-gnu-gcc and QEMU 9.x (including gtk library)
are installed on your machine, and to run the OS on emulated rpi4, run:

```sh
make qemu
```

To run it on the real hardware, first build the image:

```sh
make all
```

Then flash the image onto the card:

```sh
make flash
```

Connect a monitor to the HDMI port to see the framebuffer output
(not tested yet).
For a serial console (debug), use:

```sh
make run
```
