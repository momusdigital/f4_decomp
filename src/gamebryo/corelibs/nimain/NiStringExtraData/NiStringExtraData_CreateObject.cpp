#include "f4_common.h"
#include "NiObject.h"

class MemoryManager;
class NiStringExtraData;
class MemoryManager {
    friend class ::NiStringExtraData;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiStringExtraData {
public:
    static ::NiObject * CreateObject();
};

extern uint8_t NiStringExtraData_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t BSFixedString_ctor(uint8_t *);
uint8_t NiExtraData_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141baa010
::NiObject * NiStringExtraData::CreateObject()
{
    uint8_t *self;
    bool v3;

    v3 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(0x3c);
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x20, 0, false)));
    if (self != (uint8_t *)0x0) {
        NiExtraData_ctor(self);
        *(uint8_t ***)self = (uint8_t **)(&NiStringExtraData_vftable);
        BSFixedString_ctor((uint8_t *)(self + 0x18));
        return (::NiObject *)(self);
    }
    return (::NiObject *)((uint8_t *)0x0);
}
