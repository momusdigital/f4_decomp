// Functions of shared/animation/BGSAnimationSubGraphDataSingleton in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/Container.h"
#include "shared/CountedList.h"
#include "shared/Cursor.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/SearchValue.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/SortedRange.h"
#include "shared/SubgraphIdentifier.h"
#include "IKeywordFormBase.h"
#include "shared/ArrayEqualFunctor.h"
#include "fields/RaceSubGraphData.h"
#include "types/SubGraphData.h"
#include "types/BGSKeyword.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x1400301a0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:108
namespace ns_BGSAnimationSubGraphDataSingleton_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;
void BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_dtor(void*);
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void*);

void BGSAnimationSubGraphDataSingleton_dtor(char* self)
{
    BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_dtor(self + 0x38);
    BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(self + 0x10);
    BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton = nullptr;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_dtor

// @f4 0x140030320  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:143
namespace ns_BGSAnimationSubGraphDataSingleton_RemoveSubGraphData {
// src: PC_PDB_2019 0x140030320 (BGSAnimationSubGraphDataSingleton::RemoveSubGraphData,
// Shared/Animation/BGSAnimationSubGraphDataSingleton.cpp)
// In the animation memory context and under the data lock, finds the race's sub-graph data and removes the given
// sub-graph data that the adding race contributed.

extern __declspec(thread) uint32_t etMemContextS;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSReadWriteLock, reduced to what this function uses)
class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t uiWriterThread;   // 00
    uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed) throw();
}

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned int, unsigned int>)
struct RaceIndexMapEntry
{
    unsigned int key;           // 00
    unsigned int value;         // 04
    RaceIndexMapEntry* next;    // 08
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable>, reduced)
struct RaceIndexMap
{
    bool GetAt(unsigned int auiKey, unsigned int& arValue) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, auiKey, 0);
        RaceIndexMapEntry* found = 0;
        if (pEntries)
        {
            RaceIndexMapEntry* entry = &pEntries[hash & (uiCapacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == auiKey)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != pSentinel);
            }
        }
        bool result = found != 0;
        if (result)
            arValue = found->value;
        return result;
    }

    unsigned __int64 uiPad00;       // 00
    unsigned int uiPad08;           // 08
    unsigned int uiCapacity;        // 0C
    unsigned int uiFree;            // 10
    unsigned int uiGood;            // 14
    RaceIndexMapEntry* pSentinel;   // 18
    unsigned __int64 uiAllocPad;    // 20
    RaceIndexMapEntry* pEntries;    // 28
};


// src: PC_PDB_2019 (RaceSubGraphData, reduced)
class RaceSubGraphData
{
public:
    void RemoveData(unsigned int aAddingRaceFormID, const SubGraphData& arSubGraphData) throw();

    char unk000[0x200];
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
};

// src: PC_PDB_2019
class BGSAnimationSubGraphDataSingleton
{
public:
    void RemoveSubGraphData(unsigned int aRaceFormID, unsigned int aAddingRaceFormIDC, const SubGraphData& arSubGraphData);

    void* pSingletonPad;                                            // 00
    RaceIndexMap RaceToSubGraphDataIndexMap;                        // 08
    BSTArray<RaceSubGraphData, BSTArrayHeapAllocator> RaceSubGraphDataA;   // 38
    BSReadWriteLock DataLock;                                       // 50
};

