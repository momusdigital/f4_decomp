#include "f4_common.h"
#include "MemoryManager.h"

#define _HAS_EXCEPTIONS 0
#include <string>
#include <new>

inline void* __cdecl operator new(size_t size) _THROW1(std::bad_alloc)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void __cdecl operator delete(void* memory) _THROW0()
{
    MemoryManager::Instance().Deallocate(memory, false);
}

// src: PC_PDB_2019 0x140261de0
template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;