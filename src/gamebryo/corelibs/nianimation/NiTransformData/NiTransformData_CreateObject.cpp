#include "f4_common.h"
#include "NiObject.h"

class MemoryManager;
class NiTransformData;
class MemoryManager {
    friend class ::NiTransformData;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiTransformData {
public:
    static ::NiObject * CreateObject();
};

extern uint8_t NiTransformData_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t NiObject_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141c2f2d0
::NiObject * NiTransformData::CreateObject()
{
    uint8_t *self;
    bool v3;

    v3 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(0x74);
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x40, 0, false)));
    if (self != (uint8_t *)0x0) {
        NiObject_ctor(self);
        *(uint8_t ***)self = (uint8_t **)(&NiTransformData_vftable);
        *(uint32_t *)(self + 0x10) = 0;
        *(uint64_t *)(self + 0x28) = 0;
        *(uint64_t *)(self + 0x18) = 0;
        *(uint16_t *)(self + 0x24) = 0;
        *(uint64_t *)(self + 0x30) = 0;
        *(uint16_t *)(self + 0x14) = 0;
        *(uint64_t *)(self + 0x38) = 0;
        *(uint32_t *)(self + 0x20) = 0;
        self[0x26] = (uint8_t)0x0;
        return (::NiObject *)(self);
    }
    return (::NiObject *)((uint8_t *)0x0);
}
