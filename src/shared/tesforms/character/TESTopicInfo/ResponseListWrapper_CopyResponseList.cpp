#include "f4_common.h"
#include "Setting.h"

// src: PC_PDB_2019 0x14061f190
// Shared/TESForms/Character/TESTopicInfo.cpp

class TESResponse
{
public:
    TESResponse();
    void Copy(TESResponse* apCopy);

    void* pResponseText;        // 0x00
    TESResponse* pNext;         // 0x08
    unsigned int Data;          // 0x10
    unsigned int FaceArchetype; // 0x14
};

class ResponseListWrapper
{
public:
    void ClearResponseList();
    void CopyResponseList(TESResponse* apHead);

    TESResponse* pHead; // 0x00
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

inline void* operator new(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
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

void ResponseListWrapper::CopyResponseList(TESResponse* apHead)
{
    ClearResponseList();

    TESResponse* pPrevious = 0;
    while (apHead)
    {
        MemoryContext context(87);

        TESResponse* pCopy = new TESResponse;
        pCopy->Copy(apHead);

        if (pPrevious)
        {
            pPrevious->pNext = pCopy;
        }
        else if (!pHead)
        {
            pHead = pCopy;
        }
        else
        {
            TESResponse* pTail = pHead;
            while (pTail->pNext)
                pTail = pTail->pNext;
            pTail->pNext = pCopy;
        }

        pPrevious = pCopy;
        apHead = apHead->pNext;
    }
}
