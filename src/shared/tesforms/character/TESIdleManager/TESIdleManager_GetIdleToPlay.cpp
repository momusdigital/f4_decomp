// Source: disassembly of 0x1405ab070; PDB function facts (parameter apActionData) and PDB class layouts of
// TESIdleManager, BGSActionData, ActionInput, ActionOutput, TESIdleForm, IDLE_DATA; shared TESForm.h; decorated names of every callee.
#include "f4_common.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "shared/TESCondition.h"
#include "types/ActionInput.h"
#include "types/TESConditionItem.h"
#include "types/IDLE_DATA.h"

namespace BSStringPool {
    class Entry;
}

// Q5: private copy of the layout-only shared BSFixedString (the shared header declares no members yet)
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& arString);   // src: PC_PDB_2019 BSFixedString::operator= (decorated callee)
    BSStringPool::Entry* pData;   // 0x0
};
bool operator==(const BSFixedString& arString, const char* apText);   // src: decorated callee ??8@YA_NAEBVBSFixedString@@PEBD@Z

class BGSAction;
class NiFormArray;


// src: PC_PDB_2019 class TESCondition (head pointer)


// src: PC_PDB_2019 class TESIdleForm (fields up to AnimEventName)
class TESIdleForm : public TESForm {
public:
    TESCondition Conditions;   // 0x20
    IDLE_DATA data;   // 0x28
    NiFormArray* pChildIdles;   // 0x30
    TESIdleForm* pParentIdle;   // 0x38
    TESIdleForm* pPrevIdle;   // 0x40
    BSFixedString BehaviorGraphName;   // 0x48
    BSFixedString AnimEventName;   // 0x50
};


// src: PC_PDB_2019 class ActionOutput
class ActionOutput {
public:
    BSFixedString AnimEvent;   // 0x0
    BSFixedString TargetAnimEvent;   // 0x8
    int iResult;   // 0x10
    TESIdleForm* pSequence;   // 0x18
    const TESIdleForm* pAnimObjIdle;   // 0x20
    unsigned int uiSequenceIndex;   // 0x28
};

// src: PC_PDB_2019 class BGSActionData
class BGSActionData : public ActionInput, public ActionOutput {
public:
    unsigned int uiFlags;   // 0x58
};

// src: PC_PDB_2019 class TESIdleManager (only the members this function uses)
class TESIdleManager {
public:
    TESIdleForm* GetIdleToPlay(BGSActionData* apActionData);
    TESIdleForm* GetIdleToPlay(TESObjectREFR* apRef, TESObjectREFR* apTarget, const BGSAction* apAction);   // src: decorated callee
private:
    TESIdleForm* GetIdleForSequence(BGSActionData* apActionData, TESObjectREFR* apRef, TESObjectREFR* apTarget);   // src: decorated callee
};

// the PDB static member TESIdleManager::pCurrentActionData (thread .tls offset 0x8a0); the symbol map has no address for it
extern __declspec(thread) const BGSActionData* TESIdleManager_pCurrentActionData;

TESIdleForm* TESIdleManager::GetIdleToPlay(BGSActionData* apActionData) {
    TESIdleForm* pIdle = 0;
    if (apActionData) {
        TESIdleManager_pCurrentActionData = apActionData;
        if (apActionData->spRef) {
            if (apActionData->pSequence) {
                pIdle = GetIdleForSequence(apActionData, apActionData->spRef, apActionData->spTargetRef);
            } else {
                pIdle = GetIdleToPlay(apActionData->spRef, apActionData->spTargetRef, apActionData->pAction);
            }
        }
        if (pIdle) {
            if (pIdle->data.cFlags & 2) {
                apActionData->pSequence = pIdle;   // Q14: written through the ActionOutput base, which keeps both stores ahead of the call's argument loads as in the game
                static_cast<ActionOutput*>(apActionData)->uiSequenceIndex = 0;   // Q14: same base as the line above
                pIdle = GetIdleForSequence(apActionData, apActionData->spRef, apActionData->spTargetRef);
            }
            if (pIdle) {
                BSFixedString& rEvent = pIdle->AnimEventName;
                if (rEvent == 0) {
                    pIdle = 0;
                }
                apActionData->AnimEvent = rEvent;
                apActionData->pAnimObjIdle = pIdle;
            }
        } else {
            apActionData->pSequence = 0;
            apActionData->uiSequenceIndex = 0;
        }
        TESIdleManager_pCurrentActionData = 0;
    }
    return pIdle;
}
