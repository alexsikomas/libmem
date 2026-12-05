// Similar to the arena allocator but for fixed size data
// I've seen this referred to by different names including:
// fixed-size linear, single-type arena, non-freeing slab,
// and of course bump allocator
#pragma once
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <sys/mman.h>

struct Bump {
    uint8_t *start = nullptr;
    size_t cap = 0;
    size_t offset = 0;
    size_t obj_size = 0;
};

Bump bump_init(size_t cap, size_t obj_size);
// Returns null if out of space
void* bump_alloc(Bump* b);
void bump_clear(Bump *b);
void bump_destroy(Bump *b);



