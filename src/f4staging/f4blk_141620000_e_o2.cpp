// src/f4staging/f4blk_141620000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>

// @f4 0x14162e070
namespace f4m_14162e070 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141643b90(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14162cd70(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14162e070(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162cd70(table, table->entries, keyHash, key, value, extra)) {
        FUN_141643b90(table);
    }
}
}   // namespace f4m_14162e070

// @f4 0x14162e100
namespace f4m_14162e100 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141643c60(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14162cee0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14162e100(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162cee0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141643c60(table);
    }
}
}   // namespace f4m_14162e100

// @f4 0x14162e190
namespace f4m_14162e190 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141643d40(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14162d0e0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14162e190(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162d0e0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141643d40(table);
    }
}
}   // namespace f4m_14162e190

// @f4 0x14162e220
namespace f4m_14162e220 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141643e10(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14162d250(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14162e220(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162d250(table, table->entries, keyHash, key, value, extra)) {
        FUN_141643e10(table);
    }
}
}   // namespace f4m_14162e220

// @f4 0x14162e2b0
namespace f4m_14162e2b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141643ee0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14162d3f0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14162e2b0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162d3f0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141643ee0(table);
    }
}
}   // namespace f4m_14162e2b0

// @f4 0x14162e340
namespace f4m_14162e340 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141643fb0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14162d570(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14162e340(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162d570(table, table->entries, keyHash, key, value, extra)) {
        FUN_141643fb0(table);
    }
}
}   // namespace f4m_14162e340

// @f4 0x14162e3d0
namespace f4m_14162e3d0 {
struct MapEntry;
struct MapValue;

// Hash map keyed by a 64-bit key (BSTHashMap-style); only the entry table pointer is named.
struct KeyMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20
};

void FUN_141b10830(uint32_t* hash, uint64_t key, int seed);
bool FUN_14162d710(KeyMap* map, MapEntry* entries, uint32_t hash, const uint64_t* key, MapValue* value, MapEntry** inserted);
void FUN_141644080(KeyMap* map);

// CRC32 of a 64-bit key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// Inserts value under key, growing the table until the insert finds room; the new entry goes to inserted.
void FUN_14162e3d0(KeyMap* map, const uint64_t* key, MapValue* value, MapEntry** inserted)
{
    uint32_t hash = HashKey(*key);
    while (!FUN_14162d710(map, map->entries, hash, key, value, inserted))
        FUN_141644080(map);
}
}   // namespace f4m_14162e3d0

// @f4 0x14162e460
namespace f4m_14162e460 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141644150(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14162d8b0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14162e460(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162d8b0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141644150(table);
    }
}
}   // namespace f4m_14162e460

// @f4 0x14162e4f0
namespace f4m_14162e4f0 {
struct HashEntry;
struct EntryValue;
struct InsertPolicy;

struct ScatterTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_14162dab0(ScatterTable* table, HashEntry* entries, uint32_t hash, const uint64_t& key,
                   const EntryValue& value, const InsertPolicy& policy);
void FUN_141644230(ScatterTable* table);

void FUN_14162e4f0(ScatterTable* table, const uint64_t& key, const EntryValue& value, const InsertPolicy& policy)
{
    uint32_t computedHash;
    FUN_141b10830(&computedHash, key, 0);
    const uint32_t hash = computedHash;

    while (!FUN_14162dab0(table, table->entries, hash, key, value, policy))
        FUN_141644230(table);
}
}   // namespace f4m_14162e4f0

// @f4 0x14162e580
namespace f4m_14162e580 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141644300(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14162dcb0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14162e580(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162dcb0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141644300(table);
    }
}
}   // namespace f4m_14162e580

// @f4 0x14162e610
namespace f4m_14162e610 {
// CRC-32 of a 64-bit value.
void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t seed);

// Scatter-table entry: key, value index, next in chain.
struct IndexEntry {
    uint64_t key;
    int32_t index;
    uint32_t unk0C;
    IndexEntry* next;
};

// Scatter table mapping keys to value indices.
struct IndexScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    IndexEntry* sentinel;
    void* allocator;
    IndexEntry* entries;

    bool Find(const uint64_t& key, IndexEntry*& result) {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        IndexEntry* found = 0;
        if (entries) {
            IndexEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            result = found;
        return ok;
    }
};

// Owner of the scatter table at +0x80.
struct IndexMapOwner {
    IndexScatterTable& GetTable() { return *reinterpret_cast<IndexScatterTable*>(reinterpret_cast<uint8_t*>(this) + 0x80); }
};

