// Functions of CryptLibrary/ScopedBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>
#include "shared/TwoPointers.h"

// @f4 0x1425fb910
// Same code as 0x140185cb0 (matched). Original name unknown.

TwoPointers* CryptLibrary_ScopedBuffer_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x1425fb920
extern void* (*CryptLibrary_CryptLibrary_sAllocator)(void* source); // opens a handle on the source

// src: reasoned (an opened handle and its source)
struct Handle
{
    Handle(void* source);

    void* handle; // 0x00
    void* source; // 0x08
};

// Constructor: opens the source; keeps it only when the open succeeded.
Handle::Handle(void* s) : handle(NULL), source(NULL)
{
    handle = CryptLibrary_CryptLibrary_sAllocator(s);
    if (handle)
        source = s;
}

// @f4 0x1425fb960
extern void (*CryptLibrary_Hasher_256_dtor_data)(void* memory);   // the library's free function

struct CompressorBuffer
{
    void* memory;
    uint64_t size;
};

// Frees the memory of one of the compressor's buffers (run for each entry when the array goes out of scope).
void CryptLibrary_ScopedBuffer_dtor(CompressorBuffer* buffer)
{
    if (buffer->memory)
        CryptLibrary_Hasher_256_dtor_data(buffer->memory);
}

// @f4 0x1425fb9a0
namespace ns_CryptLibrary_ScopedBuffer_Allocate {
extern "C" void* CryptLibrary_Hasher_256_dtor_data;
extern "C" void* CryptLibrary_CryptLibrary_sAllocator;

struct Cls {
    void* ptr;
    void* unk08;
};

extern "C" bool CryptLibrary_ScopedBuffer_Allocate(Cls* self, void* arg)
{
    void* p = self->ptr;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(CryptLibrary_Hasher_256_dtor_data)(p);
        self->unk08 = nullptr;
    }
    void* r = reinterpret_cast<void*(*)(void*)>(CryptLibrary_CryptLibrary_sAllocator)(arg);
    self->ptr = r;
    if (r != nullptr) {
        self->unk08 = arg;
        return true;
    }
    return false;
}
}   // namespace ns_CryptLibrary_ScopedBuffer_Allocate

// @f4 0x1425fba00
__int64 CryptLibrary_ScopedBuffer_Get(const __int64* value)
{
    return *value;
}

// @f4 0x1425fbae0
// Answers the block's secondary link.
void* CryptLibrary_ScopedBuffer_Size(void** block)
{
    return block[1];
}
