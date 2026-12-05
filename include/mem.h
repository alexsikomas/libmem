// for convinience this is packaged as one header file
// each new section is marked with a //! [section]
// this allows you to reference one header file for all
// definitions.
#pragma once
#include <cstddef>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <sys/mman.h>

//! memutils
size_t align_up(size_t n, size_t align);

//! arena
struct Arena {
    uint8_t *start = nullptr;
    size_t cap = 0;
    size_t offset = 0;
};

Arena arena_init(size_t cap);
void arena_clear(Arena *a);
void arena_destroy(Arena *a);

// Returns null if out of space
void* arena_alloc(Arena* a, size_t s);
void* arena_alloc(Arena* a, size_t s, size_t align);

//! bump
// Similar to the arena allocator but for fixed size data
// I've seen this referred to by different names including:
// fixed-size linear, single-type arena, non-freeing slab,
// and of course bump allocator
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

