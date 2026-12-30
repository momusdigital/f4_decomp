// Functions of shared/tesforms/character/BGSKeyword in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BucketNode.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/BGSAttractionRule.h"

// @f4 0x140568740  shared/tesforms/character/BGSKeyword.cpp:33
namespace ns_BGSKeyword_ctor {
uint64_t TESForm_ctor();
uint64_t BSFixedString_ctor(uint64_t);
uint64_t TESForm_InitializeData(uint64_t);
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);

extern unsigned char BGSKeyword_vftable[];

uint64_t BGSKeyword_ctor(uint64_t self)
{
    TESForm_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSKeyword_vftable);
    BSFixedString_ctor(self + 0x20);
    *reinterpret_cast<uint8_t*>(self + 0x1a) = 4;
    TESForm_InitializeData(self);
    TESForm_SetInitialized(self, 1);
    return self;
}
}   // namespace ns_BGSKeyword_ctor

// @f4 0x140568790  shared/tesforms/character/BGSKeyword.cpp:41
namespace ns_BGSKeyword_dtor {
uint64_t BGSKeyword_ClearData();
uint64_t BSFixedString_dtor(uint64_t);
uint64_t TESForm_dtor(uint64_t);

extern unsigned char BGSKeyword_vftable[];

uint64_t BGSKeyword_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSKeyword_vftable);
    BGSKeyword_ClearData();
    BSFixedString_dtor(self + 0x20);
    return TESForm_dtor(self);
}
}   // namespace ns_BGSKeyword_dtor

// @f4 0x1405687d0  shared/tesforms/character/BGSKeyword.cpp:48
namespace ns_BGSKeyword_KillSDM {
// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // Frees the block and empties the array.
    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

extern HeapArray BGSKeyword_pTypedKeywordsA[19];

// Empties all nineteen global lists.
void BGSKeyword_KillSDM()
{
    HeapArray* list = BGSKeyword_pTypedKeywordsA;
    for (size_t i = 19; i != 0; --i)
    {
        list->Clear();
        ++list;
    }
}
}   // namespace ns_BGSKeyword_KillSDM

// @f4 0x140568820  shared/tesforms/character/BGSKeyword.cpp:57
namespace ns_BGSKeyword_InitializeData {
void TESForm_InitializeData();

void BGSKeyword_InitializeData(void)
{
    TESForm_InitializeData();
    return;
}
}   // namespace ns_BGSKeyword_InitializeData

// @f4 0x140568830  shared/tesforms/character/BGSKeyword.cpp:70
// src: PC_PDB_2019 0x140568830
namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}


class BGSKeyword : public TESForm {
public:
    virtual void ClearData();

    BSFixedString cFormEditorID; // 0x20
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class StoragePolicy>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* pAllocator;
    Entry* pEntries;
};

template <class Key, class Value, class StoragePolicy, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {};

template <class Traits>
struct BSTScatterTableKernel;

template <class Key, class Value, class StoragePolicy, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, StoragePolicy, HashPolicy, Allocator, MinSize> > {
    typedef BSTScatterTableEntry<Key, Value, StoragePolicy> Entry;

    __forceinline bool RemoveAt(Entry* apEntries, unsigned int auiHash, const Key& arKey)
    {
        if (apEntries) {
            Entry* pEntry = apEntries + ((uiSize - 1) & auiHash);
            if (pEntry->pNext) {
                Entry* pPrev = 0;
                do {
                    if (pEntry->key == arKey) {
                        Entry* pNext = pEntry->pNext;
                        if (pNext == pSentinel) {
                            if (pPrev)
                                pPrev->pNext = pSentinel;
                            pEntry->pNext = 0;
                        } else {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                            pNext->pNext = 0;
                        }
                        ++uiFreeCount;
                        return true;
                    }
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);
            }
        }
        return false;
    }

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    Entry* pSentinel;
};

template <class Key, class Value>
struct BSTDefaultScatterTable {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<
        Key,
        Value,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<Entry>,
        8
    > Traits;
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void RemoveAt(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey), 0);
        kKernel.RemoveAt(kAllocator.pEntries, uiHash, arKey);
    }

    Kernel kKernel;
    BSTScatterTableHeapAllocator<Entry> kAllocator;
};

template <class Key, class Value, template<class, class> class Table>
class BSTHashMap : public Table<Key, Value> {
};

extern BSTHashMap<BGSKeyword*, BGSAttractionRule*, BSTDefaultScatterTable> KeywordToRuleMap_at_8;

void BGSKeyword::ClearData()
{
    TESForm::ClearData();
    KeywordToRuleMap_at_8.RemoveAt(this);
}

// @f4 0x140568cd0  shared/tesforms/character/BGSKeyword.cpp:232
uint16_t BGSKeyword_GetIndexForTypedKeyword();

bool BGSKeyword_IsType()
{
    return BGSKeyword_GetIndexForTypedKeyword() != 0xffff;
}

// @f4 0x140568cf0  shared/tesforms/character/BGSKeyword.cpp:242
namespace ns_BGSKeyword_InitItemImpl {
class TESFile;

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: PC_PDB_2019 (layout); virtual functions: modding community
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void InitItemImpl();

    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    TESFileArray* pSourceFiles;         // 08
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t cFormType;          // 1a
};

// src: PC_PDB_2019
class BGSAttractionRule : public TESForm
{
};

class BGSKeyword;

// src: PC_PDB_2019 (BSTScatterTableEntry<const BGSKeyword*, BGSAttractionRule*, BSTScatterTableDefaultKVStorage>)
struct AttractionRuleEntry
{
    const BGSKeyword* key;          // 00
    BGSAttractionRule* value;       // 08
    AttractionRuleEntry* next;      // 10
};


// src: PC_PDB_2019 (BSTHashMap<const BGSKeyword*, BGSAttractionRule*>; layout from the code)
struct AttractionRuleMap
{
    bool BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_NoOpPreviousValueFunctor(AttractionRuleEntry* apEntries, uint32_t auiHash, const BGSKeyword* const& arKey,
                       BGSAttractionRule* const& arValue, NoOpPreviousValueFunctor& arFunctor);  // SetAt
    void BSTScatterTableBase_Rehash_BGSAttractionRule();                                                                       // Rehash

