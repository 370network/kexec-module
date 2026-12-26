# kexec-module
Light scaffolding for building kexec as a loadable kernel module

`kernel/`: build `kexec-mod.ko` module that exposes kexec functionality as
ioctls on `/dev/kexec`.
Unlike [ford_kexec](https://github.com/chaosmaster/ford_kexec) this avoids
files that are almost, but not quite, exact copies of in-tree functionality.
Some hacks are still needed of course, but at least you can easily see what
they are. The hacks are currently tuned for 3.8 x86 and arm kernels.

```
#basic steps for BCM
#set CROSS_COMPILE
#get linux 3.0.56
#disable CONFIG_ARM_UNWIND (aeabi unwind not on PAX)
#make CONFIG_LOCALVERSION empty
#enable CONFIG_MODULE_UNLOAD
#disable CONFIG_MODVERSIONS
#get an ARCH=arm config, build it out

KDIR=/root/linux-3.0.56/ ARCH=arm make
```

`user/`: build `redir.so` that acts as an LD_PRELOAD interposer for syscall()
and reboot() libc.so calls to allow use of unpatched `kexec-tools`.

```
#basic steps for BCM
CC=${CROSS_COMPILE}gcc make
```

# device usage
non-linux
```
#load the module
insmod kexec-mod.ko

#load a file (eg https://github.com/HTC-Leo-Revival-Project/fb_fun/ thanks Leandro)
LD_PRELOAD=/data/app/MAINAPP/redir.so kexec --atags -d -x -y -l fbfun.bin

#jump to it
LD_PRELOAD=/data/app/MAINAPP/redir.so kexec -d -x -y -e
```

linux (eg original kernel dump from /dev/block/mtdblock3) + gzipped initrd from /dev/block/mtdblock4

loading bigger files seems to fail (or it just fails when loading from the SD card?)
```
#the pax kernel and ramdisk are in the uImage format, so strip the header and use the rest
# dd if=mtdblock3.img of=zImage bs=64 skip=1
# dd if=mtdblock4.img of=initrd.gz bs=64 skip=1

insmod kexec-mod.ko

LD_PRELOAD=/data/app/MAINAPP/redir.so kexec --atags -d -x -y -f zImage --command-line="console=ttyAMA3,115200n8 mem=64M ignore_loglevel loglevel=8 bootmemheap mtdparts=bcm5892-nand:768k(boot),512k(nvram_fac),768k(boot_res),4m(kernel),6m(ramdisk),6m(base),-(data) fbmen=0x42000000,512k@C??AC@  prolin.cfg=<insert the prolin.cfg example you have from your cmdline>" --initrd=/data/app/MAINAPP/initrd.gz

```
