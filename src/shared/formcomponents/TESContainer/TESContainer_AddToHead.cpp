#include "f4_common.h"
#include "BaseFormComponent.h"
#include "shared/ContainerObject.h"

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 MemoryManager
class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);

    static MemoryManager* Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

inline void* operator new[](size_t auiSize)
{
    return MemoryManager::Instance()->Allocate(auiSize, 0, false);
}

inline void operator delete[](void* apMem)
{
    MemoryManager::Instance()->Deallocate(apMem, false);
}


// src: PC_PDB_2019 ContainerObject

// src: PC_PDB_2019 TESContainer
class TESContainer : public BaseFormComponent
{
protected:
    void AddToHead(ContainerObject* apObject);

public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// src: PC_PDB_2019 0x14014f430
void TESContainer::AddToHead(ContainerObject* apObject)
{
    ContainerObject** pNewObjects = new ContainerObject*[uiNumContainerObjects + 1];
    pNewObjects[0] = apObject;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        pNewObjects[i + 1] = pContainerObjectsA[i];
    }
    delete[] pContainerObjectsA;
    ++uiNumContainerObjects;
    pContainerObjectsA = pNewObjects;
}
