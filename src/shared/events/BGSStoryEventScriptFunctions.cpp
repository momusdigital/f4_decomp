// Functions of shared/events/BGSStoryEventScriptFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include "TESForm.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSKeyword.h"
#include "types/BGSListForm.h"
#include "types/BGSStoryEvent.h"

// @f4 0x1407ee320  shared/events/BGSStoryEventScriptFunctions.cpp:31
extern void* pEventDataFunctionNames[];

void* BGSStoryEventScriptFunctions_QFunctionName(int32_t aeFunction)
{
    return pEventDataFunctionNames[aeFunction];
}

// @f4 0x1407ee340  shared/events/BGSStoryEventScriptFunctions.cpp:42
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); virtual bool HasKeyword(const BGSKeyword*,unsigned) const=0; };
class BGSKeywordForm { public: virtual ~BGSKeywordForm(); IKeywordFormBase* Keywords() { return reinterpret_cast<IKeywordFormBase*>(reinterpret_cast<char*>(this)+8); } static BGSKeywordForm* GetFormAsKeywordForm(TESForm*); };
extern TESForm* BGSStoryEvent_QBaseForm(const BGSStoryEvent*,unsigned);
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> { public: unsigned GetEventMemberIndex(unsigned,unsigned) const; };
class BGSStoryEventScriptFunctions { public: enum FUNCTION { IsID, IsInList, GetValue, HasKeyword, Count }; static unsigned GetEventData(const BGSStoryEvent*, FUNCTION, unsigned, void*); };
// src: PC_PDB_2019 0x1407ee340
unsigned BGSStoryEventScriptFunctions::GetEventData(const BGSStoryEvent* apEvent,FUNCTION aeFunction,unsigned auiMemberID,void* apData) {
    if (!apEvent || aeFunction>=Count) return 0;
    unsigned eventIndex=apEvent->uiIndex;
    unsigned result=0;
    unsigned index=BGSStoryEventManager::QInstance().GetEventMemberIndex(eventIndex,auiMemberID);
    if (index!=~0u) {
        switch (aeFunction) {
        case IsID: if (BGSStoryEvent_QBaseForm(apEvent,index)==apData) result=1; break;
        case IsInList: {
            TESForm* form=BGSStoryEvent_QBaseForm(apEvent,index);
            if (apData && static_cast<BGSListForm*>(apData)->GetItemIndex(form)>=0) result=1;
            break;
        }
        case GetValue: result=apEvent->QValue(index); break;
        case HasKeyword: {
            BGSKeywordForm* form=BGSKeywordForm::GetFormAsKeywordForm(BGSStoryEvent_QBaseForm(apEvent,index));
            if (form && form->Keywords()->HasKeyword(static_cast<BGSKeyword*>(apData),0)) result=1;
            break;
        }
        }
    }
    return result;
}
