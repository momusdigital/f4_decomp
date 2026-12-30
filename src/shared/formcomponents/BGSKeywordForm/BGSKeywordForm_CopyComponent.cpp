#include "f4_common.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"

// src: PC_PDB_2019 0x140140fd0
// Shared/FormComponents/BGSKeywordForm.cpp

class BGSKeyword;




class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    void ClearAllKeywords();

    BGSKeyword** pKeywordsA;    // 0x10
    unsigned int uiNumKeywords; // 0x18
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

inline void* operator new[](size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

void BGSKeywordForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    BGSKeywordForm* pCopy = dynamic_cast<BGSKeywordForm*>(apCopyFC);
    if (!pCopy)
        return;

    ClearAllKeywords();

    uiNumKeywords = pCopy->uiNumKeywords;
    if (uiNumKeywords == 0)
        return;

    pKeywordsA = new BGSKeyword*[uiNumKeywords];

    for (unsigned int i = 0; i < uiNumKeywords; ++i)
        pKeywordsA[i] = pCopy->pKeywordsA[i];
}
