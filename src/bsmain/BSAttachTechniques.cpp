// Functions of bsmain/BSAttachTechniques in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include "NiRefObject.h"
#include <atomic>
#include "BSTArray.h"
#include "Setting.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BucketNode.h"
#include "shared/ChainTarget.h"
#include "shared/HashMapCtl.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/NoOpPreviousValueFunctor.h"

// @f4 0x141cc0a30  bsmain/BSAttachTechniques.cpp:27
namespace ns_BSAttachTechniques_AttachTechniqueInput_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern unsigned char BSAttachTechniques_AttachTechniqueInput_vftable[];

void BSAttachTechniques_AttachTechniqueInput_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSAttachTechniques_AttachTechniqueInput_vftable);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value231 == 0)) {
        const uint32_t atomicValue321 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue321 != 0)) {
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<NiRefObject*>(value231)->DeleteThis();
        }
    }
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value441 == 0)) {
        const uint32_t atomicValue531 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value441)->value));
        if (!(atomicValue531 != 0)) {
            const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value441);
            reinterpret_cast<DispatchInterface_3e*>(value441)->DeleteThis();
        }
    }
}
}   // namespace ns_BSAttachTechniques_AttachTechniqueInput_dtor

// @f4 0x141cc0a90  bsmain/BSAttachTechniques.cpp:30
namespace ns_BSAttachTechniques_AttachTechniqueInput_Clear {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void BSAttachTechniques_AttachTechniqueInput_Clear(uint64_t self)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value181 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
        const uint32_t atomicValue331 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value181)->value));
        if (!(atomicValue331 != 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value181);
            reinterpret_cast<NiRefObject*>(value181)->DeleteThis();
        }
    }
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value451 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x10) = static_cast<uint64_t>(0);
        const uint32_t atomicValue581 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value451)->value));
        if (!(atomicValue581 != 0)) {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value451);
            reinterpret_cast<DispatchInterface_43*>(value451)->DeleteThis();
        }
    }
    *reinterpret_cast<uint32_t*>(self + 0x18) = 0;
}
}   // namespace ns_BSAttachTechniques_AttachTechniqueInput_Clear

// @f4 0x141cc0af0  bsmain/BSAttachTechniques.cpp:34
namespace ns_BSAttachTechniques_BSAttachTechnique_dtor {
// The destructor of BSAttachTechniques::BSAttachTechnique: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSAttachTechniques {
// src: RTTI
class BSAttachTechnique {
public:
    virtual ~BSAttachTechnique();
};
}

BSAttachTechniques::BSAttachTechnique::~BSAttachTechnique()
{
}
}   // namespace ns_BSAttachTechniques_BSAttachTechnique_dtor

// @f4 0x141cc0b10  bsmain/BSAttachTechniques.cpp:36
// Always true (a trivial override).
bool BSAttachTechniques_BSAttachTechnique_Detach()
{
    return true;
}

// @f4 0x141cc0b20  bsmain/BSAttachTechniques.cpp:41
class BGSHavokGeometryAttach;

void BSAttachTechniques_BSAttachTechnique_Init(BGSHavokGeometryAttach*)
{
}