void BGSAnimationSubGraphDataSingleton::RemoveSubGraphData(unsigned int aRaceFormID, unsigned int aAddingRaceFormIDC,
    const SubGraphData& arSubGraphData)
{
    MemoryContextScope scope(0x73);
    BSAutoWriteLock locker(&DataLock);
    unsigned int uiIndex;
    if (RaceToSubGraphDataIndexMap.GetAt(aRaceFormID, uiIndex) && uiIndex < RaceSubGraphDataA.size)
        RaceSubGraphDataA[uiIndex].RemoveData(aAddingRaceFormIDC, arSubGraphData);
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_RemoveSubGraphData

// @f4 0x140030760  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:214
namespace ns_BGSAnimationSubGraphDataSingleton_InitializeSubGraphData {
void RaceSubGraphData_InitializeData(void* item);

struct BGSAnimationSubGraphDataSingleton
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t RaceToSubGraphDataIndexMap_pTerminator;
    uint64_t unk28;
    uint64_t RaceToSubGraphDataIndexMap_pTable;
    uint8_t* RaceSubGraphDataA_pBuffer;
    uint32_t RaceSubGraphDataA_iAllocSize;
    uint32_t unk44;
    uint32_t RaceSubGraphDataA_iSize;
    void InitializeSubGraphData();
};

void BGSAnimationSubGraphDataSingleton::InitializeSubGraphData()
{
    uint8_t* end = 0;
    uint8_t* begin = end;
    if (RaceSubGraphDataA_iSize != 0)
    {
        begin = RaceSubGraphDataA_pBuffer;
        end = begin + ((uint64_t)RaceSubGraphDataA_iSize << 9);
    }
    for (uint8_t* block = begin; block != end; block += 0x200)
        RaceSubGraphData_InitializeData(block);
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_InitializeSubGraphData

// @f4 0x1400308d0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:252
namespace ns_BGSAnimationSubGraphDataSingleton_HasSubgraphData_IKeywordFormBase {
// addr: 0x1400308d0
// src: public symbol PC_PDB_2019 0x1400308d0
// BGSAnimationSubGraphDataSingleton::HasSubgraphData(auiRaceFormID, areRole, arRefr, arTargetA, abFirst)

class BSReadWriteLock;
class LocalRaceSubGraphData;

template <class T>
class BSScrapArray;

// BSReadWriteLock::LockForRead, UnlockRead, BSCRC32::GenerateCRC, RaceSubGraphData::HasSubGraphData
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self) throw();
extern void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t value, uint32_t seed) throw();
extern bool RaceSubGraphData_HasSubGraphData(const LocalRaceSubGraphData* self, const uint32_t& areRole,
    const IKeywordFormBase& arRefr,
    const BSScrapArray<const IKeywordFormBase*>& arTargetA, bool abFirst) throw();

class BSReadWriteLock {
public:
    void LockForRead() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() { BSReadWriteLock_UnlockRead(this); }

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class LocalRaceSubGraphData {
public:
    bool HasSubGraphData(const uint32_t& areRole, const IKeywordFormBase& arRefr,
        const BSScrapArray<const IKeywordFormBase*>& arTargetA, bool abFirst) const
    {
        return RaceSubGraphData_HasSubGraphData(this, areRole, arRefr, arTargetA, abFirst);
    }

    char m_data[0x200];
};

struct BSTScatterTableEntry {
    uint32_t key;
    uint32_t value;
    BSTScatterTableEntry* next;
};

struct BSTHashMap {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t unk10;
    uint32_t unk14;
    BSTScatterTableEntry* sentinel;
    uint32_t unk20;
    uint32_t unk24;
    BSTScatterTableEntry* entries;

    BSTScatterTableEntry* Find(const uint32_t& key) const {
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, key, 0);
        BSTScatterTableEntry* table = entries;
        BSTScatterTableEntry* result = nullptr;
        if (table) {
            BSTScatterTableEntry* entry = &table[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    bool GetAt(const uint32_t& key, uint32_t& out) const {
        BSTScatterTableEntry* entry = Find(key);
        bool found = entry != nullptr;
        if (found) {
            out = entry->value;
        }
        return found;
    }
};

template <class T>
struct LocalBSTArray {
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t count;
    uint32_t pad14;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() { if (lock) lock->UnlockRead(); }
    BSReadWriteLock* lock;
};

class BGSAnimationSubGraphDataSingleton {
public:
    bool BGSAnimationSubGraphDataSingleton_HasSubgraphData_IKeywordFormBase(uint32_t auiRaceFormID, const uint32_t& areRole, const IKeywordFormBase& arRefr,
        const BSScrapArray<const IKeywordFormBase*>& arTargetA, bool abFirst);

private:
    void* m_vtbl;
    BSTHashMap RaceToSubGraphDataIndexMap;
    LocalBSTArray<LocalRaceSubGraphData> RaceSubGraphDataA;
    BSReadWriteLock DataLock;
};

bool BGSAnimationSubGraphDataSingleton::BGSAnimationSubGraphDataSingleton_HasSubgraphData_IKeywordFormBase(uint32_t auiRaceFormID, const uint32_t& areRole,
    const IKeywordFormBase& arRefr,
    const BSScrapArray<const IKeywordFormBase*>& arTargetA, bool abFirst)
{
    bool result = false;
    BSAutoReadLock guard(&DataLock);
    uint32_t index;
    if (RaceToSubGraphDataIndexMap.GetAt(auiRaceFormID, index)) {
        if (index < RaceSubGraphDataA.count) {
            result = RaceSubGraphDataA.data[index].HasSubGraphData(areRole, arRefr, arTargetA, abFirst);
        }
    }
    return result;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_HasSubgraphData_IKeywordFormBase

// @f4 0x140030ab0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:295
namespace ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphData_BSTObjectArena {
struct Registration;
struct LookupContext;
struct ReferenceQueue;

struct BSFixedString
{
    Registration* registration;
};

struct BSReadWriteLock
{
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

struct BGSAnimationSubGraphDataSingleton
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t RaceToSubGraphDataIndexMap_pTerminator;
    uint64_t reserved28;
    uint64_t RaceToSubGraphDataIndexMap_pTable;
    uint64_t RaceSubGraphDataA_pBuffer;
    uint64_t reserved40;
    uint64_t reserved48;
    BSReadWriteLock DataLock;
    bool RetrieveSubGraphData(uint32_t id, const LookupContext* context, BSFixedString& output, ReferenceQueue* references);
};

struct ReferenceList
{
    uint32_t capacityFlags;
    uint32_t reserved04;
    Registration** storage;
    uint32_t count;
    uint32_t reserved14;
};

struct SubGraphData
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    ReferenceList references;
    uint64_t reserved50;
    BSFixedString value;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
SubGraphData* BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(BGSAnimationSubGraphDataSingleton* table, uint32_t id, const LookupContext* context);
BSFixedString& BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString& source);
void BSTArray_AppendTo_BSFixedString_8_32(const ReferenceList* references, ReferenceQueue* output);

struct ReadGuard
{
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock& readLock)
    {
        lock = &readLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

bool BGSAnimationSubGraphDataSingleton::RetrieveSubGraphData(uint32_t auiRaceFormID, const LookupContext* arIdentifier,
                  BSFixedString& arGraphName, ReferenceQueue* arAnimationPathA)
{
    bool found = false;
    ReadGuard guard;
    guard.Enter(DataLock);
    SubGraphData* entry = BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(this, auiRaceFormID, arIdentifier);
    if (entry)
    {
        found = true;
        BSFixedString_operator_assign(&arGraphName, entry->value);
        BSTArray_AppendTo_BSFixedString_8_32(&entry->references, arAnimationPathA);
    }
    guard.Leave();
    return found;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphData_BSTObjectArena

// @f4 0x1400311f0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:426
namespace ns_BGSAnimationSubGraphDataSingleton_RemoveRaceSubGraphDataUse {
extern void RaceSubGraphData_RemoveDataForRace(void*, uint32_t);
extern void RaceSubGraphData_DecrementUseCount(void*);
    struct BGSAnimationSubGraphDataSingleton { char pad[0x38]; char* arr; char pad2[8]; uint32_t count;
    void RemoveRaceSubGraphDataUse(uint32_t idx, uint32_t arg);
};
void BGSAnimationSubGraphDataSingleton::RemoveRaceSubGraphDataUse(uint32_t auiIndex, uint32_t auiRaceFormID)
{
    char* base = (char*)this;
    if (auiIndex >= *(uint32_t*)(base + 0x48)) return;
    char* p = *(char**)(base + 0x38) + ((uint64_t)auiIndex << 9);
    RaceSubGraphData_RemoveDataForRace(p, auiRaceFormID);
    char* q = *(char**)(base + 0x38) + ((uint64_t)auiIndex << 9);
    RaceSubGraphData_DecrementUseCount(q);
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_RemoveRaceSubGraphDataUse

// @f4 0x140031240  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:440
namespace ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper {
struct BGSAnimationSubGraphDataSingleton;
struct Blob1;

void BSCRC32_GenerateCRC_2(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_2(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct BGSAnimationSubGraphDataSingleton
{
	char pad00[0x8];
	HashTable0 RaceToSubGraphDataIndexMap;
	unsigned __int64 RaceSubGraphDataA_pBuffer;
	char pad40[0x8];
	unsigned int RaceSubGraphDataA_iSize;
};
#pragma pack(pop)

#ifdef __clang__
// Preserve the pointer in RAX across the lookup while keeping the manifest symbol.
struct SubGraphData;
typedef const SubGraphData* LookupResult;
LookupResult BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(BGSAnimationSubGraphDataSingleton*, unsigned int, unsigned __int64)
    __asm__("?BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper@ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper@@YAIPEAUBGSAnimationSubGraphDataSingleton@1@I_K@Z");
LookupResult RaceSubGraphData_RetrieveDataFromIdentifier(Blob1*, unsigned __int64)
    __asm__("?RaceSubGraphData_RetrieveDataFromIdentifier@ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper@@YAIPEAUBlob1@1@_K@Z");
#else
typedef unsigned int LookupResult;
LookupResult RaceSubGraphData_RetrieveDataFromIdentifier(Blob1*, unsigned __int64);
#endif

LookupResult BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(BGSAnimationSubGraphDataSingleton* apThis, unsigned int auiRaceFormID, unsigned __int64 arIdentifier)
{
	unsigned int hv0;
	bool r0 = Get(apThis->RaceToSubGraphDataIndexMap, (unsigned int)auiRaceFormID, hv0);
	if (r0)
	{
	if (hv0 < apThis->RaceSubGraphDataA_iSize)
	{
	return RaceSubGraphData_RetrieveDataFromIdentifier((Blob1*)(apThis->RaceSubGraphDataA_pBuffer + ((unsigned __int64)(hv0) << 9)), arIdentifier);
	}
	}
	return 0;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper

// @f4 0x140031300  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:849
namespace ns_SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_2 {
// The 8-byte identifier of a subgraph record.
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void* identifier);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSFixedString_ctor(void* text);

// The header of a small array whose first element-sized slots live inside it.  src: reasoned
struct SmallArrayHeader {
    uint32_t capacityAndFlags;
    union {
        uint8_t inlineBytes[8];
        void* external;
    } buffer;
    BSTArrayBase base;
};

// One subgraph record: an identifier, three inline small arrays, a role, a graph
// name and the ordering fields.  src: reasoned
struct SubGraphData {
    uint64_t identifier;
    SmallArrayHeader actorKeywords;
    SmallArrayHeader targetKeywords;
    SmallArrayHeader animationPaths;
    uint32_t role;
    void* graphName;
    uint32_t rank;
    uint32_t order;
    uint16_t raceIndex;
    bool first;
};

// Builds an empty subgraph record.
SubGraphData* SubGraphData_ctor_BGSAnimationSubGraphDataSingleton(SubGraphData* record)
{
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&record->identifier);

    record->actorKeywords.capacityAndFlags = 0x80000000u;
    BSTArrayBase_ctor(&record->actorKeywords.base);

    record->targetKeywords.capacityAndFlags = 0x80000000u;
    BSTArrayBase_ctor(&record->targetKeywords.base);

    record->animationPaths.capacityAndFlags = 0x80000000u;
    BSTArrayBase_ctor(&record->animationPaths.base);

    // 5 is the "no role" value of the role enumeration.
    record->role = 5;
    BSFixedString_ctor(&record->graphName);

    record->rank = 0;
    record->order = 0;
    record->raceIndex = 0xffff;
    record->first = false;
    return record;
}
}   // namespace ns_SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_2

// @f4 0x140031370  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:865
namespace ns_SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_3 {
void BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BGSAnimationSubGraphDataSingleton(void* dst, const void* src);
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton(void* dst, const void* src);
void BSFixedString_ctor_2(void* dst, const void* src);

struct SubObjA {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    SubObjA& operator=(const SubObjA& rhs) {
        BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BGSAnimationSubGraphDataSingleton(this, &rhs);
        return *this;
    }
};

struct SubObjB {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    SubObjB& operator=(const SubObjB& rhs) {
        BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton(this, &rhs);
        return *this;
    }
};

struct BSFixedString {  // src: reasoned
    uint64_t unk00;

    BSFixedString& operator=(const BSFixedString& rhs) {
        BSFixedString_ctor_2(this, &rhs);
        return *this;
    }
};

struct SubGraphData {  // src: reasoned
    uint64_t unk00;
    SubObjA sub08;
    SubObjA sub20;
    SubObjB sub38;
    uint32_t unk50;
    BSFixedString sub58;
    uint32_t unk60;
    uint32_t unk64;
    uint16_t unk68;
    uint8_t unk6a;

    SubGraphData& SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_2(const SubGraphData& rhs);  // src: reasoned
};

SubGraphData& SubGraphData::SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_2(const SubGraphData& arCopy) {
    unk00 = arCopy.unk00;
    sub08 = arCopy.sub08;
    sub20 = arCopy.sub20;
    sub38 = arCopy.sub38;
    unk50 = arCopy.unk50;
    sub58 = arCopy.sub58;
    unk60 = arCopy.unk60;
    unk64 = arCopy.unk64;
    unk68 = arCopy.unk68;
    unk6a = arCopy.unk6a;
    return *this;
}
}   // namespace ns_SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_3

// @f4 0x1400313f0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:906
namespace ns_SubGraphData_ctor_BGSAnimationSubGraphDataSingleton {
struct SubgraphIdentifier
{
    uint64_t val;
    SubgraphIdentifier();
};

struct BSTSmallArrayKW
{
    uint8_t data[0x18];
    BSTSmallArrayKW(const void*);
};

struct BSTSmallArrayFS
{
    uint8_t data[0x18];
    BSTSmallArrayFS(const void*);
};

struct BSFixedString
{
    void* data;
    BSFixedString(const void*);
    const char* QString() const;
};

struct Object2
{
    int m0;
};

int CalculateKeywordArrayRank(void*);
void* BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BSScrapArrayAllocator(void*, const void*);
void* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArenaScrapAlloc(void*, const void*);
void* SubgraphIdentifier_ctor_BSSubGraphDataTypes(void*);
bool BSSubBehaviorUtils_CreateID_BSTObjectArena(const char*, const void*, void*);
void* BSFixedString_ctor_2(void*, const void*);
const char* BSFixedString_QString(const void*);

inline SubgraphIdentifier::SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
inline BSTSmallArrayKW::BSTSmallArrayKW(const void* a) { BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BSScrapArrayAllocator(this, a); }
inline BSTSmallArrayFS::BSTSmallArrayFS(const void* a) { BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArenaScrapAlloc(this, a); }
inline BSFixedString::BSFixedString(const void* a) { BSFixedString_ctor_2(this, a); }
inline const char* BSFixedString::QString() const { return BSFixedString_QString(this); }

struct SubGraphData
{
    SubgraphIdentifier Identifier;
    BSTSmallArrayKW ActorKeywordA;
    BSTSmallArrayKW TargetKeywordA;
    BSTSmallArrayFS AnimationPathA;
    int eRole;
    BSFixedString GraphName;
    uint32_t uiRank;
    uint32_t uiOrder;
    uint16_t OwnedRaceIndex;
    bool bFirst;

    SubGraphData(const Object2& areRole, const void* arActorKeywordA, const void* arTargetKeywordA, const void* arGraphName, const void* arAnimationPathA);
};

SubGraphData::SubGraphData(const Object2& areRole, const void* arActorKeywordA, const void* arTargetKeywordA, const void* arGraphName, const void* arAnimationPathA)
    : Identifier()
    , ActorKeywordA(arActorKeywordA)
    , TargetKeywordA(arTargetKeywordA)
    , AnimationPathA(arAnimationPathA)
    , eRole(areRole.m0)
    , GraphName(arGraphName)
    , uiRank(0)
    , uiOrder(0)
    , bFirst(false)
{
    BSSubBehaviorUtils_CreateID_BSTObjectArena(GraphName.QString(), arAnimationPathA, &Identifier);
    uiRank = CalculateKeywordArrayRank(&ActorKeywordA);
}
}   // namespace ns_SubGraphData_ctor_BGSAnimationSubGraphDataSingleton

// @f4 0x1400314b0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:914
#pragma push_macro("LocalBGSKeyword")
#pragma push_macro("LocalBSFixedString")
#pragma push_macro("LocalBSTArray")
#pragma push_macro("LocalBSTSmallArrayHeapAllocator")
#pragma push_macro("LocalRole")
#pragma push_macro("LocalSubGraphData")
#pragma push_macro("LocalSubgraphIdentifier")
namespace ns_SubGraphData_operator_assign {
// addr: 0x1400314b0
// src: public symbols, PC_PDB_2019 0x1400314b0 (SubGraphData::operator=)

#define LocalBGSKeyword BGSKeyword
#define LocalBSFixedString BSFixedString
#define LocalBSTSmallArrayHeapAllocator BSTSmallArrayHeapAllocator
#define LocalBSTArray BSTArray
#define LocalSubgraphIdentifier SubgraphIdentifier
#define LocalSubGraphData SubGraphData
#define LocalRole Role

class LocalBGSKeyword;

class LocalBSFixedString {
public:
    LocalBSFixedString& operator=(const LocalBSFixedString& arOther);
    ~LocalBSFixedString();

    void* m_pData;
};

// Inline storage for a small array: N bytes of element storage, or a heap block.
template <uint32_t N>
class LocalBSTSmallArrayHeapAllocator {
public:
    uint32_t m_uiCapacity;   // bit 31 set: the elements live in m_inline
    uint32_t m_uiUnused;
    union {
        void* m_pHeap;
        uint8_t m_inline[N];
    };
};

template <class T, class Allocator>
class LocalBSTArray : public Allocator {
public:
    uint32_t m_uiSize;

    T* data /* array pointer */ () {
        return (this->m_uiCapacity >> 31) ? reinterpret_cast<T*>(this->m_inline) : reinterpret_cast<T*>(this->m_pHeap);
    }

    void clear /* remove elements */ () {
        if (data()) {
            T* pData = data();
            for (uint32_t i = m_uiSize; i; --i) {
                pData->~T();
                ++pData;
            }
            m_uiSize = 0;
        }
    }

    LocalBSTArray& operator=(const LocalBSTArray& arOther) {
        clear();
        arOther.AppendTo(*this);
        return *this;
    }

    template <class U, class V>
    bool AppendTo(LocalBSTArray<U, V>& arDest) const;
};

struct LocalSubgraphIdentifier {
    uint32_t m_uiCRC;
    uint32_t m_uiIndex;
};

struct LocalSubGraphData {
    enum LocalRole {
        kRole_None
    };

    LocalSubgraphIdentifier Identifier;                                                 // 0x00
    LocalBSTArray<LocalBGSKeyword const*, LocalBSTSmallArrayHeapAllocator<8> > ActorKeywordA;    // 0x08
    LocalBSTArray<LocalBGSKeyword const*, LocalBSTSmallArrayHeapAllocator<8> > TargetKeywordA;   // 0x20
    LocalBSTArray<LocalBSFixedString, LocalBSTSmallArrayHeapAllocator<8> > AnimationPathA;       // 0x38
    LocalRole eRole;                                                                   // 0x50
    uint32_t m_uiUnused54;                                                                  // 0x54
    LocalBSFixedString GraphName;                                                      // 0x58
    uint32_t uiRank;                                                                          // 0x60
    uint32_t uiOrder;                                                                         // 0x64
    uint16_t OwnedRaceIndex;                                                                  // 0x68
    bool bFirst;                                                                              // 0x6a

    LocalSubGraphData& SubGraphData_operator_assign(const LocalSubGraphData& arCopyData);
};

static void clearStrings /* string array cleanup */ (LocalBSTArray<LocalBSFixedString, LocalBSTSmallArrayHeapAllocator<8> >& a) {
    if (a.data()) {
        uint32_t n = a.m_uiSize;
        LocalBSFixedString* pData = a.data();
        for (uint32_t i = 0; i < n; ++i) {
            pData[i].~LocalBSFixedString();
        }
        a.m_uiSize = 0;
    }
}

LocalSubGraphData& LocalSubGraphData::SubGraphData_operator_assign(const LocalSubGraphData& arCopyData)
{
    Identifier = arCopyData.Identifier;

    ActorKeywordA.clear();
    arCopyData.ActorKeywordA.AppendTo(ActorKeywordA);

    TargetKeywordA.clear();
    arCopyData.TargetKeywordA.AppendTo(TargetKeywordA);

    clearStrings(AnimationPathA);
    arCopyData.AnimationPathA.AppendTo(AnimationPathA);

    eRole = arCopyData.eRole;
    GraphName = arCopyData.GraphName;
    uiRank = arCopyData.uiRank;
    uiOrder = arCopyData.uiOrder;
    bFirst = arCopyData.bFirst;
    return *this;
}
}   // namespace ns_SubGraphData_operator_assign
#pragma pop_macro("LocalBGSKeyword")
#pragma pop_macro("LocalBSFixedString")
#pragma pop_macro("LocalBSTArray")
#pragma pop_macro("LocalBSTSmallArrayHeapAllocator")
#pragma pop_macro("LocalRole")
#pragma pop_macro("LocalSubGraphData")
#pragma pop_macro("LocalSubgraphIdentifier")

// @f4 0x1400315d0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:460
namespace ns_SubGraphDataUtils_GetAllKeywordsMatch_BGSAnimationSubGraphDataSingleton {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void* owner;
};

struct InlinePointerArray {
    uint32_t flags;
    union {
        void* inlineItem;
        void** heapItems;
    };
    uint32_t size;
};

bool FUN_00000000(const void* arBaseKeywordA, const InlinePointerArray* arKeywordToMatchA)
{
    const BSTArrayHeapAllocator* allocator =
        static_cast<const BSTArrayHeapAllocator*>(
            static_cast<const void*>(static_cast<const char*>(arBaseKeywordA) + sizeof(void*)));
    const BSTArrayBase* base = reinterpret_cast<const BSTArrayBase*>(allocator + 1);
    const uint32_t otherSize = arKeywordToMatchA->size;
    const uint32_t size = base->size;
    bool found = size >= otherSize;

    for (uint32_t i = 0; i < otherSize; ++i) {
        if (!found)
            break;

        void* const* items = (arKeywordToMatchA->flags & 0x80000000u)
            ? &arKeywordToMatchA->inlineItem
            : arKeywordToMatchA->heapItems;
        uint32_t index = UINT32_MAX;
        for (uint32_t j = 0; j < size && index == UINT32_MAX; ++j) {
            if (static_cast<void* const*>(allocator->data)[j] == items[i])
                index = j;
        }

        found = index != UINT32_MAX;
    }

    return found;
}
}   // namespace ns_SubGraphDataUtils_GetAllKeywordsMatch_BGSAnimationSubGraphDataSingleton

// @f4 0x140031680  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:473
struct MatchCandidate {
    virtual void Slot0() = 0;
    virtual bool Matches(const void* item, uint32_t flags) = 0;
};

struct MatchCollection {
    void* vtable;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
};

struct MatchInput {
    uint32_t flags;
    union {
        const void* inlineItems[1];
        const void* const* heapItems;
    };
    uint32_t size;
};

bool FUN_0(const MatchCollection* self, const MatchInput* input)
{
    bool matched = true;
    for (uint32_t i = 0; i < input->size && matched; ++i) {
        const void* const* items = (input->flags & 0x80000000u)
            ? input->inlineItems
            : input->heapItems;
        const void* item = items[i];

        matched = false;
        for (uint32_t j = 0; j < self->entries.size && !matched && item; ++j) {
            MatchCandidate* candidate =
                static_cast<MatchCandidate* const*>(self->allocator.data)[j];
            matched = candidate && candidate->Matches(item, 0);
        }
    }
    return matched;
}

// @f4 0x140031750  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:492
namespace ns_RaceSubGraphData_ctor {

// src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        uint8_t local[N];
    };

    // src: reasoned
    uint32_t* GetData() {
        return (capacity & 0x80000000)
            ? reinterpret_cast<uint32_t*>(local)
            : static_cast<uint32_t*>(heap);
    }
};


// src: reasoned
struct ArrayAlloc16 {
    void* data;
    uint32_t capacity;
    uint32_t unk0C;
};

// src: reasoned
extern ArrayAlloc16* BSTArrayHeapAllocator_ctor(ArrayAlloc16* self);
// src: reasoned
extern BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* self);
// src: reasoned
extern uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base,
                              BSTArrayBase::IAllocatorFunctor* functor,
                              uint32_t capacity,
                              uint32_t elemSize);

// src: reasoned
struct SubArrayPair {
    ArrayAlloc16 alloc;
    BSTArrayBase base;

    // src: reasoned
    void Init() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

// src: reasoned
struct SubGraphDataArray {
    SubArrayPair primary;
    SubArrayPair secondary;

    // src: reasoned
    void Init() {
        primary.Init();
        secondary.Init();
    }
};

// src: reasoned
struct SmallUint32Array {
    BSTSmallArrayHeapAllocator<8> alloc;
    BSTArrayBase base;

    // src: reasoned
    void Init() {
        alloc.capacity = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    // src: reasoned
    void PushBack(uint32_t value) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > functor(&alloc);
        uint32_t idx = BSTArrayBase_AddUninitialized(
            &base, &functor, alloc.capacity & 0x7FFFFFFF, sizeof(uint32_t));
        if (idx != static_cast<uint32_t>(-1)) {
            uint32_t* slot = &alloc.GetData()[idx];
            if (slot) {
                *slot = value;
            }
        }
    }
};

// src: reasoned
class RaceSubGraphData {
public:
    SubGraphDataArray slots[10];
    SmallUint32Array ids;
    bool ucUseCount;

    // src: reasoned
    RaceSubGraphData* RaceSubGraphData_ctor(uint32_t initialId);
};

// src: reasoned
RaceSubGraphData* RaceSubGraphData::RaceSubGraphData_ctor(uint32_t aOwnedRace) {
    SubGraphDataArray* slot = slots;
    for (int32_t remaining = 9; remaining >= 0; --remaining, ++slot) {
        slot->Init();
    }
    ids.Init();
    ucUseCount = false;
    ids.PushBack(aOwnedRace);
    return this;
}
}   // namespace ns_RaceSubGraphData_ctor

// @f4 0x140031900  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:509
namespace ns_RaceSubGraphData_AddData {
extern void TESForm_SetInGameFormFlags(TESForm* self, unsigned short ausFlags, bool abBool);

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    struct Iterator {
        const T* ptr;
        explicit Iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const Iterator& rhs) const { return ptr != rhs.ptr; }
    };
    bool empty() const { return size == 0; }
    Iterator begin() const { return Iterator(empty() ? 0 : static_cast<const T*>(data)); }
    Iterator end() const { return Iterator(empty() ? 0 : static_cast<const T*>(data) + size); }
};

typedef BSScrapArray<const BGSKeyword*> KeywordScrapArray;
typedef BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> > SmallKeywordArray;
template<class T, class Alloc, int N> class BSTObjectArena;
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> AnimationPaths;

namespace BGSAnimationSubGraphDataSingleton {
    enum Role { ROLE_2 = 2 };
}
using BGSAnimationSubGraphDataSingleton::Role;

struct SubGraphData {
    uint64_t Identifier;
    SmallKeywordArray ActorKeywordA;
    SmallKeywordArray TargetKeywordA;
    BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> > AnimationPathA;
    Role eRole;
    BSFixedString GraphName;
    unsigned int uiRank;
    unsigned int uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;
};

struct SubGraphDataArray : BSTArray<SubGraphData, BSTArrayHeapAllocator> {
    SubGraphData* buffer() { return static_cast<SubGraphData*>(data); }
    SubGraphData& operator[](unsigned int index) { return buffer()[index]; }
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;
};

template<class T, class A, class B>
bool CompareArraysIgnoreOrder(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray);

extern unsigned int BSTArray_Add_SubGraphData(BSTArray<SubGraphData, BSTArrayHeapAllocator>* self, const Role& role,
    const KeywordScrapArray& actor, const KeywordScrapArray& target, const BSFixedString& graph, const AnimationPaths& paths);

class RaceSubGraphData {
public:
    bool AddData(unsigned int aAddingRaceFormIDC, const Role& areRole,
        const KeywordScrapArray& arActorKeywordA, const KeywordScrapArray& arTargetKeywordA,
        bool abFirst, const BSFixedString& arGraphName, const AnimationPaths& arAnimationPathA);
    unsigned short GetOrCreateAddingRaceIndex(unsigned int aAddingRaceIDC);
    SubGraphDataArray SubGraphDataArrayA[10];
};

// src: PC_PDB_2019 0x140031900
bool RaceSubGraphData::AddData(unsigned int aAddingRaceFormIDC, const Role& areRole,
    const KeywordScrapArray& arActorKeywordA, const KeywordScrapArray& arTargetKeywordA,
    bool abFirst, const BSFixedString& arGraphName, const AnimationPaths& arAnimationPathA)
{
    bool bAdd = true;
    if (areRole == BGSAnimationSubGraphDataSingleton::ROLE_2 && arTargetKeywordA.empty()) {
        bAdd = false;
    }
    SubGraphDataArray& rArray = SubGraphDataArrayA[(areRole * 2) | static_cast<unsigned int>(abFirst)];
    unsigned int i = 0;
    if (bAdd) {
        const unsigned int uiCount = rArray.size;
        for (; bAdd && i < uiCount; ++i) {
            SubGraphData* data = rArray.buffer();
            if (CompareArraysIgnoreOrder(arActorKeywordA, data[i].ActorKeywordA) &&
                CompareArraysIgnoreOrder(arTargetKeywordA, data[i].TargetKeywordA)) {
                bAdd = false;
            }
        }
        if (bAdd) {
            unsigned int uiIndex = BSTArray_Add_SubGraphData(&rArray, areRole, arActorKeywordA, arTargetKeywordA, arGraphName, arAnimationPathA);
            rArray[uiIndex].uiOrder = uiIndex;
            rArray[uiIndex].OwnedRaceIndex = GetOrCreateAddingRaceIndex(aAddingRaceFormIDC);
            rArray[uiIndex].bFirst = abFirst;
            for (const BGSKeyword* keyword : arActorKeywordA) {
                TESForm_SetInGameFormFlags(const_cast<BGSKeyword*>(keyword), 1, true);
            }
        }
    }
    return bAdd;
}
}   // namespace ns_RaceSubGraphData_AddData

// @f4 0x140031a80  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:549
namespace ns_RaceSubGraphData_RemoveData {
template <size_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetBuffer() const
    {
        return uiUsingInternalBuffer ? Data.cBuffer : Data.pHeap;
    }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(this->GetBuffer())[auiIndex];
    }
};

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }

    // Removes one item at auiIndex; auiSize is the array's element count
    void Remove(uint32_t auiIndex, uint32_t auiSize)
    {
        const uint32_t uiRemaining = auiSize - auiIndex - 1;
        const uint32_t uiMoveCount = uiRemaining < 1u ? uiRemaining : 1u;
        DestructItems(auiIndex, 1);
        MoveItems(data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        --size;
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount);
};

template <class T, size_t Count>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Count> > {};


template <class T, class F, class Allocator1, class Allocator2>
bool CompareArraysIgnoreOrder(const BSTArray<T, Allocator1>& arFirst,
                              const BSTArray<T, Allocator2>& arSecond, const F& arEqual);


class BGSAnimationSubGraphDataSingleton {
public:
    enum Role : uint32_t;
};

struct SubGraphData {
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA;
    BSTSmallArray<const BGSKeyword*, 1> TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    BGSAnimationSubGraphDataSingleton::Role eRole;
    BSFixedString GraphName;
    uint32_t uiRank;
    uint32_t uiOrder;
    uint16_t OwnedRaceIndex;
    bool bFirst;
};

struct SubGraphDataArray : BSTArray<SubGraphData, BSTArrayHeapAllocator> {
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;
};

class RaceSubGraphData {
public:
    void RemoveData(uint32_t aAddingRaceFormIDC, const SubGraphData& arData);

private:
    SubGraphDataArray SubGraphDataArrayA[10];
    BSTSmallArray<uint32_t, 2> OwnedRaceA;
    uint8_t ucUseCount;
};

// src: PC_PDB_2019 0x140031a80
void RaceSubGraphData::RemoveData(uint32_t aAddingRaceFormIDC, const SubGraphData& arData)
{
    const uint32_t uiInvalid = uint32_t(-1);
    SubGraphDataArray& rArray = SubGraphDataArrayA[uint32_t(arData.eRole) * 2 | uint32_t(arData.bFirst)];
    uint32_t uiEntry = 0;
    uint32_t uiRaceIndex = uiInvalid;
    const uint32_t uiRaceCount = OwnedRaceA.size;
    for (uint32_t i = 0; i < uiRaceCount; ++i) {
        if (uiRaceIndex != uiInvalid)
            break;
        if (OwnedRaceA[i] == aAddingRaceFormIDC)
            uiRaceIndex = i;
    }
    uint32_t uiDataIndex = uiInvalid;
    if (uiRaceIndex < OwnedRaceA.size) {
        const uint32_t uiDataCount = rArray.size;
        const ArrayEqualFunctor<const BGSKeyword*, const BGSKeyword*> Equal;
        // Q14: the loop condition goes through a lambda: written in the for statement itself it compiles to another loop
        auto Searching = [&]() -> bool { return uiEntry < uiDataCount && uiDataIndex == uiInvalid; };
        for (; Searching(); ++uiEntry) {
            const SubGraphData& rEntry = rArray[uiEntry];
            // Q14: the entry is indexed again in the first two tests instead of going through rEntry: that is the code the original has
            if (rArray[uiEntry].OwnedRaceIndex == uiRaceIndex &&
                CompareArraysIgnoreOrder(arData.ActorKeywordA, rArray[uiEntry].ActorKeywordA, Equal) &&
                CompareArraysIgnoreOrder(arData.TargetKeywordA, rEntry.TargetKeywordA, Equal)) {
                uiDataIndex = uiEntry;
            }
        }
        if (uiDataIndex != uiInvalid)
            rArray.Remove(uiDataIndex, uiDataCount);
    }
}
}   // namespace ns_RaceSubGraphData_RemoveData

// @f4 0x140031bd0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:572
namespace ns_RaceSubGraphData_RemoveDataForRace {
// src: PC_PDB_2019 0x140031bd0
template <class T, unsigned int InlineCount>
class BSTSmallArray
{
public:
    T* GetData()
    {
        return usesInlineStorage ? storage.inlineData : storage.heapData;
    }

    unsigned int Find(const T& value)
    {
        unsigned int result = static_cast<unsigned int>(-1);
        for (unsigned int index = 0; index < size && result == static_cast<unsigned int>(-1); ++index)
        {
            if ((usesInlineStorage ? storage.inlineData : storage.heapData)[index] == value)
                result = index;
        }
        return result;
    }

    unsigned int capacity : 31;
    unsigned int usesInlineStorage : 1;
    union
    {
        T inlineData[InlineCount];
        T* heapData;
    } storage;
    unsigned int size;
};

// src: PC_PDB_2019 0x140031bd0
struct SubGraphData
{
    uint64_t identifier;
    BSTSmallArray<const void*, 1> actorKeywords;
    BSTSmallArray<const void*, 1> targetKeywords;
    BSTSmallArray<const char*, 1> animationPaths;
    unsigned int role;
    const char* graphName;
    unsigned int rank;
    unsigned int order;
    uint16_t ownedRaceIndex;
    bool first;
};

// src: PC_PDB_2019 0x140031bd0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: reasoned name for the array's element iterator
    class Iterator
    {
    public:
        Iterator(T* item) : item(item) {}
        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return item != other.item; }
        T* operator->() const { return item; }
        Iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    T* GetData() { return static_cast<T*>(this->data); }

    void RemoveFast(Iterator& item)
    {
        unsigned int index = static_cast<unsigned int>(item.item - GetData());
        unsigned int remaining = this->size - index - 1;
        unsigned int moved = remaining < 1 ? remaining : 1;
        DestructItems(index, 1);
        this->MoveItems(GetData(), index, this->size - moved, moved, sizeof(T));
        --this->size;
        item.item = !this->size ? nullptr : GetData() + index;
    }

private:
    // src: PC_PDB_2019 0x140035ce0
    void DestructItems(unsigned int index, unsigned int count);
};

// src: PC_PDB_2019 0x140031bd0
class SubGraphDataArray : public BSTArray<SubGraphData, BSTArrayHeapAllocator>
{
    BSTArray<unsigned int, BSTArrayHeapAllocator> orderedIndices; // src: reasoned name for secondary storage
};

// src: PC_PDB_2019 0x140031bd0
class RaceSubGraphData
{
public:
    void RemoveDataForRace(unsigned int aAddingRaceFormToRemoveIDC);

private:
    SubGraphDataArray SubGraphDataArrayA[10];
    BSTSmallArray<unsigned int, 2> OwnedRaceA;
    unsigned char ucUseCount;
};

// src: PC_PDB_2019 0x140031bd0
void RaceSubGraphData::RemoveDataForRace(unsigned int aAddingRaceFormToRemoveIDC)
{
    unsigned int raceIndex = OwnedRaceA.Find(aAddingRaceFormToRemoveIDC);
    if (raceIndex == static_cast<unsigned int>(-1))
        return;

    for (SubGraphDataArray* array = SubGraphDataArrayA; array != SubGraphDataArrayA + 10; ++array)
    {
        typedef BSTArray<SubGraphData, BSTArrayHeapAllocator>::Iterator Iterator;
        struct EndIterator
        {
            EndIterator(SubGraphDataArray* array, unsigned int count) : array(array), count(count) {}
            ~EndIterator() {}

            SubGraphData* GetPointer() const { return !count ? nullptr : array->GetData() + count; }

            SubGraphDataArray* array;
            unsigned int count;
        };
        Iterator item(!array->size ? nullptr : array->GetData());
        for (;;)
        {
            unsigned int size = array->size;
            const bool hasItem = item.item != (&item ? EndIterator(array, size).GetPointer() : nullptr);
            if (!hasItem)
                break;
            if (item->ownedRaceIndex == raceIndex)
                array->RemoveFast(item);
            else
                ++item;
        }
    }
}
}   // namespace ns_RaceSubGraphData_RemoveDataForRace

// @f4 0x1400324d0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:776
namespace ns_RaceSubGraphData_RetrieveDataFromIdentifier {
// src: PC_PDB_2019 0x1400324d0

namespace BSContainer {
enum ForEachResult { Stop = 0, Continue = 1 };
}

struct SubGraphData {
    SubgraphIdentifier Identifier;
    char pad08[0x68];
};

struct SubGraphDataArray {
    SubGraphData* pData;
    unsigned __int64 uiCapacity;
    unsigned int uiSize;
    char pad14[0x1c];

    template <class F>
    BSContainer::ForEachResult ForEach(const F& f) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::Continue; ++i) {
            eResult = f(pData[i]);
        }
        return eResult;
    }
};

