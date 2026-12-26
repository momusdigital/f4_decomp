// src/f4staging/f4blk_141bc0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x141bc1050
namespace f4m_141bc1050 {
void FUN_141bc1150(void* apThis);

void* FUN_141bc1050(void* apThis)
{
	FUN_141bc1150(apThis);
	return apThis;
}
}   // namespace f4m_141bc1050

// @f4 0x141bc1090
namespace f4m_141bc1090 {
void FUN_141bc1150(void*);

void* FUN_141bc1090(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141bc1150(ptr);
    return apArg1;
}
}   // namespace f4m_141bc1090

// @f4 0x141bc10d0
namespace f4m_141bc10d0 {
void FUN_141bc1150(void*);

void* FUN_141bc10d0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141bc1150(ptr);
    return apArg1;
}
}   // namespace f4m_141bc10d0

// @f4 0x141bc1110
namespace f4m_141bc1110 {
void FUN_141bc1150(void* apThis);

void* FUN_141bc1110(void* apThis)
{
	FUN_141bc1150(apThis);
	return apThis;
}
}   // namespace f4m_141bc1110

// @f4 0x141bc1150
namespace f4m_141bc1150 {
extern char DAT_14384965c;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_141bc1150(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_14384965c;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_141bc1150

// @f4 0x141bc1250
namespace f4m_141bc1250 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_141bc1250(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141bc1250

// @f4 0x141bc1280
namespace f4m_141bc1280 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_141bc1280(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_141bc1280(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141bc1280

// @f4 0x141bc13e0
namespace f4m_141bc13e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e17688[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141bc13e0();
};
// Base class constructor.
void FUN_141b94ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141bc13e0()
{
    FUN_141b94ee0(this);
    vftable = DAT_142e17688;
    return this;
}
}   // namespace f4m_141bc13e0

// @f4 0x141bc1410
namespace f4m_141bc1410 {
struct Object;

struct Member18_Object
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
	unsigned __int64 u40;
};

extern void* DAT_142e177e8[];
void FUN_141b94ee0();
void FUN_141bc1150(void*, unsigned int);
void FUN_141bc08a0(Object*);

Object* FUN_141bc1410(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	FUN_141b94ee0();
	apThis->pVtable = DAT_142e177e8;
	FUN_141bc1150(&apThis->k18, (unsigned int)auiArg2);
	apThis->u40 = auiArg1;
	FUN_141bc08a0(apThis);
	return apThis;
}
}   // namespace f4m_141bc1410

// @f4 0x141bc14f0
namespace f4m_141bc14f0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_141bc21d0(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_141bc14f0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_141bc21d0(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_141bc14f0

// @f4 0x141bc15c0
namespace f4m_141bc15c0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_141bc21e0(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_141bc15c0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_141bc21e0(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_141bc15c0

// @f4 0x141bc1820
namespace f4m_141bc1820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_141bc1820(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bc1820

// @f4 0x141bc1880
namespace f4m_141bc1880 {
extern volatile long DAT_145c08e70;
extern const void* const DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiAVObjectPalette; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiAVObjectPalette(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141bc1880

// @f4 0x141bc18e0
namespace f4m_141bc18e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e177e8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141bc14f0(void*, int);

void* FUN_141bc18e0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e177e8;
    FUN_141bc14f0(&apArg1->m18, apArg2);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bc18e0

// @f4 0x141bc1960
namespace f4m_141bc1960 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141bc1960(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141bc1960

// @f4 0x141bc19b0
namespace f4m_141bc19b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141bc19b0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141bc19b0

// @f4 0x141bc1b30
namespace f4m_141bc1b30 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_141bc1b30(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141bc1b30

// @f4 0x141bc1b80
namespace f4m_141bc1b80 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_14060ee40 {
    void* data;
};

struct Target_14060ee40 {
    BSFixedString_14060ee40 str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_141bc1b80(Target_14060ee40* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace f4m_141bc1b80

// @f4 0x141bc1bd0
namespace f4m_141bc1bd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141bc1bd0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141bc1bd0

// @f4 0x141bc1c10
namespace f4m_141bc1c10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141bc1c10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141bc1c10

// @f4 0x141bc1d30
namespace f4m_141bc1d30 {
class NiAVObject;
namespace BSStringPool { struct Entry; }
namespace BSCRC32 { void GenerateCRC(uint32_t&, uint64_t, uint32_t); }

struct PaletteEntry
{
    BSFixedString key;
    NiAVObject* value;
    PaletteEntry* next;
};

struct PaletteMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    PaletteEntry* sentinel;
    uint64_t unk20;
    PaletteEntry* entries;

    const PaletteEntry* GetAt(const PaletteEntry* table, uint32_t hash, const BSFixedString& key) const
    {
        const PaletteEntry* result = 0;
        if (table) {
            const PaletteEntry* entry = &table[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

class NiAVObjectPalette : public NiRefObject {};
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual NiAVObject* GetAVObject(const BSFixedString& arName);
    PaletteMap m_kHash;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc1d30
NiAVObject* NiDefaultAVObjectPalette::GetAVObject(const BSFixedString& arName)
{
    NiAVObject* result = 0;
    if (arName.QString()) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(arName.pData), 0);
        const PaletteEntry* entry = m_kHash.GetAt(m_kHash.entries, hash, arName);
        if (entry)
            result = entry->value;
    }
    return result;
}
}   // namespace f4m_141bc1d30

// @f4 0x141bc1dd0
namespace f4m_141bc1dd0 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_141bc1dd0(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141bc1dd0

// @f4 0x141bc1e20
namespace f4m_141bc1e20 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_141bc1e20(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141bc1e20

// @f4 0x141bc1e60
namespace f4m_141bc1e60 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141bc1e60(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141bc1e60(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141bc1e60

// @f4 0x141bc1ec0
namespace f4m_141bc1ec0 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_141bc1ec0(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141bc1ec0

// @f4 0x141bc1f00
namespace f4m_141bc1f00 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141bc1f00
{
    uint64_t key;
    uint64_t value;
    HashEntry_141bc1f00* next;
};

struct HashMap_141bc1f00
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141bc1f00* sentinel;
    uint64_t unk18;
    HashEntry_141bc1f00* entries;
};

bool FUN_141bc1f00(HashMap_141bc1f00* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_141bc1f00* found = nullptr;
    if (map->entries) {
        HashEntry_141bc1f00* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_141bc1f00

// @f4 0x141bc1fa0
namespace f4m_141bc1fa0 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_141bc1fa0(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141bc1fa0

// @f4 0x141bc1fe0
namespace f4m_141bc1fe0 {
// BSTScatterTableEntry<BSFixedString, NiAVObject*>: one slot of the hash table.
struct BSFixedStringNiAVObjectEntry {
    void* key;
    void* value;
    BSFixedStringNiAVObjectEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values NiAVObject*: the counts of a hash table.
struct BSFixedStringNiAVObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringNiAVObjectEntry* GetNewEntry(BSFixedStringNiAVObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringNiAVObjectEntry* BSFixedStringNiAVObjectEntryKernel::GetNewEntry(BSFixedStringNiAVObjectEntry* entries)
{
    BSFixedStringNiAVObjectEntry* entry = nullptr;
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
}   // namespace f4m_141bc1fe0
