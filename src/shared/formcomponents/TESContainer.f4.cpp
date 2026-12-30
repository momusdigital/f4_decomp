// Functions of shared/formcomponents/TESContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "types/ContainerItemExtra.h"
#include "types/TESContainer.h"

// @f4 0x14014e890  shared/formcomponents/TESContainer.cpp:804
namespace ns_TESContainer_FreeObjectList {
class MemoryManager;
class TESContainer;
class MemoryManager {
    friend class TESContainer;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESContainer {
public:
    void FreeObjectList();
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;
void ContainerItemExtra_dtor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14014e890
void TESContainer::FreeObjectList()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    uint8_t *this_00;
    uint32_t v3;

    MemoryContextScope ctx0(0x62);
    for (v3 = 0; v3 < *(uint32_t *)(self + 0x10); v3 = v3 + 1) {
        v2 = *(uint8_t **)(*(int64_t *)(self + 8) + (uint64_t)v3 * 8);
        if (v2 != (uint8_t *)0x0) {
            this_00 = *(uint8_t **)((int64_t)v2 + 0x10);
            if (this_00 != (uint8_t *)0x0) {
                ContainerItemExtra_dtor(this_00);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                }
                ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_00), false);
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v2), false);
        }
    }
    v2 = *(uint8_t **)(self + 8);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v2), false);
    *(uint64_t *)(self + 8) = 0;
    *(uint32_t *)(self + 0x10) = 0;
    return;
}
}   // namespace ns_TESContainer_FreeObjectList

// @f4 0x14014e9d0  shared/formcomponents/TESContainer.cpp:905
namespace ns_TESContainer_AddObject_TESObject {
class TESObject;
extern __declspec(thread) uint32_t etMemContextS;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void* AllocateFromHeap(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct MemoryContextScope {
    uint32_t saved;

    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
};

class TESForm;
struct ContainerItemExtra {
    TESForm* pOwnerForm;
    void* pOwnerGlobal;
    float fHealthMult;

    ContainerItemExtra* ContainerItemExtra_ctor();
    bool ContainerItemExtra_Compare(const ContainerItemExtra* other) const;
    void ContainerItemExtra_Copy(const ContainerItemExtra* other);
    bool ContainerItemExtra_IsEmpty() const;
};

struct ContainerObject {
    uint32_t count;     // +0x00
    const void* key;    // +0x08
    ContainerItemExtra* extra;   // +0x10

    ContainerObject() : count(1), key(0), extra(0) {}
};

struct TESContainer {
    void* unk00;
    ContainerObject** pContainerObjectsA;  // +0x08
    uint32_t uiNumContainerObjects;           // +0x10

    void TESContainer_AddToHead(ContainerObject* entry);
    ContainerObject* TESContainer_AddObject_TESObject(TESObject* key, int amount, ContainerItemExtra* extra);
};

ContainerObject* TESContainer::TESContainer_AddObject_TESObject(TESObject* apObj, int aiCount, ContainerItemExtra* apExtra)
{
    MemoryContextScope scope(0x62);
    if (!apObj || !aiCount)
        return 0;
    if (apExtra && apExtra->ContainerItemExtra_IsEmpty())
        apExtra = 0;
    ContainerObject* entry = 0;
    bool found = false;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        entry = pContainerObjectsA[i];
        if (entry && entry->key == apObj) {
            if (entry->extra) {
                if (apExtra && !entry->extra->ContainerItemExtra_Compare(apExtra)) {
                    found = true;
                    break;
                }
            } else if (!apExtra) {
                found = true;
                break;
            }
        }
    }
    if (!found) {
        void* memory = AllocateFromHeap(sizeof(ContainerObject));
        entry = memory ? new (memory) ContainerObject() : 0;
        entry->count = aiCount;
        entry->key = apObj;
        if (apExtra) {
            void* data = AllocateFromHeap(sizeof(ContainerItemExtra));
            ContainerItemExtra* copy = data ? static_cast<ContainerItemExtra*>(data)->ContainerItemExtra_ctor() : 0;
            entry->extra = copy;
            copy->ContainerItemExtra_Copy(apExtra);
        }
        TESContainer_AddToHead(entry);
    } else {
        entry->count += aiCount;
    }
    return entry;
}
}   // namespace ns_TESContainer_AddObject_TESObject

// @f4 0x14014ed70  shared/formcomponents/TESContainer.cpp:970
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x14014ed70
class TESBoundObject;class ContainerObject{public:int i_count;TESBoundObject*pObj;ContainerItemExtra*pItemExtra;ContainerObject():i_count(1),pObj(0),pItemExtra(0){}void Copy(ContainerObject*);};void TESContainer::AddDuplicateObject(ContainerObject*pCObj){if(pCObj){Tag tag(0x62);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(ContainerObject),0,false);ContainerObject*copy=memory?new(memory)ContainerObject:0;copy->Copy(pCObj);AddToHead(copy);}}
