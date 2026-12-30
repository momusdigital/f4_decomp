#include "f4_common.h"
#include "BaseFormComponent.h"
#include "Setting.h"
#include "IKeywordFormBase.h"

// src: PC_PDB_2019 0x1401416e0
// Shared/FormComponents/BGSKeywordForm.cpp

class BGSKeyword;


class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    void AddKeyword(BGSKeyword* apKeyword);

    BGSKeyword** pKeywordsA;    // 0x10
    unsigned int uiNumKeywords; // 0x18
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    void MemoryManager_Deallocate(char* apBuffer, void* apData, bool abUnknown);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

inline void* operator new[](size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

inline void operator delete[](void* apData)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apData, false);
}

class MemoryContext
{
public:
    MemoryContext(unsigned int auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryContext() { etMemContextS = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

void BGSKeywordForm::AddKeyword(BGSKeyword* apKeyword)
{
    MemoryContext context(98);

    if (!apKeyword)
        return;

    bool bFound = false;
    for (unsigned int i = 0; i < uiNumKeywords && !bFound; ++i)
        bFound = pKeywordsA[i] == apKeyword;

    if (bFound)
        return;

    BGSKeyword** pNewKeywords = new BGSKeyword*[uiNumKeywords + 1];
    for (unsigned int i = 0; i < uiNumKeywords; ++i)
        pNewKeywords[i] = pKeywordsA[i];
    pNewKeywords[uiNumKeywords] = apKeyword;

    delete[] pKeywordsA;
    ++uiNumKeywords;
    pKeywordsA = pNewKeywords;
}
