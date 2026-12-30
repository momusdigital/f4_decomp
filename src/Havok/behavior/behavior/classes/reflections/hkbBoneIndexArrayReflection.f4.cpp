// Functions of Havok/behavior/behavior/classes/reflections/hkbBoneIndexArrayReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141de08c0
namespace ns_hkbBoneIndexArray_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141de08c0
// hkbBoneIndexArray's scalar deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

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

class hkContainerHeapAllocator
{
public:
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct Element_30
{
    uint8_t unk00[0x2];
};


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();

    uint8_t unk10[0x30 - 0x10];
};

class __declspec(novtable) hkbBoneIndexArray : public hkbBindable
{
public:
    virtual ~hkbBoneIndexArray() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbBoneIndexArray) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbBoneIndexArray_scalar_deleting_dtor(unsigned int auiFlags);

    hkArray<Element_30, hkContainerHeapAllocator> m_array30;
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkbBoneIndexArray::hkbBoneIndexArray_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkbBoneIndexArray::~hkbBoneIndexArray();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkbBoneIndexArray_scalar_deleting_dtor
