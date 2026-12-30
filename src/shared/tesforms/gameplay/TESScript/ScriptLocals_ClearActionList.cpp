#include "f4_common.h"
#include "BSSimpleList.h"
#include "types/ACTION_OBJECT.h"
#include "types/Script.h"
#include "types/SCRIPT_EFFECT_DATA.h"

// src: PC_PDB_2019 0x1404e0a80
// Shared/TESForms/Gameplay/TESScript.cpp


extern "C"
{
    void BSSimpleList_ACTION_OBJECT_dtor(BSSimpleList<ACTION_OBJECT*>* apNode);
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

inline void operator delete(void* apBlock)
{
    FreeMemory(apBlock);
}

class ActionList : public BSSimpleList<ACTION_OBJECT*>
{
public:
    ~ActionList()
    {
        BSSimpleList_ACTION_OBJECT_dtor(this);
    }
};

class ScriptLocals
{
public:
    void ClearActionList();

private:
    Script* m_pMasterScript;      // +0x00
    char m_cFlags;              // +0x08
    ActionList* m_pActionList;  // +0x10
    void* m_pLocalList;         // +0x18
    SCRIPT_EFFECT_DATA* m_pScriptEffectData;  // +0x20
};

void ScriptLocals::ClearActionList()
{
    if (!m_pActionList)
        return;

    while (m_pActionList->m_item)
    {
        ActionList* pList = m_pActionList;
        ACTION_OBJECT* pItem = pList->m_item;
        ActionList* pNext = (ActionList*)pList->m_pkNext;
        if (pNext)
        {
            pList->m_pkNext = pNext->m_pkNext;
            pList->m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            delete pNext;
        }
        else
        {
            pList->m_item = 0;
        }

        delete pItem;
    }

    delete m_pActionList;
    m_pActionList = 0;
}
