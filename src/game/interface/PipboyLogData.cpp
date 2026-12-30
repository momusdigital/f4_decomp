// Functions of game/interface/PipboyLogData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include "shared/ChainTarget.h"
#include "shared/EntryManager.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/PipboyDataGroup.h"
#include "BSTEventSink.h"
#include "fields/PipboyLogData.h"

// @f4 0x140c1db40  game/interface/PipboyLogData.cpp:99
typedef uint64_t code_t(...);


extern uint64_t BSTScatterTableKernel_deadbeef_BSFixedString_PipboyObject;
extern uint64_t PTR_PipboyLogData_vftable_PipboyDataGroup;
extern uint64_t PTR_PipboyLogData_vftable_BSTEventSink;
uint64_t * PipboyDataGroup_ctor(void);

uint64_t * PipboyLogData_ctor(uint64_t *self,uint64_t arThrottleManager,uint64_t arStatTypeList)
{
  PipboyDataGroup_ctor();
  *(0x14 + self) = arStatTypeList;
  *self = (uint64_t)(&PTR_PipboyLogData_vftable_PipboyDataGroup);
  self[0x13] = (uint64_t)(&PTR_PipboyLogData_vftable_BSTEventSink);
  *(uint64_t *)((int64_t)self + 0xb4) = 0;
  self[0x18] = (uint64_t)(&BSTScatterTableKernel_deadbeef_BSFixedString_PipboyObject);
  ((fields::PipboyLogData *)self)->StatMap_uiLastFree = 0;
  self[0x1a] = 0;
  return self;
}

// @f4 0x140c1dbb0  game/interface/PipboyLogData.cpp:122
namespace ns_PipboyLogData_Populate {
struct PipboyLogData;
struct Object2;
struct Object3;

struct PipboyLogData
{
    uint8_t pad0[0x98];
    unsigned char m98;
    uint8_t pad99[0x7];
    void* rStatTypeArray;
    uint8_t pada8[0xc];
    int StatMap_uiSize;
    int StatMap_uiFree;
    int StatMap_uiLastFree;
    uint8_t padc0[0x10];
    void* StatMap_pTable;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object3
{
    int m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern int MemoryManager_Instance_uiinitFence;
extern int PipboyLogData_VisibleStatTypes;
extern unsigned char PipboyLogData_PopulateStatsVisitor_vftable[];
extern uint64_t TESTrackedEvents_StatCategories[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char PipboyLogData_StatTypeNameKeySC[];
extern unsigned char PipboyLogData_StatArrayKeySC[];
void* MiscStatManager_VisitStats(void*);
void* TESObjectREFR_Events_RegisterForTrackedStatsEvent(void*);
void* PipboyArray_ctor(void*, void*);
void* PipboyArray_Clear(void*);
void* PipboyArray_AddElement(void*, void*);
void* BSTScatterTableKernel_NoOpFunctor_BSFixedString_PipboyObject(void*, void*);
void* PipboyObject_CreateMember_BSFixedStringCS(void*, void*, void*);
void* PipboyObject_ctor(void*, void*);
void* PipboyObject_AddMember(void*, void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void PipboyLogData_Populate(PipboyLogData* apThis)
{
    StackObj20 populateVisitor;
    void* result;
    void* result2;
    void* value4;
    int value5;
    Object2* cur;
    int cur2;
    void* result3;
    void* result4;
    void* value10;
    int value13;
    int64_t count;
    Object3* cur4;
    void* value16;
    void* result5;
    void* result6;
    void* value22;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    void* value28;
    void* result12;
    void* result13;
    void* result14;
    void* value;
    if (apThis != 0)
    {
        value = &apThis->m98;
    }
    else
    {
        value = 0;
    }
    result = TESObjectREFR_Events_RegisterForTrackedStatsEvent(value);
    result2 = PipboyArray_Clear(apThis->rStatTypeArray);
    Object2* value11;
    if (apThis->StatMap_pTable != 0)
    {
        if (apThis->StatMap_uiSize == 0)
        {
            goto L_91;
        }
        value4 = apThis->StatMap_pTable;
        value5 = apThis->StatMap_uiSize;
        cur = (Object2*)value4;
        cur2 = value5;
        do
        {
            cur2 = cur2 - 1;
            if (cur->m10 != 0)
            {
                result3 = BSTScatterTableKernel_NoOpFunctor_BSFixedString_PipboyObject(cur, (uint8_t*)cur + 8);
                cur->m10 = 0;
                result4 = BSFixedString_dtor(cur);
            }
            cur = (Object2*)((uint8_t*)cur + 0x18);
        } while (cur2 != 0);
        value11 = cur;
    }
    else
    {
        value10 = apThis->StatMap_pTable;
        apThis->StatMap_uiSize = 0;
        value11 = (Object2*)value10;
    }
L_91:
    value13 = apThis->StatMap_uiSize;
    cur4 = (Object3*)&PipboyLogData_VisibleStatTypes;
    count = 5;
    apThis->StatMap_uiFree = value13;
    apThis->StatMap_uiLastFree = value13;
    do
    {
        value16 = apThis->rStatTypeArray;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            result5 = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        result6 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x98, 0, 0);
        if (result6 != 0)
        {
            result7 = PipboyObject_ctor(result6, value16);
            value22 = result7;
        }
        else
        {
            value22 = 0;
        }
        result8 = PipboyArray_AddElement(value16, value22);
        result9 = PipboyObject_CreateMember_BSFixedStringCS(value22, PipboyLogData_StatTypeNameKeySC, (void*)TESTrackedEvents_StatCategories[cur4->m0]);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            result10 = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        result11 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x80, 0, 0);
        if (result11 != 0)
        {
            result12 = PipboyArray_ctor(result11, value22);
            value28 = result12;
        }
        else
        {
            value28 = 0;
        }
        result13 = PipboyObject_AddMember(value22, PipboyLogData_StatArrayKeySC, value28);
        cur4 = (Object3*)((uint8_t*)cur4 + 4);
        count = count - 1;
    } while (count != 0);
    populateVisitor.m8 = apThis;
    populateVisitor.m0 = PipboyLogData_PopulateStatsVisitor_vftable;
    result14 = MiscStatManager_VisitStats(&populateVisitor);
}
}   // namespace ns_PipboyLogData_Populate

// @f4 0x140c1dd90  game/interface/PipboyLogData.cpp:106
namespace ns_PipboyLogData_DoClearData {
// A pooled, case-insensitive game string.  src: modding community
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct LogValue;
struct LogEntry {
    BSFixedString key;
    uint64_t value;
    LogEntry* next;
};

void PipboyArray_Clear(LogValue* root);
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_PipboyObject(LogEntry* entry, uint64_t* value);

struct PipboyLogData {
    void DoClearData();