// Vector storage: slot indices at +0x10, 16-byte vectors at +0x20.
struct VectorStorage {
    void* unk00;
    void* unk08;
    int32_t* slots;
    void* unk18;
    __m128* vectors;
};

VectorStorage* FUN_1417043a0(void* source);

struct VectorBinding {
    IndexMapOwner*& GetOwner() { return *reinterpret_cast<IndexMapOwner**>(reinterpret_cast<uint8_t*>(this) + 0x370); }
    void*& GetSource() { return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(this) + 0x378); }

    bool FUN_14162e610(const uint64_t* key, const __m128* value);
};

// Writes value into the vector slot registered for key; false when the key or storage is missing.
bool VectorBinding::FUN_14162e610(const uint64_t* key, const __m128* value) {
    VectorStorage* storage = FUN_1417043a0(GetSource());
    if (!storage)
        return false;
    IndexScatterTable& table = GetOwner()->GetTable();
    IndexEntry* entry;
    if (table.Find(*key, entry)) {
        storage->vectors[storage->slots[entry->index]] = *value;
        return true;
    }
    return false;
}
}   // namespace f4m_14162e610

// @f4 0x14162e6f0
namespace f4m_14162e6f0 {
// src: PC_PDB_2019 0x14162e6f0
// BShkbAnimationGraph::SetQuadVariableImplHelper<hkVector4f>: look a behavior-graph
// variable up by name and, when the graph's current variable set knows it, store a
// four-float value into the set's quad array.

// Private stand-ins until include/ has these types (Q5).
// A four-float vector: one SSE register.  src: PC_PDB_2019
class hkVector4f
{
public:
    __m128 m_quad;   // 0x00
};

class hkbBehaviorGraph;

// A Havok array: the elements, then their count and capacity.  src: reasoned name
template <class T>
class hkArray
{
public:
    T& operator[](int aiIndex) { return m_pData[aiIndex]; }

    T* m_pData;       // 0x00
    int m_iSize;      // 0x08
    int m_iCapacity;  // 0x0c
};

// The values a behavior graph's variables hold: the 32-bit ones, then the
// four-float ones.  src: PC_PDB_2019
class hkbVariableValueSet
{
public:
    void* m_pVfTable;                   // 0x00
    unsigned int m_uiRefCount;          // 0x08
    unsigned int m_uiUnused0c;          // 0x0c
    hkArray<int> m_wordValues;          // 0x10
    hkArray<hkVector4f> m_quadValues;   // 0x20
};

// The CRC the engine's hash tables key their entries by.  src: PC_PDB_2019
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 ullKey, unsigned int uiSeed);
}

namespace BShkbHkxDB
{
    // One slot of the project's variable table: the interned variable name, the
    // variable's index, and the next slot of the same hash chain.  src: reasoned name
    struct VariableEntry
    {
        BSFixedString sName;     // 0x00
        int iVariable;           // 0x08
        VariableEntry* pNext;    // 0x10  null while the slot is free
    };

    // The variable table: a slot array, one chain per slot.  src: reasoned name
    struct VariableTable
    {
        unsigned int uiUnused00;         // 0x00
        unsigned int uiCapacity;         // 0x04  slot count, a power of two
        unsigned int uiFree;             // 0x08
        unsigned int uiLastFree;         // 0x0c
        VariableEntry* pChainEnd;        // 0x10  what the last slot of a chain points at
        unsigned __int64 uiUnused18;     // 0x18
        VariableEntry* pSlots;           // 0x20
    };

    // The project's variable database.  src: PC_PDB_2019
    class ProjectDBData
    {
    public:
        char m_unknown000[0x80];      // 0x000  the project's other tables
        VariableTable kVariableTable; // 0x080
    };
}

// The animation graph, as far as this helper reads it.  src: PC_PDB_2019
class BShkbAnimationGraph
{
private:
    template <class T>
    bool SetQuadVariableImplHelper(BSFixedString const& arVarName, T const& arVal);

    char m_unknown000[0x370];                       // 0x000  driver, refcount and event sources
    BShkbHkxDB::ProjectDBData* pProjectDBData;      // 0x370
    hkbBehaviorGraph* sphkbBehaviorGraph;           // 0x378
};

namespace BShkbUtils
{
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* apGraph);
}

