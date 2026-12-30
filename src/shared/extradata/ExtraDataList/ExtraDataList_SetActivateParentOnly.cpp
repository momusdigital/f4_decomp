#include "f4_common.h"
#include "BSExtraData.h"

class ExtraDataList;
class MemoryManager;
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
    void SetActivateParentOnly(bool abVal);
};
class MemoryManager {
    friend class ::ExtraDataList;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint64_t ExtraActivateRef_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14008ef60
void ExtraDataList::SetActivateParentOnly(bool abVal)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    v2 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData('R')));
    if (v2 == (uint8_t *)0x0) {
        if (!abVal) goto LAB;
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x30, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            v2 = (uint8_t *)ExtraActivateRef_ctor(this_00);
        }
        else {
            v2 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(v2));
        if (v2 == (uint8_t *)0x0) goto LAB;
    }
    if (abVal) {
        v2[0x18] = (uint8_t)((uint8_t)v2[0x18] | 1);
    }
    else {
        v2[0x18] = (uint8_t)((uint8_t)v2[0x18] & 0xfe);
    }
LAB:
    ;
    return;
}
