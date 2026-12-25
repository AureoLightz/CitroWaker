#pragma once
// a small model of the game's heaps: one parent with a fixed size, solid heaps cut from it
#include <cstdint>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <new>
#include <vector>
typedef uint32_t u32; typedef int32_t s32; typedef uint8_t u8; typedef uint16_t u16; typedef int16_t s16; typedef float f32; typedef int BOOL;
struct JKRHeap {
  virtual ~JKRHeap() {}
  static JKRHeap* cur; static JKRHeap* getCurrentHeap() { return cur; } static JKRHeap* getSystemHeap() { return nullptr; }
  static JKRHeap* findFromRoot(void*); static void free(void*, JKRHeap*) {}
  static void* alloc(size_t n, int a, JKRHeap* h) { return (h ? h : cur)->do_alloc(n, a); }
  virtual void* do_alloc(size_t, int) { return nullptr; }
  virtual u32 getFreeSize() { return 0; } virtual u32 getTotalFreeSize() { return getFreeSize(); } virtual u32 getHeapSize() { return 0; }
};
struct JKRSolidHeap : JKRHeap {
  std::vector<u8, std::allocator<u8>>* store; u8* base; u32 size, used = 0;
  void* do_alloc(size_t n, int a) override { if (a < 8) a = 8; if (a > 8 && a == int(__STDCPP_DEFAULT_NEW_ALIGNMENT__)) a = 8;   // 8: operator new's alignment on the 3DS
    u32 at = (used + a - 1) & ~u32(a - 1); n = (n + 3) & ~size_t(3); if (at + n > size) return nullptr; used = at + u32(n); return base + at; }
  u32 getFreeSize() override { return size - used; } u32 getHeapSize() override { return size; }
};
typedef void (*JKRPcAllocFailureFn)(JKRHeap*, u32, int);