// @f4 0x141cc0b30  bsmain/BSAttachTechniques.cpp:49
namespace ns_BSAttachTechniques_Register {
namespace BSStringPool { struct Entry; }

namespace BSAttachTechniques
{
class AttachTechniqueInput;

class BSAttachTechnique
{
public:
    virtual ~BSAttachTechnique();
    virtual bool Attach(const AttachTechniqueInput* apInput);
    virtual bool Detach(const AttachTechniqueInput* apInput);
    virtual void Init();
};

BSAttachTechnique* GetTechnique(BSFixedString& arTag);
bool Register(BSFixedString& arTag, BSAttachTechnique* apTechnique);
}

namespace BSCRC32
{
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}


extern unsigned char AttachTechniqueM_at_8_BSAttachTechniques[];
extern unsigned __int64 AttachTechniqueM_pTable;

bool BSTScatterTableKernel_SetAt_BSAttachTechniques(unsigned char* apTable, void* apTableEntry, unsigned int aiCRC, BSFixedString* apKey,
                   BSAttachTechniques::BSAttachTechnique* const& arpValue,
                   NoOpPreviousValueFunctor* apPreviousHandler);
void BSTScatterTableBase_Rehash_BSAttachTechniques(unsigned char* apTable);

// src: PC_PDB_2019 0x141cc0b30
bool BSAttachTechniques::Register(BSFixedString& arTag, BSAttachTechnique* apTechnique)
{
    unsigned int aiCRC;
    NoOpPreviousValueFunctor previousValueHandler;
    BSAttachTechnique* apTarget = apTechnique;

    if (apTechnique == nullptr || GetTechnique(arTag) != nullptr)
        return false;

    apTarget->Init();

    BSCRC32::GenerateCRC(aiCRC, (unsigned __int64)arTag.pData, 0);
    unsigned int uiKey = aiCRC;

    while (!BSTScatterTableKernel_SetAt_BSAttachTechniques(AttachTechniqueM_at_8_BSAttachTechniques, (void*)AttachTechniqueM_pTable, uiKey, &arTag, apTechnique, &previousValueHandler))
        BSTScatterTableBase_Rehash_BSAttachTechniques(AttachTechniqueM_at_8_BSAttachTechniques);

    return true;
}
}   // namespace ns_BSAttachTechniques_Register

// @f4 0x141cc0c10  bsmain/BSAttachTechniques.cpp:65
namespace ns_BSAttachTechniques_KillAll {
class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

namespace BSAttachTechniques {
    class BSAttachTechnique;
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* apEntries) const { MemoryManager::Instance().Deallocate(apEntries, false); }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    void Clear(bool abFreeMemory = true) { KillTable(BSTScatterTableKernel<Traits>::NoOpFunctor, abFreeMemory); }

private:
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        if (pTable) {
            unsigned int uiCount = this->uiSize;
            if (uiCount) {
                typename Traits::entry_type* pNext = pTable + 1;
                do {
                    --uiCount;
                    typename Traits::entry_type& rEntry = pNext[-1];
                    if (rEntry.pNext) {
                        aFunctor(rEntry.key, rEntry.value);
                        rEntry.pNext = 0;
                        rEntry.~entry_type();
                    }
                    ++pNext;
                } while (uiCount);
            }
            if (abFreeMemory) {
                Traits::allocator_type::Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        } else {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

protected:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

typedef BSTScatterTableTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTScatterTableDefaultKVStorage> >, 8>
    TechniqueTableTraits;

void BSTScatterTableKernel_NoOpFunctor_BSAttachTechniques(const BSFixedString& arKey, BSAttachTechniques::BSAttachTechnique* const& arValue);

template <>
inline void BSTScatterTableBase<TechniqueTableTraits>::Clear(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel_NoOpFunctor_BSAttachTechniques, abFreeMemory);
}

extern BSTHashMap<BSFixedString, BSAttachTechniques::BSAttachTechnique*> AttachTechniqueM;

namespace BSAttachTechniques {
    void KillAll();
}

// src: PC_PDB_2019 0x141cc0c10
void BSAttachTechniques::KillAll()
{
    AttachTechniqueM.Clear(false);
}
}   // namespace ns_BSAttachTechniques_KillAll

// @f4 0x141cc0cd0  bsmain/BSAttachTechniques.cpp:73
namespace ns_BSAttachTechniques_GetTechnique {
// src: PC_PDB_2019 0x141cc0cd0
// BSMain/BSAttachTechniques.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// the hash is the CRC of the key's raw value (a pointer, an integer, or the pool entry of a fixed string)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& a_lhs, const BSFixedString& a_rhs)
{
    return a_lhs.pData == a_rhs.pData;
}

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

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

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

struct BSTDefaultScatterTable;

// the scatter table sits at +8: the second empty base takes a byte, padded to the table's alignment
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

namespace BSAttachTechniques
{
    class BSAttachTechnique;

