// Functions of shared/tesforms/gameplay/TESScript in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"

// @f4 0x1404e3330  shared/tesforms/gameplay/TESScript.cpp:1158
// src: PC_PDB_2019 0x1404e3330 Script::InitItem (TESScript.obj); structure after the FNV twin
// src: fnv_decomp src\fallout_shared\tesscript.cpp:3287 Script::InitItem

class TESFile;
struct ScriptVariable;

// src: PC_PDB_2019 (SCRIPT_REFERENCED_OBJECT: editor ID string at +0x0, form at +0x10, variable ID at +0x18)
struct SCRIPT_REFERENCED_OBJECT {
    char* pEditorID;
    unsigned short usLength;
    unsigned short usMaxLength;
    TESForm* pForm;
    unsigned int uiVariableID;
};

// src: PC_PDB_2019 (SCRIPT_HEADER, 0x14 bytes)
struct SCRIPT_HEADER {
    unsigned int uiVarCount;
    unsigned int uiRefObjectCount;
    unsigned int uiDataSize;
    unsigned int uiLastID;
    bool bIsQuestScript;
    bool bIsMagicEffectScript;
    bool bIsCompiled;
};

class TESQuest : public TESForm {
public:
    unsigned char pad_0020[0xd0];
    float fQuestDelayTime;   // 0xf0
};

// src: PC_PDB_2019 shared/tesforms/gameplay/tesscript.h:173 (size 0x80)
class Script : public TESForm {
public:
    void InitItem(TESForm* apOwner);
    bool GetInitialized() const { return (iFormFlags >> 3) & 1; }

    SCRIPT_HEADER m_header;                                   // 0x20
    char* m_text;                                             // 0x38
    char* m_data;                                             // 0x40
    float fProfilerTimer;                                     // 0x48
    float fQuestScriptDelay;                                  // 0x4c
    float fQuestScriptGetSecondsBuffer;                       // 0x50
    TESQuest* pParentQuest;                                   // 0x58
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;   // 0x60
    BSSimpleList<ScriptVariable*> listVariables;              // 0x70
};

typedef BSSimpleList<SCRIPT_REFERENCED_OBJECT*> RefObjectList;

// the form type of a quest (TESQuest, QUST)
const unsigned char kFormTypeQuest = 0x50;

// src: PC_PDB_2019 0x140152c90 TESForm::GetFormByNumericID
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);
// src: PC_PDB_2019 0x140153690 TESForm::GetFile
TESFile* TESForm_GetFile(const TESForm* self, int aiIndex);
// src: PC_PDB_2019 0x1401549f0 TESForm::AddCompileIndex
void TESForm_AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
// src: PC_PDB_2019 0x140153d70 TESForm::SetInitialized
void TESForm_SetInitialized(TESForm* self, bool abInitialized);
// src: PC_PDB_2019 0x1404e6a60 BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::Remove
void BSSimpleList_SCRIPT_REFERENCED_OBJECT_Remove(RefObjectList* self, SCRIPT_REFERENCED_OBJECT* const& arItem,
                   void (*apfnDelete)(RefObjectList*, void*), void* apData);
// src: PC_PDB_2019 0x1404e6cb0 BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::RemoveAll
void BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(RefObjectList* self, void (*apfnDelete)(RefObjectList*, void*), void* apData);

// src: PC_PDB_2019 (the quest script delay setting's value)
extern float fQuestScriptDelayTime_uValue_str;

// Sets the thread's memory context for a scope and restores it on exit.
struct MemoryContextScope {
    uint32_t uiPrevious;
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

void Script::InitItem(TESForm* apOwner)
{
    if (GetInitialized() || !apOwner)
        return;

    // src: PC_PDB_2019 Script::InitItem function statics iquestScriptCount and fdelayTimes
    static int iquestScriptCount;
    static float fdelayTimes[8];
    MemoryContextScope memContext(0x14);

    if (pParentQuest) {
        TESForm* pQuest = TESForm_GetFormByNumericID((unsigned int)(uintptr_t)pParentQuest);
        if (pQuest && pQuest->cFormType == kFormTypeQuest)
            pParentQuest = (TESQuest*)pQuest;
        else
            pParentQuest = 0;
    }

    int num = 0;
    RefObjectList* iter = &listRefObjects;
    RefObjectList* pPrev = 0;
    TESFile* pFile = TESForm_GetFile(apOwner, -1);
    while (iter && (iter->m_pkNext || iter->m_item)) {
        SCRIPT_REFERENCED_OBJECT* pRef = iter->m_item;
        unsigned int tempID = (unsigned int)(uintptr_t)pRef->pForm;
        bool bOk = false;
        if (tempID) {
            TESForm_AddCompileIndex(tempID, pFile);
            pRef->pForm = TESForm_GetFormByNumericID(tempID);
            if (pRef->pForm)
                bOk = true;
        } else if (pRef->uiVariableID) {
            bOk = true;
        }
        if (bOk) {
            pPrev = iter;
            iter = iter->m_pkNext;
        } else {
            if (pPrev) {
                BSSimpleList_SCRIPT_REFERENCED_OBJECT_Remove(pPrev, iter->m_item, 0, 0);
                iter = pPrev->m_pkNext;
            } else {
                RefObjectList* pNext = iter->m_pkNext;
                if (pNext) {
                    iter->m_pkNext = pNext->m_pkNext;
                    iter->m_item = pNext->m_item;
                    pNext->m_pkNext = 0;
                    BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(pNext, 0, 0);
                    MemoryManager::Instance().Deallocate(pNext, false);
                } else {
                    iter->m_item = 0;
                }
            }
            m_header.uiDataSize = 0;
        }
        ++num;
    }

    if (num != m_header.uiRefObjectCount && m_header.uiDataSize != 0)
        m_header.uiDataSize = 0;

    if (m_header.bIsQuestScript) {
        float fDelay = fQuestScriptDelayTime_uValue_str;
        if (fDelay > 0.0f) {
            if (iquestScriptCount == 0) {
                float fTime = fDelay;
                for (int j = 0; j < 8; ++j) {
                    fTime = fTime / 2.0f;
                    fdelayTimes[j] = fTime;
                }
            }
            int iMask = iquestScriptCount & 0xff;
            int k = 0;
            if (pParentQuest && pParentQuest->fQuestDelayTime > 0.0f) {
                fQuestScriptDelay = 0.0f;
            } else if (iMask == 0) {
                fQuestScriptDelay = fDelay;
            } else {
                while (iMask) {
                    if (iMask & 1)
                        fQuestScriptDelay += fdelayTimes[k];
                    ++k;
                    iMask >>= 1;
                }
            }
            ++iquestScriptCount;
        }
    }
    if (apOwner->cFormType == kFormTypeQuest)
        pParentQuest = (TESQuest*)apOwner;

    TESForm_SetInitialized(this, true);
}
