// Functions of bspathfinding/MovementAgent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "shared/StaticObject.h"
#include "IMovementState.h"
#include "shared/BSIntToType.h"
#include "shared/FixedStr.h"
#include "MemoryManager.h"
#include "shared/ScatterEntry.h"
#include "types/MovementAgent.h"

// @f4 0x1424e6cc0  bspathfinding/MovementAgent.cpp:23
namespace ns_MovementAgent_ctor {

// A movement agent: the virtual table, the intrusive reference count it inherits,
// and the movement state it delegates to. (// src: PDB 1.10.155)
struct MovementAgent
{
	void *__vftable;

	struct IntrusiveRefCount
	{
		unsigned int uiRefCount;
		IntrusiveRefCount() : uiRefCount(0) {}
	} refCount;

	const IMovementState *pMovementState;

	MovementAgent();
};

extern "C" const unsigned char MovementAgent_vftable[];
const IMovementState *BSTSingletonImplicit_NullMovementState_QInstance();

// MovementAgent::MovementAgent (// src: PDB 1.10.155)
MovementAgent::MovementAgent()
{
	this->__vftable = (void *)MovementAgent_vftable;
	this->pMovementState = BSTSingletonImplicit_NullMovementState_QInstance();
}
}   // namespace ns_MovementAgent_ctor

// @f4 0x1424e6d00  bspathfinding/MovementAgent.cpp:29
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char MovementAgent_vftable[];
}

void MovementAgent_dtor(void* self)
{
    *(void**)self = MovementAgent_vftable;
}

// @f4 0x1424e6d20  bspathfinding/MovementAgent.cpp:36
namespace ns_MovementAgent_RegisterWithController {
class MovementAgent;

void MovementAgent_RegisterWithController(MovementAgent*)
{
}
}   // namespace ns_MovementAgent_RegisterWithController

// @f4 0x1424e6d30  bspathfinding/MovementAgent.cpp:67
namespace ns_MovementAgent_GetDebugRenderingInterface {
class MovementHandlerAgentAnimationDriven;

int MovementAgent_GetDebugRenderingInterface(const MovementHandlerAgentAnimationDriven*)
{
    return 0;
}
}   // namespace ns_MovementAgent_GetDebugRenderingInterface

// @f4 0x1424e6d40  bspathfinding/MovementAgent.cpp:41


void MovementAgent::Activate()
{
}


// @f4 0x1424e6d50  bspathfinding/MovementAgent.cpp:47
namespace ns_MovementAgent_Init {
class MovementHandlerAgentAnimationDriven;

void MovementAgent_Init(MovementHandlerAgentAnimationDriven*)
{
}
}   // namespace ns_MovementAgent_Init

// @f4 0x1424e6d60  bspathfinding/MovementAgent.cpp:52
namespace ns_MovementAgent_Kill {
class MovementHandlerAgentAnimationDriven;

void MovementAgent_Kill(MovementHandlerAgentAnimationDriven*)
{
}
}   // namespace ns_MovementAgent_Kill

// @f4 0x1424e6d70  bspathfinding/MovementAgent.cpp:57
class MovementHandlerAgentPlayerControls;

void MovementAgent_Deactivate(MovementHandlerAgentPlayerControls*)
{
}

// @f4 0x1424e6d80  bspathfinding/MovementAgent.cpp:62
class MovementAgent;

void MovementAgent_UnregisterWithController(MovementAgent*)
{
}

// @f4 0x1424e6d90  bspathfinding/MovementAgent.cpp:74
namespace ns_MovementAgent_SaveGame {
class MovementAgent;

void MovementAgent_SaveGame(MovementAgent*)
{
}
}   // namespace ns_MovementAgent_SaveGame

// @f4 0x1424e6da0  bspathfinding/MovementAgent.cpp:81
class MovementHandlerAgentDirectControl;

void MovementAgent_LoadGame(MovementHandlerAgentDirectControl*)
{
}

// @f4 0x1424e6db0  bspathfinding/MovementAgent.cpp:85
namespace ns_MovementAgent_FinishLoadGame {
class MovementHandlerAgentAnimationDriven;

void MovementAgent_FinishLoadGame(MovementHandlerAgentAnimationDriven*)
{
}
}   // namespace ns_MovementAgent_FinishLoadGame

