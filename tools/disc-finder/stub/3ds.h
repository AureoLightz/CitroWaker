// Just enough of libctru for the drawing headers to compile on a PC; nothing here is run by view.cpp.
#pragma once
#include <cstdint>
#include <cstdlib>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int32_t s32; typedef s32 Result; typedef u32 Handle; typedef void* Thread;
#define SYSCLOCK_ARM11 268111856.0
#define U64_MAX UINT64_MAX
inline u64 svcGetSystemTick() { return 0; }
inline void svcSleepThread(int64_t) {}
inline void __dmb() {}
inline Thread threadCreate(void (*)(void*), void*, size_t, int, int, bool) { return nullptr; }
inline Result threadJoin(Thread, u64) { return 0; }
inline void threadFree(Thread) {}
