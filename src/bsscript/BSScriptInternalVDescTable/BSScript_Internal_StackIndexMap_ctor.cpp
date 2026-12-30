#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <new>
#include "types/ScrapHeap.h"


void BSFixedString_ctor(BSFixedString* apThis);                 // BSFixedString::BSFixedString
const char* BSFixedString_QString(const BSFixedString* apThis);    // BSFixedString::QString

namespace BSCRC32 {
enum ForceCaseMode { FCM_NONE = 0, FCM_UPPER = 1, FCM_LOWER = 2 };
uint32_t GenerateCRC(uint32_t& arCRC, const char* __restrict apString, ForceCaseMode aeMode, uint32_t auiSeed);
}

namespace BSScript {
class TypeInfo
{
public:
    uint64_t uiRawType;
};

namespace Internal {

struct NameTypeEntry
{
    BSFixedString kName;   // 00
    TypeInfo kType;        // 08
};

extern NameTypeEntry BSScript_Internal_VDescTable_QEmpty_instance;   // the static empty entry of VDescTable's bounds-checked lookup
extern uint32_t BSScript_Internal_VDescTable_QEmpty_local_static_guard;        // its init guard
void atexit_BSScript_Internal_VDescTable_QEmpty_instance();                 // its atexit destructor

class VDescTable
{
public:
    const NameTypeEntry& GetEntry(uint32_t auiIndex) const
    {
        if (auiIndex < usTotalEntries)
            return pEntries[auiIndex];
        uint32_t uiGuard = BSScript_Internal_VDescTable_QEmpty_local_static_guard;
        if (!(uiGuard & 1))
        {
            BSScript_Internal_VDescTable_QEmpty_local_static_guard = uiGuard | 1;
            BSFixedString_ctor(&BSScript_Internal_VDescTable_QEmpty_instance.kName);
            BSScript_Internal_VDescTable_QEmpty_instance.kType.uiRawType = 0;
            *(uint32_t*)&BSScript_Internal_VDescTable_QEmpty_instance.kType = 0;
            atexit(atexit_BSScript_Internal_VDescTable_QEmpty_instance);
        }
        return BSScript_Internal_VDescTable_QEmpty_instance;
    }

    NameTypeEntry* pEntries;       // 00
    uint16_t usParamCount;         // 08
    uint16_t usTotalEntries;       // 0a
};

class StackIndexMap
{
public:
    struct Slot
    {
        Slot() : uiValue(0x1ffff) {}
        uint32_t uiValue;
    };

    StackIndexMap(const VDescTable& arDesc);

    Slot* pkSlots;     // 00
    uint32_t uiSize;   // 08
};

inline uint32_t NextPowerOfTwo(uint32_t auiValue)
{
    uint32_t uiResult = 1;
    uint32_t uiBits = 31;
    while (uiResult < auiValue && uiBits--)
        uiResult += uiResult;
    return uiResult;
}

// src: PC_PDB_2019 0x1427941c0
StackIndexMap::StackIndexMap(const VDescTable& arDesc) : pkSlots(0)
{
    uiSize = arDesc.usTotalEntries ? NextPowerOfTwo(arDesc.usTotalEntries) : 0;
    if (uiSize)
    {
        uint32_t uiMask = uiSize - 1;
        pkSlots = (Slot*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiSize * sizeof(Slot), 8);
        for (uint32_t i = 0; i < uiSize; ++i)
            new (&pkSlots[i]) Slot();
        for (uint32_t i = 0; i < arDesc.usTotalEntries; ++i)
        {
            uint32_t uiHash;
            BSCRC32::GenerateCRC(uiHash, BSFixedString_QString(&arDesc.GetEntry(i).kName), BSCRC32::FCM_LOWER, 0);
            uiHash &= uiMask;
            uint32_t uiIndex = uiHash;
            Slot* pSlot = &pkSlots[uiIndex];
            while (pSlot->uiValue != 0x1ffff)
            {
                uiIndex = (uiIndex + 1) & uiMask;
                pSlot = &pkSlots[uiIndex];
            }
            pSlot->uiValue = i;
        }
    }
}

}
}
