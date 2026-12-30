#include "f4_common.h"
#include "Setting.h"
#include "BaseFormComponent.h"

// src: PC_PDB_2019 0x14013ff70
// Shared/FormComponents/BGSIdleCollection.cpp

class TESIdleForm;


class BGSIdleCollection : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    unsigned char cIdleFlags;        // 0x08
    unsigned char cIdleCount;        // 0x09
    TESIdleForm** pIdleArray;        // 0x10
    float fTimerCheckForIdle;        // 0x18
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

void BGSIdleCollection::CopyComponent(BaseFormComponent* apCopyFC)
{
    MemoryContext context(98);

    BGSIdleCollection* pCopy = dynamic_cast<BGSIdleCollection*>(apCopyFC);
    if (!pCopy)
        return;

    cIdleFlags = pCopy->cIdleFlags;

    delete[] pIdleArray;
    pIdleArray = 0;
    cIdleCount = 0;

    if (pCopy->cIdleCount)
    {
        pIdleArray = new TESIdleForm*[pCopy->cIdleCount];
        memcpy(pIdleArray, pCopy->pIdleArray, pCopy->cIdleCount * sizeof(TESIdleForm*));
        cIdleCount = pCopy->cIdleCount;
    }

    fTimerCheckForIdle = pCopy->fTimerCheckForIdle;
}
