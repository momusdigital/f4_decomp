#include "f4_common.h"
#include "BSExtraData.h"
#include "types/BGSSoundCategory.h"
#include "types/BGSSoundOutput.h"
#include "types/DialogueItem.h"

class ExtraDataList;
class MemoryManager;
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
    bool RemoveExtra(unsigned char);
    void SetExtraSayToTopicDialogueItem(::DialogueItem * apItem, ::BGSSoundOutput const * apSoundOutput, ::BGSSoundCategory const * apCategory);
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

uint64_t ExtraSayToTopicInfo_ctor_DialogueItem(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140093e30
void ExtraDataList::SetExtraSayToTopicDialogueItem(::DialogueItem * apItem, ::BGSSoundOutput const * apSoundOutput, ::BGSSoundCategory const * apCategory)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apItem;
    uint8_t * a2 = (uint8_t *)apSoundOutput;
    uint8_t * a3 = (uint8_t *)apCategory;
    uint8_t *v2;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    if (a1 == (uint8_t *)0x0) {
        ((::ExtraDataList *)(self))->RemoveExtra('q');
    }
    else {
        ((::DialogueItem *)(a1))->FirstResponse();
        v2 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData('q')));
        if (v2 != (uint8_t *)0x0) {
            *(uint8_t **)(v2 + 0x20) = a1;
            *(uint8_t **)(v2 + 0x38) = a2;
            *(uint8_t **)(v2 + 0x40) = a3;
            *(uint32_t *)(v2 + 0x54) = 0;
        }
        else {
            if (MemoryManager_Instance_uiinitFence != 2) {
                ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x68, 0, false)));
            if (this_00 != (uint8_t *)0x0) {
                v2 = (uint8_t *)ExtraSayToTopicInfo_ctor_DialogueItem(this_00,a1,a2,a3);
            }
            else {
                v2 = (uint8_t *)0x0;
            }
            ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(v2));
        }
        v2[0x51] = (uint8_t)0x0;
    }
    return;
}
