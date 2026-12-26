// src/f4staging/f4blk_1427a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <stdint.h>

// @f4 0x1427aa550
namespace f4m_1427aa550 {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void FUN_1427aa550(void* base, uint32_t dstIndex, uint32_t srcIndex, uint32_t count)
{
    if (srcIndex == dstIndex) {
        return;
    }
    if (count == 0) {
        return;
    }
    uint64_t byteCount = static_cast<uint64_t>(count) * 8;
    memmove_s(static_cast<uint8_t*>(base) + static_cast<uint64_t>(dstIndex) * 8, byteCount,
              static_cast<uint8_t*>(base) + static_cast<uint64_t>(srcIndex) * 8, byteCount);
    memmove_s(static_cast<uint8_t*>(base) + (static_cast<uint64_t>(dstIndex) + 7) * 8, byteCount,
              static_cast<uint8_t*>(base) + (static_cast<uint64_t>(srcIndex) + 7) * 8, byteCount);
}
}   // namespace f4m_1427aa550

// @f4 0x1427aa5d0
namespace f4m_1427aa5d0 {
// FUN_1427aa5d0: moves a_count entries from a_from to a_to in both parallel arrays of a tree
// node (keys and values).

struct TreeNodeArrays
{
    void FUN_1427aa5d0(unsigned int a_from, unsigned int a_to, unsigned int a_count);

    void* keys[7];
    void* values[7];
};

void TreeNodeArrays::FUN_1427aa5d0(unsigned int a_from, unsigned int a_to, unsigned int a_count)
{
    if (a_to != a_from && a_count) {
        size_t bytes = static_cast<size_t>(a_count) * 8;
        memmove_s(&keys[a_to], bytes, &keys[a_from], bytes);
        memmove_s(&values[a_to], bytes, &values[a_from], bytes);
    }
}
}   // namespace f4m_1427aa5d0

// @f4 0x1427aa650
namespace f4m_1427aa650 {
// Does nothing (an empty override or callback).
void FUN_1427aa650()
{
}
}   // namespace f4m_1427aa650

// @f4 0x1427aa660
namespace f4m_1427aa660 {
// Does nothing (an empty override or callback).
void FUN_1427aa660()
{
}
}   // namespace f4m_1427aa660

// @f4 0x1427aa670
namespace f4m_1427aa670 {
// Does nothing (an empty override or callback).
void FUN_1427aa670()
{
}
}   // namespace f4m_1427aa670

// @f4 0x1427aa680
namespace f4m_1427aa680 {
// Does nothing (an empty override or callback).
void FUN_1427aa680()
{
}
}   // namespace f4m_1427aa680

// @f4 0x1427aa690
namespace f4m_1427aa690 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1427aa710(void*);

void FUN_1427aa690(Object* apArg1)
{
    FUN_1427aa710(&apArg1->m8);
}
}   // namespace f4m_1427aa690

// @f4 0x1427aa6a0
namespace f4m_1427aa6a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Entry
{
    const char* key;
    uintptr_t valueStorage[8];
    Entry* next;
};