// @f4 0x1424e6dc0  bspathfinding/MovementAgent.cpp:109
namespace ns_MovementAgent_RegisterSaveType {
extern int32_t kRegisteredTypes_uiLastFree_MovementAgent;
extern uint32_t S4_MovementAgent;
extern uint8_t BSTScatterTableKernel_deadbeef_uchar_64[];
extern char kRegisteredTypes_at_8_MovementAgent[];
extern void* kRegisteredTypes_uiSize_MovementAgent;
extern void* __restrict kRegisteredTypes_pTerminator_MovementAgent;
extern void* __restrict kRegisteredTypes_pTable_MovementAgent;
void* BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent_2(void*, void*, void*) throw();
void* atexit_atonexit(void (*)(), void*);
void atexit_anonymous_namespace_QRegisteredAgentTypesMap_kRegisteredTypes();

void MovementAgent_RegisterSaveType(unsigned char aucSaveType, void* asAgentType)
{
    if ((S4_MovementAgent & 0x1) == 0)
    {
        kRegisteredTypes_uiSize_MovementAgent = 0;
        kRegisteredTypes_uiLastFree_MovementAgent = 0;
        S4_MovementAgent = S4_MovementAgent | 1u;
        kRegisteredTypes_pTerminator_MovementAgent = BSTScatterTableKernel_deadbeef_uchar_64;
        kRegisteredTypes_pTable_MovementAgent = 0;
        atexit_atonexit(atexit_anonymous_namespace_QRegisteredAgentTypesMap_kRegisteredTypes, asAgentType);
    }
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent_2(kRegisteredTypes_at_8_MovementAgent, &aucSaveType, asAgentType);
}
}   // namespace ns_MovementAgent_RegisterSaveType

// @f4 0x1424e6e30  bspathfinding/MovementAgent.cpp:123
namespace ns_MovementAgent_GetTypeFromSaveType {
// src: PC_PDB_2019 0x1424e6e30
// MovementAgent::GetTypeFromSaveType

typedef class { public: void* pData; } BSFixedString;
typedef class {
public:
    static bool GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString& arsAgentType);
} MovementAgent;

extern "C" {
extern unsigned int S4_MovementAgent;
extern unsigned __int64 kRegisteredTypes_uiSize_MovementAgent;
extern unsigned int kRegisteredTypes_uiLastFree_MovementAgent;
extern unsigned __int64 kRegisteredTypes_pTable_MovementAgent;
extern void* kRegisteredTypes_pTerminator_MovementAgent;
extern unsigned char BSTScatterTableKernel_deadbeef_uchar_64;
extern void atexit_anonymous_namespace_QRegisteredAgentTypesMap_kRegisteredTypes_address(void);
extern unsigned char kRegisteredTypes_at_8_MovementAgent;
extern bool BSTScatterTableBase_GetAtImpl_uchar_64(void* self, unsigned char const& key, BSFixedString& out);
}

bool MovementAgent::GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString& arsAgentType)
{
    if ((S4_MovementAgent & 1) == 0) {
        kRegisteredTypes_uiSize_MovementAgent = 0;
        kRegisteredTypes_uiLastFree_MovementAgent = 0;
        kRegisteredTypes_pTable_MovementAgent = 0;
        S4_MovementAgent |= 1;
        kRegisteredTypes_pTerminator_MovementAgent = (void*)&BSTScatterTableKernel_deadbeef_uchar_64;
        atexit(&atexit_anonymous_namespace_QRegisteredAgentTypesMap_kRegisteredTypes_address);
    }
    return BSTScatterTableBase_GetAtImpl_uchar_64((void*)&kRegisteredTypes_at_8_MovementAgent, aucSaveType, arsAgentType);
}
}   // namespace ns_MovementAgent_GetTypeFromSaveType

// @f4 0x1424e6ea0  bspathfinding/MovementAgent.cpp:98
namespace ns_QRegisteredAgentTypesMap {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// QRegisteredAgentTypesMap: returns the static table, built on first use (its destructor registered to run at exit). The table is
// a private stand-in; fields that are only set are named by offset.

extern uint32_t BSTScatterTableKernel_deadbeef_uchar_64;   // what the table's pointer starts at

struct StaticTable
{
    StaticTable() : unknown00c(0), unknown010(0), unknown014(0), unknown018(&BSTScatterTableKernel_deadbeef_uchar_64), unknown620(0) {}
    ~StaticTable();

