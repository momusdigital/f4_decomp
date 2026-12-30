// Functions of shared/tesforms/character/BGSLocAlias in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "shared/TESDataHandler.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/TESConditionItem.h"

// @f4 0x14056a950  shared/tesforms/character/BGSLocAlias.cpp:97
namespace ns_BGSLocAlias_dtor {
class TESQuest;

namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aData, uint32_t aSeed);
}

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

class TESCondition
{
public:
    ~TESCondition();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    TESConditionItem* pHead;
};


extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// Scatter-table entry: key, value and the chain link.
template <class K, class V>
struct BSTHashMapEntry
{
    K key;
    V value;
    BSTHashMapEntry* next;
};

// BSTHashMap<K, V, BSTDefaultScatterTable>
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTHashMapEntry<K, V> Entry;

    __forceinline bool Remove(K apKey)
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(apKey), 0);
        if (!pEntries)
            return false;
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry->next)
            return false;
        Entry* pPrev = 0;
        do
        {
            if (pEntry->key == apKey)
            {
                Entry* pNext = pEntry->next;
                if (pNext == pSentinel)
                {
                    if (pPrev)
                        pPrev->next = pSentinel;
                    pEntry->next = 0;
                }
                else
                {
                    pEntry->next = 0;
                    memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                    pNext->next = 0;
                }
                ++uiFree;
                return true;
            }
            pPrev = pEntry;
            pEntry = pEntry->next;
        } while (pEntry != pSentinel);
        return false;
    }

    void* unk00;          // +0x00
    uint32_t unk08;       // +0x08
    uint32_t uiCapacity;  // +0x0C
    uint32_t uiFree;      // +0x10
    uint32_t uiGood;      // +0x14
    Entry* pSentinel;     // +0x18
    void* pAllocator;     // +0x20
    Entry* pEntries;      // +0x28
};

class BGSBaseAlias;
extern BSTHashMap<BGSBaseAlias*, void*> BGSBaseAlias_AllForceIntoMap;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias() {}

    void RemoveFromLinkedExternalMap();

    BSFixedString AliasName;  // +0x08
    TESQuest* pOwningQuest;              // +0x10
    uint32_t uiAliasID;           // +0x18
    uint32_t uiFlags;           // +0x1C
    uint32_t unk20;           // +0x20
};

class BGSLocAlias : public BGSBaseAlias
{
public:
    virtual ~BGSLocAlias();

    BGSLocation* pForcedLoc;              // +0x28
    BGSKeyword* pForcedFromAliasFilter;   // +0x30
    TESQuest* pExternalQuest;             // +0x38
    TESCondition* pConditions;            // +0x40
    uint32_t uiForcedFromAlias;           // +0x48
    uint32_t uiForcedFromEvent;           // +0x4C
    uint32_t uiForcedEventData;           // +0x50
    uint32_t uiExternalAlias;             // +0x54
    uint32_t uiClosestToAlias;            // +0x58
};

// src: PC_PDB_2019 0x14056a950
BGSLocAlias::~BGSLocAlias()
{
    delete pConditions;
    BGSBaseAlias_AllForceIntoMap.Remove(this);
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData)
        RemoveFromLinkedExternalMap();
}
}   // namespace ns_BGSLocAlias_dtor

// @f4 0x14056b7c0  shared/tesforms/character/BGSBaseAlias.h:52
namespace ns_BGSBaseAlias_ctor_TESQuest_uint {
class TESQuest;
// Constructor of a small object: vtable, a BSFixedString name at +0x08, then owner, id, flags and state.

class BSFixedString {
public:
    BSFixedString(const char* str);
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    BSFixedString name;   // +0x08
    void* owner;          // +0x10
    int id;               // +0x18
    int flags;            // +0x1c
    short state;          // +0x20

    BGSBaseAlias(void* o, int i)
        : name((const char*)0), owner(o), id(i), flags(0), state(0)
    {
    }
};

BGSBaseAlias* BGSBaseAlias_ctor_TESQuest(BGSBaseAlias* self, TESQuest* apQuest, unsigned int aiID)
{
    __assume(self != 0);
    return new (self) BGSBaseAlias(apQuest, aiID);
}
}   // namespace ns_BGSBaseAlias_ctor_TESQuest_uint
