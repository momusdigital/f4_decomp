#include "f4_common.h"
#include "ENUM_FORM_ID.h"

class BGSLocation;
class BGSStoryTeller;
class TES;
class BGSStoryTeller {
public:
    void RunStartUpQuests();
};
class TES {
public:
    void ShowLoadingMenu(::BGSLocation *, bool, bool);
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern uint8_t * tes_2;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t TESDataHandler_ForEachFormOfType_RunQuestsFunctor(uint64_t, uint64_t, uint8_t * *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1407fa780
void BGSStoryTeller::RunStartUpQuests()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *func;

    MemoryContextScope ctx0(0x6c);
    if (self[0xd0] == (uint8_t)0x0) {
        ((::TES *)(tes_2))->ShowLoadingMenu((::BGSLocation *)((uint8_t *)0x0), false, false);
        func = self;
        TESDataHandler_ForEachFormOfType_RunQuestsFunctor(BSTSingletonSDMBase_pinstanceS_TESDataHandler,QUST_ID,&func);
        self[0xd0] = (uint8_t)0x1;
    }
    return;
}
