# Linux Memory Allocation Library

Utility library for managing memory allocations in C++ made Linux-first.

The idea is to only do what is necessary without going _over-the-top_. Instead of cleaning up memory that we no longer require we tell the OS that we are done with it. This moves the burden of cleanup onto the operating system which has code to handle reclaiming memory much more efficiently than is worthwhile for us to write.

When allocators are cleared to be reused the offset is simply reset without scrubbing bytes. This means data could be exposed via out-of-bounds reads, swap, or core dumps. Linux will zero pages before reassigning them to other processes, however this library makes no attempt to zero memory on reset or teardown. If this is the threat level you are thinking at... _you should not be here!_

Nix users can activate the direnv and build via ./build.sh

Users of other distros only require the GNU C++ compiler.
