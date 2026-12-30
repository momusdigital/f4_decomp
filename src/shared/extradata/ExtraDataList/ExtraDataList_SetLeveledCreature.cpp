#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSExtraData.h"

class ExtraDataList;
class MemoryManager;
class TESActorBase;
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
    bool RemoveExtra(unsigned char);
    void SetLeveledCreature(::TESActorBase * apOriginalBase, ::TESActorBase ** appTemplateA);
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

uint64_t ExtraLeveledCreature_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14008f880
void ExtraDataList::SetLeveledCreature(::TESActorBase * apOriginalBase, ::TESActorBase ** appTemplateA)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apOriginalBase;
    uint8_t ** a2 = (uint8_t **)appTemplateA;
    uint8_t *v2;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    if (!((a1 == (uint8_t *)0x0) || (a2 == (uint8_t **)0x0))) {
        v2 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData('-')));
        if (v2 == (uint8_t *)0x0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x88, 0, false)));
            if (this_00 != (uint8_t *)0x0) {
                v2 = (uint8_t *)ExtraLeveledCreature_ctor(this_00);
            }
            else {
                v2 = (uint8_t *)0x0;
            }
            ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(v2));
        }
        *(uint8_t **)(v2 + 0x18) = a1;
        memcpy_s(v2 + 0x20,0x68,a2,0x68);
    }
    else {
        ((::ExtraDataList *)(self))->RemoveExtra('-');
    }
    return;
}
