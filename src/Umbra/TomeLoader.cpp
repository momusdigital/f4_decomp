// Functions of Umbra/TomeLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1428a3c60
extern "C" void* imp_free;

extern "C" void Umbra_TomeLoader_freeTome(void* self, void* allocator)
{
    if (self == nullptr) {
        return;
    }
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) - 4);
    void* base = reinterpret_cast<uint8_t*>(self) - offset;
    if (allocator != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(allocator);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[2])(allocator, base);
        return;
    }
    reinterpret_cast<void(*)(void*)>(imp_free)(base);
}

// @f4 0x1428a5300
extern const void* const Umbra_MemInputStream_vftable[];

namespace Umbra
{
class Allocator;
class Tome;

class MemInputStream
{
 public:
    MemInputStream(const void* buffer, unsigned int size) : m_vtable(Umbra_MemInputStream_vftable), m_buffer(buffer), m_size(size)
    {
    }

    ~MemInputStream()
    {
        m_vtable = Umbra_MemInputStream_vftable;
    }

 private:
    const void* const* m_vtable;
    const void* m_buffer;
    unsigned int m_size;
};

class TomeLoader
{
 public:
    static const Tome* loadFromBuffer(const unsigned char* buffer, size_t size, Allocator* allocator);
    static const Tome* load(MemInputStream& stream, Allocator* allocator);
};

// src: PDB 1.10.155 0x1428a5300 (Umbra::TomeLoader::loadFromBuffer)
const Tome* TomeLoader::loadFromBuffer(const unsigned char* buffer, size_t size, Allocator* allocator)
{
    MemInputStream stream(buffer, (unsigned int)size);
    return load(stream, allocator);
}
}
