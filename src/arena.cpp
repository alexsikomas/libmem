#include "mem.h"

Arena arena_init(std::size_t cap) {
    assert(cap > 0);
    std::size_t pageSize = (size_t)sysconf(_SC_PAGESIZE);
    std::size_t aligned = align_up(cap, pageSize);
    void* ptr = mmap(nullptr, aligned, PROT_READ | PROT_WRITE,
                                       MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    assert(ptr != MAP_FAILED);

    return {
      .start = (std::uint8_t*)ptr,
      .cap = aligned,
      .offset = 0,
      .prev_offset = 0,
    };
}

void* arena_alloc(Arena* a, std::size_t s) {
    return arena_alloc(a, s, alignof(std::max_align_t));
}

void* arena_alloc(Arena* a, std::size_t s, size_t align) {
    assert(a != NULL);
    assert(align > 0 && (align & (align - 1)) == 0);

    std::size_t aligned = align_up(a->offset, align);
    if (aligned > a->cap || s > a->cap - aligned) {
        return NULL;
    }
    void* ptr = (std::uint8_t*)a->start + aligned;
    a->offset = aligned + s;
    a->prev_offset = aligned;
    return ptr;
}

void* arena_resize(Arena* a, std::size_t s) {
    assert(a != NULL && s > 0);
    if (s == a->cap) { return a->start; }

    Arena new_arena = arena_init(s);
    if (s < a->cap) {
        arena_destroy(a);
        a->start = new_arena.start;
        a->offset = 0;
        a->prev_offset = 0;
        a->cap = new_arena.cap;
    } else {
        memcpy(new_arena.start, a->start, a->offset);
        arena_destroy(a);
        a->start = new_arena.start;
        a->cap = new_arena.cap;
    }

    return a->start;
}

void arena_clear(Arena *a) {
    assert(a != NULL);
    a->offset = 0;
    a->prev_offset = 0;
}

void arena_destroy(Arena *a) {
    assert(a != NULL);
    if (a->start) munmap(a->start, a->cap);
    *a = {};
}
