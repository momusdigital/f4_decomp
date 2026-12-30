#include "f4_common.h"
#include "NiObject.h"

class MemoryManager;
class NiMeshPSysData;
class MemoryManager {
    friend class ::NiMeshPSysData;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiMeshPSysData {
public:
    static ::NiObject * CreateObject();
};

extern uint8_t NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject_vftable;
extern uint8_t NiMeshPSysData_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t NiPSysData_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141c66710
::NiObject * NiMeshPSysData::CreateObject()
{
    uint8_t *self;
    bool v3;

    v3 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(0x3e);
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0xe0, 0, false)));
    if (self != (uint8_t *)0x0) {
        NiPSysData_ctor(self);
        *(uint8_t ***)self = (uint8_t **)(&NiMeshPSysData_vftable);
        *(uint64_t *)(self + 0xb0) = 0;
        self[0xb8] = (uint8_t)0x0;
        *(uint32_t *)(self + 0xbc) = 0;
        *(uint32_t *)(self + 0xd0) = 0;
        *(uint64_t *)(self + 200) = 0;
        *(uint8_t ***)(self + 0xc0) = (uint8_t **)(&NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject_vftable);
        *(uint32_t *)(self + 0xd4) = 0x10000;
        return (::NiObject *)(self);
    }
    return (::NiObject *)((uint8_t *)0x0);
}
