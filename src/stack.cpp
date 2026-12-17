#include "mem.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <sys/mman.h>

Stack stack_init(std::size_t cap, std::size_t reserved) {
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


void *stack_alloc(Stack &stack, std::size_t s) {
    return stack_alloc(stack, s, alignof(std::max_align_t));
}

void *stack_alloc(Stack &stack, std::size_t s, std::size_t align) {
    assert(align > 0 && (align & (align - 1)) == 0);

    std::size_t aligned = align_up(stack.offset, align);
    if (aligned > stack.cap || s > stack.cap - aligned) {
        return NULL;
    }
    StackHeader header = {
        .padding = aligned - s - sizeof(StackHeader)
    };
    *(StackHeader*)(stack.start + aligned - sizeof(StackHeader)) = header;
    void *ptr = (std::uint8_t *)stack.start + aligned;
    return ptr;
}

void *stack_resize(Stack &stack, std::size_t s) {
}
void *stack_pop(Stack &stack) {
}
void stack_clear(Stack &a) {
}
void stack_destroy(Stack &a) {
}
