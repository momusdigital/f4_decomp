// Functions of Havok/common/base/reflection/registry/hkDefaultClassNameRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/hkStringMapOperations.h"
#include "shared/hkCachedHashMap.h"
#include "types/hkClassNameRegistry.h"

// @f4 0x1417fb7b0  Havok/common/base/reflection/registry/hkDefaultClassNameRegistry.cpp:12
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)







class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    hkDynamicClassNameRegistry() throw() : m_version("hk_2014.1.0-r1"), m_map(hkStringMapOperations()) {}
    virtual ~hkDynamicClassNameRegistry();

    const char* m_version;              // 0x10
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;   // 0x18
};

class hkDefaultClassNameRegistry : public hkDynamicClassNameRegistry
{
public:
    hkDefaultClassNameRegistry() throw() {}
    virtual ~hkDefaultClassNameRegistry();

    static void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0x38);
    }
};

// src: PC_PDB_2019 0x1417fb7b0
hkDefaultClassNameRegistry* hkDefaultClassNameRegistrycreate()
{
    return new hkDefaultClassNameRegistry;
}

// @f4 0x142ae1ed0  Havok/common/base/reflection/registry/hkDefaultClassNameRegistry.cpp:12
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkDefaultClassNameRegistry_m_next;
    extern float hkSingletonRegisterhkDefaultClassNameRegistry;
}

void init_hkSingletonRegisterhkDefaultClassNameRegistry() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkDefaultClassNameRegistry_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkDefaultClassNameRegistry;
}
