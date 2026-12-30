// Functions of game/ai/combat/CombatBehaviorTreeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include <string.h>
#include <stddef.h>
#include <atomic>
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ChainTarget.h"
#include "shared/DispatchObject.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorTree.h"

// @f4 0x1410c9ee0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorTreeManager_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorTreeManager_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorTreeManager_lambda_3917b636_operator_call

// @f4 0x1410c9f30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTreeManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorTreeManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorTreeManager_lambda_4b841932_operator_call

// @f4 0x1410c9f80  game/ai/combat/CombatBehaviorTreeManager.cpp:18
namespace ns_CombatBehaviorTreeManager_RegisterBehaviorTree {
struct BSFixedString {
    const char* data;
};

struct CombatBehaviorTree {
    void* vtbl;
    BSFixedString name;
};

struct CombatBehaviorTreeMapEntry {
    BSFixedString key;
    CombatBehaviorTree* value;
    CombatBehaviorTreeMapEntry* next;
};

struct CombatBehaviorTreeMap {
    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    CombatBehaviorTreeMapEntry* sentinel;
    void* allocator;
    CombatBehaviorTreeMapEntry* entries;
};

struct CombatBehaviorTreeManager {
    uint64_t pad00;
    CombatBehaviorTreeMap trees;

    void RegisterTree(CombatBehaviorTree* tree);
};

extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* data, uint32_t seed);
extern "C" bool BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager(CombatBehaviorTreeMap* map,
                              CombatBehaviorTreeMapEntry* entries,
                              uint32_t hash,
                              const BSFixedString* key,
                              CombatBehaviorTree* const* value,
                              bool* outInserted);
extern "C" void BSTScatterTableBase_Rehash_CombatBehaviorTreeManager(CombatBehaviorTreeMap* map);

inline uint32_t ComputeHash(const BSFixedString& key) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
    return hash;
}

// src: reasoned
void CombatBehaviorTreeManager::RegisterTree(CombatBehaviorTree* apTree) {
    BSFixedString* key = &apTree->name;
    CombatBehaviorTreeMap* map = &trees;

    bool found = false;
    uint32_t hash = ComputeHash(*key);
    CombatBehaviorTreeMapEntry* entry =
        map->entries ? &map->entries[hash & (map->size - 1)] : nullptr;
    if (entry && entry->next) {
        do {
            if (entry->key.data == key->data) {
                found = true;
                break;
            }
            entry = entry->next;
        } while (entry && entry != map->sentinel);
    }

    if (!found) {
        bool outInserted;
        uint32_t insertHash = ComputeHash(*key);
        while (!BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager(map, map->entries, insertHash, key, &apTree, &outInserted)) {
            BSTScatterTableBase_Rehash_CombatBehaviorTreeManager(map);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeManager_RegisterBehaviorTree

// @f4 0x1410ca080  game/ai/combat/CombatBehaviorTreeManager.cpp:30
namespace ns_CombatBehaviorTreeManager_FindTree {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arTreeName)
{
    void* value = 0;
    Entry* e = table->table.find(arTreeName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_CombatBehaviorTreeManager_FindTree

// @f4 0x1410ca110  game/ai/combat/CombatBehaviorTreeManager.cpp:40
namespace ns_CombatBehaviorTreeManager_FindRoot {


struct CombatBehaviorTreeEntry
{
    BSFixedString kKey;                        // 0x00
    CombatBehaviorTree* pValue;                // 0x08
    CombatBehaviorTreeEntry* pNext;  // 0x10
};

struct CombatBehaviorTreeIterator
{
    bool AtFreeSlot() const
    {
        return pEntry < pEnd && pEntry->pNext == 0;
    }

    CombatBehaviorTreeIterator& operator++()
    {
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
        return *this;
    }

    bool operator!=(const CombatBehaviorTreeIterator& arRHS) const
    {
        return pEntry != arRHS.pEntry;
    }

    CombatBehaviorTreeEntry* pEntry;
    CombatBehaviorTreeEntry* pEnd;
};

struct CombatBehaviorTreeMap
{
    CombatBehaviorTreeIterator begin() const
    {
        CombatBehaviorTreeIterator it = { 0, 0 };
        if (pEntries)
        {
            it.pEnd = pEntries + uiSize;
            it.pEntry = pEntries;
            while (it.AtFreeSlot())
                ++it.pEntry;
        }
        return it;
    }

    CombatBehaviorTreeIterator end() const
    {
        CombatBehaviorTreeEntry* pLast = pEntries ? pEntries + uiSize : 0;
        CombatBehaviorTreeIterator it = { pLast, pLast };
        return it;
    }

    void GetAt(const CombatBehaviorTreeIterator& arIter, CombatBehaviorTree*& arpValue) const
    {
        if (arIter.pEntry)
            arpValue = arIter.pEntry->pValue;
    }

    void* pVtable;                                // 0x00
    uint32_t uiPad08;                             // 0x08
    uint32_t uiSize;                              // 0x0c
    uint32_t uiFreeCount;                         // 0x10
    uint32_t uiFreeOffset;                        // 0x14
    CombatBehaviorTreeEntry* pSentinel; // 0x18
    uint64_t unk20;                               // 0x20
    CombatBehaviorTreeEntry* pEntries;  // 0x28
};

class CombatBehaviorTreeManager : public BSTSingletonImplicit<CombatBehaviorTreeManager>
{
public:
    const CombatBehaviorTree* FindRoot(const BSFixedString& arRootID) const;

    CombatBehaviorTreeMap BehaviorTreeMap;
};

// src: PC_PDB_2019 0x1410ca110
const CombatBehaviorTree* CombatBehaviorTreeManager::FindRoot(const BSFixedString& arRootID) const
{
    for (CombatBehaviorTreeIterator it = BehaviorTreeMap.begin();
         it != BehaviorTreeMap.end();
         ++it)
    {
        CombatBehaviorTree* pTree = 0;
        BehaviorTreeMap.GetAt(it, pTree);
        // Q14: duplicate match check across a map-size branch so pTree/this outrank pEnd/arRootID
        // during coloring; post-RA tail-merging collapses both identical arms to the exact 150 B.
        if (BehaviorTreeMap.uiSize != 0)
        {
            if (pTree->pRoot->Name.pData == arRootID.pData)
                return pTree;
        }
        else
        {
            if (pTree->pRoot->Name.pData == arRootID.pData)
                return pTree;
        }
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTreeManager_FindRoot

// @f4 0x1410ca1b0  game/ai/combat/CombatBehaviorTreeManager.cpp:64
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" UnkStruct* CombatBehaviorTreeManager_FindRoot();

extern "C" uint64_t CombatBehaviorTreeManager_FindRootNode()
{
    UnkStruct* ptr = CombatBehaviorTreeManager_FindRoot();

    if (ptr != nullptr)
    {
        return ptr->unk10;
    }

    return 0;
}

// @f4 0x1410ca1e0  game/ai/combat/CombatBehaviorTreeManager.cpp:73
extern __declspec(thread) unsigned int etMemContextS;
void CombatBehaviorTreeManager_InitializeTrees(unsigned __int64);
void CombatBehaviorTreeManager_ValidateTrees(unsigned __int64);

void CombatBehaviorTreeManager_Init(unsigned __int64 auiArg0)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x71;
	CombatBehaviorTreeManager_InitializeTrees(auiArg0);
	CombatBehaviorTreeManager_ValidateTrees(auiArg0);
	etMemContextS = v0;
}

// @f4 0x1410ca240  game/ai/combat/CombatBehaviorTreeManager.cpp:85
namespace ns_CombatBehaviorTreeManager_InitializeTrees {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class CombatBehaviorTree
{
public:
    // src: reasoned name (the first virtual)
    virtual void InitializeTree();
    bool ValidateTree() const;
};


class CombatBehaviorTreeManager : public BSTSingletonImplicit<CombatBehaviorTreeManager>
{
public:
    const CombatBehaviorTree* FindRoot(const BSFixedString& arName) const;

protected:
    void InitializeTrees();
    void ValidateTrees();

public:
    BSTHashMap<BSFixedString, CombatBehaviorTree*, BSTDefaultScatterTable> BehaviorTreeMap;
};

// src: PC_PDB_2019 0x1410ca240
void CombatBehaviorTreeManager::InitializeTrees()
{
    for (BSTHashMap<BSFixedString, CombatBehaviorTree*, BSTDefaultScatterTable>::const_iterator it = BehaviorTreeMap.begin(); it != BehaviorTreeMap.end(); ++it)
    {
        CombatBehaviorTree* pTree = 0;
        if (it.operator->())
            pTree = it->kValue;
        pTree->InitializeTree();
    }
}
}   // namespace ns_CombatBehaviorTreeManager_InitializeTrees

// @f4 0x1410ca2e0  game/ai/combat/CombatBehaviorTreeManager.cpp:98
namespace ns_CombatBehaviorTreeManager_ValidateTrees {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};



class CombatBehaviorTreeManager : public BSTSingletonImplicit<CombatBehaviorTreeManager>
{
public:
    const CombatBehaviorTree* FindRoot(const BSFixedString& arName) const;

protected:
    void InitializeTrees();
    void ValidateTrees();

public:
    BSTHashMap<BSFixedString, CombatBehaviorTree*, BSTDefaultScatterTable> BehaviorTreeMap;
};

// src: PC_PDB_2019 0x1410ca2e0
void CombatBehaviorTreeManager::ValidateTrees()
{
    for (BSTHashMap<BSFixedString, CombatBehaviorTree*, BSTDefaultScatterTable>::const_iterator it = BehaviorTreeMap.begin(); it != BehaviorTreeMap.end(); ++it)
    {
        CombatBehaviorTree* pTree = 0;
        if (it.operator->())
            pTree = it->kValue;
        pTree->ValidateTree();
    }
}
}   // namespace ns_CombatBehaviorTreeManager_ValidateTrees

// @f4 0x1410ca380  game/ai/combat/CombatBehaviorTreeManager.cpp:125
namespace ns_CombatBehaviorTreeCombat_Initialize {
class CombatBehaviorTreeCombat;
struct Object;

struct Object
{
    void* m0;
};

struct TreeBuilder
{
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char CombatBehaviorTreeNodeObject_CombatBehaviorParallel_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* CombatBehaviorTree_TreeBuilder_operator_comma(void*, void*);
void* CombatBehaviorTree_TreeBuilder_operator_index(void*, void*);
void* CombatBehaviorTree_TreeBuilder_GetNode(void*);
void* CombatBehaviorTree_AddNode(void*, const char*, void*);
void* CombatBehaviorTree_CreateLink(const char*);
void* CombatBehaviorTree_CreateTree(void*, void*);
void* CombatBehaviorTreeNode_ctor(Object*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void CombatBehaviorTreeCombat_Initialize(CombatBehaviorTreeCombat* apArg1)
{
    TreeBuilder actionLink;
    TreeBuilder movementLink;
    TreeBuilder parallelLink;

    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object* result2 = (Object*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, 0);
    Object* value5;
    if (result2 != 0)
    {
        CombatBehaviorTreeNode_ctor(result2);
        result2->m0 = CombatBehaviorTreeNodeObject_CombatBehaviorParallel_vftable;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    void* result4 = CombatBehaviorTree_CreateLink("Action");
    void* result5 = CombatBehaviorTree_AddNode(&actionLink, "Action Link", result4);
    void* result6 = CombatBehaviorTree_CreateLink("Movement");
    void* result7 = CombatBehaviorTree_AddNode(&movementLink, "Movement Link", result6);
    void* result8 = CombatBehaviorTree_TreeBuilder_operator_comma(result7, result5);
    void* result9 = CombatBehaviorTree_AddNode(&parallelLink, "Combat Parallel", value5);
    void* result10 = CombatBehaviorTree_TreeBuilder_operator_index(result9, result8);
    void* result11 = CombatBehaviorTree_TreeBuilder_GetNode(result10);
    CombatBehaviorTree_CreateTree(apArg1, result11);
    if (parallelLink.data != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&parallelLink);
        parallelLink.size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)&parallelLink + 0x10);
    BSTArrayHeapAllocator_dtor(&parallelLink);
    if (movementLink.data != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&movementLink);
        movementLink.size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)&movementLink + 0x10);
    BSTArrayHeapAllocator_dtor(&movementLink);
    if (actionLink.data != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&actionLink);
        actionLink.size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)&actionLink + 0x10);
    BSTArrayHeapAllocator_dtor(&actionLink);
}
}   // namespace ns_CombatBehaviorTreeCombat_Initialize

// @f4 0x1410ca520  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorTreeManager_lambda_2e4f0956_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorTreeManager_lambda_2e4f0956_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorTreeManager_lambda_2e4f0956_operator_call

// @f4 0x1410ca5a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorTreeManager_lambda_c0b5cb0f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorTreeManager_lambda_c0b5cb0f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorTreeManager_lambda_c0b5cb0f_operator_call

// @f4 0x1410ca630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTreeManager_lambda_4d1615bc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorTreeManager_lambda_4d1615bc_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorTreeManager_lambda_4d1615bc_operator_call

// @f4 0x1410ca650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTreeManager_lambda_4d1615bc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorTreeManager_lambda_4d1615bc_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorTreeManager_lambda_4d1615bc_helper_func_cdecl

// @f4 0x1410ca6a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTreeManager_lambda_2a619663_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorTreeManager_lambda_2a619663_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorTreeManager_lambda_2a619663_operator_call

// @f4 0x1410ca6f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTreeManager_lambda_2a619663_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorTreeManager_lambda_2a619663_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorTreeManager_lambda_2a619663_helper_func_cdecl

// @f4 0x1410ca750  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorParallel {
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();  // BSTArrayHeapAllocator ctor
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base) throw();                         // BSTArrayBase ctor

struct CombatBehaviorStack;

struct OffsetBufferRef {
    CombatBehaviorStack* buffer;  // 00
    uint32_t offset;       // 08
};

// One 0x20-byte entry: an array and a counter.
struct OffsetBufferArrayEntry {
    struct Array {
        BSTArrayHeapAllocator allocator;  // 00
        BSTArrayBase base;                // 10
    };

    OffsetBufferArrayEntry()
    {
        BSTArrayHeapAllocator_ctor(&items.allocator);
        BSTArrayBase_ctor(&items.base);
        count = 0;
    }

    Array items;     // 00
    uint32_t count;  // 18
};

// A growable byte buffer that hands out entries by offset (offsets stay valid when the block moves).
struct CombatBehaviorStack {
    OffsetBufferRef CombatBehaviorStack_Allocate_CombatBehaviorParallel();

    char* pBuffer;         // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;      // 0C
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* buffer, uint32_t minCapacity) throw();  // grows the block to hold minCapacity bytes

// src: reasoned; no name is known, so the placeholder stays.
// Appends a default-constructed entry to the buffer and returns its reference.
OffsetBufferRef CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorParallel()
{
    uint32_t newSize = uiSize + sizeof(OffsetBufferArrayEntry);
    CombatBehaviorStack_CheckBuffer(this, newSize);
    uint32_t offset = uiSize;
    uiSize = newSize;
    OffsetBufferRef ref;
    ref.buffer = this;
    ref.offset = offset;
    new (pBuffer + offset) OffsetBufferArrayEntry;
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorParallel

// @f4 0x1410ca7b0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorParallel {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorParallel;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorParallel>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorParallel

// @f4 0x1410ca820  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorParallel {
struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint8_t unknown008[0x4];
    uint32_t uiSize;
    void Deallocate();
};

void CombatBehaviorParallel_dtor(uint8_t* data);

void CombatBehaviorStack::Deallocate()
{
    CombatBehaviorParallel_dtor(pBuffer + (uiSize - 0x20));
    uiSize += -0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorParallel

// @f4 0x1410ca850  bscore/BSTScatterTable.h:342
// Chained hash node: key, mapped value and the link to the next node in the bucket.
struct HashChainNode {
    uint64_t key;
    uint64_t value;
    HashChainNode* next;
};

// Map header: bucket count (a power of two) and the chain terminator.
struct HashChainMap {
    uint32_t reserved0;
    uint32_t bucketCount;
    uint64_t reserved8;
    HashChainNode* end;
};

bool BSTScatterTableKernel_GetAt_CombatBehaviorTreeManager(HashChainMap* self, HashChainNode* buckets, uint32_t hash, uint64_t* keyPtr, uint64_t* valuePtr)
{
    HashChainNode* found = nullptr;
    if (buckets != nullptr) {
        HashChainNode* node = &buckets[(self->bucketCount - 1) & hash];
        if (node != nullptr && node->next != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != nullptr && node != self->end);
        }
    }

    bool ok = found != nullptr;
    if (ok) {
        *valuePtr = found->value;
    }
    return ok;
}

// @f4 0x1410ca8f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_CombatBehaviorTreeManager(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatBehaviorTreeManager(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatBehaviorTreeManager(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_CombatBehaviorTreeManager(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_CombatBehaviorTreeManager(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager

// @f4 0x1410caa60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_CombatBehaviorTreeManager {
void BSTScatterTableBase_Rehash_CombatBehaviorTreeManager(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_CombatBehaviorTreeManager(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_CombatBehaviorTreeManager(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CombatBehaviorTreeManager

// @f4 0x1410caaf0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_CombatBehaviorTree_ctor_CombatBehaviorTreeManager {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_CombatBehaviorTree_ctor_CombatBehaviorTreeManager(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_CombatBehaviorTree_ctor_CombatBehaviorTreeManager

// @f4 0x1410cab20  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_CombatBehaviorTreeManager(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_CombatBehaviorTreeManager(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x1410cab60
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorParallel_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorParallel_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorParallel_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorParallel_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorParallel_ctor

// @f4 0x1410cab90
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_ctor

// @f4 0x1410cabc0  game/ai/combat/CombatBehaviorFlowControl.h:246
namespace ns_CombatBehaviorParallel_ctor {
// The storage and count constructors are bound to their addresses in the shared symbol map; call them by their
// placeholder names until the BSTArray template declares them.
extern "C" void BSTArrayHeapAllocator_ctor(void* storage);
extern "C" void BSTArrayBase_ctor(void* count);

// A four-byte value passed by value to the constructor.
struct TagValue {
    uint32_t value;
};

// An owning array: heap storage, the element count, and a tag supplied at construction.
struct CombatBehaviorParallel {
    BSTArrayHeapAllocator allocator; // 0x00 (12 bytes plus tail padding)
    BSTArrayBase base;               // 0x10
    uint32_t reserved;               // 0x14
    uint32_t Flags;                    // 0x18
};

extern "C" CombatBehaviorParallel* CombatBehaviorParallel_ctor(CombatBehaviorParallel* self, TagValue aFlags)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    self->Flags = aFlags.value;
    return self;
}
}   // namespace ns_CombatBehaviorParallel_ctor

// @f4 0x1410cabf0  game/ai/combat/CombatBehaviorTreeManager.cpp:119
namespace ns_CombatBehaviorTreeCombat_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCombat {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeCombat (src: RTTI)
extern const void* const CombatBehaviorTreeCombat_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Combat": constructor of CombatBehaviorTreeCombat
CombatBehaviorTreeCombat* ConstructCombatBehaviorTreeCombat(CombatBehaviorTreeCombat* tree)
{
    CombatBehaviorTree_ctor(tree, "Combat");
    tree->vtable = CombatBehaviorTreeCombat_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeCombat_ctor

// @f4 0x1410cacf0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorParallel_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorParallel;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorParallel>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorParallel>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorParallel>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorParallel@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorParallel>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorParallel_scalar_deleting_dtor

// @f4 0x1410cad50
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorParallel {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorParallel@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorParallel

// @f4 0x1410cadb0
namespace ns_CombatBehaviorParallel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorParallel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorParallel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorParallel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorParallel_scalar_deleting_dtor

// @f4 0x1410cae10  game/ai/combat/CombatBehaviorTreeNode.inl:48
struct BehaviorStack
{
    char* data;                 // 0x000
    char pad008[0x120 - 0x8];
    uint32_t frame;             // 0x120
};

void CombatBehaviorParallel_Abort(void* behavior);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel> slot 5: runs CombatBehaviorParallel_Abort on the current frame's behavior.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_Abort(void* node, BehaviorStack* stack)
{
    CombatBehaviorParallel_Abort(stack->data + stack->frame);
}

// @f4 0x1410cae20  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatBehaviorTreeManager {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatBehaviorTreeManager(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatBehaviorTreeManager

// @f4 0x1410caf70  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_CombatBehaviorTreeManager {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_CombatBehaviorTreeManager(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_CombatBehaviorTreeManager

// @f4 0x1410cb080  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorParallel_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void CombatBehaviorParallel_Enter(void* self);

struct Cls {
    void* data;
    uint8_t unk08[0x4];
    uint32_t count;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorParallel_Enter(Cls* self, Cls* apThread)
{
    uint32_t oldCount = apThread->count;
    uint32_t newCount = oldCount + 0x20;
    CombatBehaviorStack_CheckBuffer(apThread, newCount);
    uint32_t prev = apThread->count;
    apThread->count = newCount;
    uint8_t* p = static_cast<uint8_t*>(apThread->data) + prev;
    if (p != nullptr) {
        BSTArrayHeapAllocator_ctor(p);
        BSTArrayBase_ctor(p + 0x10);
        *reinterpret_cast<uint32_t*>(p + 0x18) = 0;
    }
    uint8_t* q = static_cast<uint8_t*>(apThread->data) + apThread->offset120;
    CombatBehaviorParallel_Enter(q);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorParallel_Enter

// @f4 0x1410cb0e0  game/ai/combat/CombatBehaviorTreeNode.inl:25
extern "C" {
    void CombatBehaviorParallel_dtor(void* param1);
}

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_Exit(void* param_self, void* param_arg1) {
    uint32_t* arg1_uint32 = (uint32_t*)param_arg1;
    uint32_t val = arg1_uint32[3];

    uint64_t* base_ptr = (uint64_t*)param_arg1;
    void* target_ptr = (void*)(base_ptr[0] + (val - 0x20));

    CombatBehaviorParallel_dtor(target_ptr);

    arg1_uint32[3] -= 0x20;
}

// @f4 0x1410cb120  bscore/BSTScatterTable.h:301
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_CombatBehaviorTreeManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_CombatBehaviorTreeManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}

// @f4 0x1410cb180  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CombatBehaviorTreeManager {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_CombatBehaviorTreeManager(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatBehaviorTreeManager

// @f4 0x1410cb220  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParallel;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParallel & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParallel = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParallel | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_GetClassType

// @f4 0x1410cb280  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorTreeManager {
// BSTScatterTableEntry: pNext at 0x10, 24 bytes total // src: PDB 1.10.155
struct ScatterEntry
{
    void* key;             // 0x00
    void* value;           // 0x08
    ScatterEntry* pNext;   // 0x10
};

// BSTScatterTableKernel: gap0@0 (1 byte), uiSize@4, uiFree@8, uiLastFree@C, pTerminator@10 // src: PDB 1.10.155
struct ScatterKernel
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatBehaviorTreeManager(ScatterEntry* apTable);
};

// BSTScatterTableKernel<...>::GetNewEntry  // src: PDB 1.10.155
ScatterEntry* ScatterKernel::BSTScatterTableKernel_GetNewEntry_CombatBehaviorTreeManager(ScatterEntry* apTable)
{
    unsigned int freeCount = uiFree;
    ScatterEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & mask;
            if (apTable[uiLastFree].pNext == nullptr)
                result = &apTable[uiLastFree];
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorTreeManager

// @f4 0x1410cb300  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParallel;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParallel & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParallel = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParallel | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_GetType

// @f4 0x1410cb410  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void CombatBehaviorParallel_LoadGame(void* self, void* arg);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_LoadGame(Cls* self, Cls* apThread, void* apLoadGameBuffer)
{
    uint32_t ebx = apThread->unk0c + 0x20;
    CombatBehaviorStack_CheckBuffer(apThread, ebx);
    uint32_t eax = apThread->unk0c;
    apThread->unk0c = ebx;
    uint8_t* rbx = static_cast<uint8_t*>(apThread->unk00) + eax;
    if (rbx != nullptr) {
        BSTArrayHeapAllocator_ctor(rbx);
        BSTArrayBase_ctor(rbx + 0x10);
        *reinterpret_cast<uint32_t*>(rbx + 0x18) = 0;
    }
    void* rcx = static_cast<uint8_t*>(apThread->unk00) + apThread->unk120;
    CombatBehaviorParallel_LoadGame(rcx, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_LoadGame

// @f4 0x1410cb480  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorTreeManager {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_CombatBehaviorTreeManager(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorTreeManager

// @f4 0x1410cb590  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorParallel_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorParallel_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}

// @f4 0x1410cb5b0  bscore/bsthashmap.h:182
namespace ns_BSTHashMapBase_SetAt_CombatBehaviorTree {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_CombatBehaviorTreeManager_2(void*);

void BSTHashMapBase_SetAt_CombatBehaviorTree(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_CombatBehaviorTreeManager_2(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_SetAt_CombatBehaviorTree

// @f4 0x1410cb5c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatBehaviorTreeManager(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatBehaviorTreeManager(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager_2

// @f4 0x1410cb710  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_CombatBehaviorTreeManager_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CombatBehaviorTreeManager(HashMap* map);

void BSTScatterTableBase_SetAtImpl_CombatBehaviorTreeManager_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorTreeManager(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_CombatBehaviorTreeManager(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CombatBehaviorTreeManager_2

// @f4 0x1410cb7d0  game/ai/combat/CombatBehaviorTreeNode.inl:38
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorParallel_Update(unsigned __int64, Ptr*);
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_Update(int, Ptr* p) { CombatBehaviorParallel_Update(p->m_off + p->m_base, p); }

// @f4 0x1410cb7e0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_Validate {
class CombatBehaviorParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorNode_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorNode_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParallel_Validate

// @f4 0x142abc1d0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeManager);
}

// @f4 0x142abc200  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorTreeManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abc210  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeManager

// @f4 0x142abc220  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeManager

// @f4 0x142abc230  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeManager();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeManager

// @f4 0x142abc240  game/ai/combat/CombatBehaviorTreeManager.cpp:133
namespace ns_init_CombatTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCombat {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeCombat CombatTree;
// vtable of CombatBehaviorTreeCombat (src: RTTI)
extern const void* const CombatBehaviorTreeCombat_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_CombatTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Combat": dynamic initializer of the global CombatBehaviorTreeCombat
void InitCombatBehaviorTreeCombat()
{
    CombatBehaviorTree_ctor(&CombatTree, "Combat");
    CombatTree.vtable = CombatBehaviorTreeCombat_vftable;
    atexit_atonexit(atexit_CombatTree);
}
}   // namespace ns_init_CombatTree

// @f4 0x142abc280  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorTreeManager {
extern float DEG_1_CombatBehaviorTreeManager;
extern float DEG_15_CombatBehaviorTreeManager;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorTreeManager()
{
    DEG_15_CombatBehaviorTreeManager = DEG_1_CombatBehaviorTreeManager * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorTreeManager

// @f4 0x142abc2a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorTreeManager {
extern float DEG_TO_RAD_CombatBehaviorTreeManager;
extern float DEG_1_CombatBehaviorTreeManager;

void init_DEG_1_CombatBehaviorTreeManager()
{
    DEG_1_CombatBehaviorTreeManager = DEG_TO_RAD_CombatBehaviorTreeManager;
}
}   // namespace ns_init_DEG_1_CombatBehaviorTreeManager

// @f4 0x142abc2c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorTreeManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorTreeManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorTreeManager, 0);
}

// @f4 0x142abc2d0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_CombatBehaviorTreeManager;
extern float fBS2HkScaleSC_CombatBehaviorTreeManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorTreeManager()
{
    fBS2HkScaleSC_CombatBehaviorTreeManager = 1.0f / fHk2BSScaleSC_CombatBehaviorTreeManager;
}

// @f4 0x142abc2f0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorTreeManager {
extern float DEG_15_CombatBehaviorTreeManager;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorTreeManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorTreeManager()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorTreeManager = DEG_15_CombatBehaviorTreeManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorTreeManager

// @f4 0x142abc310  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorTreeManager {
extern float DEG_1_CombatBehaviorTreeManager;
extern float fSmallAngleS_CombatBehaviorTreeManager;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorTreeManager()
{
    fSmallAngleS_CombatBehaviorTreeManager = DEG_1_CombatBehaviorTreeManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorTreeManager

// @f4 0x142abc330  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorTreeManager {
extern float DEG_1_CombatBehaviorTreeManager;
extern float fSmallAngleSpeedS_CombatBehaviorTreeManager;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorTreeManager()
{
    fSmallAngleSpeedS_CombatBehaviorTreeManager = DEG_1_CombatBehaviorTreeManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorTreeManager

// @f4 0x142abc350  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorTreeManager {
extern float fBS2HkScaleSC_CombatBehaviorTreeManager;
extern float vBS2HkScaleSC_CombatBehaviorTreeManager;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorTreeManager;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorTreeManager;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorTreeManager()
{
	vBS2HkScaleSC_CombatBehaviorTreeManager = fBS2HkScaleSC_CombatBehaviorTreeManager;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorTreeManager = fBS2HkScaleSC_CombatBehaviorTreeManager;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorTreeManager = fBS2HkScaleSC_CombatBehaviorTreeManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorTreeManager

// @f4 0x142abc380  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorTreeManager {
extern float fHk2BSScaleSC_CombatBehaviorTreeManager;
extern float vHk2BSScaleSC_CombatBehaviorTreeManager;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorTreeManager;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorTreeManager;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorTreeManager()
{
	vHk2BSScaleSC_CombatBehaviorTreeManager = fHk2BSScaleSC_CombatBehaviorTreeManager;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorTreeManager = fHk2BSScaleSC_CombatBehaviorTreeManager;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorTreeManager = fHk2BSScaleSC_CombatBehaviorTreeManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorTreeManager

// @f4 0x142beb630
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142beb690
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeManager

// @f4 0x142beb6a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeManager()
{
}

// @f4 0x142beb6b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeManager

// @f4 0x142beb6c0
namespace ns_atexit_CombatTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_CombatTree() { CombatBehaviorTree_dtor(&CombatTree); }
}   // namespace ns_atexit_CombatTree

// @f4 0x142beb6d0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParallel
