export DEVKITPRO=/opt/devkitpro DEVKITARM=/opt/devkitpro/devkitARM; cd /st
B=$DEVKITARM/bin/arm-none-eabi; F="-march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft"; I="-I/arm/src -I$DEVKITPRO/libctru/include -D__3DS__"
b(){ $B-g++ -std=c++20 -O2 -w -mword-relocations -ffunction-sections $F $I -DAUDIO_FILE="\"$2\"" $3 main.cpp -specs=3dsx.specs -Wl,--gc-sections -L$DEVKITPRO/libctru/lib -lctru -lm -o $1.elf; }
b old /st/old_audio.cpp & b new /arm/src/audio_3ds.cpp & b silent /arm/src/audio_3ds.cpp -DN3DS_TEST_DSP_SILENT=1 & wait
