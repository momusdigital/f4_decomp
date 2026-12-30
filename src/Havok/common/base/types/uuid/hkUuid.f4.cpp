// Functions of Havok/common/base/types/uuid/hkUuid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "havok_base.h"

// @f4 0x141ef7670
namespace ns_hkUuidPseudoRandomGenerator_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141ef7670
// hkUuidPseudoRandomGenerator's scalar deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkMT19937RandomGenerator
{
public:
    ~hkMT19937RandomGenerator();

    uint8_t unk00[0x10];
};

class __declspec(novtable) hkUuidPseudoRandomGenerator : public hkReferencedObject
{
public:
    virtual ~hkUuidPseudoRandomGenerator() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkUuidPseudoRandomGenerator) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkUuidPseudoRandomGenerator_scalar_deleting_dtor(unsigned int auiFlags);

    hkMT19937RandomGenerator m_member10;
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkUuidPseudoRandomGenerator::hkUuidPseudoRandomGenerator_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkUuidPseudoRandomGenerator::~hkUuidPseudoRandomGenerator();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkUuidPseudoRandomGenerator_scalar_deleting_dtor
