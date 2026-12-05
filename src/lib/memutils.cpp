#include "memutils.h"

size_t align_up(size_t n, size_t align) {
    return (n + align - 1) & ~(align - 1);
}
