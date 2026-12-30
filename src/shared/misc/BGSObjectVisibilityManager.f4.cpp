// Functions of shared/misc/BGSObjectVisibilityManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1401b9bc0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_ObjectVisibilityData_NoOpPreviousValueFunctor {
struct ObjectVisibilityData {
    uint32_t v0, v1, v2, v3, v4, v5;
    __forceinline ObjectVisibilityData(const ObjectVisibilityData& o)
        : v0(o.v0), v1(o.v1), v2(o.v2), v3(o.v3), v4(o.v4), v5(o.v5) {}
};

struct Pair {
    uint32_t first;
    ObjectVisibilityData second;
    __forceinline Pair(uint32_t k, const ObjectVisibilityData& v) : first(k), second(v) {}
};

struct ScatterEntry {
    Pair value;
    uint32_t pad1c;
    ScatterEntry* next;
    __forceinline ScatterEntry(uint32_t k, const ObjectVisibilityData& v, ScatterEntry* n)
        : value(k, v), next(n) {}
};

extern "C" {
    ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager(void* table, ScatterEntry* entries);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
    void BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager(ScatterEntry* dst, ScatterEntry* next, const uint32_t* key, const ObjectVisibilityData* val);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // Inserts or updates a uint32-keyed 24-byte value entry in the scatter table.
    // src: PC_PDB_2019 0x1401b9bc0
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t& key, const ObjectVisibilityData& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t& aKey, const ObjectVisibilityData& aValue, void* arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & auiHashValue];
        uint32_t k = aKey;
        if (!slot->next) {
            new (slot) ScatterEntry(k, aValue, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->value.first == k) {
                    cur->value.second = aValue;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_2(&homeHash, slot->value.first, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager(spare, slot->next, &aKey, &aValue);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager(slot, sentinel, &aKey, &aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_ObjectVisibilityData_NoOpPreviousValueFunctor

// @f4 0x1401b9d60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager {
typedef uint32_t ScatterKey;

struct ScatterVal {
    uint8_t raw[0x70];
    void operator=(const ScatterVal& o);
};

struct ScatterEntry {
    ScatterKey key;
    uint8_t pad04[0x0c];
    ScatterVal val;
    ScatterEntry* next;
    uint64_t pad88;
    ScatterEntry(const ScatterKey& k, const ScatterVal& v, ScatterEntry* n);
};

extern "C" {
    ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatMathUtilities(void* table, ScatterEntry* entries);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, ScatterKey key, uint32_t seed);
    void BSTScatterTableKernel_ConstructEntry_CombatMathUtilities(ScatterEntry* dst, ScatterEntry* next, const ScatterKey* k, const ScatterVal* v);
    void BSTTuple_CombatMathUtilities_Box_float_operator_assign(ScatterVal* dst, const ScatterVal* src);
}

inline ScatterEntry::ScatterEntry(const ScatterKey& k, const ScatterVal& v, ScatterEntry* n) {
    BSTScatterTableKernel_ConstructEntry_CombatMathUtilities(this, n, &k, &v);
}

inline void ScatterVal::operator=(const ScatterVal& o) {
    BSTTuple_CombatMathUtilities_Box_float_operator_assign(this, &o);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

// Inserts or updates a key-value entry in the scatter table, resolving bucket collisions.
// src: PC_PDB_2019 0x1401b9d60
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const ScatterKey& aKey, const ScatterVal& aValue, void* arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            new (slot) ScatterEntry(aKey, aValue, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == aKey) {
                    cur->val = aValue;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_CombatMathUtilities(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_2(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(aKey, aValue, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(aKey, aValue, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager
