// Test that __asan_allocas_unpoison clears the whole range [top, bottom) when
// top is not granule-aligned.
//
// RUN: %clangxx_asan -O0 %s -o %t && %run %t

#include <assert.h>
#include <sanitizer/asan_interface.h>
#include <stdint.h>

extern "C" void __asan_allocas_unpoison(uintptr_t top, uintptr_t bottom);

alignas(64) static char buffer[64];

int main() {
  __asan_poison_memory_region(buffer, sizeof(buffer));
  uintptr_t top = reinterpret_cast<uintptr_t>(buffer) + 1;
  uintptr_t bottom = reinterpret_cast<uintptr_t>(buffer) + sizeof(buffer);
  __asan_allocas_unpoison(top, bottom);
  assert(!__asan_region_is_poisoned(reinterpret_cast<void *>(top),
                                    bottom - top));
  return 0;
}
