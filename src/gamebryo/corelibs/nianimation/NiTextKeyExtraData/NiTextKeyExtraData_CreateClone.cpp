#include "f4_common.h"
#include "NiObject.h"

class MemoryManager;
class NiCloningProcess;
class NiTextKeyExtraData;
class MemoryManager {
    friend class ::NiTextKeyExtraData;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiTextKeyExtraData {
public:
    virtual ::NiObject * CreateClone(::NiCloningProcess & kCloning);
    void CopyMembers(::NiTextKeyExtraData *, ::NiCloningProcess &);
};

extern uint8_t NiTextKeyExtraData_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t NiExtraData_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141c467b0
::NiObject * NiTextKeyExtraData::CreateClone(::NiCloningProcess & kCloning)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&kCloning;
    uint8_t *this_00;
    bool v3;

    v3 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(0x74);
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x28, 0, false)));
    if (this_00 != (uint8_t *)0x0) {
        NiExtraData_ctor(this_00);
        *(uint32_t *)(this_00 + 0x18) = 0;
        *(uint8_t ***)this_00 = (uint8_t **)(&NiTextKeyExtraData_vftable);
        *(uint64_t *)(this_00 + 0x20) = 0;
    }
    else {
        this_00 = (uint8_t *)0x0;
    }
    ((::NiTextKeyExtraData *)(self))->CopyMembers((::NiTextKeyExtraData *)(this_00), *(::NiCloningProcess *)(a1));
    return (::NiObject *)(this_00);
}