struct EntryTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    Entry* entries;
    Entry* chainEnd;

    Entry* Find(Entry* buckets, uint32_t hash, const char* const& key) const
    {
        Entry* found = 0;
        if (buckets)
        {
            Entry* entry = buckets + (size_t(capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::PropertyTypeInfo,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr in the 2019 PC symbols; placeholder name kept (template: BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::PropertyTypeInfo,BSTScatterTableDefaultKVS)
bool FUN_1427aa6a0(const EntryTable* table, Entry* buckets, uint32_t hash, const char* const& key)
{
    return table->Find(buckets, hash, key) ? true : false;
}
}   // namespace f4m_1427aa6a0

// @f4 0x1427aa710
namespace f4m_1427aa710 {
struct HashEntry_1427aa710
{
    uint64_t key;                     // 0x00
    char pad08[0x40];
    HashEntry_1427aa710* next;        // 0x48: null when the slot is empty
};

struct HashTable_1427aa710
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_1427aa710* sentinel;    // 0x10
    char pad18[0x8];
    HashEntry_1427aa710* entries;     // 0x20

    bool FUN_1427aa710(const uint64_t* key);
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

static inline HashEntry_1427aa710* Find_1427aa710(HashTable_1427aa710* table, HashEntry_1427aa710* entries, uint32_t hash, const uint64_t* key)
{
    HashEntry_1427aa710* result = 0;
    if (entries)
    {
        HashEntry_1427aa710* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool HashTable_1427aa710::FUN_1427aa710(const uint64_t* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1427aa710* entry = Find_1427aa710(this, entries, hash, key);
    return entry ? true : false;
}
}   // namespace f4m_1427aa710

// @f4 0x1427aa870
namespace f4m_1427aa870 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void FUN_141b10830(uint32_t* hash, void* key, int flags);
extern Entry* FUN_141b13f70(void* allocator, size_t bytes, int alignment);
extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_1427ab340(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void FUN_1427aa870(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = FUN_141b13f70(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1427ab340(table, table->entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(table->allocator, oldEntries);
    }
}
}   // namespace f4m_1427aa870

// @f4 0x1427aa940
namespace f4m_1427aa940 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void FUN_141b10830(uint32_t* hash, void* key, int flags);
extern Entry* FUN_141b13f70(void* allocator, size_t bytes, int alignment);
extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_1427ab490(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void FUN_1427aa940(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = FUN_141b13f70(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1427ab490(table, table->entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(table->allocator, oldEntries);
    }
}
}   // namespace f4m_1427aa940

// @f4 0x1427aaa10
namespace f4m_1427aaa10 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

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

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_1427ab5e0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1427aaa10(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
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
			FUN_141b10830(&hash, entry->key, 0);
			FUN_1427ab5e0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1427aaa10

// @f4 0x1427aab20
namespace f4m_1427aab20 {
struct Entry_1427aab20 {
    uint64_t key;
    uint8_t pad_key[64];
    Entry_1427aab20* next;
};

extern "C" Entry_1427aab20* FUN_141b13f70(void* alloc, size_t size, size_t align);
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void FUN_1427ab730(void* table, Entry_1427aab20* entries, uint32_t hash, Entry_1427aab20* src);
extern "C" void FUN_141b14580(void* alloc, void* ptr);

struct ScatterTable_1427aab20 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_1427aab20* entries;
    void Rehash();
};

static inline Entry_1427aab20* AllocEntries_1427aab20(void* alloc, uint32_t n) {
    return FUN_141b13f70(alloc, sizeof(Entry_1427aab20) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_1427aab20::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_1427aab20* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_1427aab20* newEntries = AllocEntries_1427aab20(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_1427aab20* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_1427aab20* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                FUN_141b10830(&h, cur->key, 0);
                FUN_1427ab730(this, entries, h, cur);
            }
            ++cur;
        }
        FUN_141b14580(alloc, oldEntries);
    }
}
}   // namespace f4m_1427aab20

// @f4 0x1427aabf0
namespace f4m_1427aabf0 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void FUN_141b10830(uint32_t* hash, void* key, int flags);
extern Entry* FUN_141b13f70(void* allocator, size_t bytes, int alignment);
extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_1427ab8d0(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void FUN_1427aabf0(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = FUN_141b13f70(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1427ab8d0(table, table->entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(table->allocator, oldEntries);
    }
}
}   // namespace f4m_1427aabf0

// @f4 0x1427aace0
namespace f4m_1427aace0 {
struct SearchTree;

struct TreeEntry
{
    uint32_t key;
    uint32_t value;
};

struct TreeNode
{
    TreeEntry entries[6];
    TreeNode* children[7];
    uint32_t count;
};

void FUN_1427a9f20(SearchTree* tree, TreeNode* parent, TreeNode* child,
                    uint32_t* underflow, uint32_t index);

// src: PC_PDB_2019 0x1427aace0
void FUN_1427aace0(SearchTree* tree, TreeNode* parent, TreeNode* node,
                    uint32_t* underflow, uint32_t index)
{
    const uint32_t newCount = node->count - 1;
    TreeNode* child = node->children[newCount + 1];
    if (child)
    {
        FUN_1427aace0(tree, parent, child, underflow, index);
        if (*underflow)
            return FUN_1427a9f20(tree, node, child, underflow, node->count);
    }
    else
    {
        node->children[newCount + 1] = parent->children[index + 1];
        memcpy_s(&parent->entries[index], sizeof(TreeEntry), &node->entries[newCount], sizeof(TreeEntry));
        memcpy_s(&parent->children[1] + index, sizeof(TreeNode*), &node->children[1] + newCount, sizeof(TreeNode*));
        node->count = newCount;
        *underflow = newCount < 3;
    }
}
}   // namespace f4m_1427aace0

// @f4 0x1427aadd0
namespace f4m_1427aadd0 {
namespace BSStringPool { struct Entry; }

template <class T> class BSTScrapSet { public: struct Entry; };

struct BSTObjectArenaScrapAlloc {
    void* pAllocator;
};

struct BSTBTreePolicyScrapNode {
    char pad00[0x30];
    BSTBTreePolicyScrapNode* pChild;
    char pad38[0x30];
    uint32_t uiCount;
};

struct BSTBTreePolicyNoOpFunctor {
    char unused;
};

extern "C" bool FUN_1427a3230(void* self, BSTBTreePolicyScrapNode* apNode, uint32_t& arCollapse, BSFixedString const& arKey, BSTBTreePolicyNoOpFunctor* apFunctor);

template <class Key, class Value, class Entry, class Alloc, int N, int M>
class BSTBTreePolicy : public Alloc {
public:
    typedef BSTBTreePolicyScrapNode Node;
    typedef BSTBTreePolicyNoOpFunctor NoOpFunctor;

    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

    bool RemoveImpl(Key const& arKey);
};

// src: PC_PDB_2019 0x1427aadd0
bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::RemoveImpl(BSFixedString const& arKey)
{
    Node* pNode = pRoot;
    if (pNode) {
        NoOpFunctor functor;
        uint32_t uiCollapse = 0;
        bool result = FUN_1427a3230(this, pNode, uiCollapse, arKey, &functor);

        if (uiCollapse != 0 && pNode->uiCount == 0) {
            Node* pChild = pNode->pChild;
            if (pChild) {
                pRoot = pChild;
                (&pNode->pChild)[0] = pAvailNodes;
                pNode->uiCount = 0;
                pAvailNodes = pNode;
            }
        }

        uiActiveEntry -= static_cast<uint32_t>(result);
        return result;
    }
    return false;
}
}   // namespace f4m_1427aadd0

// @f4 0x1427aae60
namespace f4m_1427aae60 {
uint64_t FUN_141b41e60(uint64_t, uint32_t);

void FUN_1427aae60(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_141b41e60(value2 + (static_cast<uint64_t>((value1 - 1)) * 8), (value1 - 1));
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x18) - 1);
}
}   // namespace f4m_1427aae60

// @f4 0x1427aaee0
namespace f4m_1427aaee0 {
// FUN_1427aaee0: gives an empty scatter table its first entry block: room for the requested count rounded up to a power
// of two (at most 31 doublings), taken from the table's allocator, with every entry marked free. Does nothing for a
// zero count or a table that already has entries. The table is a private stand-in of BSTScatterTable (field names
// after CommonLibF4 BSTHashMap.h) until include/ has the type.

class TableAllocator;

void* FUN_141b13f70(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void FUN_1427aaee0(uint32_t count);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::FUN_1427aaee0(uint32_t count)
{
    if (count && !entries && !capacity)
    {
        uint32_t newCapacity = 1;
        uint32_t doublings = 31;
        while (newCapacity < count && doublings--)
            newCapacity *= 2;
        entries = static_cast<Entry*>(FUN_141b13f70(allocator, newCapacity * sizeof(Entry), 0x10));
        if (entries)
        {
            capacity = newCapacity;
            freeCount = newCapacity;
            freeIndex = newCapacity;
            Entry* entry = entries;
            for (uint32_t left = newCapacity; left; --left)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace f4m_1427aaee0

// @f4 0x1427aaf80
namespace f4m_1427aaf80 {
// FUN_1427aaf80: gives an empty scatter table its first entry block: room for the requested count rounded up to a power
// of two (at most 31 doublings), taken from the table's allocator, with every entry marked free. Does nothing for a
// zero count or a table that already has entries. The table is a private stand-in of BSTScatterTable (field names
// after CommonLibF4 BSTHashMap.h) until include/ has the type.

class TableAllocator;

void* FUN_141b13f70(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void FUN_1427aaf80(uint32_t count);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::FUN_1427aaf80(uint32_t count)
{
    if (count && !entries && !capacity)
    {
        uint32_t newCapacity = 1;
        uint32_t doublings = 31;
        while (newCapacity < count && doublings--)
            newCapacity *= 2;
        entries = static_cast<Entry*>(FUN_141b13f70(allocator, newCapacity * sizeof(Entry), 0x10));
        if (entries)
        {
            capacity = newCapacity;
            freeCount = newCapacity;
            freeIndex = newCapacity;
            Entry* entry = entries;
            for (uint32_t left = newCapacity; left; --left)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace f4m_1427aaf80