    static uint32_t CalcHash(const BGSKeyword* apKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)apKey, 0);
        return hash;
    }

    AttractionRuleEntry* Find(const BGSKeyword* apKey) const
    {
        const uint32_t hash = CalcHash(apKey);
        AttractionRuleEntry* result = 0;
        if (m_entries) {
            AttractionRuleEntry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == apKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    bool GetAt(const BGSKeyword* const& arKey, BGSAttractionRule*& arValue) const
    {
        AttractionRuleEntry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    void SetAt(const BGSKeyword* apKey, BGSAttractionRule* const& arValue)
    {
        const uint32_t hash = CalcHash(apKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_NoOpPreviousValueFunctor(m_entries, hash, apKey, arValue, functor))
            BSTScatterTableBase_Rehash_BGSAttractionRule();
    }

    __forceinline void Remove(const BGSKeyword* apKey)
    {
        const uint32_t hash = CalcHash(apKey);
        AttractionRuleEntry* entries = m_entries;
        if (!entries)
            return;
        AttractionRuleEntry* entry = &entries[hash & (m_capacity - 1)];
        if (!entry->next)
            return;
        AttractionRuleEntry* prev = 0;
        do {
            if (entry->key == apKey) {
                AttractionRuleEntry* next = entry->next;
                if (next == m_sentinel) {
                    if (prev)
                        prev->next = m_sentinel;
                    entry->next = 0;
                    ++m_freeCount;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(AttractionRuleEntry), next, sizeof(AttractionRuleEntry));
                    next->next = 0;
                    ++m_freeCount;
                }
                return;
            }
            prev = entry;
            entry = entry->next;
        } while (entry != m_sentinel);
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;                // 04
    uint32_t m_freeCount;               // 08
    uint32_t m_freeIndex;               // 0c
    AttractionRuleEntry* m_sentinel;    // 10
    uint8_t pad18[0x20 - 0x18];
    AttractionRuleEntry* m_entries;     // 20
};

extern AttractionRuleMap KeywordToRuleMap_at_8;     // the attraction rule of each keyword

// src: PC_PDB_2019
class BGSKeyword : public TESForm
{
public:
    virtual void InitItemImpl();

    const char* cFormEditorID;      // 20 (a BSFixedString)
};

// src: PC_PDB_2019 (BGSKeyword::InitItemImpl)
void BGSKeyword::InitItemImpl()
{
    BGSAttractionRule* pattractionRule;
    if (KeywordToRuleMap_at_8.GetAt(this, pattractionRule) && pattractionRule && !IsInitialized()) {
        do {
            uint32_t uitempint = (uint32_t)(uintptr_t)pattractionRule;
            if (uitempint) {
                TESForm::AddCompileIndex(uitempint, GetFile(-1));
                pattractionRule = dynamic_cast<BGSAttractionRule*>(TESForm::GetFormByNumericID(uitempint));
                if (!pattractionRule)
                    break;
            }
            if (pattractionRule->cFormType == 0x97) {
                KeywordToRuleMap_at_8.SetAt(this, pattractionRule);
                return;
            }
        } while (false);
        KeywordToRuleMap_at_8.Remove(this);
    }
}
}   // namespace ns_BGSKeyword_InitItemImpl

// @f4 0x140568f60  shared/tesforms/character/BGSKeyword.cpp:174
void TESFullName_GetFullName_TESForm();

void BGSKeyword_GetDisplayName(void)
{
    TESFullName_GetFullName_TESForm();
    return;
}

// @f4 0x140568f70  shared/tesforms/character/BGSKeyword.cpp:277
namespace ns_BGSKeyword_GetAttractionRuleForKeyword {
// src: RTTI (class key)
class BGSAttractionRule;

// src: RTTI (class key)
class BGSKeyword;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the keyword to its attraction rule hash table.  src: reasoned (key, value, next: 24 bytes)
struct AttractionRuleEntry {
    const BGSKeyword* key;
    BGSAttractionRule* value;
    AttractionRuleEntry* next;
};

// A hash table from keyword to its attraction rule.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct AttractionRuleMap {
    AttractionRuleEntry* Find(const BGSKeyword* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        AttractionRuleEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    AttractionRuleEntry* sentinel;
    uint64_t pad20;
    AttractionRuleEntry* entries;
};

// The keyword to its attraction rule table.  src: reasoned (read by the getter below)
extern AttractionRuleMap KeywordToRuleMap;

// src: RTTI
class BGSKeyword {
public:
    static BGSAttractionRule* GetAttractionRuleForKeyword(const BGSKeyword* keyword);
};

// The attraction rule of a keyword, or none.  src: modding community (Buffout 4 PDB)
BGSAttractionRule* BGSKeyword::GetAttractionRuleForKeyword(const BGSKeyword* apAttractionKeyword)
{
    BGSAttractionRule* result = 0;
    AttractionRuleEntry* entry = KeywordToRuleMap.Find(apAttractionKeyword);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_BGSKeyword_GetAttractionRuleForKeyword

// @f4 0x140568ff0  shared/tesforms/character/BGSKeyword.cpp:184
namespace ns_BGSKeyword_GetIndexForTypedKeyword {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class K>
    uint32_t GetItemIndex(const K& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < this->size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(this->data)[i] == item) {
                index = i;
            }
        }
        return index;
    }
};

class BGSKeyword
{
public:
    enum KeywordType
    {
        KT_NONE = 0,
        KT_COUNT = 19
    };

    static unsigned short GetIndexForTypedKeyword(const BGSKeyword* keyword, KeywordType type);
};

extern BSTArray<BGSKeyword*> BGSKeyword_pTypedKeywordsA[BGSKeyword::KT_COUNT];

// src: PC_PDB_2019 0x140568ff0
unsigned short BGSKeyword::GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType)
{
    unsigned short index = 0xFFFF;
    if (aeType > KT_NONE && aeType < KT_COUNT) {
        uint32_t found = BGSKeyword_pTypedKeywordsA[aeType].GetItemIndex(apKeyword);
        if (found != (uint32_t)-1 && found < 0xFFFF) {
            index = (unsigned short)found;
        }
    }
    return index;
}
}   // namespace ns_BGSKeyword_GetIndexForTypedKeyword

// @f4 0x140569070  shared/tesforms/character/BGSKeyword.cpp:206
namespace ns_BGSKeyword_GetTypedKeywordByIndex {
class BGSKeyword;
struct FormTable {
    void** entries;
    uint32_t reserved0;
    uint32_t reserved1;
    uint32_t capacity;
    uint32_t reserved2;
};

extern FormTable BGSKeyword_pTypedKeywordsA[];

void* BGSKeyword_GetTypedKeywordByIndex(int aeType, uint16_t aIndex) {
    if (aeType > 0 && aeType < 19) {
        if (aIndex < BGSKeyword_pTypedKeywordsA[aeType].capacity) return BGSKeyword_pTypedKeywordsA[aeType].entries[aIndex];
    }
    return 0;
}
}   // namespace ns_BGSKeyword_GetTypedKeywordByIndex

// @f4 0x1405690b0  shared/tesforms/character/BGSKeyword.cpp:220
namespace ns_BGSKeyword_ClearTypedKeywordArrays {
extern unsigned char BGSKeyword_pTypedKeywordsA[];
extern unsigned char BGSLocAlias_Type[];

void BGSKeyword_ClearTypedKeywordArrays()
{
    uint64_t loopValue1 = reinterpret_cast<uintptr_t>(BGSKeyword_pTypedKeywordsA);
    for (;;) {
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value161 == static_cast<uint64_t>(0))) {
            *reinterpret_cast<uint32_t*>(loopValue1 + 0x10) = 0;
        }
        loopValue1 = (loopValue1 + 0x18);
        if (!(loopValue1 != reinterpret_cast<uintptr_t>(BGSLocAlias_Type))) {
            break;
        }
    }
}
}   // namespace ns_BGSKeyword_ClearTypedKeywordArrays

// @f4 0x1405690e0  bscore/bstarrayalg.h:351
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_BGSKeyword_BSTArrayHeapAllocator(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}

// @f4 0x140569190  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSKeyword: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSKeyword(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1405691b0  bscore/BSCRC32.h:96
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BGSKeyword_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}

// @f4 0x1405691d0  bscore/BSTScatterTable.h:606
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x1405692d0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSKeyword_ArrayEqualFunctor_BSTArray_BGSKeyword {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSKeyword_ArrayEqualFunctor_BSTArray_BGSKeyword(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSKeyword_ArrayEqualFunctor_BSTArray_BGSKeyword

// @f4 0x140569320  bscore/bstarrayalg.h:197
namespace ns_Find_BGSKeyword_ArrayEqualFunctor_BSTArray_BGSKeyword_2 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSKeyword_ArrayEqualFunctor_BSTArray_BGSKeyword_2(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSKeyword_ArrayEqualFunctor_BSTArray_BGSKeyword_2

// @f4 0x140569370  bscore/bstarrayalg.h:220
namespace ns_Find_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword

// @f4 0x1405693c0  bscore/bstarrayalg.h:220
namespace ns_Find_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword_2(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword_2

// @f4 0x140569410  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BGSKeyword(HashMapCtl* map, BucketNode** table, unsigned int want,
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

// @f4 0x1405694b0  shared/formcomponents/TESForm.h:1165
class TESFile;



TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_BGSAttractionRule(BGSAttractionRule** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<BGSAttractionRule*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}

// @f4 0x140569530  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSAttractionRule {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSAttractionRule(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSAttractionRule

// @f4 0x1405695f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSAttractionRule(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSAttractionRule(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_NoOpPreviousValueFunctor

// @f4 0x140569760  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_BGSAttractionRule_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSAttractionRule(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSKeyword_BGSAttractionRule_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSAttractionRule(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_BGSAttractionRule_BSTScatterTableKernel

// @f4 0x1405697f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSKeyword_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_ctor

// @f4 0x140569930  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSKeyword_4_ctor {
class BGSKeyword;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSKeyword, 4>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(4, this);
}
}   // namespace ns_ConcreteFormFactory_BGSKeyword_4_ctor

// @f4 0x1405699a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_dtor {
struct BGSKeyword;  // BGSKeyword
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSKeyword_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSKeywordPtrArray::BSTArray_BGSKeyword_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_dtor

// @f4 0x140569a20  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSAttractionRule {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSAttractionRule(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSAttractionRule(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSAttractionRule(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSAttractionRule

// @f4 0x140569b20  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSKeyword_4_dtor {
class BGSKeyword;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSKeyword, 4>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(4);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSKeyword_4_dtor

// @f4 0x140569bb0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSAttractionRule_operator_call {
class BGSAttractionRule : public TESForm {};
extern TESForm *TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSAttractionRule; looks up a form and checks the
// requested type.
BGSAttractionRule *LookupAttractionRule(void *context, const uint32_t *auiID) {
  (void)context;
  return dynamic_cast<BGSAttractionRule *>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSAttractionRule_operator_call

// @f4 0x140569bf0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAttractionRule {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_BGSAttractionRule(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_BGSAttractionRule(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAttractionRule

// @f4 0x140569cb0
namespace ns_ConcreteObjectFormFactory_BGSKeyword_4_70_4_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void IFormFactory_dtor(void* factory);
void IFormFactory_UnregisterFormFactory(uint8_t formType);

class BGSKeyword;

template<class Form, uint32_t FormType>
struct ConcreteFormFactory
{
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }

    virtual Form* Create();
};

struct KeywordFactory : ConcreteFormFactory<BGSKeyword, 4>
{
    KeywordFactory* ConcreteObjectFormFactory_BGSKeyword_4_70_4_scalar_deleting_dtor(uint32_t flags);
};

KeywordFactory* KeywordFactory::ConcreteObjectFormFactory_BGSKeyword_4_70_4_scalar_deleting_dtor(uint32_t flags)
{
    this->ConcreteFormFactory::~ConcreteFormFactory();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSKeyword_4_70_4_scalar_deleting_dtor

// @f4 0x140569d20
namespace ns_BGSKeyword_scalar_deleting_dtor {
struct BGSKeyword;

struct BGSKeyword
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BGSKeyword_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* TESForm_dtor(void*);
void* BGSKeyword_ClearData(BGSKeyword*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BGSKeyword_scalar_deleting_dtor(BGSKeyword* apArg1, int apArg2)
{
    apArg1->m0 = BGSKeyword_vftable;
    BGSKeyword_ClearData(apArg1, apArg2);
    BSFixedString_dtor(&apArg1->m20);
    TESForm_dtor(apArg1);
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
}   // namespace ns_BGSKeyword_scalar_deleting_dtor

// @f4 0x140569d90  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSKeyword_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_Add

// @f4 0x140569df0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_AddUninitialized {
// Element type of the array; only its pointer is ever stored.
struct BGSKeyword;

// A BSTArray of BGSKeyword pointers: the heap block followed by the element count.
struct BGSKeywordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_BGSKeyword_BSTArrayHeapAllocator_AddUninitialized(BGSKeywordArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BGSKeyword*));
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140569e30  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSAttractionRule(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}

// @f4 0x140569e80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_Clear {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_BGSKeyword_BSTArrayHeapAllocator_Clear(BGSKeywordPtrArray* array, bool abFreeMemory)
{
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_Clear

// @f4 0x140569ed0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSKeyword_4_Create {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* BGSKeyword_vftable[];

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

class BGSKeyword;

void TESForm_ctor(BGSKeyword* form);
void TESForm_InitializeData(BGSKeyword* form);
void TESForm_SetInitialized(BGSKeyword* form, bool set);
void BSFixedString_ctor(void* string);

class TESFileArray;
class BGSKeyword
{
public:
    const void* const* vtable;  // 00
    TESFileArray* sourceFiles;          // 08
    uint32_t flags;             // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A
    uint8_t unk1B;              // 1B
    uint32_t unk1C;             // 1C
    void* formEditorID;         // 20
};

template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual T* DoCreate();
};

// Allocates a keyword form from the game heap and runs its inline constructor.
template <>
BGSKeyword* ConcreteFormFactory<BGSKeyword, 4>::DoCreate()  // src: RTTI
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BGSKeyword* keyword = static_cast<BGSKeyword*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSKeyword), 0, false));
    if (keyword)
    {
        TESForm_ctor(keyword);
        keyword->vtable = BGSKeyword_vftable;
        BSFixedString_ctor(&keyword->formEditorID);
        keyword->formType = 4;
        TESForm_InitializeData(keyword);
        TESForm_SetInitialized(keyword, true);
        return keyword;
    }
    return 0;
}
}   // namespace ns_ConcreteFormFactory_BGSKeyword_4_Create

// @f4 0x140569f50  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSAttractionRule {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSAttractionRule(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSAttractionRule

// @f4 0x140569fa0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BGSKeyword_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_DestructItems

// @f4 0x140569fb0  bscore/BSTArray.inl:481
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_GetAt {
// BSTArray_BGSKeyword_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_BGSKeyword_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_BGSKeyword_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_GetAt

// @f4 0x140569fc0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BGSAttractionRule {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BGSAttractionRule(void*);

void BSTHashMapBase_GetAt_BGSAttractionRule(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BGSAttractionRule(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSAttractionRule

// @f4 0x140569fd0  bscore/BSTScatterTable.h:301
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BGSKeyword_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// @f4 0x14056a030  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSAttractionRule {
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

bool BSTScatterTableBase_GetAtImpl_BGSAttractionRule(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSAttractionRule

// @f4 0x14056a0d0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSKeyword_4_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSKeyword;

const ENUM_FORM_ID kKYWD = static_cast<ENUM_FORM_ID>(0x04);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSKeyword, kKYWD>*)
{
    return kKYWD;
}
}   // namespace ns_ConcreteFormFactory_BGSKeyword_4_GetFormID

// @f4 0x14056a0e0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSKeyword_4_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSKeyword_4_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSKeyword_4_GetFormName

// @f4 0x14056a0f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSAttractionRule {

// Header of a chained scatter table: the bucket count, how many buckets are still free,
// the cursor the free-bucket scan starts from, the end-of-chain marker and the buckets.
// src: reasoned name (the find, insert and grow routines next to this one share the layout)
struct ScatterTable {
    uint32_t unk00;               // +0x00
    uint32_t bucketCount;         // +0x04: power-of-two bucket count
    uint32_t freeCount;           // +0x08: buckets still free
    uint32_t freeCursor;          // +0x0C: where the free-bucket scan starts
    ScatterTableEntry* chainEnd;  // +0x10: ends every bucket chain
    uint64_t unk18;               // +0x18
    ScatterTableEntry* buckets;   // +0x20
};

// Steps the table's free cursor down through the bucket array and returns the first free
// bucket reached, or null when the table has none left. A bucket is free while its chain
// link is null.
ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSAttractionRule(ScatterTable* table, ScatterTableEntry* apTable)
{
    ScatterTableEntry* found = nullptr;
    uint32_t freeCount = table->freeCount;
    if (freeCount != 0) {
        uint32_t mask = table->bucketCount - 1;
        uint32_t index = table->freeCursor;
        do {
            table->freeCursor = (index - 1) & mask;
            ScatterTableEntry* entry = &apTable[table->freeCursor];
            index = table->freeCursor;
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = freeCount - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSAttractionRule

// @f4 0x14056a150  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSKeyword_4_70_4_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSKeyword;

const OBJECT_CATEGORY_TYPE kBGSKeywordObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(4);
typedef ConcreteObjectFormFactory<
    BGSKeyword, static_cast<ENUM_FORM_ID>(0x04),
    static_cast<OBJECT_TYPE>(70), kBGSKeywordObjectCategory> BGSKeywordObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSKeywordObjectFactory*)
{
    return kBGSKeywordObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSKeyword_4_70_4_GetObjectCategory

// @f4 0x14056a160  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSKeyword_4_70_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSKeyword_4_70_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSKeyword_4_70_4_GetObjectName

// @f4 0x14056a170  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSKeyword_4_70_4_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSKeyword;

const OBJECT_TYPE kBGSKeywordObjectType = static_cast<OBJECT_TYPE>(70);
typedef ConcreteObjectFormFactory<
    BGSKeyword, static_cast<ENUM_FORM_ID>(0x04),
    kBGSKeywordObjectType, static_cast<OBJECT_CATEGORY_TYPE>(4)> BGSKeywordObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSKeywordObjectFactory*)
{
    return kBGSKeywordObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSKeyword_4_70_4_GetObjectType

// @f4 0x14056a180  bscore/BSTScatterTable.h:1634
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BGSKeyword_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}

// @f4 0x14056a210  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSAttractionRule {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSAttractionRule()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSAttractionRule

// @f4 0x14056a220  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BGSKeyword_BGSAttractionRule_QKey(void* self) { return self; }

// @f4 0x14056a230  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSAttractionRule(void* self) { return self; }

// @f4 0x14056a240  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSAttractionRule;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143713b98.
void* BSTScatterTableKernel_QTerminatorAddr_BGSAttractionRule()
{
    return &BSTScatterTableKernel_deadbeef_BGSAttractionRule;
}

// @f4 0x14056a250  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BGSKeyword_BGSAttractionRule_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BGSKeyword_BGSAttractionRule_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSKeyword_BGSAttractionRule_QValue

// @f4 0x14056a260  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSAttractionRule {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSAttractionRule(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSAttractionRule

// @f4 0x14056a270  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSAttractionRule {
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

// src: reasoned
struct CellWorldHandleMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, CellWorldHandleMapTag> CellWorldHandleScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_BSTScatterTableHeapAllocator(
    CellWorldHandleScatterTable* table,
    CellWorldHandleScatterTable::Entry* entries,
    uint32_t hash,
    CellWorldHandleScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, CellWorldHandleMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, CellWorldHandleMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSAttractionRule

// @f4 0x14056a380  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSAttractionRule {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSAttractionRule(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSAttractionRule(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSAttractionRule(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSAttractionRule

// @f4 0x14056a3d0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSAttractionRule {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSAttractionRule(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_BGSAttractionRule(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_BGSAttractionRule(Entry* apTable, uint32_t auiHashValue, const uint32_t& aKey)
{
    Pair functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSAttractionRule(apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSAttractionRule

// @f4 0x14056a3f0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSAttractionRule {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_BGSAttractionRule(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(HashedNameTable* table, const char** aKey)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSAttractionRule(table, table->buckets, hash, aKey, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSAttractionRule

// @f4 0x14056a450  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSAttractionRule(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSAttractionRule(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_BSTScatterTableHeapAllocator

// @f4 0x14056a5a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_BGSAttractionRule_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSAttractionRule(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSKeyword_BGSAttractionRule_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSKeyword_BGSAttractionRule_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSAttractionRule(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_BGSAttractionRule_BSTScatterTableHeapAllocator

// @f4 0x1429d3c20  shared/tesforms/character/BGSKeyword.cpp:28
namespace ns_init_BGSKeyword_pTypedKeywordsA {
extern unsigned char BGSKeyword_pTypedKeywordsA[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSKeyword_pTypedKeywordsA();

void init_BGSKeyword_pTypedKeywordsA()
{
    void* cur = BGSKeyword_pTypedKeywordsA;
    int cur2 = 0x12;
    do
    {
        BSTArrayHeapAllocator_ctor(cur);
        BSTArrayBase_ctor((uint8_t*)cur + 0x10);
        cur = (uint8_t*)cur + 0x18;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    atexit_atonexit(atexit_BGSKeyword_pTypedKeywordsA);
}
}   // namespace ns_init_BGSKeyword_pTypedKeywordsA

// @f4 0x1429d3c70  shared/tesforms/character/BGSKeyword.cpp:23
void atexit_KeywordToRuleMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_KeywordToRuleMap()
{
    atexit_atonexit(atexit_KeywordToRuleMap);
}

// @f4 0x1429d3c80  shared/tesforms/character/BGSKeyword.cpp:20
namespace ns_init_sKeywordFactory {
extern void* sKeywordFactory;
extern void* ConcreteObjectFormFactory_BGSKeyword_4_70_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sKeywordFactory();
int atexit_atonexit(void (*apFunc)());

void init_sKeywordFactory()
{
	IFormFactory_RegisterFormFactory(4, &sKeywordFactory);
	sKeywordFactory = ConcreteObjectFormFactory_BGSKeyword_4_70_4_vftable;
	atexit_atonexit(atexit_sKeywordFactory);
}
}   // namespace ns_init_sKeywordFactory

// @f4 0x142b6d3a0
namespace ns_atexit_BGSKeyword_pTypedKeywordsA {
extern "C" void BSTArray_BGSKeyword_BSTArrayHeapAllocator_DestructItems(void* self, uint32_t a, uint32_t b);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" uint8_t BGSLocAlias_Type;

struct Entry {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void atexit_BGSKeyword_pTypedKeywordsA()
{
    Entry* entry = reinterpret_cast<Entry*>(&BGSLocAlias_Type);
    int32_t count = 0x12;
    do {
        entry = reinterpret_cast<Entry*>(reinterpret_cast<uint8_t*>(entry) - 0x18);
        if (entry->data != nullptr) {
            BSTArray_BGSKeyword_BSTArrayHeapAllocator_DestructItems(entry, 0, entry->unk10);
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(entry));
            entry->unk10 = 0;
        }
        BSTArrayBase_dtor(&entry->unk10);
        BSTArrayHeapAllocator_dtor(entry);
        --count;
    } while (count >= 0);
}
}   // namespace ns_atexit_BGSKeyword_pTypedKeywordsA

// @f4 0x142b6d410
namespace ns_atexit_KeywordToRuleMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordToRuleMap_at_8;
void BSTScatterTableBase_dtor_BGSAttractionRule(void *object);

void atexit_KeywordToRuleMap() { BSTScatterTableBase_dtor_BGSAttractionRule(&KeywordToRuleMap_at_8); }
}   // namespace ns_atexit_KeywordToRuleMap