    BSAttachTechnique* GetTechnique(BSFixedString& arTag);
}

// the registered attach techniques, by tag
extern BSTHashMap<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTDefaultScatterTable> AttachTechniqueM;

BSAttachTechniques::BSAttachTechnique* BSAttachTechniques::GetTechnique(BSFixedString& arTag)
{
    BSAttachTechnique* pTechnique = 0;
    AttachTechniqueM.GetValue(arTag, pTechnique);
    return pTechnique;
}
}   // namespace ns_BSAttachTechniques_GetTechnique

// @f4 0x141cc0d50  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSAttachTechniques(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x141cc0dc0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSAttachTechniques {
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
void BSTScatterTableKernel_ConstructEntry_BSAttachTechniques(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSAttachTechniques(ScatterEntry* a_entries);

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
	bool BSTScatterTableKernel_SetAt_BSAttachTechniques(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSAttachTechniques(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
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
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAttachTechniques(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSAttachTechniques(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSAttachTechniques(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAttachTechniques

// @f4 0x141cc0f30  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BSAttachTechniques(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSAttachTechniques(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSAttachTechniques(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSAttachTechniques(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSAttachTechniques(table);
    }
}

// @f4 0x141cc0fc0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSAttachTechniques {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSAttachTechniques(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSAttachTechniques

// @f4 0x141cc0ff0  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BSAttachTechniques(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSAttachTechniques(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x141cc1040  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAttachTechniques {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSAttachTechniques(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSAttachTechniques

// @f4 0x141cc10c0  bscore/BSTScatterTable.h:209
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BSAttachTechniques(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}

// @f4 0x141cc1120  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSAttachTechniques_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSAttachTechniques_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSAttachTechniques_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAttachTechniques_2

// @f4 0x141cc1180  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSAttachTechniques {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSAttachTechniques(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSAttachTechniques

// @f4 0x141cc1220  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique*>: one slot of the hash table.
struct BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry {
    void* key;
    void* value;
    BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSAttachTechniques::BSAttachTechnique*: the counts of a hash table.
struct BSFixedStringBSAttachTechniques_BSAttachTechniqueEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry* GetNewEntry(BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry* BSFixedStringBSAttachTechniques_BSAttachTechniqueEntryKernel::GetNewEntry(BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry* entries)
{
    BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry* entry = nullptr;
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

// @f4 0x141cc12f0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSAttachTechniques {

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
void BSTScatterTableKernel_SetAt_BSAttachTechniques_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSAttachTechniques(ScatterTable* table)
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
			BSTScatterTableKernel_SetAt_BSAttachTechniques_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSAttachTechniques

// @f4 0x141cc1410  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSAttachTechniques_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSAttachTechniques(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSAttachTechniques_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAttachTechniques(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAttachTechniques_2

// @f4 0x141cc1560  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSAttachTechniques_2 {
typedef const char* FixedString;

struct HashEntry;
struct InsertPolicy {};
struct StringValue;

struct StringTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;

    bool BSTScatterTableKernel_SetAt_BSAttachTechniques(HashEntry* entries, uint32_t hash,
                       const FixedString& key, StringValue* const& value, InsertPolicy* policy);
    void BSTScatterTableBase_Rehash_BSAttachTechniques();
    void BSTScatterTableBase_SetAtImpl_BSAttachTechniques_2(const FixedString& key, StringValue* const& value);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* stringEntry, uint32_t seed);


void StringTable::BSTScatterTableBase_SetAtImpl_BSAttachTechniques_2(const FixedString& aKey, StringValue* const& aValue)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_uint64(&computedHash, aKey, 0);
    const uint32_t hash = computedHash;

    InsertPolicy functor;
    while (!BSTScatterTableKernel_SetAt_BSAttachTechniques(entries, hash, aKey, aValue, &functor))
        BSTScatterTableBase_Rehash_BSAttachTechniques();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAttachTechniques_2

// @f4 0x142af48e0  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM {
void atexit_BSAttachTechniques_AttachTechniqueM();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM

// @f4 0x142bfe520
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_BSAttachTechniques;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_BSAttachTechniques); }
