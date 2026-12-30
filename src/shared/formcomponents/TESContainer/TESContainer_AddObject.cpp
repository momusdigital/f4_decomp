#include "f4_common.h"
#include "MemoryManager.h"
#include "types/ContainerItemExtra.h"

extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned etMemContextS;

static inline MemoryManager *GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
enum HeapAllocation { kGameHeap };
inline void *operator new[](size_t size, HeapAllocation)
{
    return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
}
struct MemoryContext
{
    unsigned previous;
    MemoryContext(unsigned value) : previous(etMemContextS) { etMemContextS = value; }
    ~MemoryContext() { etMemContextS = previous; }
};
class TESBoundObject;
struct CONTAINER_OBJECT_FILE
{
    unsigned objectID;
    int count;
};
class ContainerObject
{
public:
    int count;
    TESBoundObject *object;
    ContainerItemExtra *extra;
    ContainerObject() : count(1), object(0), extra(0) {}
    static void *operator new(size_t size) { return MemoryManager_Allocate(GetMemoryManager(), size, 0, false); }
};
class TESContainer
{
public:
    virtual ~TESContainer();
    ContainerObject **pContainerObjectsA;
    unsigned uiNumContainerObjects;
    ContainerObject *AddObject(CONTAINER_OBJECT_FILE *apCOFile);
};

// src: PC_PDB_2019 0x14014eba0
ContainerObject *TESContainer::AddObject(CONTAINER_OBJECT_FILE *apCOFile)
{
    MemoryContext context(0x62);
    if (!apCOFile)
        return 0;

    ContainerObject *entry = new ContainerObject;
    entry->object = reinterpret_cast<TESBoundObject *>(static_cast<uintptr_t>(apCOFile->objectID));
    entry->count = apCOFile->count;

    bool inserted = false;
    for (unsigned i = 0; i < uiNumContainerObjects; ++i) {
        if (!pContainerObjectsA[i]) {
            pContainerObjectsA[i] = entry;
            i = uiNumContainerObjects;
            inserted = true;
        }
    }
    if (!inserted) {
        ContainerObject **objects = new (kGameHeap) ContainerObject *[uiNumContainerObjects + 1];
        objects[0] = entry;
        for (unsigned i = 0; i < uiNumContainerObjects; ++i)
            objects[i + 1] = pContainerObjectsA[i];
        ContainerObject **old = pContainerObjectsA;
        MemoryManager_Deallocate(GetMemoryManager(), old, false);
        ++uiNumContainerObjects;
        pContainerObjectsA = objects;
    }
    return entry;
}
