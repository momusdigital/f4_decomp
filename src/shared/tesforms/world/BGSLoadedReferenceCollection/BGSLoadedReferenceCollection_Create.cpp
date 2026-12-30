#include "f4_common.h"

class BGSLoadedReferenceCollection;
class MemoryManager;
class BGSLoadedReferenceCollection {
public:
    static void Create();
};
class MemoryManager {
    friend class ::BGSLoadedReferenceCollection;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint64_t pLoadedReferenceCollection;
extern __declspec(thread) uint32_t etMemContextS;
uint64_t BGSLoadedReferenceCollection_ctor(uint8_t *);

// src: PC_PDB_2019 0x14037a0d0
void BGSLoadedReferenceCollection::Create()
{
    struct { uint32_t v; } w_v1;
    uint8_t *self;
    bool v3;

    v3 = MemoryManager_Instance_uiinitFence != 2;
    w_v1.v = etMemContextS;
    etMemContextS = 0x56;
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x2d8, 0, false)));
    if (self != (uint8_t *)0x0) {
        pLoadedReferenceCollection = BGSLoadedReferenceCollection_ctor(self);
        etMemContextS = w_v1.v;
        return;
    }
    etMemContextS = w_v1.v;
    pLoadedReferenceCollection = 0;
    return;
}
