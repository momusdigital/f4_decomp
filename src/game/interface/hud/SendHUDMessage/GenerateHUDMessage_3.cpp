#include "f4_common.h"
#include "MemoryManager.h"
#include <memory>

// The engine's global operator new goes through its memory manager.
inline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }

extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSStringPool
{
class Entry;
}

// src: PC_PDB_2019 (class BSFixedString, 8 bytes)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 (class BSFixedStringCS, 8 bytes)
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator<<(const char* apString);

    BSStringPool::Entry* pData;
};

namespace InterfaceStrings
{
const BSFixedString& QHUDMenu();
}

// src: PC_PDB_2019 (enum UI_MESSAGE_TYPE); value 0 named by reason
enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_UPDATE = 0
};

// src: PC_PDB_2019 (class HUDData, 0x50 bytes, base HUDDataBase); only what is used here is declared
class HUDData
{
public:
    HUDData();
    virtual ~HUDData();

    // src: reasoned names (set from GenerateHUDMessage's parameters)
    char cPad08[0x18 - 0x08];
    BSFixedString sType;        // 18
    char cPad20[0x28 - 0x20];
    BSFixedStringCS sText;      // 28
    char cPad30[0x3c - 0x30];
    bool bFlag;                 // 3C
    char cPad3D[0x48 - 0x3d];
    float fValue;               // 48
    char cPad4C[0x50 - 0x4c];
};

// src: PC_PDB_2019 (class UIMessageQueue); only what is used here is declared
class UIMessageQueue
{
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& arData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // UIMessageQueue singleton (no map name)

namespace
{
// src: PC_PDB_2019 0x140ae2fe0
void GenerateHUDMessage(const BSFixedString& arType, bool abFlag, const char* apString, float afValue)
{
    MemoryContextScope kContext(0x42);
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue)
    {
        std::unique_ptr<HUDData> phudData(new HUDData);
        HUDData* pData = phudData.get();   // Q14: the fields are filled through the raw pointer (kept in a register across the calls)
        pData->sType = arType;
        pData->bFlag = abFlag;
        pData->sText << apString;
        pData->fValue = afValue;
        UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // Q14: the queue is read before the menu name is fetched
        pQueue->AddMessage(InterfaceStrings::QHUDMenu(), UI_MESSAGE_UPDATE, phudData);
    }
}
}

