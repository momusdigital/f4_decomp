#include "f4_common.h"
#include "BaseFormComponent.h"
#include "Setting.h"
#include "TESForm.h"
#include "types/ContainerItemExtra.h"

// src: PC_PDB_2019 0x14015ba50
// Shared/FormComponents/TESLeveledList.cpp

// The memory context a leveled-list free runs in.
const uint32_t kContextFreeLeveledList = 0x62;



struct LEVELED_OBJECT
{
    TESForm* pForm;                 // 0x00
    ContainerItemExtra* pItemExtra; // 0x08
    uint16_t usLevel;               // 0x10
    uint16_t usCount;               // 0x12
    uint8_t ucChanceNone;           // 0x14
    uint8_t ucUnk15[3];             // 0x15

    ~LEVELED_OBJECT();
};

inline LEVELED_OBJECT::~LEVELED_OBJECT()
{
    if (pItemExtra)
    {
        pItemExtra->~ContainerItemExtra();
        ::operator delete(pItemExtra);
    }
}


class TESLeveledList : public BaseFormComponent
{
public:
    void FreeLeveledList();

    TESForm* pChanceGlobal;              // 0x08
    void* pKeywordChanceA;               // 0x10
    LEVELED_OBJECT* pLeveledListA;       // 0x18
    LEVELED_OBJECT** pScriptAddedListA;  // 0x20
    uint8_t ucScriptListCount;           // 0x28
    uint8_t ucBaseListCount;             // 0x29
    uint8_t cChanceNone;                 // 0x2A
    uint8_t cLLFlags;                    // 0x2B
    uint8_t cMaxUseAllCount;             // 0x2C
};

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void MemoryManager_Deallocate(char* cbuffer, void* pData, bool abUnk);
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

inline void operator delete(void* pData)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pData, false);
}

inline void operator delete[](void* pData)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pData, false);
}

void TESLeveledList::FreeLeveledList()
{
    BSMemoryContext context(kContextFreeLeveledList);

    if (pLeveledListA)
        delete[] pLeveledListA;
    pLeveledListA = 0;
    ucBaseListCount = 0;

    delete[] pScriptAddedListA;
    pScriptAddedListA = 0;
    ucScriptListCount = 0;
}
