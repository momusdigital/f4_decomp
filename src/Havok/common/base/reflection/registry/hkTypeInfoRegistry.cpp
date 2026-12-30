// Functions of Havok/common/base/reflection/registry/hkTypeInfoRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/hkStringMapOperations.h"
#include "havok_base.h"

// @f4 0x1417fb820  Havok/common/base/reflection/registry/hkTypeInfoRegistry.cpp:12
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)




template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
    char m_storage[0x18];
};


// src: RTTI
class hkTypeInfoRegistry : public hkReferencedObject
{
public:
    hkTypeInfoRegistry() : m_map(hkStringMapOperations()), m_finishFlag(1), m_informMemoryTracker(1) {}
    virtual ~hkTypeInfoRegistry();

    static void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0x30);
    }

    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;   // 0x10
    int m_finishFlag;                                                                  // 0x28
    int m_informMemoryTracker;                                                                  // 0x2c
};

// src: PC_PDB_2019 0x1417fb820
hkTypeInfoRegistry* hkTypeInfoRegistrycreate()
{
    return new hkTypeInfoRegistry;
}