    uint8_t unknown000[0xc];
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t* unknown018;
    uint8_t unknown020[0x600];
    void* unknown620;
};

extern uint32_t S4_MovementAgent;         // guard bit of the table
extern StaticTable kRegisteredTypes_MovementAgent;      // the table
void atexit_anonymous_namespace_QRegisteredAgentTypesMap_kRegisteredTypes();                   // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

StaticTable* QRegisteredAgentTypesMap()
{
    if ((S4_MovementAgent & 1) == 0)
    {
        S4_MovementAgent |= 1;
        new (&kRegisteredTypes_MovementAgent) StaticTable;
        atexit_atonexit(atexit_anonymous_namespace_QRegisteredAgentTypesMap_kRegisteredTypes);
    }
    return &kRegisteredTypes_MovementAgent;
}
}   // namespace ns_QRegisteredAgentTypesMap

// @f4 0x1424e6f00  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_unsigned_char {
// Callee at 0x141b10740, declared by its address.
void BSCRC32_GenerateCRC(uint32_t* out, void* source, int mode, uint32_t value);

// Fetches a 32-bit result through the callee into a local and returns it.
uint32_t BSCRC32_CRC_unsigned_char(void* aData, uint32_t aInitialValue)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, aData, 1, aInitialValue);
    return result;
}
}   // namespace ns_BSCRC32_CRC_unsigned_char

// @f4 0x1424e6f30  bscore/BSCRC32.h:71
namespace ns_BSCRC32_CRC_unsigned_char_BSIntToType_1 {

// class key unknown (no RTTI)
class uchar;

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 1 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<uchar, 1>(uchar& data, uint32_t seed, BSIntToType<1>)
{
    uint32_t result;
    BSCRC32_GenerateCRC(result, &data, 1, seed);
    return result;
}
}   // namespace ns_BSCRC32_CRC_unsigned_char_BSIntToType_1

// @f4 0x1424e6f60  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent {
struct HashEntry
{
    uint8_t key;
    uint8_t unknown001[7];
    uint8_t unknown008;
    uint8_t unknown009[7];
    HashEntry* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashEntry* endEntry;
};

void BSFixedString_operator_assign(void* context, void* value);

bool BSTScatterTableKernel_GetAt_uchar_64(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint8_t* aKey, void* aValue)
{
    HashEntry* found = NULL;
    if (apTable != NULL)
    {
        uint32_t index = (table->capacity - 1) & auiHashValue;
        HashEntry* entry = &apTable[index];
        if (entry != NULL && entry->next != NULL)
        {
            uint8_t wanted = *aKey;
            HashEntry* current = entry;
            do
            {
                if (current->key == wanted)
                {
                    found = current;
                    break;
                }
                current = current->next;
            } while (current != NULL && current != table->endEntry);
        }
    }

    bool matched = (found != NULL);
    if (matched)
        BSFixedString_operator_assign(aValue, &found->unknown008);
    return matched;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent

// @f4 0x1424e6fd0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uchar_64 {
// src: symbol map
struct BSFixedString
{
    ~BSFixedString();
    const char* data;
};

struct MapEntry
{
    BSFixedString key;
    BSFixedString value;
    MapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x608];
    MapEntry* buckets;
};

typedef void (*EntryCallback)(MapEntry* entry, BSFixedString* value);

