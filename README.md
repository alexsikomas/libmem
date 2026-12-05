# libmem

Utility library for managing memory allocations in C++ made Linux-first (and only).

The idea is to only do what is necessary without going _over-the-top_. Instead of cleaning up memory that we no longer require we tell the OS that we are done with it. This moves the burden of cleanup onto the operating system which has code to handle reclaiming memory much more efficiently than is worthwhile for us to write.

When allocators are cleared to be reused the offset is simply reset without scrubbing bytes. This means data could be exposed via out-of-bounds reads, swap, or core dumps. Linux will zero pages before reassigning them to other processes, however this library makes no attempt to zero memory on reset or teardown. If this is the threat level you are thinking at... _you should not be here!_

There should be no guarantees of this working for non-Linux systems -- it's not a goal of this project. I would even go as far as to _not_ guarantee that this library works on all POSIX compatible systems. It is not a goal and therefore has never been checked. The library is so small that you could very easily tweak it to match the operating system™ that you run. 

The purpose of libmem is not the greatest surface of compatability between many operating systems but rather doing memory allocation in a specific way on one of them. I don't intend to grandiously make this a 'production-grade' allocation system for Linux either. These already exist. Rather, this is a two-part exploration of the "C-like C++" philosophy as well as understanding memory allocators for myself. Hopefully, you'll take a look at the code and think it's delightfully simple and transparent. The unfamiliar reader need only brush up on memory alignment and a few slightly arcane Linux system calls to be able to understand the code -- at least that is the goal.

## Features

The following allocators are provided:
* Arena -- grouping different sized data with short lifetimes (typically)
* Bump -- for shared lifetimes of same sized data, really should be the same type of data but this is not enforced
* Pool -- like bump but featuring induvidual free operation via a free list

## Building

Nix users can activate the direnv and build via ./build.sh

Users of other distros only require the GNU C++ compiler, g++, then just run ./build.sh. You really also need ar but this is a dependency of the compiler under binutils so most users should be fine with just downloading g++.

Running the script provides you with a libmem.a file within the build directory.

## Notes
Further reading can be found here:
* [GingerBill Memory Allocation](https://www.gingerbill.org/series/memory-allocation-strategies/)
* [Buddy Allocator](https://grimoire.carcano.ch/blog/memory-management-the-buddy-allocator/)