    uint8_t unk00[0xa0];
    LogValue* root;
    uint8_t unka8[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t StatMap_pTerminator;
    uint64_t unkc8;
    LogEntry* entries;
};

// Releases the value tree and clears the log map.
void PipboyLogData::DoClearData() {
    PipboyArray_Clear(root);
    LogEntry* entry = entries;
    if (entry) {
        for (uint32_t remaining = capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_PipboyObject(entry, &entry->value);
                entry->next = 0;
                entry->key.~BSFixedString();
            }
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace ns_PipboyLogData_DoClearData

// @f4 0x140c1de30  game/interface/PipboyLogData.cpp:115
uint32_t TESObjectREFR_Events_UnregisterForTrackedStatsEvent(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyLogData_DoClearSink(char* self)
{
    if (self != 0) {
        return TESObjectREFR_Events_UnregisterForTrackedStatsEvent((self + 0x98));
    }
    return TESObjectREFR_Events_UnregisterForTrackedStatsEvent(self);
}

// @f4 0x140c1de50  game/interface/PipboyLogData.cpp:163
void PipboyLogData_UpdateStat(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyLogData_ProcessEvent(char* self, char* evt)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((evt + 0x8));
    PipboyLogData_UpdateStat((self - 0x98), evt, value1);
    return 0;
}

// @f4 0x140c1dee0  game/interface/PipboyLogData.cpp:144
namespace ns_PipboyLogData_UpdateStat {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);
}

template <class T>
class PipboyPrimitiveValue {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void OnValueChanged();
    uint64_t pad08[2];
    T value;
};

class PipboyObject {
public:
    template <class T>
    T* GetMember(BSFixedString const& name);
};

extern "C" const BSFixedString PipboyLogData_StatValueKeySC;

class PipboyArray;

struct StatEntry {
    void* key;
    PipboyObject* value;
    StatEntry* next;
};

struct StatHashMap {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    StatEntry* pSentinel;
    uint64_t pad20;
    StatEntry* pEntries;

    __forceinline StatEntry* FindEntry(BSFixedString const& arId) {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)arId.pData, 0);
        if (!pEntries) return 0;
        StatEntry* entry = &pEntries[crc & (uiSize - 1)];
        if (!entry || !entry->next) return 0;

        StatEntry* res = 0;
        do {
            if (entry->key == arId.pData) { res = entry; break; }
            entry = entry->next;
        } while (entry && entry != pSentinel);
        return res;
    }
};



class TESTrackedStatsEvent;

class PipboyLogData : public PipboyDataGroup, public BSTEventSink<TESTrackedStatsEvent> {
public:
    PipboyArray& rStatTypeArray;
    StatHashMap StatMap;

private:
    void UpdateStat(BSFixedString const& arId, int aiValue);
};

// src: PC_PDB_2019 0x140c1dee0
void PipboyLogData::UpdateStat(BSFixedString const& arId, int aiValue) {
    StatEntry* entry = StatMap.FindEntry(arId);
    if (entry && entry->value) {
        PipboyPrimitiveValue<int>* pVal = entry->value->GetMember<PipboyPrimitiveValue<int> >(PipboyLogData_StatValueKeySC);
        if (pVal->value != aiValue) {
            pVal->value = aiValue;
            pVal->OnValueChanged();
        }
    }
}
}   // namespace ns_PipboyLogData_UpdateStat

// @f4 0x140c1dfd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyLogData_lambda_452cde9b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyLogData_lambda_452cde9b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyLogData_lambda_452cde9b_operator_call

// @f4 0x140c1e050  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyLogData_lambda_90a71de8_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c1e0e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyLogData_lambda_91ebde67_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyLogData_lambda_91ebde67_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PipboyLogData_lambda_91ebde67_operator_call

// @f4 0x140c1e130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyLogData_lambda_91ebde67_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyLogData_lambda_91ebde67_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyLogData_lambda_91ebde67_helper_func_cdecl

// @f4 0x140c1e1b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyLogData_lambda_53d9f14f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyLogData_lambda_53d9f14f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyLogData_lambda_53d9f14f_operator_call

// @f4 0x140c1e1d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyLogData_lambda_53d9f14f_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyLogData_lambda_53d9f14f_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyLogData_lambda_53d9f14f_helper_func_cdecl

// @f4 0x140c1e200  bscore/BSTScatterTable.h:342
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_PipboyObject_PipboyLogData(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_PipboyObject_PipboyLogData(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}

// @f4 0x140c1e270  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_NoOpPreviousValueFunctor {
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
void BSTScatterTableKernel_ConstructEntry_PipboyObject(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_PipboyObject(ScatterEntry* a_entries);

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
	bool BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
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
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_PipboyObject(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_PipboyObject(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_PipboyObject(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_NoOpPreviousValueFunctor

// @f4 0x140c1e3e0  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BSFixedString_PipboyObject(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_PipboyObject_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSFixedString_PipboyObject(table);
    }
}

// @f4 0x140c1e520  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_PipboyObject_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_PipboyObject_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_PipboyObject_ctor

// @f4 0x140c1e550  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_PipboyObject(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_PipboyObject(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x140c1e5d0
namespace ns_PipboyLogData_scalar_deleting_dtor {
struct PipboyLogData;

struct PipboyLogData
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
    uint8_t pad61[0x37];
    void* m98; // +0x98
    uint8_t pada0[0x10];
    unsigned char mb0; // +0xb0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char PipboyDataGroup_vftable[];
extern unsigned char BSTEventSink_TESTrackedStatsEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* BSTEventSource_PipboyValueChangedEvent_dtor(void*);
void* BSTScatterTableBase_dtor_BSFixedString_PipboyObject(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyLogData_scalar_deleting_dtor(PipboyLogData* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BSFixedString_PipboyObject(&apArg1->mb0, apArg2);
    apArg1->m98 = BSTEventSink_TESTrackedStatsEvent_vftable;
    apArg1->m0 = PipboyDataGroup_vftable;
    DeleteCriticalSection(&apArg1->m60);
    BSTEventSource_PipboyValueChangedEvent_dtor(&apArg1->m8);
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
}   // namespace ns_PipboyLogData_scalar_deleting_dtor

// @f4 0x140c1e660  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_PipboyObject {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedString_PipboyObject(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_PipboyObject

// @f4 0x140c1e6e0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_PipboyObject {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_PipboyObject(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PipboyObject

// @f4 0x140c1e740  bscore/BSTScatterTable.h:301
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_PipboyObject_PipboyLogData_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_PipboyObject_PipboyLogData_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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

// @f4 0x140c1e7a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_PipboyObject {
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

bool BSTScatterTableBase_GetAtImpl_BSFixedString_PipboyObject(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_PipboyObject

// @f4 0x140c1e840  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, PipboyObject*>: one slot of the hash table.
struct BSFixedStringPipboyObjectEntry {
    void* key;
    void* value;
    BSFixedStringPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values PipboyObject*: the counts of a hash table.
struct BSFixedStringPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringPipboyObjectEntry* GetNewEntry(BSFixedStringPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringPipboyObjectEntry* BSFixedStringPipboyObjectEntryKernel::GetNewEntry(BSFixedStringPipboyObjectEntry* entries)
{
    BSFixedStringPipboyObjectEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x140c1e920  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_PipboyObject {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BSFixedString_PipboyObject();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSFixedString_PipboyObject() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_PipboyObject

// @f4 0x140c1ea40  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BSFixedString_PipboyObject(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BSFixedString_PipboyObject(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_BSTScatterTableHeapAllocator

// @f4 0x140c1eb90  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_PipboyObject(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_PipboyObject_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_PipboyObject_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSFixedString_PipboyObject(map);
}

// @f4 0x142a8fb70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogData

// @f4 0x142a8fb80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogData

// @f4 0x142a8fb90  game/interface/PipboyLogData.cpp:41
namespace ns_init_PipboyLogData_StatArrayKeySC {
class BSFixedString;

extern BSFixedString PipboyLogData_StatArrayKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyLogData_StatArrayKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStatArrayFixedString()
{
    BSFixedString_ctor_char(&PipboyLogData_StatArrayKeySC, "statArray");
    atexit_atonexit(atexit_PipboyLogData_StatArrayKeySC);
}
}   // namespace ns_init_PipboyLogData_StatArrayKeySC

// @f4 0x142a8fbc0  game/interface/PipboyLogData.cpp:42
struct BSFixedString;
extern BSFixedString PipboyLogData_StatNameKeySC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyLogData_StatNameKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int init_PipboyLogData_StatNameKeySC()
{
    BSFixedString_ctor_char(&PipboyLogData_StatNameKeySC, "text");
    return atexit_atonexit(atexit_PipboyLogData_StatNameKeySC);
}

// @f4 0x142a8fbf0  game/interface/PipboyLogData.cpp:43
namespace ns_init_PipboyLogData_StatShowIfZeroKeySC {
class BSFixedString;

extern BSFixedString PipboyLogData_StatShowIfZeroKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyLogData_StatShowIfZeroKeySC();

// src: The initializer's string literal supplies the name.
void InitializeShowIfZeroFixedString()
{
    BSFixedString_ctor_char(&PipboyLogData_StatShowIfZeroKeySC, "showIfZero");
    atexit_atonexit(atexit_PipboyLogData_StatShowIfZeroKeySC);
}
}   // namespace ns_init_PipboyLogData_StatShowIfZeroKeySC

// @f4 0x142a8fc20  game/interface/PipboyLogData.cpp:40
namespace ns_init_PipboyLogData_StatTypeNameKeySC {
struct BSFixedString;
extern BSFixedString PipboyLogData_StatTypeNameKeySC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyLogData_StatTypeNameKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int init_PipboyLogData_StatTypeNameKeySC()
{
    BSFixedString_ctor_char(&PipboyLogData_StatTypeNameKeySC, "text");
    return atexit_atonexit(atexit_PipboyLogData_StatTypeNameKeySC);
}
}   // namespace ns_init_PipboyLogData_StatTypeNameKeySC

// @f4 0x142a8fc50  game/interface/PipboyLogData.cpp:44
namespace ns_init_PipboyLogData_StatValueKeySC {
struct BSFixedString;
extern BSFixedString PipboyLogData_StatValueKeySC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyLogData_StatValueKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int init_PipboyLogData_StatValueKeySC()
{
    BSFixedString_ctor_char(&PipboyLogData_StatValueKeySC, "value");
    return atexit_atonexit(atexit_PipboyLogData_StatValueKeySC);
}
}   // namespace ns_init_PipboyLogData_StatValueKeySC

// @f4 0x142a8fc80  bsanimation/BSSubGraphDataTypes.h:71
struct SubgraphIdentifier; // src: PDB 1.10.155

extern SubgraphIdentifier *SubgraphIdentifier_ctor_uint64(void *a1, int a2); // src: PDB 1.10.155
extern unsigned char EmptyIdentifierSC_PipboyLogData[];

SubgraphIdentifier *init_SubgraphDataUtils_EmptyIdentifierSC_PipboyLogData(void) // src: PDB 1.10.155
{
    return SubgraphIdentifier_ctor_uint64(&EmptyIdentifierSC_PipboyLogData, 0);
}

// @f4 0x142a8fc90  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyLogData {
extern float fHk2BSScaleSC_PipboyLogData;
extern float fBS2HkScaleSC_PipboyLogData;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyLogData()
{
    fBS2HkScaleSC_PipboyLogData = 1.0f / fHk2BSScaleSC_PipboyLogData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyLogData

// @f4 0x142a8fcb0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyLogData {
extern float fBS2HkScaleSC_PipboyLogData;
extern float vBS2HkScaleSC_PipboyLogData;
extern float vBS2HkScaleSC_m128_f32_1_PipboyLogData;
extern float vBS2HkScaleSC_m128_f32_2_PipboyLogData;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboyLogData()
{
    vBS2HkScaleSC_PipboyLogData = fBS2HkScaleSC_PipboyLogData;
    vBS2HkScaleSC_m128_f32_1_PipboyLogData = fBS2HkScaleSC_PipboyLogData;
    vBS2HkScaleSC_m128_f32_2_PipboyLogData = fBS2HkScaleSC_PipboyLogData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyLogData

// @f4 0x142a8fce0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyLogData {
extern float fHk2BSScaleSC_PipboyLogData;
extern float vHk2BSScaleSC_PipboyLogData;
extern float vHk2BSScaleSC_m128_f32_1_PipboyLogData;
extern float vHk2BSScaleSC_m128_f32_2_PipboyLogData;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyLogData()
{
    vHk2BSScaleSC_PipboyLogData = fHk2BSScaleSC_PipboyLogData;
    vHk2BSScaleSC_m128_f32_1_PipboyLogData = fHk2BSScaleSC_PipboyLogData;
    vHk2BSScaleSC_m128_f32_2_PipboyLogData = fHk2BSScaleSC_PipboyLogData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyLogData

// @f4 0x142bd2af0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogData()
{
}

// @f4 0x142bd2b00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogData

// @f4 0x142bd2b10
namespace ns_atexit_PipboyLogData_StatArrayKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatArrayKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyLogData_StatArrayKeySC() { BSFixedString_dtor(&PipboyLogData_StatArrayKeySC); }
}   // namespace ns_atexit_PipboyLogData_StatArrayKeySC

// @f4 0x142bd2b20
namespace ns_atexit_PipboyLogData_StatNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyLogData_StatNameKeySC() { BSFixedString_dtor(&PipboyLogData_StatNameKeySC); }
}   // namespace ns_atexit_PipboyLogData_StatNameKeySC

// @f4 0x142bd2b30
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatShowIfZeroKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyLogData_StatShowIfZeroKeySC() { BSFixedString_dtor(&PipboyLogData_StatShowIfZeroKeySC); }

// @f4 0x142bd2b40
namespace ns_atexit_PipboyLogData_StatTypeNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatTypeNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyLogData_StatTypeNameKeySC() { BSFixedString_dtor(&PipboyLogData_StatTypeNameKeySC); }
}   // namespace ns_atexit_PipboyLogData_StatTypeNameKeySC

// @f4 0x142bd2b50
namespace ns_atexit_PipboyLogData_StatValueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatValueKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyLogData_StatValueKeySC() { BSFixedString_dtor(&PipboyLogData_StatValueKeySC); }
}   // namespace ns_atexit_PipboyLogData_StatValueKeySC