void BSTScatterTableBase_KillTable_uchar_64(HashMap* map, EntryCallback aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    aFunctor(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uchar_64

// @f4 0x1424e7080  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent {
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
void BSFixedString_operator_assign(FixedStr* dst, const FixedStr* src);
}
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_uchar_64(ScatterEntry* dst, ScatterEntry* next, const uint8_t* key, const FixedStr* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uchar_64(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterEntry {
    uint8_t key;
    FixedStr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint8_t& newKey, const FixedStr& newValue) {
        key = newKey; BSFixedString_ctor_2(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint8_t* key, const FixedStr* value);
};

// src: PC_PDB_2019 0x1424e7080
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint8_t* aKey, const FixedStr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSFixedString_operator_assign(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uchar_64(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, &entry->key, 1, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_uchar_64(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_uchar_64(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent

// @f4 0x1424e71f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent {
struct Object;

struct Object
{
    uint8_t pad0[0x618];
    void* m618; // +0x618
};

void BSCRC32_GenerateCRC(void*, void*, int, int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_uchar_64(void*);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent(Object* apArg1, void* aKey, void* aValue, void* arPreviousValue)
{
    int tmp;
    BSCRC32_GenerateCRC(&tmp, aKey, 0 + 1, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent(apArg1, apArg1->m618, tmp, aKey, aValue, arPreviousValue)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_uchar_64(apArg1);
        } while ((BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent(apArg1, apArg1->m618, value, aKey, aValue, arPreviousValue)) == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent

// @f4 0x1424e7320  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_char_BSFixedString_ctor {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BSTScatterTableDefaultKVStorage_unsigned_char_BSFixedString_ctor(uint64_t self, uint64_t aKey, uint64_t aValue)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(aKey);
    *reinterpret_cast<uint8_t*>((self + 8) - 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    BSFixedString_ctor_2((self + 8), aValue);
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_char_BSFixedString_ctor

// @f4 0x1424e7350  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_uchar_BSFixedString {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct Result {
    uint8_t unk00;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Result* BSTScatterTableEntry_ctor_uchar_BSFixedString(Result* self, uint64_t apNext, const uint8_t* aKey, const void* aValue)
{
    self->unk00 = *aKey;
    BSFixedString_ctor_2(reinterpret_cast<uint8_t*>(self) + 8, aValue);
    self->unk08 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_uchar_BSFixedString

// @f4 0x1424e7440  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uchar_64 {
class BSFixedString
{
public:
	~BSFixedString();

	const char* pData;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
	Key key;
	Value value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Storage<Key, Value> Data;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value, unsigned int N, template <class> class HashPolicy>
struct BSTStaticHashMapBase
{
	template <class Entry>
	struct Allocator
	{
		void Deallocate() { pTable = 0; }

		__declspec(align(8)) unsigned char Storage[N * sizeof(Entry)];
		Entry* pTable;
	};
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class AllocatorT, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key key_type;
	typedef Value mapped_type;
	typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
	typedef AllocatorT allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
	typedef typename Traits::entry_type entry_type;

	static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue);

	unsigned int pad00;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	const entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef BSTScatterTableKernel<Traits> Kernel;
	typedef typename Kernel::entry_type entry_type;

	typename Traits::allocator_type Alloc;

protected:
	~BSTScatterTableBase();
};

// src: PC_PDB_2019 0x1424e7440
template <class Traits>
BSTScatterTableBase<Traits>::~BSTScatterTableBase()
{
	if (Alloc.pTable)
	{
		entry_type* pEntry = Alloc.pTable;
		unsigned int n = this->uiSize;
		while (n)
		{
			--n;
			if (pEntry->pNext)
			{
				Kernel::NoOpFunctor(pEntry->Data.key, pEntry->Data.value);
				pEntry->pNext = 0;
				pEntry->Data.value.~BSFixedString();
			}
			++pEntry;
		}
		this->uiSize = 0;
		this->uiFree = 0;
		Alloc.Deallocate();
		this->uiLastFree = 0;
	}
	else
	{
		this->uiSize = 0;
		this->uiFree = 0;
		this->uiLastFree = 0;
	}
}

typedef BSTScatterTableEntry<unsigned char, BSFixedString, BSTScatterTableDefaultKVStorage> ButtonNameEntry;
typedef BSTScatterTableTraits<unsigned char, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned char>,
	BSTStaticHashMapBase<unsigned char, BSFixedString, 64, BSTScatterTableDefaultHashPolicy>::Allocator<ButtonNameEntry>, 64> ButtonNameTraits;

template BSTScatterTableBase<ButtonNameTraits>::~BSTScatterTableBase();
}   // namespace ns_BSTScatterTableBase_dtor_uchar_64

// @f4 0x1424e7590
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uchar_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_uchar_BSFixedString(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uchar_BSFixedString

// @f4 0x1424e7600
namespace ns_MovementAgent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (MovementAgent, vtable slot 0 is its scalar deleting destructor)
class MovementAgent
{
public:
	virtual ~MovementAgent() {}

	void* MovementAgent_scalar_deleting_dtor(unsigned int flags);
};

void* MovementAgent::MovementAgent_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementAgent::~MovementAgent();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementAgent_scalar_deleting_dtor

// @f4 0x1424e7650
namespace ns_NullMovementState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementState, vtable slot 0 is its scalar deleting destructor)
class IMovementState
{
public:
	virtual ~IMovementState() { IMovementInterface_dtor(this); }

	void* NullMovementState_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementState::NullMovementState_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementState::~IMovementState();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NullMovementState_scalar_deleting_dtor

// @f4 0x1424e76c0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_uchar_64 {
// The small per-object state initialized here: a one-byte flag, the lock that
// has been acquired for the object, and the object it belongs to.
struct ScopedLockState {
    bool active;
    BSSpinLock* lock;
    void* owner;
};

// Acquires the spin lock held by *lockHolder and records it in the output slot.
void BSFixedString_ctor_2(BSSpinLock** outSlot, BSSpinLock** lockHolder);

// Initializes a scoped-lock record: copies the flag, acquires the lock and
// stores the owning pointer. // src: reasoned name from the field layout and the lock-acquire call
void InitScopedLockState(ScopedLockState* apEntry, void* apNext, const bool* aKey, BSSpinLock** aValue)
{
    if (!apEntry)
        return;

    apEntry->active = *aKey;
    BSFixedString_ctor_2(&apEntry->lock, aValue);
    apEntry->owner = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_uchar_64

// @f4 0x1424e7740  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent_2 {
struct Entry {
    uint8_t key;
    uint8_t unk01[0x0F];
    Entry* next;
};

struct Table {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Entry* sentinel;
};

Entry* target(Table* self, Entry* apTable, uint32_t aHashValue, const uint8_t& aKey) {
    Entry* found = nullptr;
    if (apTable) {
        Entry* e = &apTable[(self->capacity - 1) & aHashValue];
        if (e && e->next != nullptr) {
            do {
                if (e->key == aKey) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != self->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent_2

// @f4 0x1424e77a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uchar_64 {
struct TableBucket
{
    uint8_t key;
    uint64_t unk08;
    TableBucket* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t mask;
    uint64_t m_next;
    TableBucket* end;
    uint64_t unk18;
    uint8_t unk20[0x5f8];
    TableBucket* buckets;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const uint8_t* key, uint32_t seed, uint32_t flags);
void BSFixedString_operator_assign(void* out, const void* value);

bool BSTScatterTableBase_GetAtImpl_uchar_64(HashTable* table, const uint8_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, aKey, 1, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        BSFixedString_operator_assign(aValue, &found->unk08);
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uchar_64

// @f4 0x1424e7850  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<uchar, BSFixedString>: one slot of the hash table.
struct UcharBSFixedStringEntry {
    uint8_t key;
    void* value;
    UcharBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys uchar and values BSFixedString: the counts of a hash table.
struct UcharBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UcharBSFixedStringEntry* GetNewEntry(UcharBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UcharBSFixedStringEntry* UcharBSFixedStringEntryKernel::GetNewEntry(UcharBSFixedStringEntry* entries)
{
    UcharBSFixedStringEntry* entry = nullptr;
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

// @f4 0x1424e78b0  bscore/BSTScatterTable.h:1634
void BSCRC32_GenerateCRC(uint32_t* result, void* source, uint32_t first, uint32_t second);

// Runs BSCRC32_GenerateCRC on the source with the arguments 1 and 0 and returns the 32-bit result it writes.
uint32_t BSTScatterTableDefaultHashPolicy_unsigned_char_Hash(void* object, void* source)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, source, 1, 0);
    return result;
}

// @f4 0x1424e7940  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uchar_64()
{
}

// @f4 0x1424e7950  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_NullMovementState_QInstance {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern int BSTSingletonImplicit_NullMovementState_QInstance_initBarrier;
extern uint32_t BSTSingletonImplicit_NullMovementState_QInstance_local_static_guard;
extern StaticObject BSTSingletonImplicit_NullMovementState_QInstance_instance;
extern char NullMovementState_vftable;
extern void atexit_BSTSingletonImplicit_instance_NullMovementState();

void atexit_atonexit(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* BSTSingletonImplicit_NullMovementState_QInstance()
{
    int state = BeginInit(&BSTSingletonImplicit_NullMovementState_QInstance_initBarrier);
    if ((BSTSingletonImplicit_NullMovementState_QInstance_local_static_guard & 1) == 0) {
        BSTSingletonImplicit_NullMovementState_QInstance_local_static_guard |= 1;
        BSTSingletonImplicit_NullMovementState_QInstance_instance.vtable = &NullMovementState_vftable;
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_NullMovementState);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_NullMovementState_QInstance_initBarrier = 2;
    }
    return &BSTSingletonImplicit_NullMovementState_QInstance_instance;
}
}   // namespace ns_BSTSingletonImplicit_NullMovementState_QInstance

// @f4 0x1424e7a50  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uchar_64 {
struct BSTScatterTableEntry {
    unsigned char key;
    BSFixedString value;
    BSTScatterTableEntry* next;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, const void* __restrict data, unsigned int size, unsigned int seed);
}

struct BSTScatterTableKernel {
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIdx;
    unsigned long long pad10;
};

struct BSTScatterTableStaticAllocator {
    BSTScatterTableEntry staticTable[64];
};

struct BSTScatterTableBase : BSTScatterTableKernel, BSTScatterTableStaticAllocator {
    BSTScatterTableEntry* pTable;

    void Rehash();
};

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent_2(BSTScatterTableBase* table, BSTScatterTableEntry* entries, unsigned int hash,
                   const BSTScatterTableEntry* entry);

// src: PC_PDB_2019 0x1424e7a50
void BSTScatterTableBase::Rehash()
{
    unsigned int oldCapacity = capacity;
    BSTScatterTableEntry* oldTable = pTable;
    unsigned int newCapacity;
    if (oldCapacity != 0)
        newCapacity = oldCapacity * 2;
    else
        newCapacity = 64;
    pTable = BSTScatterTableStaticAllocator::staticTable;
    capacity = newCapacity;
    freeCount = newCapacity;
    freeIdx = newCapacity;
    if (pTable && newCapacity != 0) {
        BSTScatterTableEntry* e = pTable;
        for (unsigned int n = newCapacity; n != 0; --n) {
            e->next = 0;
            ++e;
        }
    }
    if (oldTable && oldCapacity) {
        unsigned int n = oldCapacity;
        do {
            --n;
            if (oldTable->next) {
                unsigned int hash;
                BSCRC32::GenerateCRC(hash, oldTable, 1, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent_2(this, pTable, hash, oldTable);
            }
            ++oldTable;
        } while (n);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uchar_64

// @f4 0x1424e7b10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent_2 {

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uchar_64(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_uchar_64(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket, 0x1, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry), bucket, sizeof(ScatterEntry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent_2

// @f4 0x1424e7c70  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x618];
    void* m618; // +0x618
};

void BSCRC32_GenerateCRC(void*, void*, int, int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_uchar_64(void*);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent_2(Object* apArg1, void* aKey, void* aValue)
{
    int tmp;
    char tmp2;
    BSCRC32_GenerateCRC(&tmp, aKey, 0 + 1, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent(apArg1, apArg1->m618, tmp, aKey, aValue, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_uchar_64(apArg1);
        } while ((BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent(apArg1, apArg1->m618, value, aKey, aValue, &tmp2)) == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementAgent_2

// @f4 0x142c02270
namespace ns_atexit_BSTSingletonImplicit_instance_NullMovementState {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IMovementState_vftable[];
extern void* BSTSingletonImplicit_NullMovementState_QInstance_instance;
void IMovementInterface_dtor(void*);

void atexit_BSTSingletonImplicit_instance_NullMovementState()
{
    BSTSingletonImplicit_NullMovementState_QInstance_instance = IMovementState_vftable;
    IMovementInterface_dtor(&BSTSingletonImplicit_NullMovementState_QInstance_instance);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_NullMovementState

// @f4 0x142c02290
namespace ns_atexit_anonymous_namespace_QRegisteredAgentTypesMap_kRegisteredTypes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kRegisteredTypes_at_8_MovementAgent;
void BSTScatterTableBase_dtor_uchar_64(void *object);

void atexit_anonymous_namespace_QRegisteredAgentTypesMap_kRegisteredTypes() { BSTScatterTableBase_dtor_uchar_64(&kRegisteredTypes_at_8_MovementAgent); }
}   // namespace ns_atexit_anonymous_namespace_QRegisteredAgentTypesMap_kRegisteredTypes
