#include "mem.h"

Arena arena_init(std::size_t cap, std::size_t reserved) {
    ensure(cap > 0);
    std::size_t alignedCap = align_up(cap, pageSize);
    std::size_t alignedRes = align_up(reserved, pageSize);
    ensure(alignedCap <= alignedRes);

    void *ptr = mmap(nullptr, alignedRes, PROT_NONE,
                     MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    ensure(ptr != MAP_FAILED);

    if (mprotect(ptr, alignedCap, PROT_READ | PROT_WRITE) != 0) {
        munmap(ptr, alignedRes);
    }

    return {
        .start = (std::uint8_t *)ptr,
        .cap = alignedCap,
        .offset = 0,
        .reserved = alignedRes,
    };
}

void *arena_alloc(Arena &a, std::size_t s) {
    return arena_alloc(a, s, alignof(std::max_align_t));
}

void *arena_alloc(Arena &a, std::size_t s, size_t align) {
    assert(align > 0 && (align & (align - 1)) == 0);

    std::size_t aligned = align_up(a.offset, align);
    if (aligned > a.cap || s > a.cap - aligned) {
        return NULL;
    }
    void *ptr = (std::uint8_t *)a.start + aligned;
    a.offset = aligned + s;
    return ptr;
}

void *arena_resize(Arena &a, std::size_t s) {
    ensure(s > 0);
    std::size_t alignedSize = align_up(s, pageSize);
    if (alignedSize == a.cap) {
        return a.start;
    }
    if (alignedSize > a.reserved) {
        return NULL;
    }

    if (alignedSize < a.cap) {
        // I won't wipe your data if you request a
        // smaller arena but you probably should
        std::size_t diff = a.cap - alignedSize;
        void *end = (void *)(a.start + alignedSize);
        if (mprotect(end, diff, PROT_NONE) != 0) {
            return NULL;
        }
        if (madvise(end, diff, MADV_DONTNEED) != 0) {
            return NULL;
        }

        if (a.offset > alignedSize) {
            a.offset = alignedSize;
        }
    } else {
        void *grow_start = a.start + a.cap;
        std::size_t diff = alignedSize - a.cap;
        if (mprotect(grow_start, diff, PROT_WRITE | PROT_READ) != 0) {
            return NULL;
        }
    }
    a.cap = alignedSize;

    return a.start;
}

void arena_clear(Arena &a) { a.offset = 0; }

void arena_destroy(Arena &a) {
    if (a.start)
        munmap(a.start, a.reserved);
    a = {};
}
