#include "memutils.h"
#include "arena.h"

Arena arena_init(size_t cap) {
    assert(cap > 0);
    size_t pageSize = (size_t)sysconf(_SC_PAGESIZE);
    size_t aligned = align_up(cap, pageSize);
    void* ptr = mmap(nullptr, aligned, PROT_READ | PROT_WRITE,
                                       MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    assert(ptr != MAP_FAILED);

    return {
      .start = (uint8_t*)ptr,
      .cap = aligned,
      .offset = 0,
    };
}

void* arena_alloc(Arena* a, size_t s) {
    return arena_alloc(a, s, alignof(std::max_align_t));
}

void* arena_alloc(Arena* a, size_t s, size_t align) {
    assert(a != NULL);
    assert(align > 0 && (align & (align - 1)) == 0);

    size_t aligned = align_up(a->offset, align);
    if (aligned > a->cap || s > a->cap - aligned) {
        return NULL;
    }
    void* ptr = (uint8_t*)a->start + aligned;
    a->offset = aligned + s;
    return ptr;
}


void arena_clear(Arena *a) {
    assert(a != NULL);
    a->offset = 0;
}

void arena_destroy(Arena *a) {
    assert(a != NULL);
    if (a->start) munmap(a->start, a->cap);
    *a = {};
}
