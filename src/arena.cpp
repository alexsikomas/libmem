#include "mem.h"

Arena arena_init(std::size_t cap, std::size_t res) {
    return {
        .header = alloc_header(cap, res)
    };
}

void *arena_alloc(Arena &a, std::size_t s) {
    return arena_alloc(a, s, alignof(std::max_align_t));
}

void *arena_alloc(Arena &a, std::size_t s, std::size_t align) {
    assert(align > 0 && (align & (align - 1)) == 0);

    std::size_t aligned = align_up(a.header.offset, align);
    if (aligned > a.header.cap || s > a.header.cap - aligned) {
        return nullptr;
    }
    void *ptr = (std::uint8_t *)a.header.start + aligned;
    a.header.offset = aligned + s;
    return ptr;
}

void *arena_resize(Arena &a, std::size_t s) {
    return resize(a.header, s);
}

void arena_clear(Arena &a) {
    clear(a.header);
}

void arena_destroy(Arena &a) {
    destroy(a.header);
}
