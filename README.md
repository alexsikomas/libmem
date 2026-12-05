# libmem

Utility library for managing memory allocations in C++ made Linux-first (and only).

The idea is to only do what is necessary without going _over-the-top_. Instead of cleaning up memory that we no longer require we tell the OS that we are done with it. This moves the burden of cleanup onto the operating system which has code to handle reclaiming memory much more efficiently than is worthwhile for us to write.

When allocators are cleared to be reused the offset is simply reset without scrubbing bytes. This means data could be exposed via out-of-bounds reads, swap, or core dumps. Linux will zero pages before reassigning them to other processes, however this library makes no attempt to zero memory on reset or teardown. If this is the threat level you are thinking at... _you should not be here!_

There should be no guarantees of this working for non-Linux systems -- it's not a goal of this project. I would even go as far as to _not_ guarantee this library works on POSIX compatible systems. It is not a goal and therefore has never been checked. The library is so small that you could very easily tweak it to match the operating system™ that you run. The purpose of libmem is not the greatest surface of compatability between many operating systems but rather doing memory allocation in a specific way on one of them.

Nix users can activate the direnv and build via ./build.sh

Users of other distros only require the GNU C++ compiler.
