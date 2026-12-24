#pragma once
// Anonymous private mappings only (audio/custom_ost.cpp).
#include <cstddef>
#define PROT_READ 1
#define PROT_WRITE 2
#define MAP_PRIVATE 2
#define MAP_ANON 0x20
#define MAP_FAILED ((void *)-1)
extern "C" void *mmap(void *address, std::size_t bytes, int protection, int flags, int fd, long long offset);
extern "C" int munmap(void *address, std::size_t bytes);
