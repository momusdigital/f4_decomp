// src/f4staging/f4blk_141640000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x141641000
namespace f4m_141641000 {
struct HashEntry_141641000 {
    void* key;                    
    uint8_t unk08[0x50];          
    HashEntry_141641000* next;    
};

struct HashTable_141641000 {
    uint32_t unk00;               
    uint32_t bucketCount;         
    uint8_t unk08[0x08];          
    HashEntry_141641000* end;     
};

HashEntry_141641000* FUN_141641000(HashTable_141641000* table, HashEntry_141641000* buckets, uint32_t hash, void** key)
{
    HashEntry_141641000* found = 0;
    if (buckets != 0) {
        HashEntry_141641000* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_141641000

// @f4 0x141641060
namespace f4m_141641060 {
namespace BShkbUtils {
    struct SavedPoseMatchingGenData;
}

struct BSTScatterTableDefaultKVStorage;

struct BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData {
    BSFixedString key;
    char pad08[0x18];
    BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData* pNext;
};

struct BSTScatterTableDefaultHashPolicy_BSFixedString;

struct BSTScatterTableScrapAllocator_BSTScatterTableEntry;

struct BSTScatterTableTraits_BSFixedString_SavedPoseMatchingGenData;

template <typename Traits>
class BSTScatterTableKernel;

template <>
class BSTScatterTableKernel<BSTScatterTableTraits_BSFixedString_SavedPoseMatchingGenData> {
public:
    typedef BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData Entry;

    Entry const* GetAt(Entry const* apTable, unsigned int aHashValue, BSFixedString const& aKey) const;
};

// src: PC_PDB_2019 0x141641060
BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData const* BSTScatterTableKernel<BSTScatterTableTraits_BSFixedString_SavedPoseMatchingGenData>::GetAt(BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData const* apTable, unsigned int aHashValue, BSFixedString const& aKey) const
{
    Entry const* result = 0;
    if (apTable) {
        unsigned int mask = *(unsigned int*)((uint8_t*)this + 4) - 1;
        Entry const* entry = &apTable[mask & aHashValue];
        if (entry && entry->pNext) {
            void const* wanted = aKey.pData;
            do {
                if (entry->key.pData == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != *(Entry**)((uint8_t*)this + 0x10));
        }
    }
    return result;
}
}   // namespace f4m_141641060

// @f4 0x1416410c0
namespace f4m_1416410c0 {
struct WideScatterLookupEntry {
    uintptr_t key;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    WideScatterLookupEntry* next;
};

struct WideScatterLookupTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t unknown08;
    uint32_t unknown0c;
    WideScatterLookupEntry* chainEnd;
};

// src: reasoned name from looking up a wide scatter-table bucket by its hashed key.
const WideScatterLookupEntry* FindWideScatterEntry(const WideScatterLookupTable* table,
                                                    const WideScatterLookupEntry* entries,
                                                    uint32_t hash, const uintptr_t& key)
{
    const WideScatterLookupEntry* match = nullptr;
    if (entries) {
        const WideScatterLookupEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            const uintptr_t searchKey = key;
            do {
                if (entry->key == searchKey) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return match;
}
}   // namespace f4m_1416410c0

// @f4 0x1416411c0
namespace f4m_1416411c0 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_1416411c0(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1416411c0

// @f4 0x141641220
namespace f4m_141641220 {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct HashEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    HashEntry* next;
};

// The lookup side of the table.  src: reasoned from the target listing
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* hash, uint16_t key, uint32_t seed);

bool FUN_141641220(HashTable* table, uint16_t* key, uint16_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    HashEntry* result = 0;
    HashEntry* entry = 0;
    if (table->entries != 0)
        entry = &table->entries[hash & (table->capacity - 1)];

    if (entry != 0 && entry->next != 0) {
        do {
            if (entry->key == *key) {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry != 0 && entry != table->sentinel);
    }

    bool found = result != 0;
    if (found)
        *out = result->value;
    return found;
}
}   // namespace f4m_141641220

// @f4 0x1416412b0
namespace f4m_1416412b0 {
struct BSTScatterTableEntry_Float {
    void* Key;
    float Value;
    uint8_t pad0C[4];
    BSTScatterTableEntry_Float* pNext;
};

struct BSTScatterTableBase_Float {
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[8];
    BSTScatterTableEntry_Float* pTerminator;
    uint8_t pad18[8];
    BSTScatterTableEntry_Float* pTable;
};

extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1416412b0
bool BSTScatterTableBase_Float_GetAtImpl(const BSTScatterTableBase_Float* table, const BSFixedString& aKey, float& aValue)
{
    uint32_t hash;
    FUN_141b10830(&hash, (uint64_t)aKey.pData, 0);

    BSTScatterTableEntry_Float* entry = table->pTable;
    BSTScatterTableEntry_Float* found = 0;
    if (entry) {
        uint32_t index = hash & (table->uiSize - 1);
        entry = &entry[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == aKey.pData) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        aValue = found->Value;
    return result;
}
}   // namespace f4m_1416412b0

// @f4 0x141641350
namespace f4m_141641350 {
// FUN_141641350: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141641350
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14162ad10(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_141641350(void* const& a_key, void* a_value);
};

void Table_141641350::FUN_141641350(void* const& a_key, void* a_value)
{
	Table_141641350* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_14162ad10(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141641350

// @f4 0x1416413b0
namespace f4m_1416413b0 {
// FUN_1416413b0: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1416413b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14162ada0(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_1416413b0(void* const& a_key, void* a_value);
};

void Table_1416413b0::FUN_1416413b0(void* const& a_key, void* a_value)
{
	Table_1416413b0* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_14162ada0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1416413b0

// @f4 0x141641410
namespace f4m_141641410 {
// FUN_141641410: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141641410
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14162aea0(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_141641410(void* const& a_key, void* a_value);
};

void Table_141641410::FUN_141641410(void* const& a_key, void* a_value)
{
	Table_141641410* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_14162aea0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141641410

// @f4 0x141641470
namespace f4m_141641470 {
// FUN_141641470: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141641470
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14162af60(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_141641470(void* const& a_key, void* a_value);
};

void Table_141641470::FUN_141641470(void* const& a_key, void* a_value)
{
	Table_141641470* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_14162af60(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141641470

// @f4 0x1416414d0
namespace f4m_1416414d0 {
// FUN_1416414d0: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1416414d0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14162aff0(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_1416414d0(void* const& a_key, void* a_value);
};

void Table_1416414d0::FUN_1416414d0(void* const& a_key, void* a_value)
{
	Table_1416414d0* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_14162aff0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1416414d0

// @f4 0x141641530
namespace f4m_141641530 {
// FUN_141641530: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141641530
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14162b0b0(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_141641530(void* const& a_key, void* a_value);
};

void Table_141641530::FUN_141641530(void* const& a_key, void* a_value)
{
	Table_141641530* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_14162b0b0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141641530

// @f4 0x141641590
namespace f4m_141641590 {
// FUN_141641590: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141641590
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14162b1b0(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_141641590(void* const& a_key, void* a_value);
};

void Table_141641590::FUN_141641590(void* const& a_key, void* a_value)
{
	Table_141641590* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_14162b1b0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141641590

// @f4 0x1416415f0
namespace f4m_1416415f0 {
// FUN_1416415f0: looks a 64-bit key up in a scatter table of one-byte values; when it is there, copies its value out.
// Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned char uint8_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint8_t value;
        Entry* next;
    };

    bool FUN_1416415f0(const uint64_t& key, uint8_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::FUN_1416415f0(const uint64_t& key, uint8_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1416415f0

// @f4 0x141641730
namespace f4m_141641730 {
struct HashEntry_141641730
{
    uint64_t value;     // 00
    HashEntry_141641730* next;    // 08
};

struct HashTable_141641730
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_141641730* FUN_141641730(HashTable_141641730* table, HashEntry_141641730* entries)
{
    HashEntry_141641730* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_141641730* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_141641730

// @f4 0x141641780
namespace f4m_141641780 {
// BSTScatterTableEntry<BSFixedString, short>: one slot of the hash table.
struct BSFixedStringShortEntry {
    void* key;
    uint16_t value;
    BSFixedStringShortEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values short: the counts of a hash table.
struct BSFixedStringShortEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringShortEntry* GetNewEntry(BSFixedStringShortEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringShortEntry* BSFixedStringShortEntryKernel::GetNewEntry(BSFixedStringShortEntry* entries)
{
    BSFixedStringShortEntry* entry = nullptr;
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
}   // namespace f4m_141641780

// @f4 0x1416417e0
namespace f4m_1416417e0 {
// BSTScatterTableEntry<BSFixedString, float>: one slot of the hash table.
struct BSFixedStringFloatEntry {
    void* key;
    float value;
    BSFixedStringFloatEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values float: the counts of a hash table.
struct BSFixedStringFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringFloatEntry* GetNewEntry(BSFixedStringFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringFloatEntry* BSFixedStringFloatEntryKernel::GetNewEntry(BSFixedStringFloatEntry* entries)
{
    BSFixedStringFloatEntry* entry = nullptr;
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
}   // namespace f4m_1416417e0

// @f4 0x141641840
namespace f4m_141641840 {
// BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper*>: one slot of the hash table.
struct BSFixedStringBSAnimationGraphLoadScrapperEntry {
    void* key;
    void* value;
    BSFixedStringBSAnimationGraphLoadScrapperEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSAnimationGraphLoadScrapper*: the counts of a hash table.
struct BSFixedStringBSAnimationGraphLoadScrapperEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSAnimationGraphLoadScrapperEntry* GetNewEntry(BSFixedStringBSAnimationGraphLoadScrapperEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSAnimationGraphLoadScrapperEntry* BSFixedStringBSAnimationGraphLoadScrapperEntryKernel::GetNewEntry(BSFixedStringBSAnimationGraphLoadScrapperEntry* entries)
{
    BSFixedStringBSAnimationGraphLoadScrapperEntry* entry = nullptr;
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
}   // namespace f4m_141641840

// @f4 0x1416418a0
namespace f4m_1416418a0 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_1416418a0(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_1416418a0

// @f4 0x1416418f0
namespace f4m_1416418f0 {
struct Entry
{
    uint8_t unknown000[0x90];
    void* unknown090;
};

struct Table
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint32_t count;
    uint32_t freeIndex;
};

Entry* FUN_1416418f0(Table* table, Entry* entries)
{
    uint32_t count = table->count;
    Entry* entry = 0;
    if (count != 0)
    {
        uint32_t mask = table->capacity - 1;
        do
        {
            table->freeIndex = (table->freeIndex - 1) & mask;
            Entry* candidate = &entries[table->freeIndex];
            if (candidate->unknown090 == 0)
                entry = candidate;
        } while (entry == 0);
        table->count = count - 1;
    }
    return entry;
}
}   // namespace f4m_1416418f0

// @f4 0x141641950
namespace f4m_141641950 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_141641950(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_141641950(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_141641950

// @f4 0x1416419b0
namespace f4m_1416419b0 {
namespace BSStringPool { class Entry; }

class ScrapHeap;
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

namespace BShkbUtils {
struct SavedLookAtModifierBoneData;
struct SavedLookAtModifierData {
    bool flags[3];
    float weight;
    bool targetInsideLimits;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> bones;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> eyeBones;
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> class BSTScatterTableScrapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLookAtModifierData,
                             BSTScatterTableDefaultKVStorage> LookAtEntry;
typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedLookAtModifierData,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<LookAtEntry>, 8> LookAtTraits;

// src: PC_PDB_2019 0x1416419b0
template <> LookAtEntry* BSTScatterTableKernel<LookAtTraits>::GetNewEntry(LookAtEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace f4m_1416419b0

// @f4 0x141641a10
namespace f4m_141641a10 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_141641a10(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_141641a10

// @f4 0x141641a60
namespace f4m_141641a60 {
struct ScatterEntry {
    uint64_t keyLow;
    uint64_t keyHigh;
    uint64_t valueLow;
    uint64_t valueHigh;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

ScatterEntry* FUN_141641a60(ScatterTable* table, ScatterEntry* entries)
{
    const uint32_t freeCount = table->freeCount;
    ScatterEntry* freeEntry = nullptr;
    if (freeCount != 0) {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            ScatterEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        } while (freeEntry == nullptr);

        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace f4m_141641a60

// @f4 0x141641ac0
namespace f4m_141641ac0 {
namespace BSStringPool { class Entry; }

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString stateName;
    uint64_t transitionState;
    uint32_t stateTime;
    uint16_t stateIDs[4];
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> class BSTScatterTableScrapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData,
                             BSTScatterTableDefaultKVStorage> SavedStateEntry;
typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedStateMachineData,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<SavedStateEntry>, 8> SavedStateTraits;

// src: PC_PDB_2019 0x141641ac0
template <> SavedStateEntry* BSTScatterTableKernel<SavedStateTraits>::GetNewEntry(SavedStateEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace f4m_141641ac0

// @f4 0x141641b20
namespace f4m_141641b20 {
class ScatterTable
{
public:
    struct Entry
    {
        uint8_t unknown000[0xa0];
        Entry* next;
    };

    Entry* FUN_141641b20(Entry* entries);

    uint8_t unknown000[4];
    uint32_t capacity;
    uint32_t count;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_141641b20(Entry* entries)
{
    uint32_t index = freeIndex;
    Entry* entry = 0;
    if (count != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --count;
    }
    return entry;
}
}   // namespace f4m_141641b20

// @f4 0x141641b80
namespace f4m_141641b80 {
// A slot of the table: 0x70 bytes of key and value, then the chain link (null while the slot is free).
struct TableEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    TableEntry* next;
};

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    TableEntry* FUN_141641b80(TableEntry* entries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
};

// Takes a free slot: walks the last-good index backwards (wrapping at the capacity) until it finds a slot with
// no chain link. Returns null when no slot is free.
TableEntry* ScatterTableState::FUN_141641b80(TableEntry* entries)
{
    TableEntry* entry = 0;
    if (free) {
        uint32_t mask = capacity - 1;
        do {
            good = (good - 1) & mask;
            TableEntry* candidate = entries + good;
            if (!candidate->next) {
                entry = candidate;
            }
        } while (!entry);
        --free;
    }
    return entry;
}
}   // namespace f4m_141641b80

// @f4 0x141641bd0
namespace f4m_141641bd0 {
// BSTScatterTableEntry<BSFixedString, bool>: one slot of the hash table.
struct BSFixedStringBoolEntry {
    void* key;
    bool value;
    BSFixedStringBoolEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values bool: the counts of a hash table.
struct BSFixedStringBoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBoolEntry* GetNewEntry(BSFixedStringBoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBoolEntry* BSFixedStringBoolEntryKernel::GetNewEntry(BSFixedStringBoolEntry* entries)
{
    BSFixedStringBoolEntry* entry = nullptr;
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
}   // namespace f4m_141641bd0
