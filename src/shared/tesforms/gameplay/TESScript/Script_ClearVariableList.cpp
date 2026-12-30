#include "f4_common.h"
#include "BSSimpleList.h"

// src: PC_PDB_2019 0x1404e53f0
// Shared/TESForms/Gameplay/TESScript.cpp

struct ScriptVariable;

extern "C"
{
    bool BSSimpleList_ScriptVariable_IsEmpty(BSSimpleList<ScriptVariable*>* apList);
    void BSSimpleList_ScriptVariable_RemoveAll(BSSimpleList<ScriptVariable*>* apNode, void* apFunctor, void* apArg);
    void MemoryManager_Deallocate(char* apBuffer, void* apBlock, bool abUnknown);
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

inline void FreeMemory(void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apBlock, false);
}

struct ScriptVariable
{
    ~ScriptVariable()
    {
        if (cName_pString)
        {
            FreeMemory(cName_pString);
            cName_pString = 0;
        }
    }

    uint64_t unk00;  // +0x00
    uint64_t unk08;  // +0x08
    void*    cName_pString;  // +0x10
    uint64_t unk18;  // +0x18
};

class Script
{
protected:
    void ClearVariableList();

private:
    unsigned char m_unk00[0x70];                  // +0x00
    BSSimpleList<ScriptVariable*> m_variableList; // +0x70
};

inline void operator delete(void* apBlock)
{
    FreeMemory(apBlock);
}

void Script::ClearVariableList()
{
    BSSimpleList<ScriptVariable*>* pList = &m_variableList;
    while (pList && !BSSimpleList_ScriptVariable_IsEmpty(pList))
    {
        if (pList->m_item)
            delete pList->m_item;

        BSSimpleList<ScriptVariable*>* pNext = pList->m_pkNext;
        if (pNext)
        {
            pList->m_pkNext = pNext->m_pkNext;
            pList->m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            BSSimpleList_ScriptVariable_RemoveAll(pNext, 0, 0);
            delete pNext;
        }
        else
        {
            pList->m_item = 0;
        }
    }
}
