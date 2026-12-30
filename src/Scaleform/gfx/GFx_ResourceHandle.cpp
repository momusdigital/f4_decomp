// Functions of Scaleform/gfx/GFx_ResourceHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1421ecd80  Scaleform/kernel/sf_allocator.h:119
namespace ns_Scaleform_DestructArray_Scaleform_GFx_ResourceBindData {
void Scaleform_GFx_Resource_Release(void* object);

struct ResourceBindData
{
    void* pResource;
    void* pBinding;
};

void Scaleform_DestructArray_Scaleform_GFx_ResourceBindData(ResourceBindData* pobj, uint64_t count)
{
    if (count == 0)
        return;
    ResourceBindData* cursor = pobj;
    do {
        void* item = cursor->pResource;
        if (item != 0)
            Scaleform_GFx_Resource_Release(item);
        cursor += 1;
        --count;
    } while (count != 0);
}
}   // namespace ns_Scaleform_DestructArray_Scaleform_GFx_ResourceBindData

// @f4 0x1421ecdc0  Scaleform/gfx/GFx_ResourceHandle.h:200
namespace ns_Scaleform_GFx_ResourceBindData_ctor {
struct ResourceBindData;
struct Object2;

struct ResourceBindData
{
    void* pResource; // +0x0
    void* pBinding; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_GFx_Resource_AddRef(void*, Object2*);
void Scaleform_GFx_Resource_Release(void*);

void* Scaleform_GFx_ResourceBindData_ctor(ResourceBindData* apArg1, Object2* src)
{
    apArg1->pResource = 0;
    if (src->m0 != 0)
    {
        Scaleform_GFx_Resource_AddRef(src->m0, src);
    }
    if (0 != apArg1->pResource)
    {
        Scaleform_GFx_Resource_Release(apArg1->pResource);
    }
    apArg1->pResource = src->m0;
    apArg1->pBinding = src->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceBindData_ctor

// @f4 0x1421ece10  Scaleform/gfx/GFx_ResourceHandle.cpp:27
namespace ns_Scaleform_GFx_ResourceBinding_ctor {
struct ResourceBinding;

struct ResourceBinding
{
    void* pHeap; // +0x0
    int ResourceCount; // +0x8
    uint8_t padc[0x4];
    void* pResources; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x27];
    unsigned char Frozen; // +0x40
    uint8_t pad41[0x7];
    void* pOwnerDefRes; // +0x48
};

void Scaleform_Lock_ctor(void*, int);

ResourceBinding* Scaleform_GFx_ResourceBinding_ctor(ResourceBinding* apArg1, void* pheap)
{
    apArg1->pHeap = pheap;
    Scaleform_Lock_ctor(&apArg1->m18, 0);
    apArg1->pResources = 0;
    apArg1->ResourceCount = 0;
    apArg1->Frozen = 0;
    apArg1->pOwnerDefRes = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceBinding_ctor

// @f4 0x1421ece40  Scaleform/gfx/GFx_ResourceHandle.cpp:34
namespace ns_Scaleform_GFx_ResourceBinding_dtor {
struct ResourceBinding;

struct ResourceBinding
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Scaleform_Lock_dtor(void*);
void Scaleform_GFx_ResourceBinding_Destroy(void*);

void Scaleform_GFx_ResourceBinding_dtor(ResourceBinding* apArg1)
{
    Scaleform_GFx_ResourceBinding_Destroy(apArg1);
    Scaleform_Lock_dtor(&apArg1->m18);
}
}   // namespace ns_Scaleform_GFx_ResourceBinding_dtor

// @f4 0x1421ece60
namespace ns_Scaleform_GFx_ResourceBindData_scalar_deleting_dtor {
struct ResourceBindData;

struct ResourceBindData
{
    void* pResource; // +0x0
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_Resource_Release(void*, int);

void* Scaleform_GFx_ResourceBindData_scalar_deleting_dtor(ResourceBindData* apArg1, int apArg2)
{
    if (apArg1->pResource != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->pResource, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceBindData_scalar_deleting_dtor

// @f4 0x1421ecea0  Scaleform/gfx/GFx_ResourceHandle.cpp:39
namespace ns_Scaleform_GFx_ResourceBinding_Destroy {
typedef void* volatile VolatilePtr;
typedef volatile uint32_t* VolatileCount;

extern "C" void Scaleform_GFx_Resource_Release(void* pResource);
extern VolatilePtr Scaleform_Memory_pGlobalHeap;

inline void releaseList(void* list)
{
    void* heap = Scaleform_Memory_pGlobalHeap;
    void** vt = reinterpret_cast<void***>(heap)[0];
    void (*freeFn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(vt[12]);
    freeFn(heap, list);
}

// src: PC_PDB_2019 0x1421ecea0
void Destroy(void* pBinding)
{
    void* const entries = reinterpret_cast<VolatilePtr*>(pBinding)[2];
    if (!entries)
        return;

    void** it = reinterpret_cast<void***>(pBinding)[2];
    const uint32_t count = reinterpret_cast<VolatileCount>(pBinding)[2];
    size_t n = count;
    if (count)
    {
        do
        {
            void* resource = it[0];
            if (resource)
                Scaleform_GFx_Resource_Release(resource);
            it += 2;
        } while (--n);
    }

    releaseList(reinterpret_cast<VolatilePtr*>(pBinding)[2]);
    reinterpret_cast<void***>(pBinding)[2] = 0;
}
}   // namespace ns_Scaleform_GFx_ResourceBinding_Destroy
