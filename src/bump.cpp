#include "mem.h"

Bump bump_init(std::size_t cap, size_t obj_size) {
    assert(cap > 0 && obj_size > 0);
    cap = align_up(cap, obj_size);

    std::size_t pageSize = (size_t)sysconf(_SC_PAGESIZE);
    std::size_t aligned  = (cap + pageSize - 1) & ~(pageSize - 1);
    void* ptr       = mmap(nullptr, aligned, PROT_READ | PROT_WRITE,
                                             MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    assert(ptr != MAP_FAILED);

    return {
        .start  = (std::uint8_t*)ptr,
        .cap    = aligned,
        .offset = 0,
    };
}

void *bump_alloc(Bump *b) {
    assert(b != NULL);

    if (b->obj_size > b->cap - b->offset) {
        return NULL;
    }
    void* ptr = (std::uint8_t*)b->start + b->offset;
    b->offset = b->offset + b->obj_size;
    return ptr;
}

void bump_clear(Bump *b) {
    assert(b != NULL);
    b->offset = 0;
}

void bump_destroy(Bump *b) {
    assert(b != NULL);
    if (b->start) munmap(b->start, b->cap);
    *b = {};
}

