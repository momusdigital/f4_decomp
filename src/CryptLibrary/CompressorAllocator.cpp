// Functions of CryptLibrary/CompressorAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <stdexcept>
#include <bitset>
#include <memory>

// @f4 0x14264b820
extern void* (*CryptLibrary_CryptLibrary_sAllocator)(size_t size);   // the library's allocation function

// Allocation callback of the zlib stream (its zalloc member): room for "items" elements of "size" bytes.
void* CryptLibrary_CompressorAllocator_zalloc(void*, unsigned int items, unsigned int size)
{
    return CryptLibrary_CryptLibrary_sAllocator(items * size);
}

// @f4 0x14264b830
// Same code as 0x1426dd480 (matched). Original name unknown.

extern void (*CryptLibrary_Hasher_256_dtor_data)(void* argument);

void CryptLibrary_CompressorAllocator_zfree(void* context, void* argument)
{
    CryptLibrary_Hasher_256_dtor_data(argument);
}
