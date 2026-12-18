#include "mem.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <sys/mman.h>

Stack stack_init(std::size_t cap, std::size_t reserved) {
    ensure(cap > 0);
    return {
        .header = alloc_header(cap, reserved)
    };
}


void *stack_alloc(Stack &stack, std::size_t s) {
    return stack_alloc(stack, s, alignof(std::max_align_t));
}

void *stack_alloc(Stack &stack, std::size_t s, std::size_t align) {
    assert(align > 0 && (align & (align - 1)) == 0);

    std::size_t aligned = align_up(stack.header.offset, align);
    if (aligned > stack.header.cap || s > stack.header.cap - aligned) {
        return nullptr;
    }
    StackHeader header = {
        .padding = aligned - s - sizeof(StackHeader)
    };
    *(StackHeader*)(stack.header.start + aligned - sizeof(StackHeader)) = header;
    void *ptr = (std::uint8_t *)stack.header.start + aligned;
    return ptr;
}

void stack_pop(Stack &stack, void *ptr) {
    ensure(ptr != nullptr);
    std::uint8_t *start = stack.header.start;
    std::uint8_t *end = start + stack.header.cap;
    std::uint8_t *cur = (std::uint8_t*)ptr;

    ensure(start <= cur && cur < end);
    // forbid double free
    ensure(cur <= start+stack.header.offset);
    StackHeader *header = (StackHeader*)(cur - sizeof(StackHeader));
    stack.header.offset = (std::size_t)(cur - header->padding - start);
}

void *stack_resize(Stack &stack, std::size_t s) {
    return resize(stack.header, s);
}

void stack_clear(Stack &stack) {
    clear(stack.header);
}

void stack_destroy(Stack &stack) {
    destroy(stack.header);
}
