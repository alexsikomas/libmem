// for convinience this is packaged as one header file
// each new section is marked with a // -- [section] --
// this allows you to reference one header file for all
// definitions.
#pragma once
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <source_location>
#include <sys/mman.h>
#include <unistd.h>

// -- memutils --

// shared by every allocator
struct AllocHeader {
    std::uint8_t *start = nullptr;
    std::size_t cap = 0;
    std::size_t offset = 0;
    std::size_t reserved = 0;
};

inline void
ensure(bool cond,
       const std::source_location l = std::source_location::current())
{
    if (!cond) {
        std::fprintf(stderr, "Fatal error at %s:%u\n", l.file_name(), l.line());
        std::abort();
    }
}

constexpr std::size_t KiB = 1024;
constexpr std::size_t MiB = 1024 * KiB;
constexpr std::size_t GiB = 1024 * MiB;
// we don't check this is valid but you should
const std::size_t pageSize = (size_t)sysconf(_SC_PAGESIZE);
std::size_t align_up(size_t n, size_t align);
AllocHeader alloc_header(std::size_t cap, std::size_t res);
void *resize(AllocHeader &header, std::size_t s);
void clear(AllocHeader &header);
void destroy(AllocHeader &header);

// -- arena --
//
// This is your go to allocator for temporary/scratch
// buffers. However, you can also use it to group 
// allocations by lifetimes.
//
// In an arena allocator if you request bytes on a non-aligned
// memory address we align forward, and give you the aligned
// address that means the amount we allocated, i.e. the padding,
// is lost. See the stack allocator for for an allocator that
// retains that data.
struct Arena {
    AllocHeader header = {};
};

// We allocate a page-aligned cap for the arena using virtual
// memory through mmap however, we then also reserve some extra
// memory afterwards using PROT_NONE so any access to that data
// leads to an operating system interrupt. Then as resize operations
// are performed we just take from our reserved pool this leads to the
// benefit of being able to resize without invalidating our current pointers
Arena arena_init(std::size_t cap, std::size_t res = 4 * GiB);
// Returns null if out of space
void *arena_alloc(Arena &a, std::size_t s);
void *arena_alloc(Arena &a, std::size_t s, std::size_t align);
void *arena_resize(Arena &a, std::size_t s);

void arena_clear(Arena &a);
void arena_destroy(Arena &a);

// -- bump --
//
// Similar to the arena allocator but for fixed size data
// I've seen this referred to by different names including:
// fixed-size linear, single-type arena, non-freeing slab,
// and of course bump allocator.
//
// You can see that this actually looks like a special case
// of the arena allocator that's because it mostly is!
// I opted to crete a seperate structure for this to drive
// home the point that they have different lifetime implications.
struct Bump {
    AllocHeader header = {};
    std::size_t obj_size = 0;
};

// aligns cap to be factor of obj_size and page size
Bump bump_init(std::size_t cap, std::size_t obj_size, std::size_t res = 4 * GiB);
// Returns null if out of space
void *bump_alloc(Bump &b);
void *bump_resize(Bump &a, std::size_t s);
void bump_clear(Bump &b);
void bump_destroy(Bump &b);

// -- stack --
//
// Really this is an arena but we just make the alignment more
// obvious, the padding stores the amount of extra bytes we need
// to align a particular "object" allocation.
//

struct Stack {
    AllocHeader header;
};

struct StackHeader {
    std::size_t padding;
};

Stack stack_init(std::size_t cap, std::size_t reserved = 4 * GiB);
void *stack_alloc(Stack &stack, std::size_t s);
void *stack_alloc(Stack &stack, std::size_t s, std::size_t align);
void *stack_resize(Stack &stack, std::size_t s);
void stack_pop(Stack &stack, void *ptr);
void stack_clear(Stack &a);
void stack_destroy(Stack &a);

