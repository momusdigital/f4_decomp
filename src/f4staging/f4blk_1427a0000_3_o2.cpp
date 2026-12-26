// src/f4staging/f4blk_1427a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x1427a3030
namespace f4m_1427a3030 {
struct ScriptLogger;

struct FixedString
{
    const char* data;
};

struct CachedErrorMessage
{
    const void* vtable;
    const char* messageText;
    FixedString cachedText;
};

extern const void* DAT_143083490[];
void FUN_14270a120(CachedErrorMessage* message);
void FUN_141b41ca0(FixedString* string);
void FUN_14270a8f0(ScriptLogger* logger, CachedErrorMessage* message, uint32_t severity);
void FUN_141b41e60(FixedString* string);
void FUN_14270a140(CachedErrorMessage* message);

void FUN_1427a3030(ScriptLogger* logger, const char* text, uint32_t severity)
{
    CachedErrorMessage message;
    FUN_14270a120(&message);
    message.messageText = text;
    message.vtable = DAT_143083490;
    FUN_141b41ca0(&message.cachedText);

    FUN_14270a8f0(logger, &message, severity);

    FUN_141b41e60(&message.cachedText);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a3030

// @f4 0x1427a30b0
namespace f4m_1427a30b0 {
extern char DAT_1430833a0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427a30b0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_1430833a0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427a30b0

// @f4 0x1427a3130
namespace f4m_1427a3130 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_1427a04a0(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_1427a05a0(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_1427a3130(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_1427a04a0(list, context, 0, last);
            if (pivot != 0)
                FUN_1427a05a0(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_1427a05a0(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1427a3130

// @f4 0x1427a31b0
namespace f4m_1427a31b0 {
template <class T>
class BSTScrapSet {
public:
	struct Entry {
		T Key;
	};
};

struct BSTObjectArenaScrapAlloc {
	void* pArena;
};

template <class Key, class Value, class EntryT, class Alloc, int Size, int Unk>
class BSTBTreePolicy : public Alloc {
public:
	struct Node {
		EntryT Entries[6];
		Node* pNodes[7];
		unsigned int uiUsedEntries;
	};

	struct NoOpFunctor {};

private:
	template <class F>
	bool RemoveEntry(Node*& arpNode, const Key& arKey, F& arFunctor);
	template <class F>
	bool RemoveEntry(Node* apNode, unsigned int& auiHeightModified, const Key& arKey, F& arFunctor);

public:
	void FreeNode(Node* apNode)
	{
		apNode->pNodes[0] = pAvailNodes;
		apNode->uiUsedEntries = 0;
		pAvailNodes = apNode;
	}

	unsigned int uiActiveEntry;
	unsigned int uiAllocatedSize;
	Node* pRoot;
	Node* pAvailNodes;
};

typedef BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0> ScrapSetPolicy;

// src: PC_PDB_2019 0x1427a31b0
template <>
template <>
bool ScrapSetPolicy::RemoveEntry<ScrapSetPolicy::NoOpFunctor>(Node*& arpNode, const BSFixedString& arKey, NoOpFunctor& arFunctor)
{
	Node* pNode = arpNode;
	unsigned int uiheightModified = 0;
	bool bResult = RemoveEntry(pNode, uiheightModified, arKey, arFunctor);
	if (uiheightModified && pNode->uiUsedEntries == 0) {
		Node* pChild = pNode->pNodes[0];
		if (pChild) {
			arpNode = pChild;
			FreeNode(pNode);
		}
	}
	uiActiveEntry -= bResult;
	return bResult;
}
}   // namespace f4m_1427a31b0

// @f4 0x1427a33b0
namespace f4m_1427a33b0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1427a33b0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1427a33b0* m_next;     // 10

	ScatterEntry_1427a33b0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1427a33b0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1427a8700(ScatterEntry_1427a33b0* a_entry, ScatterEntry_1427a33b0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1427a33b0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1427a33b0* m_eolPtr;   // 10

	ScatterEntry_1427a33b0* FUN_1427a9ce0(ScatterEntry_1427a33b0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1427a33b0* Find(ScatterEntry_1427a33b0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1427a33b0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1427a33b0(ScatterEntry_1427a33b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1427a33b0::FUN_1427a33b0(ScatterEntry_1427a33b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1427a33b0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1427a33b0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1427a33b0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1427a33b0* freeEntry = FUN_1427a9ce0(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1427a33b0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1427a8700(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1427a33b0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1427a33b0), entry, sizeof(ScatterEntry_1427a33b0));
						prev->m_next = freeEntry;
						FUN_1427a8700(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1427a33b0

// @f4 0x1427a3520
namespace f4m_1427a3520 {
struct FixedStr_1427a3520 {
    const void* pData;
};

extern "C" void FUN_141b41d70(FixedStr_1427a3520* dst, const FixedStr_1427a3520* src);

struct RefObj_1427a3520 {
    virtual ~RefObj_1427a3520();
    volatile long refCount;
};

struct SmartPtr_1427a3520 {
    RefObj_1427a3520* ptr;

    __forceinline void InitFrom(const SmartPtr_1427a3520& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr_1427a3520& o) {
        RefObj_1427a3520* old = ptr;
        RefObj_1427a3520* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry_1427a3520;
struct ScatterTable_1427a3520;

extern "C" void FUN_1427a8750(ScatterEntry_1427a3520* dst, ScatterEntry_1427a3520* next, const FixedStr_1427a3520* key, const SmartPtr_1427a3520* value);
extern ScatterEntry_1427a3520* FUN_1427a9d40(ScatterTable_1427a3520* table, ScatterEntry_1427a3520* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_1427a3520 {
    FixedStr_1427a3520 key;
    SmartPtr_1427a3520 value;
    ScatterEntry_1427a3520* next;

    __forceinline ScatterEntry_1427a3520(ScatterEntry_1427a3520* nextEntry, const FixedStr_1427a3520& newKey, const SmartPtr_1427a3520& newValue) {
        FUN_141b41d70(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1427a3520 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427a3520* sentinel;

    bool SetAt(ScatterEntry_1427a3520* entries, uint32_t hash, const FixedStr_1427a3520* key, const SmartPtr_1427a3520* value);
};

// src: PC_PDB_2019 0x1427a3520
bool ScatterTable_1427a3520::SetAt(ScatterEntry_1427a3520* entries, uint32_t hash, const FixedStr_1427a3520* key, const SmartPtr_1427a3520* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427a3520* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427a3520(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427a3520* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1427a3520* freeEntry = FUN_1427a9d40(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1427a3520* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1427a8750(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427a3520), entry, sizeof(ScatterEntry_1427a3520));
                        home->next = freeEntry;
                        FUN_1427a8750(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427a3520

// @f4 0x1427a36d0
namespace f4m_1427a36d0 {
struct FixedStr_1427a36d0 {
    const void* pData;
};

extern "C" void FUN_141b41d70(FixedStr_1427a36d0* dst, const FixedStr_1427a36d0* src);

struct RefObj_1427a36d0 {
    virtual ~RefObj_1427a36d0();
    volatile long refCount;
};

struct SmartPtr_1427a36d0 {
    RefObj_1427a36d0* ptr;

    __forceinline void InitFrom(const SmartPtr_1427a36d0& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr_1427a36d0& o) {
        RefObj_1427a36d0* old = ptr;
        RefObj_1427a36d0* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry_1427a36d0;
struct ScatterTable_1427a36d0;

extern "C" void FUN_1427a87a0(ScatterEntry_1427a36d0* dst, ScatterEntry_1427a36d0* next, const FixedStr_1427a36d0* key, const SmartPtr_1427a36d0* value);
extern ScatterEntry_1427a36d0* FUN_1427a9da0(ScatterTable_1427a36d0* table, ScatterEntry_1427a36d0* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_1427a36d0 {
    FixedStr_1427a36d0 key;
    SmartPtr_1427a36d0 value;
    ScatterEntry_1427a36d0* next;

    __forceinline ScatterEntry_1427a36d0(ScatterEntry_1427a36d0* nextEntry, const FixedStr_1427a36d0& newKey, const SmartPtr_1427a36d0& newValue) {
        FUN_141b41d70(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1427a36d0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427a36d0* sentinel;

    bool SetAt(ScatterEntry_1427a36d0* entries, uint32_t hash, const FixedStr_1427a36d0* key, const SmartPtr_1427a36d0* value);
};

// src: PC_PDB_2019 0x1427a36d0
bool ScatterTable_1427a36d0::SetAt(ScatterEntry_1427a36d0* entries, uint32_t hash, const FixedStr_1427a36d0* key, const SmartPtr_1427a36d0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427a36d0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427a36d0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427a36d0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1427a36d0* freeEntry = FUN_1427a9da0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1427a36d0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1427a87a0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427a36d0), entry, sizeof(ScatterEntry_1427a36d0));
                        home->next = freeEntry;
                        FUN_1427a87a0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427a36d0

// @f4 0x1427a3880
namespace f4m_1427a3880 {
struct FixedStr_1427a3880 { const void* pData; };
struct PropInfo_1427a3880 { uint64_t unk00[8]; };
extern "C" {
void FUN_141b41d70(FixedStr_1427a3880* dst, const FixedStr_1427a3880* src);
void FUN_1426f9fc0(PropInfo_1427a3880* dst, const PropInfo_1427a3880* src);
void FUN_14054b350(PropInfo_1427a3880* dst, const PropInfo_1427a3880* src);
}
struct ScatterEntry_1427a3880;
struct ScatterTable_1427a3880;

extern "C" {
void FUN_1427a87f0(ScatterEntry_1427a3880* dst, ScatterEntry_1427a3880* next, const FixedStr_1427a3880* key, const PropInfo_1427a3880* value);
}
extern ScatterEntry_1427a3880* FUN_1427a9e00(ScatterTable_1427a3880* table, ScatterEntry_1427a3880* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_1427a3880 {
    FixedStr_1427a3880 key;
    PropInfo_1427a3880 value;
    ScatterEntry_1427a3880* next;

    __forceinline ScatterEntry_1427a3880(ScatterEntry_1427a3880* nextEntry, const FixedStr_1427a3880& newKey, const PropInfo_1427a3880& newValue) {
        FUN_141b41d70(&key, &newKey); FUN_1426f9fc0(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable_1427a3880 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427a3880* sentinel;

    bool SetAt(ScatterEntry_1427a3880* entries, uint32_t hash, const FixedStr_1427a3880* key, const PropInfo_1427a3880* value);
};

// src: PC_PDB_2019 0x1427a3880
bool ScatterTable_1427a3880::SetAt(ScatterEntry_1427a3880* entries, uint32_t hash, const FixedStr_1427a3880* key, const PropInfo_1427a3880* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427a3880* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427a3880(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427a3880* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_14054b350(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1427a3880* freeEntry = FUN_1427a9e00(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1427a3880* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1427a87f0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427a3880), entry, sizeof(ScatterEntry_1427a3880));
                        home->next = freeEntry;
                        FUN_1427a87f0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427a3880

// @f4 0x1427a39f0
namespace f4m_1427a39f0 {
struct KeyObj_1427a39f0;
extern "C" void FUN_141b41d70(KeyObj_1427a39f0* dst, const KeyObj_1427a39f0* src);
struct KeyObj_1427a39f0 {
    void* pData;
    __forceinline KeyObj_1427a39f0(const KeyObj_1427a39f0& o) { FUN_141b41d70(this, &o); }
};
struct ValWrap_1427a39f0 {
    uint64_t raw;
    ValWrap_1427a39f0() : raw(0) {}
    ValWrap_1427a39f0(const ValWrap_1427a39f0& o) : raw(o.raw) {}
};
struct ScatterEntry_1427a39f0;
extern "C" void FUN_1427a8840(ScatterEntry_1427a39f0* dst, ScatterEntry_1427a39f0* next, const KeyObj_1427a39f0* key, const ValWrap_1427a39f0* value);
struct ScatterEntry_1427a39f0 {
    KeyObj_1427a39f0 key;
    ValWrap_1427a39f0 value;
    ScatterEntry_1427a39f0* next;
    __forceinline ScatterEntry_1427a39f0(ScatterEntry_1427a39f0* nextEntry, const KeyObj_1427a39f0& newKey, const ValWrap_1427a39f0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};
struct ScatterTable_1427a39f0;
extern ScatterEntry_1427a39f0* FUN_1427a9e60(ScatterTable_1427a39f0* table, ScatterEntry_1427a39f0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);
struct ScatterTable_1427a39f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427a39f0* sentinel;
    bool SetAt(ScatterEntry_1427a39f0* entries, uint32_t hash, const KeyObj_1427a39f0* key, const ValWrap_1427a39f0* value);
};
// src: PC_PDB_2019 0x1427a39f0
bool ScatterTable_1427a39f0::SetAt(ScatterEntry_1427a39f0* entries, uint32_t hash, const KeyObj_1427a39f0* key, const ValWrap_1427a39f0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427a39f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427a39f0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427a39f0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1427a39f0* freeEntry = FUN_1427a9e60(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1427a39f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1427a8840(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427a39f0), entry, sizeof(ScatterEntry_1427a39f0));
                        home->next = freeEntry;
                        FUN_1427a8840(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427a39f0

// @f4 0x1427a3b60
namespace f4m_1427a3b60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1427aa870(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1427a33b0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1427a3b60(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427a33b0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1427aa870(table);
    }
}
}   // namespace f4m_1427a3b60

// @f4 0x1427a3bf0
namespace f4m_1427a3bf0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1427aa940(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1427a3520(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1427a3bf0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427a3520(table, table->entries, keyHash, key, value, extra)) {
        FUN_1427aa940(table);
    }
}
}   // namespace f4m_1427a3bf0

// @f4 0x1427a3c80
namespace f4m_1427a3c80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1427aaa10(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1427a36d0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1427a3c80(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427a36d0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1427aaa10(table);
    }
}
}   // namespace f4m_1427a3c80

// @f4 0x1427a3d10
namespace f4m_1427a3d10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1427aab20(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1427a3880(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1427a3d10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427a3880(table, table->entries, keyHash, key, value, extra)) {
        FUN_1427aab20(table);
    }
}
}   // namespace f4m_1427a3d10

// @f4 0x1427a3da0
namespace f4m_1427a3da0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1427aabf0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1427a39f0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1427a3da0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427a39f0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1427aabf0(table);
    }
}
}   // namespace f4m_1427a3da0

// @f4 0x1427a3e30
namespace f4m_1427a3e30 {
void FUN_14279cbd0(void*, void*);

void* FUN_1427a3e30(void* apArg1, void* apArg2)
{
    FUN_14279cbd0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1427a3e30

// @f4 0x1427a3e50
namespace f4m_1427a3e50 {
void FUN_14279edf0(void*, void*);

void* FUN_1427a3e50(void* apArg1, void* apArg2)
{
    FUN_14279edf0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1427a3e50