template <class T>
bool BShkbAnimationGraph::SetQuadVariableImplHelper(BSFixedString const& arVarName, T const& arVal)
{
    hkbVariableValueSet* pValues = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
    if (!pValues)
        return false;

    // The project database holds the table the graph's variable names live in.
    BShkbHkxDB::ProjectDBData* pDB = pProjectDBData;

    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arVarName.pData, 0);

    BShkbHkxDB::VariableEntry* pFound = 0;
    if (pDB->kVariableTable.pSlots)
    {
        BShkbHkxDB::VariableEntry* pEntry =
            &pDB->kVariableTable.pSlots[(size_t)uiHash & (pDB->kVariableTable.uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            const void* pName = arVarName.pData;
            do
            {
                if (pEntry->sName.pData == pName)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pDB->kVariableTable.pChainEnd);
        }
    }

    bool bFound = pFound != 0;
    if (bFound)
    {
        int iVariable = pFound->iVariable;
        int iQuad = pValues->m_wordValues[iVariable];
        pValues->m_quadValues[iQuad].m_quad = arVal.m_quad;
        return true;
    }
    return bFound;
}

template bool BShkbAnimationGraph::SetQuadVariableImplHelper<hkVector4f>(
    BSFixedString const& arVarName, hkVector4f const& arVal);
}   // namespace f4m_14162e6f0

// @f4 0x14162e7e0
namespace f4m_14162e7e0 {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool SetWordVariableImplHelper(const BSFixedString& arVarName, T aVal);
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162e7e0
template<> bool BShkbAnimationGraph::SetWordVariableImplHelper<int>(const BSFixedString& arVarName, int aVal)
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    set->words[index] = aVal;
    return true;
}
}   // namespace f4m_14162e7e0

// @f4 0x14162e8c0
namespace f4m_14162e8c0 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 aiData, unsigned int aiStart);
}

class hkbBehaviorGraph;

class hkbVariableValueSet {
public:
    uint8_t unk00[0x10];
    int32_t* m_wordVariableValues;     // 10
    int m_wordVariableValuesSize;      // 18

    void SetWordValue(int index, float value) { m_wordVariableValues[index] = *reinterpret_cast<const int32_t*>(&value); }
};

namespace BShkbUtils {
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* apGraph);
}

// Name to variable index scatter table.
struct VariableIndexTable {
    struct Entry {
        uint64_t key;
        int value;
        Entry* next;
    };

    uint32_t unk00;
    uint32_t capacity;     // 04
    uint32_t free;         // 08
    uint32_t lastFree;     // 0C
    Entry* sentinel;       // 10
    void* allocator;       // 18
    Entry* entries;        // 20

    bool Find(unsigned int crc, const uint64_t& key, Entry*& out) const
    {
        Entry* found = 0;
        if (entries) {
            Entry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            out = found;
        return ok;
    }
};

struct ProjectDBData {
    uint8_t unk00[0x80];
    VariableIndexTable VariableIndexMap;  // 80
};

class BShkbAnimationGraph {
private:
    template <class T>
    bool SetWordVariableImplHelper(const BSFixedString& arVarName, T aVal);

public:
    uint8_t unk000[0x370];
    ProjectDBData* pProjectDBData;           // 370
    hkbBehaviorGraph* sphkbBehaviorGraph;    // 378
};

// Writes a word variable of the current behavior graph by name.
// src: PC_PDB_2019 0x14162e8c0
template <>
bool BShkbAnimationGraph::SetWordVariableImplHelper<float>(const BSFixedString& arVarName, float aVal)
{
    hkbVariableValueSet* pSet = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
    if (pSet) {
        const uint64_t& key = reinterpret_cast<const uint64_t&>(arVarName.pData);
        VariableIndexTable& table = pProjectDBData->VariableIndexMap;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        VariableIndexTable::Entry* pEntry;
        if (table.Find(crc, key, pEntry)) {
            int index = pEntry->value;
            if (index >= 0 && index < pSet->m_wordVariableValuesSize) {
                pSet->SetWordValue(index, aVal);
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_14162e8c0

// @f4 0x14162e9b0
namespace f4m_14162e9b0 {
// One entry of a scatter table keyed by a fixed string's data pointer.  src: modding community (BSTScatterTable)
struct NameIndexEntry {
    const char* key;
    int32_t index;
    NameIndexEntry* next;
};

void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

// A position in the table; null is the end.
struct NameIndexIterator {
    NameIndexIterator(NameIndexEntry* entry) : entry(entry) {}
    bool operator!=(const NameIndexIterator& other) const { return entry != other.entry; }

    NameIndexEntry* entry;
};

// A scatter table from names to indices.
struct NameIndexTable {
    NameIndexIterator end() { return NameIndexIterator(nullptr); }

    NameIndexIterator find(const char* const& key) {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        NameIndexEntry* found = nullptr;
        NameIndexEntry* entry = entries ? &entries[hash & (capacity - 1)] : nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return NameIndexIterator(found);
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    NameIndexEntry* sentinel;
    uint64_t allocatorUnk20;
    NameIndexEntry* entries;
};

// An owner of the name table.
struct NameIndexOwner {
    uint8_t unk00[0x78];
    NameIndexTable names;
};

// The values the indices refer to.
struct IndexedValues {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t* values;
    int32_t count;
};

// Reads the index of key; returns whether the table has it.
inline bool GetNameIndex(NameIndexTable& names, const char* const& key, int32_t& index) {
    NameIndexIterator it = names.find(key);
    bool found = it != names.end();
    if (found) {
        index = it.entry->index;
    }
    return found;
}

struct IndexedValueSetter {
    bool FUN_14162e9b0(const char* const& name, bool value);

    uint8_t unk000[0x370];
    NameIndexOwner* owner;
    void* source;
};

IndexedValues* FUN_1417043a0(void* source);

// Looks up name and sets the value at its index; returns whether it was set.
bool IndexedValueSetter::FUN_14162e9b0(const char* const& name, bool value) {
    IndexedValues* values = FUN_1417043a0(source);
    if (values) {
        int32_t index;
        if (GetNameIndex(owner->names, name, index) && index >= 0 && index < values->count) {
            values->values[index] = value;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14162e9b0

// @f4 0x14162ea90
namespace f4m_14162ea90 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FUN_14162a7e0(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void FUN_1416424d0(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t FUN_14162ea90(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_14162a7e0(entries, entry, compare);
    if (index != -1)
        FUN_1416424d0(entries, index, entry);
    return index;
}
}   // namespace f4m_14162ea90

// @f4 0x14162eaf0
namespace f4m_14162eaf0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1417053e0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_14162eaf0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1417053e0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_14162eaf0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14162eaf0

// @f4 0x14162ebc0
namespace f4m_14162ebc0 {
struct Node_14162ebc0;

struct Visitor_14162ebc0 {
    void* unk00;                      
};

class CollisionObject_14162ebc0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void* unkc8();

    uint8_t field08[0x10];              
    uint16_t flags;                   
    uint16_t unk1a;                   
    uint32_t unk1c;                   
    void* boundObject;                
};

class Object_14162ebc0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_14162ebc0* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();

    uint8_t field08[0xf8];              
    CollisionObject_14162ebc0* collision; 
};

struct Node_14162ebc0 {
    uint8_t unk00[0x128];             
    Object_14162ebc0** children;      
    uint16_t capacity;                
    uint16_t count;                   
};

// src: PC_PDB_2019 0x14162ebc0
int FUN_14162ebc0(Object_14162ebc0* object, Visitor_14162ebc0* visitor)
{
    uint32_t index = 0;
    int result = 0;

    if (object) {
        CollisionObject_14162ebc0* collision = object->collision;
        if (collision) {
            if (collision->unkc8() != 0 && collision->boundObject == visitor->unk00)
                collision->flags |= 0x400;
        }

        Node_14162ebc0* node = object->unk20();
        if (node) {
            uint32_t count = node->count;
            for (; index < count; ++index) {
                if (result == 1)
                    break;
                Object_14162ebc0* child = node->children[index];
                result = FUN_14162ebc0(child, visitor);
            }
        }
    }

    return result;
}
}   // namespace f4m_14162ebc0

// @f4 0x14162ec90
namespace f4m_14162ec90 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_1416296c0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14162ec90(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1416296c0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14162ec90(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14162ec90

// @f4 0x14162ed70
namespace f4m_14162ed70 {
// src: PC_PDB_2019 0x14162ed70
// BSVisit::TraverseScenegraphNPCollision<lambda> (BSAnimation/BShkbAnimationGraph.cpp): depth-first walk over a scene
// graph, handing each object's Havok NP collision object to the visitor, until the visitor asks to stop. The lambda's
// own name cannot be spelled in source, so this instance is written as a plain function under its placeholder name.

class NiNode;
class bhkPhysicsSystem;

// src: PC_PDB_2019 (NiCollisionObject); slot 25 tells whether the object is in a physics world
class NiAVObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void* GetWorld();

    volatile long m_uiRefCount;      // 08
    NiAVObject* m_pkSceneObject;     // 10
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced: physics system and the body index inside it)
class bhkNPCollisionObject : public NiCollisionObject
{
public:
    char pad18[0x20 - 0x18];
    bhkPhysicsSystem* spSystem;      // 20 BSTSmartPointer<bhkPhysicsSystem>
    uint32_t uiSystemBodyIdx;        // 28
};

// src: RTTI / vtable layout; fields from PC_PDB_2019 (NiAVObject; slot 4 IsNode returns this in NiNode)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    char pad08[0x100 - 0x08];                     // NiObjectNET data, transforms, bounds: not used here
    bhkNPCollisionObject* m_spCollisionObject;    // 100 NiPointer<NiCollisionObject>
};

class NiNode : public NiAVObject
{
public:
    char pad108[0x128 - sizeof(NiAVObject)];   // NiAVObject tail and NiNode data before the children, not used here
    NiAVObject** m_children;                   // 128 NiTObjectArray<NiPointer<NiAVObject>>
    uint16_t m_childrenCapacity;               // 130
    uint16_t m_childrenSize;                   // 132
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1,
        kSkipChildren = 2
    };

    // The BShkbAnimationGraph.cpp lambda: finds the body index of the collision object that belongs to the given
    // physics system and scene object, and stops once one is known.
    struct FindSystemBodyFunctor
    {
        __forceinline BSVisitControl operator()(bhkNPCollisionObject* collision) const
        {
            if (!collision->GetWorld())
                return kContinue;
            if (collision->spSystem == pSystem && collision->m_pkSceneObject == pSceneObject)
                ruiBodyIdx = collision->uiSystemBodyIdx;
            return ruiBodyIdx != (uint32_t)-1 ? kStop : kContinue;
        }

        bhkPhysicsSystem* pSystem;
        NiAVObject* pSceneObject;
        uint32_t& ruiBodyIdx;
    };

    BSVisitControl FUN_14162ed70(NiAVObject* apAVObject, const FindSystemBodyFunctor& visitor)
    {
        uint32_t i = 0;
        BSVisitControl result = kContinue;
        if (apAVObject) {
            bhkNPCollisionObject* collision = apAVObject->m_spCollisionObject;
            if (collision)
                result = visitor(collision);
            if (result == kSkipChildren) {
                result = kContinue;
            } else {
                NiNode* node = apAVObject->IsNode();
                if (node) {
                    uint32_t count = node->m_childrenSize;
                    for (; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* child = node->m_children[i];
                        result = FUN_14162ed70(child, visitor);
                    }
                }
            }
        }
        return result;
    }
}
}   // namespace f4m_14162ed70

// @f4 0x14162eef0
namespace f4m_14162eef0 {
// Allocates a float buffer and returns its actual element capacity.
struct Allocator {
 virtual ~Allocator(); virtual void* AllocateMemoryBlock(int); virtual void ReleaseBlock(void*,int);
 virtual void* AllocateBufferWithSize(int&); virtual void ReturnMemory(void*,int);
 float* FUN_14162eef0(int& requested);
};
float* Allocator::FUN_14162eef0(int& requested) {
 int bytes=requested*4;
 void* p=AllocateBufferWithSize(bytes); requested=bytes/4; return static_cast<float*>(p);
}
}   // namespace f4m_14162eef0

// @f4 0x14162ef30
namespace f4m_14162ef30 {
struct Allocator {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* Allocate(int& bytes);
};
struct Elem { char data[0x30]; };
Elem* FUN_14162ef30(Allocator* a, int& count) {
    int bytes = count * (int)sizeof(Elem);
    Elem* p = (Elem*)a->Allocate(bytes);
    count = bytes / (int)sizeof(Elem);
    return p;
}
}   // namespace f4m_14162ef30

// @f4 0x14162efc0
namespace f4m_14162efc0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_14162efc0 {
    // Takes a reference.
    hkRefPtr_14162efc0(const hkRefPtr_14162efc0& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object with a 16-bit value.  src: reasoned
struct hkRefPtrWithValue_14162efc0 {
    // Takes a reference, copies the value.
    hkRefPtrWithValue_14162efc0(const hkRefPtrWithValue_14162efc0& other) : object(other.object), value(other.value) {}
    hkRefPtr_14162efc0 object;
    uint16_t value;
};

// src: reasoned name (copy-constructs count elements in place, as hkArrayUtil does)
void CopyConstructHavokReferences_14162efc0(hkRefPtrWithValue_14162efc0* destination, int count, const hkRefPtrWithValue_14162efc0* source)
{
    for (int i = 0; i < count; i++)
        new (&destination[i]) hkRefPtrWithValue_14162efc0(source[i]);
}
}   // namespace f4m_14162efc0
