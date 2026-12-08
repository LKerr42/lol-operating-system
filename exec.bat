@echo off

cd build

qemu-system-x86_64 ^
    -drive format=raw,file=os.img ^
    -m 4G ^
    -machine i8042=on 