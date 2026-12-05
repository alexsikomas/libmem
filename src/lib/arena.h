#pragma once
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <sys/mman.h>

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

