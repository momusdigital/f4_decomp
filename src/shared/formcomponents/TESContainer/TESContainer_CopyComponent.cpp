#include "f4_common.h"

// src: PC_PDB_2019 0x14014e590
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern uint8_t TESContainer_RTTI_Type_Descriptor;
extern uint8_t BaseFormComponent_RTTI_Type_Descriptor;

void TESContainer_FreeObjectList(void* output);
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
void ContainerObject_Copy(void* item, void* sourceItem);
extern "C" void* RTDynamicCast(void* object, long unused, void* fromType, void* toType, long flags);

// Clang treats (size_t, void*) as standard placement new and writes
// directly into the manager. Use a distinct allocator argument type.
typedef uint64_t* HeapArg;
inline void* operator new[](size_t size, HeapArg heap)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(heap, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(heap, size, 0, false);
}

inline void* operator new(size_t size, HeapArg heap)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(heap, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(heap, size, 0, false);
}

struct TESContainer {
    uint64_t unk00;
    void** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct LocalSource {
    uint64_t unk00;
    void** sourceItems;
    uint32_t count;
};

struct LocalItem {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

void TESContainer_CopyComponent(TESContainer* output, void* apCopyFC)
{
    LocalSource* container = (LocalSource*)RTDynamicCast(
        apCopyFC, 0, &BaseFormComponent_RTTI_Type_Descriptor, &TESContainer_RTTI_Type_Descriptor, 0);

    if (container == 0)
        return;

    TESContainer_FreeObjectList(output);

    uint32_t count = container->count;
    if (count == 0)
        return;

    void** items = new (&MemoryManager_Instance_cbuffer) void*[count];

    uint32_t destIndex = count - 1;
    for (uint32_t i = 0; i < count; ++i)
    {
        LocalItem* raw = new (&MemoryManager_Instance_cbuffer) LocalItem;
        LocalItem* item;
        if (raw != 0)
        {
            raw->flags = 1;
            raw->unk08 = 0;
            raw->unk10 = 0;
            item = raw;
        }
        else
        {
            item = 0;
        }

        ContainerObject_Copy(item, container->sourceItems[i]);
        items[destIndex] = item;
        --destIndex;
    }

    output->pContainerObjectsA = items;
    output->uiNumContainerObjects = count;
}
