#include "f4_common.h"

class BGSIdleCollection;
class MemoryManager;
class BGSIdleCollection {
public:
    virtual void ClearDataComponent();
};
class MemoryManager {
    friend class ::BGSIdleCollection;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14013fed0
void BGSIdleCollection::ClearDataComponent()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    bool v4;

    v4 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(0x62);
    v2 = *(uint8_t **)(self + 0x10);
    if (v4) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    ((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v2), false);
    self[9] = (uint8_t)0x0;
    *(uint64_t *)(self + 0x10) = 0;
    return;
}
