#include "f4_common.h"

struct ReserveResult
{
    int m_enum;
    ReserveResult() {}
    ReserveResult(const ReserveResult& o) : m_enum(o.m_enum) {}
};

class hkMemoryAllocator;
extern char hkContainerDebugAllocator_s_alloc[];

ReserveResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct PlacementTag {};
inline void* operator new(size_t, void* p, PlacementTag) { return p; }
inline void operator delete(void*, void*, PlacementTag) {}

struct Indenter
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void reserve(int n)
    {
        hkArrayUtil_reserve(*reinterpret_cast<hkMemoryAllocator*>(hkContainerDebugAllocator_s_alloc), this, n, 1);
    }
    __forceinline void pushBack(char c)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(*reinterpret_cast<hkMemoryAllocator*>(hkContainerDebugAllocator_s_alloc), this, 1);
        char* p = m_data + m_size; __assume(p != 0); new (p, PlacementTag()) char(c);
        m_size++;
    }
};

// src: PC_PDB_2019 0x141aa6260
Indenter* Indenter_ctor_hkMonitorStreamAnalyzer(Indenter* self)
{
    self->m_data = 0;
    self->m_size = 0;
    self->m_capacityAndFlags = 0x80000000;
    self->reserve(64);
    self->pushBack(0);
    return self;
}
