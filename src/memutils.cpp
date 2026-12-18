#include "mem.h"
#include <sys/mman.h>


std::size_t align_up(std::size_t n, std::size_t align) {
    return (n + align - 1) & ~(align - 1);
}

AllocHeader alloc_header(std::size_t cap, std::size_t res) {
    ensure(cap > 0);
    std::size_t alignedCap = align_up(cap, pageSize);
    std::size_t alignedRes = align_up(res, pageSize);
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

void *resize(AllocHeader &header, std::size_t s) {
    ensure(s > 0);
    std::size_t alignedSize = align_up(s, pageSize);
    if (alignedSize == header.cap) {
        return header.start;
    }
    if (alignedSize > header.reserved) {
        return nullptr;
    }

    if (alignedSize < header.cap) {
        // I won't wipe your data if you request a
        // smaller arena but you probably should
        std::size_t diff = header.cap - alignedSize;
        void *end = (void *)(header.start + alignedSize);
        if (mprotect(end, diff, PROT_NONE) != 0) {
            return nullptr;
        }
        if (madvise(end, diff, MADV_DONTNEED) != 0) {
            return nullptr;
        }

        if (header.offset > alignedSize) {
            header.offset = alignedSize;
        }
    } else {
        void *grow_start = header.start + header.cap;
        std::size_t diff = alignedSize - header.cap;
        if (mprotect(grow_start, diff, PROT_WRITE | PROT_READ) != 0) {
            return nullptr;
        }
    }
    header.cap = alignedSize;

    return header.start;
}

void clear(AllocHeader &header) {
    header.offset = 0;
}

void destroy(AllocHeader &header) {
    if (header.start)
        munmap(header.start, header.reserved);
    header = {};
}
