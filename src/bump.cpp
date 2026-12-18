#include "mem.h"

Bump bump_init(std::size_t cap, size_t obj_size, std::size_t res) {
    assert(obj_size > 0);
    return {
        .header = alloc_header(cap, res),
        .obj_size = obj_size
    };
}

void *bump_alloc(Bump &b) {
    if (b.obj_size > b.header.cap - b.header.offset) {
        return NULL;
    }
    void *ptr = (std::uint8_t *)b.header.start + b.header.offset;
    b.header.offset = b.header.offset + b.obj_size;
    return ptr;
}

void *bump_resize(Bump &a, std::size_t s) {
    return resize(a.header, s);
}

void bump_clear(Bump &b) {
    clear(b.header);
}

void bump_destroy(Bump &b) {
    destroy(b.header);
}
