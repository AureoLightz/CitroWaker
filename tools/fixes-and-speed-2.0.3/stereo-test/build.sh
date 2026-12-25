export DEVKITPRO=/opt/devkitpro DEVKITARM=/opt/devkitpro/devkitARM
set -e; cd /st; B=$DEVKITARM/bin/arm-none-eabi; F="-march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft"; I="-I/arm/citro3d/include -I$DEVKITPRO/libctru/include -I/arm/src -I/hw6/src -D__3DS__"; mkdir -p o
ls /arm/citro3d/source/*.c /arm/citro3d/source/maths/*.c | xargs -P4 -I{} sh -c "$B-gcc -O2 -w -mword-relocations -ffunction-sections $F $I -DCITRO3D_BUILD -c {} -o o/\$(basename {}).o"
$B-g++ -std=c++20 -O2 -w -mword-relocations -ffunction-sections $F $I -include /st/log.h -c main.cpp -o o/main.o
$B-g++ -std=c++20 -O2 -w -mword-relocations $F $I -c /hw6/src/picaenc.cpp -o o/pe.o
$B-g++ -specs=3dsx.specs $F -Wl,--gc-sections o/*.o -L$DEVKITPRO/libctru/lib -lctru -lm -o st.elf && ls -la st.elf