struct FindByIdentifier {
    FindByIdentifier(const SubgraphIdentifier& arIdentifier, const SubGraphData*& arpResult)
        : rIdentifier(arIdentifier), rpResult(arpResult) {}
    BSContainer::ForEachResult operator()(const SubGraphData& arData) const
    {
        rpResult = arData.Identifier.ulIdentifier == rIdentifier.ulIdentifier ? &arData : 0;
        return rpResult == 0 ? BSContainer::Continue : BSContainer::Stop;
    }
    const SubgraphIdentifier& rIdentifier;
    const SubGraphData*& rpResult;
};

class RaceSubGraphData {
public:
    const SubGraphData* RetrieveDataFromIdentifier(const SubgraphIdentifier& arIdentifier) const;

    template <class F>
    BSContainer::ForEachResult ForEachSubGraphData(const F& f) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; i < 10 && eResult == BSContainer::Continue; ++i) {
            const SubGraphDataArray& rArray = SubGraphDataArrayA[i];
            for (unsigned int j = 0; j < rArray.uiSize && eResult == BSContainer::Continue; ++j) {
                eResult = f(rArray.pData[j]);
            }
        }
        return eResult;
    }

    SubGraphDataArray SubGraphDataArrayA[10];
};

const SubGraphData* RaceSubGraphData::RetrieveDataFromIdentifier(const SubgraphIdentifier& arIdentifier) const
{
    const SubGraphData* pResult = 0;
    ForEachSubGraphData(FindByIdentifier(arIdentifier, pResult));
    return pResult;
}
}   // namespace ns_RaceSubGraphData_RetrieveDataFromIdentifier

// @f4 0x140032540  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:814
namespace ns_RaceSubGraphData_GetOrCreateAddingRaceIndex {
// src: PC_PDB_2019 0x140032540

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return sizeFlags & 0x7fffffff; }
    void* GetData() const
    {
        return (sizeFlags & 0x80000000) ? const_cast<BSTSmallArrayHeapAllocator*>(this)->inlineData : heapData;
    }

    uint32_t sizeFlags;  // 0x00
    uint32_t unk04;      // 0x04
    union
    {
        uint8_t inlineData[N];  // 0x08
        void* heapData;         // 0x08
    };
};

template <class T, class Allocator>
class BSTArray
{
public:
    uint32_t FindIndex(T const& arValue) const
    {
        uint32_t index = uint32_t(-1);
        for (uint32_t i = 0; i < base.size && index == uint32_t(-1); ++i)
        {
            if (static_cast<T const*>(allocator.GetData())[i] == arValue)
                index = i;
        }
        return index;
    }

    uint32_t AppendValue(T const& arValue)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
                *pEntry = arValue;
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

class RaceSubGraphData
{
public:
    unsigned short GetOrCreateAddingRaceIndex(unsigned int aAddingRaceIDC);

    uint8_t SubGraphDataArrayA[480];                                              // 0x000
    BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8> > OwnedRaceA;            // 0x1e0
    uint8_t ucUseCount;                                                           // 0x1f8
};

unsigned short RaceSubGraphData::GetOrCreateAddingRaceIndex(unsigned int aAddingRaceIDC)
{
    unsigned int index = OwnedRaceA.FindIndex(aAddingRaceIDC);
    if (index == uint32_t(-1))
        index = OwnedRaceA.AppendValue(aAddingRaceIDC);
    return index < 0xffff ? static_cast<unsigned short>(index) : 0xffff;
}
}   // namespace ns_RaceSubGraphData_GetOrCreateAddingRaceIndex

// @f4 0x140032600  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:829
namespace ns_RaceSubGraphData_DecrementUseCount {
extern void BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(void*, uint32_t, uint32_t);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
void RaceSubGraphData_DecrementUseCount(uint8_t* self)
{
    if (--((fields::RaceSubGraphData *)self)->ucUseCount != 0) return;
    uint8_t* end = self + 0x1e0;
    for (uint8_t* p = self; p != end; p += 0x30) {
        if (*(void**)p) {
            BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(p, 0, *(uint32_t*)(p + 0x10));
            ((BSTArrayHeapAllocator*)p)->Deallocate();
            *(uint32_t*)(p + 0x10) = 0;
        }
    }
    void* q = (*(uint32_t*)end & 0x80000000u) ? (void*)(end + 8) : *(void**)(end + 8);
    if (q) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(end);
        *(uint32_t*)(end + 0x10) = 0;
    }
}
}   // namespace ns_RaceSubGraphData_DecrementUseCount

// @f4 0x1400328a0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:874
namespace ns_CalculateKeywordArrayRank {
// BGSKeyword: the form type that carries a typed keyword (KYWD). Only the parts
// this file needs are declared; IsType resolves to the engine's own function.
class BGSKeyword
{
public:
    enum KeywordType : uint32_t
    {
        kNone,
        kComponentTechLevel,
        kAttachPoint,
        kComponentProperty,
        kInstantiationFilter,
        kModAssociation,
        kSound,
        kAnimArchetype,
        kFunctionCall,
        kRecipeFilter,
        kAttractionType,
        kDialogueSubtype,
        kQuestTarget,
        kAnimFlavor,
        kAnimGender,
        kAnimFaceArchetype,
        kQuestGroup,
        kAnimInjured,
        kDispelEffect,

        kTotal
    };

    bool IsType(KeywordType type) const;
};

// BSTSmallArray: a BSTArray that keeps its first elements inline. The high bit
// of the flags word says the element storage starts at the data member itself;
// otherwise the data member holds the heap block.
template <class T, uint32_t N>
class BSTSmallArray
{
public:
    uint32_t size() const { return count; }

    bool empty() const { return count == 0; }

    const T* data() const { return (flags & 0x80000000) ? inlineStorage : heapData; }

    const T* begin() const { return empty() ? nullptr : data(); }

    const T* end() const { return empty() ? nullptr : data() + size(); }

private:
    uint32_t flags;
    union
    {
        T* heapData;
        T inlineStorage[N];
    };
    uint32_t count;
};

namespace
{
    // Ranks a keyword array: bit 1 for an animation archetype keyword, bit 0
    // for an animation gender keyword.
    // src: PC_PDB_2019 0x1400328a0
    unsigned int CalculateKeywordArrayRank(const BSTSmallArray<const BGSKeyword*, 1>& arKeywordA)
    {
        unsigned int rank = 0;
        const BGSKeyword* const* keyword = arKeywordA.begin();
        const BGSKeyword* const* keywordEnd = arKeywordA.end();
        while (keyword != keywordEnd)
        {
            const BGSKeyword* pKeyword = *keyword;
            if (pKeyword->IsType(BGSKeyword::kAnimArchetype))
            {
                rank |= 2;
                ++keyword;
                continue;
            }
            if (pKeyword->IsType(BGSKeyword::kAnimGender))
                rank |= 1;
            ++keyword;
        }
        return rank;
    }
}
}   // namespace ns_CalculateKeywordArrayRank

// @f4 0x140032970  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAnimationSubGraphDataSingleton_lambda_fb2a3b3a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAnimationSubGraphDataSingleton_lambda_fb2a3b3a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_lambda_fb2a3b3a_operator_call

// @f4 0x1400329f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAnimationSubGraphDataSingleton_lambda_137640e9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAnimationSubGraphDataSingleton_lambda_137640e9_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_lambda_137640e9_operator_call

// @f4 0x140032a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimationSubGraphDataSingleton_lambda_5e24ded8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAnimationSubGraphDataSingleton_lambda_5e24ded8_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAnimationSubGraphDataSingleton_lambda_5e24ded8_operator_call

// @f4 0x140032ad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimationSubGraphDataSingleton_lambda_5e24ded8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAnimationSubGraphDataSingleton_lambda_5e24ded8_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAnimationSubGraphDataSingleton_lambda_5e24ded8_helper_func_cdecl

// @f4 0x140032b50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimationSubGraphDataSingleton_lambda_b2f1c61a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAnimationSubGraphDataSingleton_lambda_b2f1c61a_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_lambda_b2f1c61a_operator_call

// @f4 0x140032b70  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAnimationSubGraphDataSingleton_lambda_b2f1c61a_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140032ba0  bscore/BSTArray.inl:121
namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BSScrapArrayAllocator {

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray of keywords.
struct Unknown_Iterator {
    explicit Unknown_Iterator(const BGSKeyword* const* item) : item(item) {}
    const BGSKeyword* const*& Get() { return item; }
    const BGSKeyword* const& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const BGSKeyword* const* item;
};

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSScrapArray<const BGSKeyword*>.
class Unknown_Source : public BSScrapArrayAllocator {
public:
    Unknown_Iterator begin() const
    {
        const BGSKeyword* const* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const BGSKeyword* const*>(pBuffer);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const BGSKeyword* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BGSKeyword* const*>(pBuffer) + base.size;
        }
        return Unknown_Iterator(last);
    }

    BSTArrayBase base;
};

// A BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 0x140032ba0
class Unknown_Array {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(const BGSKeyword*));
    }

    void Add(const BGSKeyword* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(const BGSKeyword*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            const BGSKeyword** pData;
            if (allocator.capacityAndFlag & 0x80000000) {
                pData = &local;
            } else {
                pData = static_cast<const BGSKeyword**>(heap);
            }
            new (&pData[index]) const BGSKeyword*(item);
        }
    }

    // Builds the array as a copy of a scrap array.  src: PC_PDB_2019 0x140032ba0 (copy constructor)
    Unknown_Array* BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BSScrapArrayAllocator(const Unknown_Source& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        const BGSKeyword* local;
    };
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BSScrapArrayAllocator(const Unknown_Source& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BSScrapArrayAllocator

// @f4 0x140032ca0  bscore/BSTSmallArray.inl:183
namespace ns_BSTSmallArray_BSFixedString_1_ctor_BSTObjectArenaScrapAlloc {
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArenaScrapAlloc(void* apThis);

void* BSTSmallArray_BSFixedString_1_ctor_BSTObjectArenaScrapAlloc(void* apThis)
{
	BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArenaScrapAlloc(apThis);
	return apThis;
}
}   // namespace ns_BSTSmallArray_BSFixedString_1_ctor_BSTObjectArenaScrapAlloc

// @f4 0x140032e50  bscore/BSTSmallArray.inl:176
namespace ns_BSTSmallArray_BGSKeyword_1_ctor_BSScrapArrayAllocator {
void BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BSScrapArrayAllocator(void* apThis);

void* BSTSmallArray_BGSKeyword_1_ctor_BSScrapArrayAllocator(void* apThis)
{
	BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BSScrapArrayAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTSmallArray_BGSKeyword_1_ctor_BSScrapArrayAllocator

// @f4 0x140032e70  bscore/BSTArray.inl:677
namespace ns_BSTArray_Add_SubGraphData {
struct Array : public BSTArrayHeapAllocator
{
    void BSTArray_ConstructItems_SubGraphData(uint32_t index, uint32_t flag, void* a, void* b, void* c, void* d, void* e);

    BSTArrayBase base;      // 0x10
};

uint32_t BSTArray_Add_SubGraphData(Array* array, void* aP0, void* aP1, void* aP2, void* aP3, void* aP4)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t capacity = array->capacity;
    uint32_t index = array->base.AddUninitialized(functor, capacity, 0x70);
    if (index != 0xffffffff)
        array->BSTArray_ConstructItems_SubGraphData(index, 1, aP0, aP1, aP2, aP3, aP4);
    return index;
}
}   // namespace ns_BSTArray_Add_SubGraphData

// @f4 0x140032f20  bscore/BSTArray.inl:629
namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_Add_unsigned_int {
struct Outer_f20 {
    void* data;
    uint32_t cap;
    char pad[4];
    BSTArrayBase array;
};
extern "C" void BSTArray_ConstructItems_RaceSubGraphData(void*, uint32_t, uint32_t, uint32_t);

uint32_t BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_Add_unsigned_int(Outer_f20* self, uint32_t aP0)
{
    uint32_t cap = self->cap;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(functor, cap, 0x200);
    if (idx != 0xFFFFFFFFu)
        BSTArray_ConstructItems_RaceSubGraphData(self, idx, 1, aP0);
    return idx;
}
}   // namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_Add_unsigned_int

// @f4 0x1400333c0  bscore/bstarrayalg.inl:49
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ArrayPartitionRecursive_SubGraphData {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSKeyword;

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<8> >
{
};


struct SubGraphData
{
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA;
    BSTSmallArray<const BGSKeyword*, 1> TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    int eRole;
    BSFixedString GraphName;
    uint32_t uiRank;
    uint32_t uiOrder;
    uint16_t OwnedRaceIndex;
    bool bFirst;
};

namespace BSTArrayInternal
{
    void SwapElements(void* apFirst, void* apSecond, void* apBuffer, unsigned int auiSize);
}

// The sort order BGSAnimationSubGraphDataSingleton.cpp hands to the array sort (the map names this lambda's type
// lambda_7168b5c1b6bf54d35bfd6a7f6a447466): more actor keywords first, then more target keywords, then rank, then order.
struct lambda_7168b5c1b6bf54d35bfd6a7f6a447466
{
    int operator()(const SubGraphData& arA, const SubGraphData& arB) const
    {
        if (arA.ActorKeywordA.size > arB.ActorKeywordA.size)
            return -1;
        if (arA.ActorKeywordA.size < arB.ActorKeywordA.size)
            return 1;
        if (arA.TargetKeywordA.size > arB.TargetKeywordA.size)
            return -1;
        if (arA.TargetKeywordA.size < arB.TargetKeywordA.size)
            return 1;
        if (arA.uiRank > arB.uiRank)
            return 1;
        if (arA.uiRank < arB.uiRank)
            return -1;
        return arA.uiOrder > arB.uiOrder ? 1 : (arA.uiOrder < arB.uiOrder ? -1 : 0);
    }
};

// One partition step of the array quicksort: the item at aiLowIndex is the pivot; gives the pivot's final index.
template <class T, class F, class A>
unsigned int ArrayPartitionRecursive(BSTArray<T, A>& arArray, const F& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char aSwapBuffer[sizeof(T)];
    unsigned int uiLow = aiLowIndex;
    unsigned int uiHigh = aiHighIndex;
    const T& rPivot = static_cast<T*>(arArray.QBuffer())[aiLowIndex];
    while (uiLow < uiHigh)
    {
        while (uiLow < uiHigh && arFunctor(static_cast<T*>(arArray.QBuffer())[uiHigh], rPivot) > 0)
            --uiHigh;
        while (uiLow < uiHigh && arFunctor(static_cast<T*>(arArray.QBuffer())[uiLow], rPivot) <= 0)
            ++uiLow;
        if (uiLow < uiHigh)
            BSTArrayInternal::SwapElements(&static_cast<T*>(arArray.QBuffer())[uiLow], &static_cast<T*>(arArray.QBuffer())[uiHigh],
                                           aSwapBuffer, sizeof(T));
    }
    BSTArrayInternal::SwapElements(&static_cast<T*>(arArray.QBuffer())[aiLowIndex], &static_cast<T*>(arArray.QBuffer())[uiHigh],
                                   aSwapBuffer, sizeof(T));
    return uiHigh;
}

// src: PC_PDB_2019 0x1400333c0
template unsigned int ArrayPartitionRecursive<SubGraphData, lambda_7168b5c1b6bf54d35bfd6a7f6a447466, BSTArrayHeapAllocator>(
    BSTArray<SubGraphData, BSTArrayHeapAllocator>& arArray, const lambda_7168b5c1b6bf54d35bfd6a7f6a447466& arFunctor,
    unsigned int aiLowIndex, unsigned int aiHighIndex);
}   // namespace ns_ArrayPartitionRecursive_SubGraphData
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140033510  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_SubGraphData {
unsigned int ArrayPartitionRecursive_SubGraphData(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_SubGraphData(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_SubGraphData(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_SubGraphData(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_SubGraphData

// @f4 0x1400335a0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_unsigned_int_BGSAnimationSubGraphDataSingleton {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t*, uint32_t, uint32_t);
uint32_t BSCRC32_CRC_unsigned_int_BGSAnimationSubGraphDataSingleton(uint32_t* aData, uint32_t aInitialValue)
{
    uint32_t out;
    BSCRC32_GenerateCRC_2(&out, *aData, aInitialValue);
    return out;
}
}   // namespace ns_BSCRC32_CRC_unsigned_int_BGSAnimationSubGraphDataSingleton

// @f4 0x1400335c0  bscore/BSCRC32.h:88
namespace ns_BSCRC32_CRC_unsigned_int_BSIntToType {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t*, uint32_t, uint32_t);
uint32_t BSCRC32_CRC_unsigned_int_BSIntToType(uint32_t* aData, uint32_t aInitialValue, uint32_t a3)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_2(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_unsigned_int_BSIntToType

// @f4 0x1400335e0  bscore/bstarrayalg.inl:522
namespace ns_CompareArraysIgnoreOrder_BGSKeyword_ArrayEqualFunctor {
struct FixedString
{
    const char* text;

    bool operator==(const FixedString& other) const
    {
        return text == other.text;
    }
};

struct SmallStringArray
{
    uint32_t capacityAndFlags;
    union
    {
        FixedString local[1];
        FixedString* heap;
    };
    uint32_t count;
};

const FixedString& BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_operator_index(const SmallStringArray* array, uint32_t index);

bool CompareArraysIgnoreOrder_BGSKeyword_ArrayEqualFunctor(const SmallStringArray* arArray, const SmallStringArray* arOtherArray)
{
    const uint32_t actualCount = arOtherArray->count;
    const uint32_t expectedCount = arArray->count;
    if (actualCount == expectedCount)
    {
        bool matches = true;
        for (uint32_t index = 0; index < expectedCount && matches; ++index)
        {
            matches = false;
            for (uint32_t other = 0; other < actualCount && !matches; ++other)
            {
                const FixedString* entries = (arOtherArray->capacityAndFlags & 0x80000000) ? arOtherArray->local : arOtherArray->heap;
                const FixedString& candidate = entries[other];
                matches = BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_operator_index(arArray, index) == candidate;
            }
        }
        return matches;
    }
    return false;
}
}   // namespace ns_CompareArraysIgnoreOrder_BGSKeyword_ArrayEqualFunctor

// @f4 0x1400336a0  bscore/bstarrayalg.inl:522
struct ElementList
{
    void* vtable;       // 0x00
    void** items;       // 0x08
    uint32_t unused10;  // 0x10
    uint32_t unused14;  // 0x14
    uint32_t count;     // 0x18
};

struct PackedList
{
    uint32_t flags;     // 0x00
    uint32_t unused04;  // 0x04
    void* items;        // 0x08
    uint32_t count;     // 0x10
};

bool CompareArraysIgnoreOrder_BGSKeyword_ArrayEqualFunctor_BSScrapArrayAllocator(ElementList* left, PackedList* right)
{
    uint32_t rightCount = right->count;
    uint32_t leftCount = left->count;
    if (rightCount == leftCount)
    {
        bool allFound = true;
        for (uint32_t i = 0; i < leftCount; ++i)
        {
            if (!allFound)
                break;
            allFound = false;
            for (uint32_t j = 0; j < rightCount; ++j)
            {
                if (allFound)
                    break;
                void** rightItems = (right->flags & 0x80000000u)
                    ? &right->items
                    : *reinterpret_cast<void***>(&right->items);
                allFound = (left->items[i] == rightItems[j]);
            }
        }
        return allFound;
    }
    return false;
}

// @f4 0x140033750  bscore/bstarrayalg.inl:546
struct Record;

struct RecordSet
{
    void* allocator;
    Record** records;
    size_t capacity;
    uint32_t count;
};

struct SmallRecordSet
{
    uint32_t storageFlags;
    union
    {
        Record* inlineRecords[1];
        Record** heapRecords;
    };
    uint32_t count;

    Record* At(uint32_t index) const
    {
        return ((storageFlags & 0x80000000) ? inlineRecords : heapRecords)[index];
    }
};

bool CompareArraysIgnoreOrder_BGSKeyword_BSScrapArrayAllocator_8(const RecordSet* left, const SmallRecordSet* right)
{
    const uint32_t rightCount = right->count;
    const uint32_t leftCount = left->count;
    if (rightCount == leftCount)
    {
        bool matches = true;
        for (uint32_t index = 0; index < leftCount && matches; ++index)
        {
            matches = false;
            for (uint32_t candidateIndex = 0; candidateIndex < rightCount && !matches; ++candidateIndex)
                matches = left->records[index] == right->At(candidateIndex);
        }
        return matches;
    }
    return false;
}

// @f4 0x1400337f0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_SubGraphData {
// One animation sub-graph entry of the array, 112 bytes.  // src: PDB 1.10.155
struct SubGraphData
{
    unsigned char pad00[0x68];
    unsigned short OwnedRaceIndex;  // src: PDB 1.10.155
    unsigned char pad6A[6];
};

// The removal predicate: the race index whose sub-graph goes away.  // src: PC_PDB_2019
struct SubGraphRemoveFunctor
{
    unsigned int indexForRace;
};

// BSTArray<SubGraphData, BSTArrayHeapAllocator>  // src: PC_PDB_2019
struct SubGraphArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Iteration guard kept in memory by the original loop.  // src: reasoned
struct IterState
{
    volatile unsigned int marker;
};

// BSTArray<SubGraphData, BSTArrayHeapAllocator>::DestructItems  // src: PC_PDB_2019
void BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(SubGraphArray* apArray, unsigned int auiStartIndex, unsigned int auiCount);
void BSTArrayBase_MoveItems(BSTArrayBase* base, void* data, unsigned int dst, unsigned int src, unsigned int count,
                   unsigned int itemSize);

// BSTArray<SubGraphData,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_40e38f26af1abd738c14f692b03e1f6b> >
// src: PC_PDB_2019 0x1400337f0
void BSTArray_ConditionalRemove_SubGraphData(SubGraphArray* apArray, const SubGraphRemoveFunctor* aFunctor, bool abRemoveFast)
{
    unsigned int iterFlags = 0;
    IterState state;
    state.marker = 0;
    SubGraphData* pCursor;
    if (apArray->base.size == 0)
        pCursor = nullptr;
    else
        pCursor = (SubGraphData*)apArray->allocator.data;

    for (;;)
    {
        iterFlags |= 1u;
        unsigned int size = apArray->base.size;
        SubGraphData* pEnd;
        if (size == 0)
            pEnd = nullptr;
        else
            pEnd = (SubGraphData*)apArray->allocator.data + size;
        bool bNotAtEnd = pCursor != pEnd;
        if ((iterFlags & 1u) != 0)
            iterFlags &= ~1u;
        if (!bNotAtEnd)
            break;

        if (pCursor->OwnedRaceIndex == aFunctor->indexForRace)
        {
            if (abRemoveFast)
            {
                unsigned int index = (unsigned int)(((const char*)pCursor - (const char*)apArray->allocator.data) / 0x70);
                unsigned int toRemove = 1;
                unsigned int remaining = size - index - 1;
                if (remaining < toRemove)
                    toRemove = remaining;
                BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(apArray, index, 1);
                apArray->base.MoveItems(apArray->allocator.data, index, apArray->base.size - toRemove, toRemove, 0x70);
                if (--apArray->base.size == 0)
                {
                    pCursor = nullptr;
                    continue;
                }
                pCursor = (SubGraphData*)apArray->allocator.data + index;
                continue;
            }

            unsigned int index = (unsigned int)(((const char*)pCursor - (const char*)apArray->allocator.data) / 0x70);
            if (size == 1)
            {
                if (apArray->allocator.data != nullptr)
                {
                    BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(apArray, 0, 1);
                    apArray->base.size = 0;
                    pCursor = nullptr;
                    continue;
                }
            }
            else
            {
                BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(apArray, index, 1);
                apArray->base.MoveItems(apArray->allocator.data, index, index + 1, apArray->base.size - index - 1, 0x70);
                --apArray->base.size;
            }
            if (apArray->base.size == 0)
            {
                pCursor = nullptr;
                continue;
            }
            pCursor = (SubGraphData*)apArray->allocator.data + index;
            continue;
        }

        ++pCursor;
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_SubGraphData

// @f4 0x140033c50  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

uint32_t BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage(HashTable* table, HashEntry* apTable, uint32_t auiHashValue,
                   const uint32_t& arKey, uint32_t* const& arFunctor)
{
    bool removed = false;
    if (apTable)
    {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next)
        {
            const uint32_t lookupKey = arKey;
            HashEntry* previous = nullptr;
            do
            {
                if (entry->key == lookupKey)
                {
                    removed = true;
                    *arFunctor = entry->value;
                    HashEntry* next = entry->next;
                    HashEntry* chainEnd = table->chainEnd;
                    if (next == chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = chainEnd;
                        }
                        entry->next = nullptr;
                    }
                    else
                    {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(HashEntry), next, sizeof(HashEntry));
                        next->next = nullptr;
                    }
                    ++table->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            }
            while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage

// @f4 0x140033dd0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFixedString_BSScrapArrayAllocator {
extern BSFixedString* BSFixedString_ctor_2(BSFixedString*, const BSFixedString&);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140033dd0
void BSTArray<BSFixedString, BSScrapArrayAllocator>::ConstructItems<const BSFixedString&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFixedString& aP0)
{
    BSFixedString* next = static_cast<BSFixedString*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            BSFixedString_ctor_2(next, aP0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSFixedString_BSScrapArrayAllocator

// @f4 0x140034060  bscore/bstarrayalg.h:197
namespace ns_Find_BSTSmallArrayHeapAllocator_8 {
struct SearchValue
{
    uint32_t value;
};

struct SearchArray
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* data;
    uint32_t count;
};

int Find_BSTSmallArrayHeapAllocator_8(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    for (; aiStartIndex < count; ++aiStartIndex)
    {
        if (result != -1)
            break;
        uint32_t* entries;
        if (arArray->unknown000 & 0x80000000)
            entries = (uint32_t*)&arArray->data;
        else
            entries = (uint32_t*)arArray->data;
        if (entries[aiStartIndex] == arValue->value)
            result = aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_BSTSmallArrayHeapAllocator_8

// @f4 0x1400340c0  bscore/bstarrayalg.h:220
namespace ns_Find_unsigned_int_BSTSmallArrayHeapAllocator_8_unsigned_int {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int Find_unsigned_int_BSTSmallArrayHeapAllocator_8_unsigned_int(SearchArray* arArray, const uint32_t& arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (arArray->flags & 0x80000000u)
            entries = arArray->localEntries;
        else
            entries = arArray->heapEntries;
        if (entries[i] == arValue)
            found = (int)i;
    }
    return found;
}
}   // namespace ns_Find_unsigned_int_BSTSmallArrayHeapAllocator_8_unsigned_int

// @f4 0x140034120  bscore/bstarrayalg.h:197
namespace ns_Find_BGSAnimationSubGraphDataSingleton {
struct SearchArray
{
    uint8_t unknown000[8];
    void** entries;
    uint8_t unknown010[8];
    uint32_t count;
};

int Find_BGSAnimationSubGraphDataSingleton(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint32_t i = aiStartIndex; i < count && found == -1; ++i)
    {
        if (arArray->entries[i] == arValue->value)
            found = (int)i;
    }
    return found;
}
}   // namespace ns_Find_BGSAnimationSubGraphDataSingleton

// @f4 0x140034170  bscore/bstarrayalg.h:220
namespace ns_Find_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSAnimationSubGraphDataSingleton {
struct SearchArray
{
    uint8_t unknown000[0x8];
    void** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

int Find_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSAnimationSubGraphDataSingleton(SearchArray* arArray, SearchValue* arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (arArray->entries[i] == arValue->value)
            found = (int)i;
    }
    return found;
}
}   // namespace ns_Find_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSAnimationSubGraphDataSingleton

// @f4 0x1400341c0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_SubGraphData {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}


// src: RTTI (class key)
class IRaceSubGraphDataFunctor {
public:
    virtual BSContainer::ForEachResult operator()(SubGraphData& item) = 0;
};

template <class T, class Allocator>
class BSTArray;

// BSTArray<SubGraphData, BSTArrayHeapAllocator>
template <>
class BSTArray<SubGraphData, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

// Calls functor on each item until it asks to stop; returns its last answer.  src: modding community (Buffout 4 PDB)
template <>
BSContainer::ForEachResult BSTArray<SubGraphData, BSTArrayHeapAllocator>::ForEach<IRaceSubGraphDataFunctor>(IRaceSubGraphDataFunctor& functor)
{
    SubGraphData* last = 0;
    SubGraphData* it = 0;
    if (size) {
        it = static_cast<SubGraphData*>(data);
        last = it + size;
    }
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_SubGraphData

// @f4 0x1400342a0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:799
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_RaceSubGraphData_ForEachSubGraphData_lambda_2b465da3 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSKeyword;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const
    {
        return ExtendedBuffer.Core.uiUsingInternalBuffer ? ExtendedBuffer.Core.Buffer.InternalA
                                                         : ExtendedBuffer.Core.Buffer.pExternal;
    }

    union
    {
        struct
        {
            unsigned int uiAllocSize : 31;
            unsigned int uiUsingInternalBuffer : 1;
            union
            {
                unsigned char InternalA[8];
                void* pExternal;
            } Buffer;
        } Core;
        uint8_t RawBuffer[BufferBytes + 0x8];
    } ExtendedBuffer;
};

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

template <class T, class TAllocator, class TValue>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TValue& arValue, unsigned int aiStartIndex)
{
    unsigned int uiFoundIndex = 0xFFFFFFFFu;
    const unsigned int uiCount = arArray.QSize();
    for (unsigned int uiIndex = aiStartIndex; uiIndex < uiCount; ++uiIndex)
    {
        if (uiFoundIndex != 0xFFFFFFFFu)
            break;
        if (arArray[uiIndex] == arValue)
            uiFoundIndex = uiIndex;
    }
    return uiFoundIndex;
}

struct SubGraphData
{
    uint64_t ulIdentifier;
    BSTSmallArray<BGSKeyword const*, 1> ActorKeywordA;
    BSTSmallArray<BGSKeyword const*, 1> TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    int eRole;
    BSFixedString GraphName;
    unsigned int uiRank;
    unsigned int uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;
};

class SubGraphDataArray : public BSTArray<SubGraphData, BSTArrayHeapAllocator>
{
public:
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;
};

class IRaceSubGraphDataFunctor
{
public:
    BSContainer::ForEachResult operator()(const SubGraphData& arSubGraphData)
    {
        return ForEachOperator(arSubGraphData);
    }

    virtual BSContainer::ForEachResult ForEachOperator(const SubGraphData& arSubGraphData) = 0;
};

class lambda_2b465da35de771582277d6dc3c22fb0e
{
public:
    IRaceSubGraphDataFunctor& arFunctor;

    BSContainer::ForEachResult operator()(const SubGraphData& arData) const { return arFunctor(arData); }
};

class RaceSubGraphData
{
public:
    template <class TFunctor>
    void ForEachSubGraphData(unsigned int aAddedRaceFilterID, const TFunctor& arFunctor) const;

    SubGraphDataArray SubGraphDataArrayA[10];
    BSTSmallArray<unsigned int, 2> OwnedRaceA;
    unsigned char ucUseCount;
};

// src: PC_PDB_2019 0x1400342a0
template <>
void RaceSubGraphData::ForEachSubGraphData<lambda_2b465da35de771582277d6dc3c22fb0e>(
    unsigned int aAddedRaceFilterID, const lambda_2b465da35de771582277d6dc3c22fb0e& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    const unsigned int uiRaceIndex = Find(OwnedRaceA, aAddedRaceFilterID, 0);
    for (unsigned int uiIndex = 0; uiRaceIndex < OwnedRaceA.QSize() && uiIndex < 10 && eResult == BSContainer::Continue;
         ++uiIndex)
    {
        const SubGraphDataArray& arSubGraphDataArray = SubGraphDataArrayA[uiIndex];
        for (unsigned int uiSubGraphIndex = 0;
             uiSubGraphIndex < arSubGraphDataArray.QSize() && eResult == BSContainer::Continue; ++uiSubGraphIndex)
        {
            if (arSubGraphDataArray[uiSubGraphIndex].OwnedRaceIndex == uiRaceIndex)
                eResult = arFunctor(arSubGraphDataArray[uiSubGraphIndex]);
        }
    }
}
}   // namespace ns_RaceSubGraphData_ForEachSubGraphData_lambda_2b465da3
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140034390  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:785
struct RecordBucket {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
    uint8_t metadata[0x1c];
};

struct RecordVisitor {
    virtual uint32_t Visit(void* record) = 0;
};

// src: Fallout 4 1.10.163 x64
void VisitRecordBuckets(RecordBucket* buckets, RecordVisitor** visitor)
{
    uint32_t result = 1;
    for (uint32_t bucket = 0; bucket < 10; ++bucket) {
        if (result != 1)
            break;

        RecordBucket& current = buckets[bucket];
        for (uint32_t index = 0; index < current.array.size; ++index) {
            if (result != 1)
                break;

            result = (*visitor)->Visit(
                static_cast<uint8_t*>(current.allocator.data) +
                static_cast<size_t>(index) * 0x70);
        }
    }
}

// @f4 0x140034460  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BGSAnimationSubGraphDataSingleton {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BGSAnimationSubGraphDataSingleton(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                aFunctor(entry, entry + 4);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSAnimationSubGraphDataSingleton
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140034520  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_SubGraphData_lambda_7168b5c1_BSTArrayHeapAllocator {
uint32_t ArrayPartitionRecursive_SubGraphData(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_SubGraphData(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_SubGraphData_lambda_7168b5c1_BSTArrayHeapAllocator(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_SubGraphData(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_SubGraphData(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_SubGraphData(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_SubGraphData_lambda_7168b5c1_BSTArrayHeapAllocator

// @f4 0x1400345a0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSAnimationSubGraphDataSingleton(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSAnimationSubGraphDataSingleton(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton

// @f4 0x140034710  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSAnimationSubGraphDataSingleton {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSAnimationSubGraphDataSingleton(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSAnimationSubGraphDataSingleton

// @f4 0x1400347a0  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_BGSKeyword_ctor_BGSAnimationSubGraphDataSingleton {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_BGSKeyword_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_BGSKeyword_ctor_BGSAnimationSubGraphDataSingleton
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140034810  bscore/BSTArray.inl:43
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_ctor_BGSAnimationSubGraphDataSingleton {
extern "C" void BSTArrayBase_ctor(void*);
struct S { uint32_t size; char pad4[0xc]; char field10; };
S* BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_ctor(S* self)
{
    self->size = 0x80000000;
    BSTArrayBase_ctor(&self->field10);
    return self;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_ctor_BGSAnimationSubGraphDataSingleton

// @f4 0x140034840  bscore/BSTArray.inl:43
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSAnimationSubGraphDataSingleton {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSAnimationSubGraphDataSingleton(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSAnimationSubGraphDataSingleton

// @f4 0x140034860  bscore/BSTArray.inl:102
namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BGSAnimationSubGraphDataSingleton {
class Unknown_Item;

// The allocator of a BSTSmallArray with 8 bytes of local storage: the top bit of the capacity says the items sit in
// the local storage.  src: RTTI (BSTSmallArrayHeapAllocator<8>)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* data;
        Unknown_Item* local;
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A position in an Unknown_Array.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Item** item) : item(item) {}
    Unknown_Item**& Get() { return item; }
    Unknown_Item*& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Item** item;
};

// A BSTSmallArray<Unknown_Item*, 1>.
struct Unknown_Array {
    Unknown_Array(const Unknown_Array& other);

    Unknown_Item** Data() const
    {
        Unknown_Item** items;
        if (allocator.capacity & 0x80000000) {
            items = const_cast<Unknown_Item**>(&allocator.local);
        } else {
            items = static_cast<Unknown_Item**>(allocator.data);
        }
        return items;
    }
    Unknown_Iterator begin() const
    {
        Unknown_Item** first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_Item** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, 8);
    }

    void Push(Unknown_Item* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown_Item*(item);
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Copies other: starts on the local storage, reserves other's count and appends each of its items.
Unknown_Array::Unknown_Array(const Unknown_Array& aCopy)
{
    allocator.capacity = 0x80000000;
    BSTArrayBase_ctor(&base);
    Reserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Push(item);
    }
}
}   // namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BGSAnimationSubGraphDataSingleton

// @f4 0x140034980  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BGSAnimationSubGraphDataSingleton_2 {
extern "C" void BSTArrayBase_ctor(void*);
struct S { uint32_t size; char pad4[0xc]; char field10; };
S* BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BGSAnimationSubGraphDataSingleton_2(S* self)
{
    self->size = 0x80000000;
    BSTArrayBase_ctor(&self->field10);
    return self;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BGSAnimationSubGraphDataSingleton_2

// @f4 0x1400349b0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BGSAnimationSubGraphDataSingleton {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BGSAnimationSubGraphDataSingleton(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BGSAnimationSubGraphDataSingleton
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140034a20  bscore/BSTArray.inl:43
namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_SubGraphData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_ctor

// @f4 0x140034a40  bscore/BSTArray.inl:43
namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_ctor

// @f4 0x140034c40  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_unsigned_int_2_ctor_BGSAnimationSubGraphDataSingleton {
extern "C" void BSTArrayBase_ctor(void*);
struct S { uint32_t size; char pad4[0xc]; char field10; };
S* BSTSmallArray_unsigned_int_2_ctor_BGSAnimationSubGraphDataSingleton(S* self)
{
    self->size = 0x80000000;
    BSTArrayBase_ctor(&self->field10);
    return self;
}
}   // namespace ns_BSTSmallArray_unsigned_int_2_ctor_BGSAnimationSubGraphDataSingleton

// @f4 0x140034c70  bscore/BSTSmallArray.inl:165
namespace ns_BSTSmallArray_BGSKeyword_1_ctor_BGSAnimationSubGraphDataSingleton {
extern "C" void BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BGSAnimationSubGraphDataSingleton(void*);
struct S { char b[8]; };
S* BSTSmallArray_BGSKeyword_1_ctor_BGSAnimationSubGraphDataSingleton(S* self)
{
    BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BGSAnimationSubGraphDataSingleton(self);
    return self;
}
}   // namespace ns_BSTSmallArray_BGSKeyword_1_ctor_BGSAnimationSubGraphDataSingleton

// @f4 0x140034c90  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BGSKeyword_1_ctor_BGSAnimationSubGraphDataSingleton_2 {
extern "C" void BSTArrayBase_ctor(void*);
struct S { uint32_t size; char pad4[0xc]; char field10; };
S* BSTSmallArray_BGSKeyword_1_ctor_BGSAnimationSubGraphDataSingleton_2(S* self)
{
    self->size = 0x80000000;
    BSTArrayBase_ctor(&self->field10);
    return self;
}
}   // namespace ns_BSTSmallArray_BGSKeyword_1_ctor_BGSAnimationSubGraphDataSingleton_2

// @f4 0x140034d20
namespace ns_SubGraphDataArray_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
struct SubGraphDataArray { char b10[0x10]; char f10; char b11[7]; char f18; char b19[0xf]; char f28; };

SubGraphDataArray* SubGraphDataArray_ctor(SubGraphDataArray* self)
{
    char* sub = (char*)self + 0x10;
    BSTArrayHeapAllocator_ctor(sub - 0x10);
    BSTArrayBase_ctor(sub);
    BSTArrayHeapAllocator_ctor(&self->f18);
    BSTArrayBase_ctor(&self->f28);
    return self;
}
}   // namespace ns_SubGraphDataArray_ctor

// @f4 0x140034d60
namespace ns_BSScrapArray_BGSKeyword_dtor_BGSAnimationSubGraphDataSingleton {
struct BGSKeyword;  // BGSKeyword
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSKeyword*, BSScrapArrayAllocator>
struct BGSKeywordPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSKeyword_dtor_BGSAnimationSubGraphDataSingleton();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSKeywordPtrArrayScrap::BSScrapArray_BGSKeyword_dtor_BGSAnimationSubGraphDataSingleton()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSKeyword_dtor_BGSAnimationSubGraphDataSingleton

// @f4 0x140034d90  bscore/BSTArray.inl:155
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_dtor {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_dtor

// @f4 0x140034dd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_dtor {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_unsigned_int_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UintArray::BSTArray_unsigned_int_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_dtor

// @f4 0x140034e10  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_dtor {
// The small container stored either inline or on the heap.  src: reasoned name
struct InlineContainer {
    uint64_t unknown00;
};

// The owning object: the storage flag, the container slot and the trailing
// member destroyed last.  src: reasoned name
struct StorageOwner {
    uint32_t flags;      // 0x00
    uint32_t pad04;      // 0x04
    void* storage;       // 0x08
    uint32_t field10;    // 0x10
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(StorageOwner* owner);
extern "C" int32_t BSTArrayBase_dtor(void* member);

// Destroys the inline-or-heap container and the trailing member.  src: reasoned name
int32_t StorageOwner_dtor(StorageOwner* owner)
{
    InlineContainer* container = (owner->flags & 0x80000000) != 0
                                     ? (InlineContainer*)&owner->storage
                                     : (InlineContainer*)owner->storage;
    if (container != 0) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(owner);
        owner->field10 = 0;
    }
    return BSTArrayBase_dtor(&owner->field10);
}
}   // namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_dtor

// @f4 0x140034e50  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_dtor_BGSAnimationSubGraphDataSingleton {
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { char pad00[8]; void* field08; char pad10[8]; uint32_t field18; };
void BSTArray_BGSKeyword_BSScrapArrayAllocator_dtor_BGSAnimationSubGraphDataSingleton(S* self)
{
    if (self->field08) {
        BSScrapArrayAllocator_Deallocate(self);
        self->field18 = 0;
    }
    return BSTArrayBase_dtor(&self->field18);
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_dtor_BGSAnimationSubGraphDataSingleton

// @f4 0x140034e80  bscore/BSTArray.inl:155
namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_dtor {
extern "C" void BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(void*, void*, uint32_t);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
struct S { BSTArrayHeapAllocator allocator; uint32_t count; };
void BSTArray_SubGraphData_BSTArrayHeapAllocator_dtor(S* self)
{
    if (self->allocator.data) {
        uint32_t n = self->count;
        BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(self, nullptr, n);
        self->allocator.Deallocate();
        self->count = 0;
    }
    BSTArrayBase_dtor(&self->count);
    return BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_dtor

// @f4 0x140034ec0  bscore/BSTArray.inl:155
namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_dtor {
// RaceSubGraphData (512 bytes)
struct RaceSubGraphData {
    // RaceSubGraphData::~RaceSubGraphData  // src: modding community (Buffout 4 PDB)
    void RaceSubGraphData_dtor();

    uint8_t bytes[512];
};
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>
struct RaceSubGraphDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: destroys every item, frees the block, then runs the base destructors.
void RaceSubGraphDataArray::BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        RaceSubGraphData* items = static_cast<RaceSubGraphData*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].RaceSubGraphData_dtor();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_dtor

// @f4 0x140034fd0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct Key {
    uint32_t value;
};

struct Entry {
    uint32_t field_00;
    Key key;
    void* item;
};

struct CountPair {
    uint32_t used;
    uint32_t field_08;
};

struct EntryTable {
    uint32_t field_00;
    CountPair counts;
    uint32_t field_0c;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(Entry* entry, Key* key);

// Releases every entry's item, frees the entry block and resets the counters.
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(EntryTable* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t count = table->counts.used;
        if (count != 0) {
            do {
                --count;
                if (entry->item) {
                    BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(entry, &entry->key);
                    entry->item = 0;
                }
                ++entry;
            } while (count != 0);
        }
        void* memory = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        table->counts.used = 0;
        table->counts.field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->counts.used = 0;
        table->counts.field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton

// @f4 0x140035100
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);

void BSTSmallArray_unsigned_int_2_dtor(void* self)
{
    uint32_t f = *(uint32_t*)self;
    void* p = (f & 0x80000000) ? (char*)self + 8 : *(void**)((char*)self + 8);
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        *(uint32_t*)((char*)self + 0x10) = 0;
    }
    BSTArrayBase_dtor((char*)self + 0x10);
}

// @f4 0x140035140
namespace ns_BSTSmallArray_BGSKeyword_1_dtor {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);

void BSTSmallArray_BGSKeyword_1_dtor(void* self)
{
    uint32_t f = *(uint32_t*)self;
    void* p = (f & 0x80000000) ? (char*)self + 8 : *(void**)((char*)self + 8);
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        *(uint32_t*)((char*)self + 0x10) = 0;
    }
    BSTArrayBase_dtor((char*)self + 0x10);
}
}   // namespace ns_BSTSmallArray_BGSKeyword_1_dtor

// @f4 0x140035210
namespace ns_SubGraphDataArray_dtor {
extern "C" {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
}

struct ArrayPair {
    BSTArrayHeapAllocator firstAllocator;
    BSTArrayBase firstBase;
    BSTArrayHeapAllocator secondAllocator;
    BSTArrayBase secondBase;
};

void lambda_1472f570_operator_call_helper(ArrayPair* self)
{
    if (self->secondAllocator.data) {
        self->secondAllocator.Deallocate();
        self->secondBase.size = 0;
    }

    BSTArrayBase_dtor(&self->secondBase);
    BSTArrayHeapAllocator_dtor(&self->secondAllocator);

    if (self->firstAllocator.data) {
        BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(&self->firstAllocator, 0, self->firstBase.size);
        self->firstAllocator.Deallocate();
        self->firstBase.size = 0;
    }

    BSTArrayBase_dtor(&self->firstBase);
    BSTArrayHeapAllocator_dtor(&self->firstAllocator);
}
}   // namespace ns_SubGraphDataArray_dtor

// @f4 0x140035370  bscore/BSTArray.inl:471
namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_operator_index {
// A small array that keeps its items inline while the top bit of the header is set, on the heap otherwise.
struct SmallArray {
    uint32_t header;
    uint32_t unk04;
    union {
        void** heapItems;
        void* inlineItems[1];
    };
};

// Address of the item at the index.
void** BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_operator_index(SmallArray* array, uint32_t aiIndex)
{
    void** items = (array->header & 0x80000000) ? array->inlineItems : array->heapItems;
    return &items[aiIndex];
}
}   // namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_operator_index

// @f4 0x140035390  bscore/BSTArray.inl:471
struct ArrayContainer
{
    uint8_t unknown000[8];
    uint64_t* unknown008;
};

uint64_t* BSTArray_BGSKeyword_BSScrapArrayAllocator_operator_index(ArrayContainer* object, uint32_t index)
{
    return object->unknown008 + index;
}

// @f4 0x1400353a0  bscore/BSTArray.inl:471
void** BSTArray_IKeywordFormBase_BSScrapArrayAllocator_operator_index(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}

// @f4 0x1400353b0  bscore/BSTArray.inl:462
namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_operator_index_BGSAnimationSubGraphDataSingleton {
struct Entry
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68;
};

// src: reasoned - returns an entry from a table of 112-byte records.
Entry* GetTableEntry112(Entry* const* entries, unsigned int aiIndex)
{
    return *entries + aiIndex;
}
}   // namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_operator_index_BGSAnimationSubGraphDataSingleton

// @f4 0x1400353c0  bscore/BSTArray.inl:471
namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_operator_index_BGSAnimationSubGraphDataSingleton_2 {
struct Element { char pad[0x70]; };

struct Array
{
    Element* data;

};

Element* BSTArray_SubGraphData_BSTArrayHeapAllocator_operator_index(Array* array, uint32_t aiIndex)
{
    return &array->data[aiIndex];
}
}   // namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_operator_index_BGSAnimationSubGraphDataSingleton_2

// @f4 0x1400353d0  bscore/BSTArray.inl:462
namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_operator_index_BGSAnimationSubGraphDataSingleton {
// src: reasoned - computes an entry address with a 512-byte table stride.
unsigned char* GetTableEntry512(unsigned char* const* entries, unsigned int aiIndex)
{
    return *entries + static_cast<unsigned __int64>(aiIndex) * 512;
}
}   // namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_operator_index_BGSAnimationSubGraphDataSingleton

// @f4 0x1400353e0  bscore/BSTArray.inl:471
namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_operator_index_BGSAnimationSubGraphDataSingleton_2 {
// src: reasoned - computes an entry address with a 512-byte table stride.
unsigned char* GetTableEntry512(unsigned char* const* entries, unsigned int aiIndex)
{
    return *entries + static_cast<unsigned __int64>(aiIndex) * 512;
}
}   // namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_operator_index_BGSAnimationSubGraphDataSingleton_2

// @f4 0x1400353f0  bscore/BSTArray.inl:1602
// Object read by this accessor: the pointer it holds sits at 0.
struct LinkField
{
    void* unk00;
};

void* BSTArrayConstIterator_BGSKeyword_operator_mul(LinkField* self)
{
    return self->unk00;
}

// @f4 0x140035400  bscore/BSTArray.inl:1602
namespace ns_BSTArrayConstIterator_SubGraphData_operator_mul {
// Object read by this accessor: the pointer it holds sits at 0.
struct BackLink
{
    void* unk00;
};

void* BSTArrayConstIterator_SubGraphData_operator_mul(BackLink* self)
{
    return self->unk00;
}
}   // namespace ns_BSTArrayConstIterator_SubGraphData_operator_mul

// @f4 0x140035410  bscore/BSTArray.inl:1707
// The object this reads from; only the pointer it returns is known.
struct SlotObject
{
    void* unk00;
};

void* BSTArrayIterator_BGSKeyword_operator_mul(SlotObject* self)
{
    return self->unk00;
}

// @f4 0x140035420  bscore/BSTArray.inl:1707
// src: reasoned; reads the pointer the object starts with.
void* BSTArrayIterator_SubGraphData_operator_mul(void* const* self)
{
    return self[0];
}

// @f4 0x140035430  bscore/BSTArray.inl:1707
// Holds one pointer as its first member.
struct FirstPointer
{
    void* unk00;   // 00
};

void* BSTArrayIterator_RaceSubGraphData_operator_mul(FirstPointer* self)
{
    return self->unk00;
}

// @f4 0x140035440  bscore/BSTObjectArena.h:517
namespace ns_BSTObjectArena_Iterator_operator_mul_BSFixedString_32 {
// A pointer at offset 0 (distinct from the FirstPointer type already in this unit).
struct FirstPointerB
{
    void* unk00;   // 00
};

void* BSTObjectArena_Iterator_operator_mul_BSFixedString_32(FirstPointerB* self)
{
    return self->unk00;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_BSFixedString_32

// @f4 0x140035450  bscore/BSTArray.inl:1627
// Iterator over an array of 8-byte entries: the first member is the current position.
struct EntryIterator {
    uint64_t* current;

    EntryIterator& BSTArrayConstIterator_BGSKeyword_operator_inc();
};

// Pre-increment: steps to the next entry and returns the iterator itself.
EntryIterator& EntryIterator::BSTArrayConstIterator_BGSKeyword_operator_inc()
{
    ++current;
    return *this;
}

// @f4 0x140035460  bscore/BSTArray.inl:1627
// Advances the stride counter by a full record and returns the owning block.
unsigned long long* BSTArrayConstIterator_SubGraphData_operator_inc(unsigned long long* self)
{
    *self += 0x70;
    return self;
}

// @f4 0x140035470  bscore/BSTArray.inl:1729
// Steps a cursor over 8-byte entries to the next entry and hands the cursor back.
void*** BSTArrayIterator_BGSKeyword_operator_inc(void*** cursor)
{
    ++*cursor;
    return cursor;
}

// @f4 0x140035480  bscore/BSTArray.inl:1729
// Second instance of the record-stride bump for its own block type.
unsigned long long* BSTArrayIterator_SubGraphData_operator_inc(unsigned long long* self)
{
    *self += 0x70;
    return self;
}

// @f4 0x140035490  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_RaceSubGraphData_operator_inc {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

Object* BSTArrayIterator_RaceSubGraphData_operator_inc(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0x200;
	return apThis;
}
}   // namespace ns_BSTArrayIterator_RaceSubGraphData_operator_inc

// @f4 0x1400354a0  bscore/BSTObjectArena.h:491
namespace ns_BSTObjectArena_Iterator_operator_inc_BSFixedString_32 {
uint64_t BSTObjectArena_Iterator_operator_inc_BSFixedString_32(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint64_t*>(self) = (*reinterpret_cast<const uint64_t*>(self) + 8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    if (value3 < (value1 + 0x100)) {
        return self;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>((value1 + 0x100));
    *reinterpret_cast<uint64_t*>(self + 0x8) = value4;
    if (value4 == 0) {
        return self;
    }
    *reinterpret_cast<uint64_t*>(self) = value4;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BSFixedString_32

// @f4 0x1400354d0  bscore/bstarrayalg.h:184
struct Self {
    int value;
};

// src: reasoned — compare the dwords behind the two pointer arguments
bool ArrayEqualFunctor_unsigned_int_unsigned_int_operator_call(void* self, Self* a, Self* b)
{
    return a->value == b->value;
}

// @f4 0x1400354e0  bscore/bstarrayalg.h:184
bool ArrayEqualFunctor_BGSKeyword_BGSKeyword_operator_call_BGSAnimationSubGraphDataSingleton(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}

// @f4 0x1400354f0  bscore/BSTScatterTable.h:137
// BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint_BSTScatterTableHeapAllocator: stores a 32-bit value through the pointer held by the first argument and reports success.  src: reasoned name (placeholder kept)
bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint_BSTScatterTableHeapAllocator(uint32_t** destination, void* unused, const uint32_t* value)
{
    **destination = *value;
    return true;
}

// @f4 0x140035500  shared/animation/BGSAnimationSubGraphDataSingleton.h:134
namespace ns_IRaceSubGraphDataFunctor_operator_call {
struct IRaceSubGraphDataFunctor {
    virtual void s0();
};


void IRaceSubGraphDataFunctor_operator_call(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((IRaceSubGraphDataFunctor*)((__int64)(a0)))->s0();
    return;
}
}   // namespace ns_IRaceSubGraphDataFunctor_operator_call

// @f4 0x140035510
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAnimationSubGraphDataSingleton {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, uint>: one slot of the hash table.
struct UintUintEntry {
    uint32_t key;
    uint32_t value;
    UintUintEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintUintEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSAnimationSubGraphDataSingleton(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintUintEntry* UintUintEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSAnimationSubGraphDataSingleton(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAnimationSubGraphDataSingleton

// @f4 0x140035560
namespace ns_RaceSubGraphData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void RaceSubGraphData_dtor(void* object);

void* RaceSubGraphData_scalar_deleting_dtor(void* object, unsigned int flags)
{
    RaceSubGraphData_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_RaceSubGraphData_scalar_deleting_dtor

// @f4 0x1400355c0
namespace ns_SubGraphData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void SubGraphData_dtor(void* object);

void* SubGraphData_scalar_deleting_dtor(void* object, unsigned int flags)
{
    SubGraphData_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_SubGraphData_scalar_deleting_dtor

// @f4 0x140035620  bscore/BSTArray.inl:584
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_Add {
extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];

// BSTSmallArrayHeapAllocator<8> header: capacity/flag word plus the inline
// buffer or the pointer to the external allocation.
struct SmallArrayHeapCore {
    uint32_t Core;       // bit 31: using the inline buffer; bits 0..30: capacity
    uint32_t pad;
    union {
        void* pExternal;
        uint32_t Buffer[2];
    };
};

struct SmallArrayUInt {
    SmallArrayHeapCore ExtendedBuffer;  // offset 0
    BSTArrayBase Base;                  // offset 0x10
};

// Allocation functor for the small-array heap allocator.
struct SmallArrayFunctor {
    const unsigned char* vftable;
    SmallArrayUInt* allocator;

    SmallArrayFunctor(SmallArrayUInt* a)
        : vftable(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable), allocator(a) {}
};

// BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8> >::Add  // src: PDB 1.10.155
uint32_t BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_Add(SmallArrayUInt* aArray, const uint32_t* aValue)
{
    uint32_t core = aArray->ExtendedBuffer.Core;
    SmallArrayFunctor functor(aArray);
    uint32_t index = aArray->Base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        core & 0x7FFFFFFF, 4);

    if (index != 0xFFFFFFFF) {
        uint32_t* data;
        if (aArray->ExtendedBuffer.Core & 0x80000000u)
            data = aArray->ExtendedBuffer.Buffer;
        else
            data = static_cast<uint32_t*>(aArray->ExtendedBuffer.pExternal);
        uint32_t* slot = data + index;
        if (slot != nullptr)
            *slot = *aValue;
    }
    return index;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_Add

// @f4 0x1400356a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_Add {
template<int N> class BSTSmallArrayHeapAllocator {};

struct Outer {
    uint32_t flags;
    char pad[0xc];
    BSTArrayBase array;
};

uint32_t BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_Add(Outer* self, uint64_t* aValue)
{
    uint32_t count = self->flags & 0x7fffffffu;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > f((BSTSmallArrayHeapAllocator<8>*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 8);
    if (idx != 0xFFFFFFFFu) {
        uint64_t* data = (self->flags & 0x80000000u)
            ? (uint64_t*)((char*)self + 8)
            : *(uint64_t**)((char*)self + 8);
        uint64_t* slot = &data[idx];
        if (slot) *slot = *aValue;
    }
    return idx;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_Add

// @f4 0x140035720  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton {
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern const void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BSFixedString_ctor_2(void* a1, const void* a2);

struct Functor {
    const void* vftable;
    void* allocator;
};

uint32_t BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(void* self, const void* aValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<char*>(self) + 0x18, &functor, *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x10), 8);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* elem = *reinterpret_cast<char**>(static_cast<char*>(self) + 8) + static_cast<uint64_t>(idx) * 8;
        if (elem) {
            BSFixedString_ctor_2(elem, aValue);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton

// @f4 0x1400357a0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Add {
struct S { char pad[0x38]; uint32_t f38; };
extern "C" void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(S* self);
extern "C" void BSFixedString_ctor_2(void* p, void* arg);
uint32_t BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Add(S* self, void* arElem) {
    void* p = BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(self);
    if (p) BSFixedString_ctor_2(p, arElem);
    return self->f38 - 1;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140035890  bscore/BSTArray.inl:731
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_AddUninitialized {
extern "C" char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
struct Functor { void* vtbl; void* owner; };
extern "C" void BSTArrayBase_AddUninitialized(void* arr, Functor* f, uint32_t n, uint32_t m);
void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_AddUninitialized(void* self) {
    uint32_t n = *(uint32_t*)self;
    n &= ~(1u << 31);
    Functor f; f.owner = self; f.vtbl = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
    BSTArrayBase_AddUninitialized((char*)self + 0x10, &f, n, 4);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_AddUninitialized

// @f4 0x1400358d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_AddUninitialized {
extern "C" char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
struct Functor { void* vtbl; void* owner; };
extern "C" void BSTArrayBase_AddUninitialized(void* arr, Functor* f, uint32_t n, uint32_t m);
void BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_AddUninitialized(void* self) {
    uint32_t n = *(uint32_t*)self;
    n &= ~(1u << 31);
    Functor f; f.owner = self; f.vtbl = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
    BSTArrayBase_AddUninitialized((char*)self + 0x10, &f, n, 8);
}
}   // namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_AddUninitialized

// @f4 0x140035910  bscore/BSTArray.inl:731

// BSTArray<SubGraphData, BSTArrayHeapAllocator>
struct SubGraphDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SubGraphDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 112  /* sizeof(SubGraphData) */);
}

// @f4 0x140035950  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_AddUninitialized {
struct BSFixedString;  // BSFixedString
class ScrapHeap;

// BSTArray<BSFixedString, BSScrapArrayAllocator>
struct BSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFixedStringArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSFixedString) */);
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140035990  bscore/BSTArray.inl:731
namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_AddUninitialized {
struct RaceSubGraphData;  // RaceSubGraphData

// BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>
struct RaceSubGraphDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t RaceSubGraphDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 512  /* sizeof(RaceSubGraphData) */);
}
}   // namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1400359d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSAnimationSubGraphDataSingleton {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSAnimationSubGraphDataSingleton(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSAnimationSubGraphDataSingleton

// @f4 0x140035a20  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x140035aa0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_Clear {
// Clears a small array: when it has storage (inline or on the heap) it optionally releases the heap storage, then
// sets the size to zero.

struct SmallArray
{
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_Clear(bool a_freeMemory);

	uint32_t capacity;  // 00 (top bit: data is stored inline)
	uint32_t unk04;     // 04
	void* heapData;     // 08
	uint32_t size;      // 10
};

void SmallArray::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_Clear(bool abFreeMemory)
{
	void* data = (capacity & 0x80000000) ? (void*)&heapData : heapData;
	if (data) {
		if (abFreeMemory)
			BSTSmallArrayHeapAllocatorCore_Deallocate();
		size = 0;
	}
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_Clear

// @f4 0x140035ae0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Clear {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UintArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Clear

// @f4 0x140035b10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_Clear {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);

void BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_Clear(Object* object, bool abFreeMemory)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (abFreeMemory)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        }
        object->value = 0;
    }
}
}   // namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_Clear

// @f4 0x140035b50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_Clear_BGSAnimationSubGraphDataSingleton {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSKeyword_BSScrapArrayAllocator_Clear_BGSAnimationSubGraphDataSingleton(bool enable);
};

void NiCamera::BSTArray_BGSKeyword_BSScrapArrayAllocator_Clear_BGSAnimationSubGraphDataSingleton(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_Clear_BGSAnimationSubGraphDataSingleton

// @f4 0x140035b80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_Clear {
struct ArrayAllocation {
    void* data;
    uint32_t capacity;
};

struct ElementArray : ArrayAllocation {
    uint32_t size;
};

extern "C" void BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(ElementArray* array, uint32_t first, uint32_t count);
extern "C" void BSTArrayHeapAllocator_Deallocate(ArrayAllocation* allocation);

extern "C" void BSTArray_SubGraphData_BSTArrayHeapAllocator_Clear(ElementArray* array, bool abFreeMemory)
{
    if (array->data) {
        BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(array, 0, array->size);
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_Clear

// @f4 0x140035bc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_Clear {
struct OwnedEntry
{
    unsigned char state[0x200];
};

struct ArrayStorage
{
    OwnedEntry* entries;
    uint32_t capacity;
};

struct EntryArray
{
    ArrayStorage storage;
    uint32_t count;
};

void RaceSubGraphData_dtor(OwnedEntry* entry);
void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);

void BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_Clear(EntryArray* array, bool abFreeMemory)
{
    OwnedEntry* entry = array->storage.entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                RaceSubGraphData_dtor(entry);
                ++entry;
            } while (--remaining != 0);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(&array->storage);
        array->count = 0;
    }
}
}   // namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_Clear

// @f4 0x140035c50  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSAnimationSubGraphDataSingleton {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeAllocatorEntry(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSAnimationSubGraphDataSingleton

// @f4 0x140035cb0  bscore/BSTArray.inl:1452
// Empty stub: performs no work and returns to the caller.
void __stdcall BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems() {}

// @f4 0x140035cc0  bscore/BSTArray.inl:1452
// Empty function: does nothing and returns. No vtable or name is known for it.
// Real name unknown: no vtable or string refers to it.
void BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_DestructItems()
{
}

// @f4 0x140035cd0  bscore/BSTArray.inl:1452
// Empty stub: performs no work and returns to the caller.
void __stdcall BSTArray_BGSKeyword_BSScrapArrayAllocator_DestructItems() {}

// @f4 0x140035e00  bscore/BSTArray.inl:1452
namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_DestructItems {
void RaceSubGraphData_dtor(void* block);

struct BlockOwner
{
    uint8_t* blocks;
};

void BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_DestructItems(BlockOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint8_t* block = owner->blocks + ((uint64_t)aiStartIndex << 9);
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        RaceSubGraphData_dtor(block);
        block += 0x200;
    }
}
}   // namespace ns_BSTArray_RaceSubGraphData_BSTArrayHeapAllocator_DestructItems

// @f4 0x140035e80  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:64
struct BucketEntry {
    uint8_t storage[0x70];
};

struct Bucket {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
    uint8_t storage[0x1C];
};

class BucketVisitor {
public:
    virtual int Visit(BucketEntry* entry) = 0;
};

// src: supplied Fallout 4 1.10.163 disassembly
int VisitBuckets(Bucket* buckets, BucketVisitor* visitor)
{
    int result = 1;
    for (uint32_t bucket = 0; bucket < 10 && result == 1; ++bucket) {
        for (uint32_t index = 0; index < buckets[bucket].array.size; ++index) {
            if (result != 1)
                break;

            result = visitor->Visit(
                static_cast<BucketEntry*>(buckets[bucket].allocator.data) + index);
        }
    }
    return result;
}

// @f4 0x140035ef0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:66
namespace ns_RaceSubGraphData_ForEachData_uint {
struct ObjectGroupVisitor {
  virtual bool Visit(void *object) = 0;
};
struct VisitorReference {
  ObjectGroupVisitor *visitor;
};
extern void RaceSubGraphData_ForEachSubGraphData_lambda_2b465da3(void *registry, uint32_t group,
                          const VisitorReference *visitor);
// src: reasoned — visits the objects associated with a group identifier.
void VisitObjectGroup(void *registry, uint32_t aAddedRaceFilterID,
                      ObjectGroupVisitor *visitor) {
  VisitorReference reference = {visitor};
  RaceSubGraphData_ForEachSubGraphData_lambda_2b465da3(registry, aAddedRaceFilterID, &reference);
}
}   // namespace ns_RaceSubGraphData_ForEachData_uint

// @f4 0x140035fa0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSAnimationSubGraphDataSingleton {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BGSAnimationSubGraphDataSingleton(const void* table, const uint32_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSAnimationSubGraphDataSingleton

// @f4 0x1400360a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSAnimationSubGraphDataSingleton {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[8];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_BGSAnimationSubGraphDataSingleton(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BGSAnimationSubGraphDataSingleton(Entry* apTable)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &apTable[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSAnimationSubGraphDataSingleton

// @f4 0x1400360f0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:49
namespace ns_RaceSubGraphData_GetSubGraphDataArray_BGSAnimationSubGraphDataSingleton {
struct RaceSubGraphData {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    RaceSubGraphData* GetSubGraphDataArray(uint32_t index, uint8_t flag);
};

RaceSubGraphData* RaceSubGraphData::GetSubGraphDataArray(uint32_t aeRole, uint8_t abFirst)
{
    uint32_t combined = (aeRole << 1) | abFirst;
    return (RaceSubGraphData*)((uint8_t*)this + ((uint64_t)combined * 48));
}
}   // namespace ns_RaceSubGraphData_GetSubGraphDataArray_BGSAnimationSubGraphDataSingleton

// @f4 0x140036110  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:50
struct RaceSubGraphData {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    RaceSubGraphData* GetSubGraphDataArray(uint32_t index, uint8_t flag);
};

RaceSubGraphData* RaceSubGraphData::GetSubGraphDataArray(uint32_t index, uint8_t flag)
{
    uint32_t combined = (index << 1) | flag;
    return (RaceSubGraphData*)((uint8_t*)this + ((uint64_t)combined * 48));
}

// @f4 0x140036130  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_unsigned_int_Hash {
void BSCRC32_GenerateCRC_2(void*, uint32_t, int);
uint32_t BSTScatterTableDefaultHashPolicy_unsigned_int_Hash(void*, uint32_t* aKey)
{
    uint32_t out;
    BSCRC32_GenerateCRC_2(&out, *aKey, 0);
    return out;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_unsigned_int_Hash

// @f4 0x1400361b0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_InitialReserve {
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator;

extern "C" void BSTArrayBase_InitialReserve(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    uint32_t count,
    uint32_t itemSize);

// src: BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> vtable.
void UpdateSmallArray8(BSTSmallArrayHeapAllocator<8>* allocator, uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> functor(allocator);
    BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(
        reinterpret_cast<unsigned char*>(allocator) + 0x10);
    BSTArrayBase_InitialReserve(array, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_InitialReserve

// @f4 0x1400361f0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_InitialReserve_BGSAnimationSubGraphDataSingleton {
uint32_t BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);
struct S { uint64_t f0; uint32_t f8; uint32_t f12; uint32_t count; uint32_t pad; BSTArrayBase array; };
uint32_t BSTArray_BGSKeyword_BSScrapArrayAllocator_InitialReserve_BGSAnimationSubGraphDataSingleton(S* self, uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f((BSScrapArrayAllocator*)self);
    return BSTArrayBase_InitialReserve((char*)self + 0x18, &f, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_InitialReserve_BGSAnimationSubGraphDataSingleton

// @f4 0x140036250  bscore/BSTArray.inl:1478
void BSTArray_BGSKeyword_BSScrapArrayAllocator_MoveItems(char* self, uint32_t a, uint32_t b, uint32_t c)
{
    ((BSTArrayBase*)(self + 0x18))->MoveItems(*(void**)(self + 8), a, b, c, 8);
}

// @f4 0x140036280  bscore/BSTArray.inl:1478
namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_MoveItems {
struct SubGraphData;  // SubGraphData

// BSTArray<SubGraphData, BSTArrayHeapAllocator>
struct SubGraphDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SubGraphDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 112  /* sizeof(SubGraphData) */);
}
}   // namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400362b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton {
// Empty stub: performs no work and returns to the caller.
void __stdcall BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton() {}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton

// @f4 0x1400362c0  bscore/BSTObjectArena.h:66
// Addresses the table area sitting behind the block header.
void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_PageEnd(char* block)
{
    return block + 0x100;
}

// @f4 0x1400362d0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_PageEndT {
// Object with an embedded member block at +0x100.
struct Owner {
    uint8_t unk000[0x100];
    uint8_t member100[8];

    void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_PageEndT();
};

// Returns the address of the embedded member at +0x100.
void* Owner::BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_PageEndT()
{
    return member100;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1400362e0  bscore/BSTArray.inl:367
unsigned int BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}

// @f4 0x1400362f0  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_QAllocSize {
unsigned int BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_QAllocSize

// @f4 0x140036300  bscore/BSTArray.inl:367
// Object read by this accessor: the word it reports sits at 0x10.
struct WordAt10
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

uint32_t BSTArray_BSFixedString_BSScrapArrayAllocator_QAllocSize(WordAt10* self)
{
    return self->unk10;
}

// @f4 0x140036310  bscore/BSScrapArray.inl:126
namespace ns_BSScrapArrayAllocator_QBuffer {
struct BSScrapArrayAllocator
{
    uint8_t unk00[0x8];
    uint64_t pBuffer; // 0x08
    uint64_t QBuffer() const;
};

// Returns the 64-bit field at offset 0x8.
uint64_t BSScrapArrayAllocator::QBuffer() const
{
    return pBuffer;
}
}   // namespace ns_BSScrapArrayAllocator_QBuffer

// @f4 0x140036320  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:85
bool RaceSubGraphData_QInUse(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x1f8);
    return value1 > static_cast<uint8_t>(0);
}

// @f4 0x140036330  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSAnimationSubGraphDataSingleton {
extern uint8_t BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton[];

// Returns the address of a static object.
void* BSTSingletonSDMBase_QInstancePtr_BGSAnimationSubGraphDataSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSAnimationSubGraphDataSingleton

// @f4 0x140036340  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_unsigned_int_unsigned_int_QKey(void* value)
{
    return value;
}

// @f4 0x140036350  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_uint_BSTScatterTableDefaultKVStorage(void* self)
{
    return self;
}

// @f4 0x140036360  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:71
namespace ns_RaceSubGraphData_QOwnedRace {
// src: target disassembly
uint32_t GetFirstIndex(const void* self)
{
    const uint8_t* bytes = static_cast<const uint8_t*>(self);
    if (*reinterpret_cast<const uint32_t*>(bytes + 0x1f0) != 0) {
        const uint32_t* first =
            (*reinterpret_cast<const uint32_t*>(bytes + 0x1e0) & 0x80000000u)
                ? reinterpret_cast<const uint32_t*>(bytes + 0x1e8)
                : *reinterpret_cast<const uint32_t* const*>(bytes + 0x1e8);
        return *first;
    }
    return 0xffffffffu;
}
}   // namespace ns_RaceSubGraphData_QOwnedRace

// @f4 0x140036390  bscore/BSTObjectArena.h:154
// A read-only word at offset 0x38.
struct DwordAt38
{
    uint64_t unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
    uint64_t unk20;   // 20
    uint64_t unk28;   // 28
    uint64_t unk30;   // 30
    uint32_t unk38;   // 38
};

uint32_t BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_QSize(DwordAt38* self)
{
    return self->unk38;
}

// @f4 0x1400363a0  bscore/BSTScatterTable.h:163
extern uint8_t BSTScatterTableKernel_deadbeef[];

// Returns the address of a static object.
void* BSTScatterTableKernel_QTerminatorAddr_BGSAnimationSubGraphDataSingleton()
{
    return BSTScatterTableKernel_deadbeef;
}

// @f4 0x1400363b0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_unsigned_int_QValue {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_unsigned_int_QValue(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_unsigned_int_QValue

// @f4 0x1400363c0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSAnimationSubGraphDataSingleton {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_BGSAnimationSubGraphDataSingleton(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSAnimationSubGraphDataSingleton

// @f4 0x1400363d0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400364e0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_Remove {
// A dynamic array of pointers: the heap block followed by the element count.
struct PointerArray : BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

// An object whose array of pointers starts after one word.
struct ArrayOwner
{
    void* unk00;
    PointerArray array;
};

// Removes count elements starting at first, shifting the rest down.
void BSTArray_BGSKeyword_BSScrapArrayAllocator_Remove(ArrayOwner* owner, uint32_t aiIndex, uint32_t aiHowMany)
{
    PointerArray* array = &owner->array;
    if (aiHowMany == array->base.size)
    {
        if (array->data != 0)
            array->base.size = 0;
    }
    else
    {
        array->base.MoveItems(array->data, aiIndex, aiIndex + aiHowMany,
                              array->base.size - aiIndex - aiHowMany, 8);
        array->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_Remove

// @f4 0x140036550  bscore/BSTArray.inl:1040
namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_Remove {
extern "C" void BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* array, uint32_t index, uint32_t count);

// src: Fallout 4 1.10.163 disassembly
void RemoveRange(BSTArrayHeapAllocator* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(array + 1);
    const uint32_t size = base->size;

    if (aiHowMany == size) {
        if (array->data) {
            BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(array, 0, size);
            base->size = 0;
        }
    } else {
        BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(array, aiIndex, aiHowMany);
        base->MoveItems(array->data, aiIndex, aiIndex + aiHowMany,
                        base->size - aiIndex - aiHowMany, 0x70);
        base->size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_Remove

// @f4 0x1400365e0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_RemoveAt {
class BGSKeyword;

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1400365e0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<const BGSKeyword*> BSTArray<const BGSKeyword*, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<const BGSKeyword*>);
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_RemoveAt

// @f4 0x140036680  bscore/BSTArray.inl:1076
typedef uint8_t ArrayElement[0x70];

struct EraseArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern "C" void BSTArray_SubGraphData_BSTArrayHeapAllocator_Remove(EraseArray* array, uint32_t index, uint32_t count);

ArrayElement** BSTArray_SubGraphData_BSTArrayHeapAllocator_Remove_erase_iterator(EraseArray* array, ArrayElement** result,
                                           ArrayElement* const* position)
{
    const uint32_t index = static_cast<uint32_t>(
        *position - static_cast<ArrayElement*>(array->allocator.data));

    BSTArray_SubGraphData_BSTArrayHeapAllocator_Remove(array, index, 1);
    if (array->base.size == 0) {
        *result = 0;
        return result;
    }

    *result = static_cast<ArrayElement*>(array->allocator.data) + index;
    return result;
}

// @f4 0x140036710  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint_BSTDefaultScatterTable {
extern "C" {
    void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t v, uint32_t z);
    void BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage(void* a, void* b, uint32_t c, void* d, void* e);
}

void BSTHashMapBase_RemoveAt_uint_BSTDefaultScatterTable(char* self, uint32_t* aKey, void* v)
{
    char* q = self + 8;
    uint32_t out;
    BSCRC32_GenerateCRC_2(&out, *aKey, 0);
    void* local = v;
    BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage(q, *(void**)(q + 0x20), out, aKey, &local);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_BSTDefaultScatterTable

// @f4 0x140036770  bscore/BSTScatterTable.h:681
void BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_BSTScatterTableHeapAllocator_8(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage(object, source, count, context, copy);
}

// @f4 0x1400367a0  bscore/BSTScatterTable.h:1150
extern "C" {
    void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t v, uint32_t z);
    void BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage(void* a, void* b, uint32_t c, void* d, void* e);
}

void BSTScatterTableBase_RemoveAtImpl_uint_BSTScatterTableHeapAllocator(char* self, uint32_t* p, void* v)
{
    uint32_t out;
    BSCRC32_GenerateCRC_2(&out, *p, 0);
    void* local = v;
    BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage(self, *(void**)(self + 0x20), out, p, &local);
}

// @f4 0x140036800  bscore/BSTArray.inl:1121
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_RemoveFast_BSTArrayIterator {
class ScrapHeap;
class BGSKeyword;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<const BGSKeyword*, BSScrapArrayAllocator> KeywordArray;
typedef BSTArrayIterator<const BGSKeyword*> KeywordIterator;

template<>
// src: PC_PDB_2019 0x140036800
KeywordIterator KeywordArray::RemoveFast(KeywordIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(const BGSKeyword*));
    --size;
    return KeywordIterator(*this, index);
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140036890  bscore/BSTArray.inl:1146
struct PointerArrayOwner {
    uint64_t prefix;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

// src: BSTArrayBase::MoveItems call and element count update.
void RemovePointerArrayItems(PointerArrayOwner* self, uint32_t index, uint32_t count)
{
    BSTArrayBase& array = self->array;
    const uint32_t size = array.size;
    const uint32_t remaining = size - index - count;
    const uint32_t moveCount = remaining < count ? remaining : count;
    array.MoveItems(self->allocator.data, index, size - moveCount, moveCount, 8);
    array.size -= count;
}

// @f4 0x1400368f0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
extern "C" void BSTArray_SubGraphData_BSTArrayHeapAllocator_RemoveFast(BSTArrayHeapAllocator* array, uint32_t index, uint32_t count);

// src: inserts an element at the supplied position and returns its address through result.
uint8_t** InsertArrayElement(BSTArrayHeapAllocator* array, uint8_t** result, uint8_t* const* aWhere)
{
    const uint32_t index = static_cast<uint32_t>(
        (*aWhere - static_cast<uint8_t*>(array->data)) / 0x70);
    BSTArray_SubGraphData_BSTArrayHeapAllocator_RemoveFast(array, index, 1);

    if (reinterpret_cast<const BSTArrayBase*>(array + 1)->size == 0) {
        *result = 0;
        return result;
    }

    *result = static_cast<uint8_t*>(array->data) + static_cast<uint64_t>(index) * 0x70;
    return result;
}
}   // namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140036980  bscore/BSTArray.inl:1146
namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_RemoveFast_uint {
extern "C" void BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(void* array, uint32_t index, uint32_t count);

void BSTArray_SubGraphData_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    BSTArrayHeapAllocator* heap = static_cast<BSTArrayHeapAllocator*>(array);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(heap + 1);

    const uint32_t remaining = base->size - aiIndex - aiHowMany;
    const uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;

    BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(array, aiIndex, aiHowMany);
    base->MoveItems(heap->data, aiIndex, base->size - moveCount, moveCount, 0x70);
    base->size -= aiHowMany;
}
}   // namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x140036a00  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve {
// BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve: hands out the next free slot of a pool that keeps its slots in linked blocks of 32, taking a block
// from the free list or the allocator when the current one is full. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void** BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve();

    uint8_t unknown000[0x10];
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** cursor;
    SlotBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotPool* pool, uint32_t size);

void** SlotPool::BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve()
{
    if (!current || cursor == current->slots + 32)
    {
        SlotBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(this, sizeof(SlotBlock)));
        if (block)
        {
            block->next = 0;
            *tail = block;
            tail = &block->next;
        }
        current = block;
        cursor = block->slots;
        if (!first)
            first = block;
    }
    ++count;
    return cursor++;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140036a90  bscore/BSTArray.inl:451
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_SetAllocSize {
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void UintArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 4  /* sizeof(uint) */);
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140036ad0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_SetAllocSize {
template<int N> class BSTSmallArrayHeapAllocator {};

extern "C" void BSTArrayBase_SetAllocSize(void* a, void* b, uint32_t c, uint32_t d, uint32_t e);

void BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_SetAllocSize(char* self, uint32_t aiAllocSize)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > f((BSTSmallArrayHeapAllocator<8>*)self);
    BSTArrayBase_SetAllocSize(self + 0x10, &f, *(uint32_t*)self & 0x7fffffff, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_SetAllocSize

// @f4 0x140036b10  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_SetAllocSize {
template<int N> class BSTSmallArrayHeapAllocator {};

extern "C" void BSTArrayBase_SetAllocSize(void* a, void* b, uint32_t c, uint32_t d, uint32_t e);

void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_SetAllocSize(char* self, uint32_t aiAllocSize)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > f((BSTSmallArrayHeapAllocator<8>*)self);
    BSTArrayBase_SetAllocSize(self + 0x10, &f, *(uint32_t*)self & 0x7fffffff, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_SetAllocSize

// @f4 0x140036b50  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_SetAllocSize {
struct BSFixedString;  // BSFixedString
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFixedString, BSScrapArrayAllocator>
struct BSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSFixedStringArrayScrap::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 8  /* sizeof(BSFixedString) */);
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140036ba0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton_2 {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton_2

// @f4 0x140036d30  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSAnimationSubGraphDataSingleton_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BGSAnimationSubGraphDataSingleton_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSAnimationSubGraphDataSingleton_2

// @f4 0x140036dc0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:74
namespace ns_RaceSubGraphData_SetOwnedRace {
// Adds the value to the owner's small list (+0x1e0, BSTSmallArray of 32-bit values with 8 bytes inline) only
// while the list is still empty. Real names unknown.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// src: modding community (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class LocalBSTSmallArray : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    void push_back(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N> > functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity & 0x7FFFFFFF, sizeof(T));
        if (index != 0xFFFFFFFF) {
            T* items = (this->capacity & 0x80000000) ? (T*)this->local : (T*)this->heap;
            new (&items[index]) T(value);
        }
    }
};

struct Owner
{
    void AddFirst(uint32_t value);

    char unk000[0x1e0];
    LocalBSTSmallArray<uint32_t, 8> values;   // 1e0
};

void Owner::AddFirst(uint32_t aOwnerRaceC)
{
    if (values.empty())
        values.push_back(aOwnerRaceC);
}
}   // namespace ns_RaceSubGraphData_SetOwnedRace

// @f4 0x140036e70  bscore/BSTArray.inl:1300
namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_Swap {
extern "C" void BSTArrayInternal_SwapElements(void* a, void* b, void* c, uint32_t d);

void BSTArray_SubGraphData_BSTArrayHeapAllocator_Swap(void** pp, uint32_t aiIndex1, uint32_t aiIndex2)
{
    char local[0x70];
    char* base = (char*)pp[0];
    BSTArrayInternal_SwapElements(base + (uint64_t)aiIndex1 * 0x70, base + (uint64_t)aiIndex2 * 0x70, local, 0x70);
}
}   // namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_Swap

// @f4 0x140036eb0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_SubGraphData_112_Swap {
extern void BSTArrayInternal_SwapElements(void*, void*, void*, uint32_t);
void BSTArrayInternal_SwapItems_SubGraphData_112_Swap(void* apItem1, void* apItem2)
{
    char tempBuffer[0x70];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 0x70);
}
}   // namespace ns_BSTArrayInternal_SwapItems_SubGraphData_112_Swap

// @f4 0x140036fa0  bscore/BSTObjectArena.h:555
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x1429a2260  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSubGraphDataSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSubGraphDataSingleton();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSubGraphDataSingleton()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSubGraphDataSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSubGraphDataSingleton

// @f4 0x1429a2270  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSubGraphDataSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSubGraphDataSingleton();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSubGraphDataSingleton()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSubGraphDataSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSubGraphDataSingleton

// @f4 0x1429a2280  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSAnimationSubGraphDataSingleton[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAnimationSubGraphDataSingleton()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAnimationSubGraphDataSingleton, 0);
}

// @f4 0x142b524f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSubGraphDataSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSubGraphDataSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSubGraphDataSingleton

// @f4 0x142b52500
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSubGraphDataSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSubGraphDataSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSubGraphDataSingleton
