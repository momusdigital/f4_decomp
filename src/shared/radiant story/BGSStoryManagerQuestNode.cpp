// Functions of shared/radiant story/BGSStoryManagerQuestNode in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/TESCondition.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/BSTArrayIterator.h"
#include "shared/ScatterTableEntry.h"
#include "shared/Member40_Object.h"
#include "TESForm.h"
#include "fields/BGSStoryManagerQuestNode.h"
#include "types/BGSStoryManagerBranchNode.h"
#include "types/BGSStoryManagerNodeBase.h"
#include "types/TESConditionItem.h"
#include "enums/BSContainer.h"

// @f4 0x1407f4ec0  shared/radiant story/BGSStoryManagerQuestNode.cpp:51
namespace ns_BGSStoryManagerQuestNode_RemoveChild {
// addr: 0x1407f4ec0
// src: public symbol BGSStoryManagerQuestNode::RemoveChild, PC_PDB_2019 0x1407f4ec0

class LocalTESQuest;

// BSTArray<TESQuest*, BSTArrayHeapAllocator>: allocator block, then the base count.
struct QuestChildArray
{
    LocalTESQuest** data;  // +0x00
    uint32_t capacity;          // +0x08
    uint32_t unk0c;             // +0x0c
    BSTArrayBase base;          // +0x10
};

struct BGSStoryManagerQuestNode
{
    uint8_t unk00[0x48];                  // +0x00
    QuestChildArray Children;   // +0x48
    void RemoveChild(LocalTESQuest* apChild);
};

void BGSStoryManagerQuestNode::RemoveChild(LocalTESQuest* apChild)
{
    int32_t iIndex = -1;
    for (int32_t i = 0; (uint32_t)i < Children.base.size && iIndex == -1; ++i)
    {
        if (Children.data[i] == apChild)
            iIndex = i;
    }
    uint32_t uiIndex = iIndex;

    if (uiIndex == (uint32_t)-1)
        return;

    if (Children.base.size == 1)
    {
        if (Children.data)
            Children.base.size = 0;
        return;
    }

    Children.base.MoveItems(Children.data, uiIndex, uiIndex + 1, Children.base.size - uiIndex - 1, sizeof(LocalTESQuest*));
    --Children.base.size;
}
}   // namespace ns_BGSStoryManagerQuestNode_RemoveChild

// @f4 0x1407f4f50  shared/radiant story/BGSStoryManagerQuestNode.cpp:400
namespace ns_BGSStoryManagerQuestNode_GetQuestFlag {
// src: RTTI (class key)
class TESQuest;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the quest-flags hash table.  src: reasoned (key, value, next: 24 bytes)
struct QuestFlagsEntry {
    const TESQuest* key;
    uint32_t value;
    QuestFlagsEntry* next;
};

// A hash table from quest to its flags.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct QuestFlagsMap {
    QuestFlagsEntry* Find(const TESQuest* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        QuestFlagsEntry* entry = &entries[hash & (capacity - 1)];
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
    QuestFlagsEntry* sentinel;
    uint64_t pad20;
    QuestFlagsEntry* entries;
};

// A story manager node that holds a list of quests.  src: RTTI
class BGSStoryManagerQuestNode {
public:
    // The flags this node keeps for a quest, or 0.  src: modding community (Buffout 4 PDB)
    __forceinline uint32_t GetQuestFlags(TESQuest* quest) const
    {
        uint32_t result = 0;
        QuestFlagsEntry* entry = questFlags.Find(quest);
        if (entry) {
            result = entry->value;
        }
        return result;
    }

    bool GetQuestFlag(TESQuest* quest, uint32_t flag) const;

    uint8_t pad000[0x60];
    QuestFlagsMap questFlags;  // src: reasoned (the table at +0x60)
};

// Whether this node has flag (a bit number) set for a quest.  src: modding community (Buffout 4 PDB)
bool BGSStoryManagerQuestNode::GetQuestFlag(TESQuest* apQuest, uint32_t aiFlag) const
{
    return (GetQuestFlags(apQuest) & (1 << aiFlag)) ? true : false;
}
}   // namespace ns_BGSStoryManagerQuestNode_GetQuestFlag

// @f4 0x1407f4ff0  shared/radiant story/BGSStoryManagerQuestNode.cpp:408
namespace ns_BGSStoryManagerQuestNode_SetQuestFlag {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == this->m_sentinel) {
                            if (prev)
                                prev->next = this->m_sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != this->m_sentinel);
            }
        }
    }
};

class TESQuest;

typedef BSTScatterTableTraits<TESQuest*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<TESQuest*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    QuestFlagsTraits;

// src: PC_PDB_2019 (BSTHashMap<TESQuest*, uint32_t, BSTDefaultScatterTable>; layout from the code)
struct QuestFlagsMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<QuestFlagsTraits> m_table;      // 08
};

// src: PC_PDB_2019
class BGSStoryManagerQuestNode
{
public:
    void SetQuestFlag(TESQuest* apQuest, uint32_t aiFlag, bool abVal);

    uint8_t pad00[0x60];                            // BGSStoryManagerNodeBase, Children
    QuestFlagsMap PerQuestFlags;                    // 60
};

// src: PC_PDB_2019 0x1407f4ff0
void BGSStoryManagerQuestNode::SetQuestFlag(TESQuest* apQuest, uint32_t aiFlag, bool abVal)
{
    uint32_t iflags = 0;
    PerQuestFlags.m_table.GetAt(apQuest, iflags);
    if (abVal)
        iflags |= 1 << aiFlag;
    else
        iflags &= ~(1 << aiFlag);
    PerQuestFlags.m_table.SetAt(apQuest, iflags);
}
}   // namespace ns_BGSStoryManagerQuestNode_SetQuestFlag

// @f4 0x1407f5120  shared/radiant story/BGSStoryManagerQuestNode.cpp:599
namespace ns_BGSStoryManagerQuestNode_GetQuestFlags {
// src: RTTI (class key)
class TESQuest;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the quest-flags hash table.  src: reasoned (key, value, next: 24 bytes)
struct QuestFlagsEntry {
    const TESQuest* key;
    uint32_t value;
    QuestFlagsEntry* next;
};

// A hash table from quest to its flags.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct QuestFlagsMap {
    QuestFlagsEntry* Find(const TESQuest* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        QuestFlagsEntry* entry = &entries[hash & (capacity - 1)];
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
    QuestFlagsEntry* sentinel;
    uint64_t pad20;
    QuestFlagsEntry* entries;
};

// A story manager node that holds a list of quests.  src: RTTI
class BGSStoryManagerQuestNode {
public:
    uint32_t GetQuestFlags(TESQuest* quest) const;

    uint8_t pad000[0x60];
    QuestFlagsMap questFlags;  // src: reasoned (the table at +0x60)
};

// The flags this node keeps for a quest, or 0.  src: modding community (Buffout 4 PDB)
uint32_t BGSStoryManagerQuestNode::GetQuestFlags(TESQuest* apQuest) const
{
    uint32_t result = 0;
    QuestFlagsEntry* entry = questFlags.Find(apQuest);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_BGSStoryManagerQuestNode_GetQuestFlags

// @f4 0x1407f5440  shared/radiant story/BGSStoryManagerQuestNode.cpp:423
namespace ns_BGSStoryManagerQuestNode_GetChild {
class BGSStoryManagerTreeForm;
// BGSStoryManagerQuestNode_GetChild: returns entry a_index of the pointer array whose data is at +0x48.
// src: reasoned (name unknown)
struct BGSStoryManagerQuestNode {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t pParent;  // 28
    uint64_t pPrevSibling;  // 30
    uint64_t unk38;  // 38
    uint64_t Conditions;  // 40
    void**   Children_pBuffer;  // 48

    void* BGSStoryManagerQuestNode_GetChild(uint32_t a_index);
};

void* BGSStoryManagerQuestNode::BGSStoryManagerQuestNode_GetChild(uint32_t uiIndex)
{
    return Children_pBuffer[uiIndex];
}
}   // namespace ns_BGSStoryManagerQuestNode_GetChild

// @f4 0x1407f5460  shared/radiant story/BGSStoryManagerQuestNode.cpp:64
namespace ns_BGSStoryManagerQuestNode_ClearData {
class TESQuest;

template <class Value> struct QuestStateEntry {
    TESQuest* quest;
    Value value;
    QuestStateEntry* next;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_TESQuest_uint(TESQuest**, unsigned int*);
extern "C" void BSTScatterTableKernel_NoOpFunctor_TESQuest_float(TESQuest**, float*);

template <class Value> struct QuestStateTable {
    char allocatorState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    QuestStateEntry<Value>* sentinel;
    char storageState[8];
    QuestStateEntry<Value>* entries;

    void Clear(void (*release)(TESQuest**, Value*)) {
        if (entries) {
            QuestStateEntry<Value>* entry = entries;
            unsigned int remaining = capacity;
            while (remaining) {
                --remaining;
                if (entry->next) {
                    release(&entry->quest, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeIndex = capacity;
    }
};

struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class BGSStoryManagerNodeBase {
public:
    virtual void ClearData();

protected:
    char formState[0x34];
    unsigned int nodeFlags;
    char nodeState[8];
};

class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase {
    QuestArray quests;
    QuestStateTable<unsigned int> questFlags;
    QuestStateTable<float> questResetHours;
    unsigned int nextQuestIndex;

public:
    virtual void ClearData();
};

// src: PC_PDB_2019 0x1407f5460
void BGSStoryManagerQuestNode::ClearData() {
    nextQuestIndex = 1;
    BGSStoryManagerNodeBase::ClearData();
    quests.Clear();
    questResetHours.Clear(BSTScatterTableKernel_NoOpFunctor_TESQuest_float);
    questFlags.Clear(BSTScatterTableKernel_NoOpFunctor_TESQuest_uint);
    nodeFlags |= 0x20000;
}
}   // namespace ns_BGSStoryManagerQuestNode_ClearData

// @f4 0x1407f5550  shared/radiant story/BGSStoryManagerQuestNode.cpp:75
namespace ns_BGSStoryManagerQuestNode_Load {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;
class TESQuest;

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_FNAM = 0x4d414e46,
    CHUNK_HNAM = 0x4d414e48,
    CHUNK_MNAM = 0x4d414e4d,
    CHUNK_QNAM = 0x4d414e51,
    CHUNK_RNAM = 0x4d414e52
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile members)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);
};

// src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aData, unsigned int auiSeed);
}

// A form.  src: PC_PDB_2019 TESForm (layout), f4decomp_symbols.json (members)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aruiFormID, TESFile* apFile);

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// LoadFormChunks: reads the chunks every chunked form has.  src: f4decomp_symbols.json 0x1407f1e10
bool BGSStoryManagerNodeBase_Load(TESForm* apForm, TESFile* apFile);


struct Unknown_FlagEntry;
struct Unknown_HoursEntry;
class Unknown_FlagTable;
class Unknown_HoursTable;

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> and BSTScatterTableBase<...>::Rehash of the
// BSTHashMap<TESQuest*, unsigned int> and BSTHashMap<TESQuest*, float> tables.
// src: f4decomp_symbols.json 0x1407f6a10, 0x1407f7fa0, 0x1407f6b80, 0x1407f80b0
bool BSTScatterTableKernel_SetAt_TESQuest_NoOpPreviousValueFunctor(Unknown_FlagTable* table, Unknown_FlagEntry* apTable, unsigned int auiHashValue, TESQuest* const& aKey,
                   const unsigned int& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
void BSTScatterTableBase_Rehash_TESQuest_uint(Unknown_FlagTable* table);
bool BSTScatterTableKernel_SetAt_TESQuest_float_NoOpPreviousValueFunctor(Unknown_HoursTable* table, Unknown_HoursEntry* apTable, unsigned int auiHashValue, TESQuest* const& aKey,
                   const float& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
void BSTScatterTableBase_Rehash_TESQuest_float(Unknown_HoursTable* table);

// A BSTDefaultScatterTable<TESQuest*, unsigned int>.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown_FlagTable {
public:
    void Insert(TESQuest* aKey, const unsigned int& aValue, NoOpPreviousValueFunctor& handler)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(aKey), 0);
        unsigned int hash = crc;
        while (!BSTScatterTableKernel_SetAt_TESQuest_NoOpPreviousValueFunctor(this, pTable, hash, aKey, aValue, handler)) {
            BSTScatterTableBase_Rehash_TESQuest_uint(this);
        }
    }

    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t unk14;
    uint64_t unk18;
    Unknown_FlagEntry* pTable;
};

// A BSTDefaultScatterTable<TESQuest*, float>.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown_HoursTable {
public:
    void Insert(TESQuest* aKey, const float& aValue, NoOpPreviousValueFunctor& handler)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(aKey), 0);
        unsigned int hash = crc;
        while (!BSTScatterTableKernel_SetAt_TESQuest_float_NoOpPreviousValueFunctor(this, pTable, hash, aKey, aValue, handler)) {
            BSTScatterTableBase_Rehash_TESQuest_float(this);
        }
    }

    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t unk14;
    uint64_t unk18;
    Unknown_HoursEntry* pTable;
};

// A BSTHashMap<TESQuest*, unsigned int>: its traits and its table.  src: PC_PDB_2019 (BSTHashMapBase layout)
struct Unknown_FlagMap {
    uint64_t traits;
    Unknown_FlagTable table;
};

// A BSTHashMap<TESQuest*, float>: its traits and its table.  src: PC_PDB_2019 (BSTHashMapBase layout)
struct Unknown_HoursMap {
    uint64_t traits;
    Unknown_HoursTable table;
};

// A BSTArray<TESQuest*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_QuestArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(TESQuest* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESQuest*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        TESQuest** slot = static_cast<TESQuest**>(data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

// A form of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerTreeForm
class BGSStoryManagerTreeForm : public TESForm {
public:
    uint32_t iLastVisitorID;
};


// A node of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerNodeBase
class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    BGSStoryManagerBranchNode* pParent;
    BGSStoryManagerNodeBase* pPrevSibling;
    uint32_t iMaxQuests;
    uint32_t iFlags;
    TESCondition Conditions;
};

// The array of last run times of a quest node.  src: PC_PDB_2019 (BSTArray<float> layout)
class Unknown_FloatArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A story manager node that starts quests.  src: PC_PDB_2019 BGSStoryManagerQuestNode
class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase {
public:
    virtual bool Load(TESFile* apFile);

    Unknown_QuestArray Children;
    Unknown_FlagMap PerQuestFlags;
    Unknown_HoursMap PerQuestHoursUntilReset;
    uint32_t uiNumQuestsToStart;
    Unknown_FloatArray ChildrenLastRunA;
};

// Reads the node: the number of quests to start, the default reset time, and per quest its flags and reset time.
// src: PC_PDB_2019 0x1407f5550
bool BGSStoryManagerQuestNode::Load(TESFile* apFile)
{
    NoOpPreviousValueFunctor handler;
    if (!BGSStoryManagerNodeBase_Load(this, apFile)) {
        return false;
    }
    if (apFile->GetTESChunk() == CHUNK_MNAM) {
        apFile->GetChunkData(&uiNumQuestsToStart, 4);
        apFile->NextChunk();
    }
    if (apFile->GetTESChunk() == CHUNK_HNAM) {
        float fhours = 0.0f;
        apFile->GetChunkData(&fhours, 4);
        PerQuestHoursUntilReset.table.Insert(nullptr, fhours, handler);
        apFile->NextChunk();
    }
    if (apFile->GetTESChunk() == CHUNK_QNAM) {
        uint32_t iquestCount = 0;
        apFile->GetChunkData(&iquestCount, 4);
        apFile->NextChunk();
        for (uint32_t i = 0; i < iquestCount; ++i) {
            uint32_t id = 0;
            apFile->GetChunkData(&id, 4);
            apFile->NextChunk();
            AddCompileIndex(id, GetFile(-1));
            Children.Add(reinterpret_cast<TESQuest*>(static_cast<uintptr_t>(id)));
            if (apFile->GetTESChunk() == CHUNK_FNAM) {
                uint32_t iflags = 0;
                apFile->GetChunkData(&iflags, 4);
                apFile->NextChunk();
                PerQuestFlags.table.Insert(reinterpret_cast<TESQuest*>(static_cast<uintptr_t>(id)), iflags, handler);
                if (iflags & 1) {
                    PerQuestHoursUntilReset.table.Insert(reinterpret_cast<TESQuest*>(static_cast<uintptr_t>(id)), 24.0f, handler);
                }
            }
            if (apFile->GetTESChunk() == CHUNK_RNAM) {
                float ftime = 0.0f;
                apFile->GetChunkData(&ftime, 4);
                apFile->NextChunk();
                PerQuestHoursUntilReset.table.Insert(reinterpret_cast<TESQuest*>(static_cast<uintptr_t>(id)), ftime, handler);
            }
        }
    }
    return true;
}
}   // namespace ns_BGSStoryManagerQuestNode_Load

// @f4 0x1407f59a0  shared/radiant story/BGSStoryManagerQuestNode.cpp:230
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSStoryManagerQuestNode_InitItemImpl {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1407f59a0 (function name and the locals iflags, ftime, pquest)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are
// gaps named by their offset)

// src: PDB 1.10.155 (namespace BSCRC32: GenerateCRC with its parameters)
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}


// src: PDB 1.10.155 (class BSTArray: QSize, operator[], Remove, SetSize)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    __forceinline void Remove(unsigned int aiIndex, unsigned int aiHowMany)
    {
        if (aiHowMany == size)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            this->MoveItems(this->QBuffer(), aiIndex, aiIndex + aiHowMany,
                            size - aiIndex - aiHowMany, sizeof(T));
            size -= aiHowMany;
        }
    }

    __forceinline bool SetSize(unsigned int auiSize)
    {
        if (auiSize == 0)
        {
            if (this->QBuffer())
                size = 0;
        }
        else if (auiSize != size && auiSize > this->QAllocSize())
        {
            bool bOk;
            if (this->QAllocSize() == 0)
                bOk = this->Allocate(auiSize, sizeof(T));
            else
                bOk = this->Reallocate(auiSize, size, 0, 0, sizeof(T));
            if (!bOk)
                return false;
        }
        size = auiSize;
        return true;
    }
};

// src: PDB 1.10.155 (struct BSTScatterTableEntry: the members)
template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct BSTScatterTableDefaultHashPolicy)
template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    __forceinline static unsigned int Hash(const K& aKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey), 0);
        return uiCRC;
    }
};

// src: PDB 1.10.155 (struct BSTScatterTableHeapAllocator: the members)
template <class E>
struct BSTScatterTableHeapAllocator
{
    uint64_t unknown00;
    E* pEntries;
};

// src: PDB 1.10.155 (struct BSTScatterTableTraits)
template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef K Key;
    typedef V Value;
    typedef HashPolicy Hasher;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

// src: PDB 1.10.155 (class BSTScatterTableKernel: members, SetAt with its parameters, NoOpPreviousValueFunctor)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class F>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& aKey, const Value& aValue, F& aFunctor);

    __forceinline Entry* Find(Entry* apEntries, unsigned int auiHash, const Key& aKey) const
    {
        Entry* pFound = 0;
        if (apEntries)
        {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unknown00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* apEntries, unsigned int auiHash, const Key& aKey, const Value& aValue,
                                         F& aFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext)
    {
        pEntry->key = aKey;
        pEntry->value = aValue;
        pEntry->pNext = pSentinel;
        --uiFree;
        return true;
    }
    Entry* pCurrent = pEntry;
    do
    {
        if (pCurrent->key == aKey)
        {
            pCurrent->value = aValue;
            return true;
        }
        pCurrent = pCurrent->pNext;
    } while (pCurrent != pSentinel);
    if (!uiFree)
        return false;
    Entry* pFresh = 0;
    while (!pFresh)
    {
        uiLastFree = (uiLastFree - 1) & (uiSize - 1);
        if (!apEntries[uiLastFree].pNext)
            pFresh = &apEntries[uiLastFree];
    }
    --uiFree;
    unsigned int uiHomeHash;
    BSCRC32::GenerateCRC(uiHomeHash, reinterpret_cast<unsigned __int64>(pEntry->key), 0);
    Entry* pHome = &apEntries[uiHomeHash & (uiSize - 1)];
    if (pEntry == pHome)
    {
        pFresh->key = aKey;
        pFresh->value = aValue;
        pFresh->pNext = pEntry->pNext;
        pEntry->pNext = pFresh;
    }
    else
    {
        while (pHome->pNext != pEntry)
            pHome = pHome->pNext;
        memcpy_s(pFresh, sizeof(Entry), pEntry, sizeof(Entry));
        pHome->pNext = pFresh;
        pEntry->key = aKey;
        pEntry->value = aValue;
        pEntry->pNext = pSentinel;
    }
    return true;
}

// src: PDB 1.10.155 (class BSTScatterTableBase: bases, Rehash, GetAt, SetAt, RemoveAt)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;
    typedef typename Kernel::Entry Entry;

    __forceinline bool GetAt(const Key& aKey, Value& aValue) const
    {
        unsigned int uiHash = Traits::Hasher::Hash(aKey);
        Entry* pEntry = Kernel::Find(this->pEntries, uiHash, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->value;
        return bFound;
    }

    __forceinline void SetAt(const Key& aKey, const Value& aValue)
    {
        unsigned int uiHash = Traits::Hasher::Hash(aKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(this->pEntries, uiHash, aKey, aValue, kFunctor))
            Rehash();
    }

    __forceinline bool RemoveAt(const Key& aKey)
    {
        unsigned int uiHash = Traits::Hasher::Hash(aKey);
        Entry* pEntries = this->pEntries;
        bool bRemoved = false;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (this->uiSize - 1)];
            if (pEntry->pNext)
            {
                Entry* pPrev = 0;
                do
                {
                    if (pEntry->key == aKey)
                    {
                        Entry* pNext = pEntry->pNext;
                        bRemoved = true;
                        if (pNext == this->pSentinel)
                        {
                            if (pPrev)
                                pPrev->pNext = this->pSentinel;
                            pEntry->pNext = 0;
                        }
                        else
                        {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                            pNext->pNext = 0;
                        }
                        ++this->uiFree;
                    }
                    else
                    {
                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    }
                } while (!bRemoved && pEntry != this->pSentinel);
            }
        }
        return bRemoved;
    }

private:
    void Rehash();
};

// src: PDB 1.10.155 (class BSTHashMap over the default scatter table; the size, 0x30)
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy<K>,
                                                      BSTScatterTableHeapAllocator<Entry>, 8> >
        Table;

    __forceinline bool GetAt(const K& aKey, V& aValue) const { return kTable.GetAt(aKey, aValue); }
    __forceinline void SetAt(const K& aKey, const V& aValue) { kTable.SetAt(aKey, aValue); }
    __forceinline bool RemoveAt(const K& aKey) { return kTable.RemoveAt(aKey); }

    uint64_t unknown00;
    Table kTable;
};

// src: PDB 1.10.155 (the virtual destructor, the virtual functions up to InitItemImpl, the members and the
// non-virtual methods with their parameters; a private stand-in)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008(void);
    virtual void InitializeDataComponent(void);
    virtual void ClearDataComponent(void);
    virtual void InitComponent(void);
    virtual void unknown028(void);
    virtual void unknown030(void);
    virtual void InitializeData(void);
    virtual void ClearData(void);
    virtual void Load(void);
    virtual void LoadPartial(void);
    virtual void LoadEdit(void);
    virtual void CreateDuplicateForm(void);
    virtual void AddChange(void);
    virtual void RemoveChange(void);
    virtual void FindInFileFast(void);
    virtual void CheckSaveGame(void);
    virtual void SaveGame(void);
    virtual void LoadGame(void);
    virtual void InitLoadGame(void);
    virtual void FinishLoadGame(void);
    virtual void Revert(void);
    virtual void InitItemImpl();   // slot 22 (+0xb0)

    // src: PC_PDB_2019 0x140152c90 (GetFormByNumericID with its parameter)
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    bool GetInitialized() const { return ((iFormFlags >> 3) & 1) != 0; }

    // src: PC_PDB_2019 0x140153d70 (SetInitialized with its parameter)
    void SetInitialized(bool abInitialized);

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;           // 0x10
    unsigned int iFormID;              // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;           // 0x1a
    uint8_t unknown01B[0x5];
};

// src: PDB 1.10.155 (base and the member; the size, 0x28)
class BGSStoryManagerTreeForm : public TESForm
{
public:
    unsigned int iLastVisitorID;
    uint8_t unknown024[0x4];
};

// src: PDB 1.10.155 (base; the size, 0x2f0)
class TESQuest : public BGSStoryManagerTreeForm
{
public:
    uint8_t unknown028[0x2c8];
};

// src: PDB 1.10.155 (base, InitItemImpl; the size, 0x48)
class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm
{
public:
    // src: PC_PDB_2019 0x1407f20b0
    virtual void InitItemImpl();

    uint8_t unknown028[0x20];
};

// src: PDB 1.10.155 (base, the members at their offsets; the size, 0xe0)
class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase
{
public:
    virtual void InitItemImpl();

    // src: PC_PDB_2019 0x1407f52c0 (SetQuestHoursUntilReset with its parameters)
    void SetQuestHoursUntilReset(TESQuest* apQuest, float afHours);

    BSTArray<TESQuest*, BSTArrayHeapAllocator> Children;              // 48
    BSTHashMap<TESQuest*, unsigned int> PerQuestFlags;                // 60
    BSTHashMap<TESQuest*, float> PerQuestHoursUntilReset;             // 90
    unsigned int uiNumQuestsToStart;                                  // c0
    BSTArray<float, BSTArrayHeapAllocator> ChildrenLastRunA;          // c8
};

// Hours-to-seconds scale factor used when initializing per-quest reset intervals.
extern float real_3d2aaaab;

// src: PC_PDB_2019 0x1407f59a0
void BGSStoryManagerQuestNode::InitItemImpl()
{
    if (GetInitialized())
        return;

    BGSStoryManagerNodeBase::InitItemImpl();

    unsigned int uiCount = Children.QSize();
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        unsigned int uiFormID = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(Children[i]));
        TESQuest* pquest = dynamic_cast<TESQuest*>(GetFormByNumericID(uiFormID));
        Children[i] = pquest;
        TESQuest* pNewKey = pquest;
        TESQuest* pOldKey = reinterpret_cast<TESQuest*>(static_cast<unsigned __int64>(uiFormID));

        unsigned int iflags;
        if (PerQuestFlags.GetAt(pOldKey, iflags))
        {
            if (pquest)
                PerQuestFlags.SetAt(pNewKey, iflags);
            PerQuestFlags.RemoveAt(pOldKey);
        }

        float ftime;
        if (PerQuestHoursUntilReset.GetAt(pOldKey, ftime))
        {
            if (pquest)
                PerQuestHoursUntilReset.SetAt(pNewKey, ftime);
            PerQuestHoursUntilReset.RemoveAt(pOldKey);
        }
    }

    for (unsigned int i = 0; i < Children.QSize(); ++i)
    {
        bool bDuplicate = false;
        TESQuest* pChild = Children[i];
        if (pChild)
        {
            for (unsigned int j = 1; j <= i; ++j)
            {
                if (pChild == Children[j - 1])
                    bDuplicate = true;
            }
        }
        if (!pChild || bDuplicate)
        {
            Children.Remove(i, 1);
            --i;
        }
    }

    ChildrenLastRunA.SetSize(Children.QSize());
    for (unsigned int i = 0; i < Children.QSize(); ++i)
        ChildrenLastRunA[i] = 0.0f;

    unsigned int uiChild = 0;
    if (uiChild < Children.QSize())
    {
        const float fFactor = real_3d2aaaab;
        do
        {
            float ftime;
            if (PerQuestHoursUntilReset.GetAt(Children[uiChild], ftime) && ftime > 0.0f)
                SetQuestHoursUntilReset(Children[uiChild], ftime * fFactor);
        } while (++uiChild < Children.QSize());
    }

    SetInitialized(true);
}
}   // namespace ns_BGSStoryManagerQuestNode_InitItemImpl
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407f5f80  shared/radiant story/BGSStoryManagerQuestNode.cpp:417
class BGSStoryManagerQuestNode_AcceptVisitor_Visitor
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Visit(void* object, bool flag); // 0x10
};

// Reasoned: presents this object to a visitor (with the flag set).
struct BGSStoryManagerQuestNode_AcceptVisitor_Object
{
    void BGSStoryManagerQuestNode_AcceptVisitor(BGSStoryManagerQuestNode_AcceptVisitor_Visitor* visitor);
};

void BGSStoryManagerQuestNode_AcceptVisitor_Object::BGSStoryManagerQuestNode_AcceptVisitor(BGSStoryManagerQuestNode_AcceptVisitor_Visitor* visitor)
{
    visitor->Visit(this, true);
}

// @f4 0x1407f5fa0  shared/radiant story/BGSStoryManagerQuestNode.cpp:461
namespace ns_BGSStoryManagerQuestNode_GetQuestsStarted {
extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

int BGSStoryManagerQuestNode_GetQuestsStarted(int64_t self)

{
  int64_t value1;
  uint32_t value2;
  uint32_t index2;
  uint64_t value4;
  int index;
  int64_t *value6;
  int64_t index3;

  index = 0;
  if (((fields::BGSStoryManagerQuestNode *)self)->Children_iSize != 0) {
    value6 = *(int64_t * *)&((fields::BGSStoryManagerQuestNode *)self)->Children_pBuffer;
    value4 = (uint64_t)((fields::BGSStoryManagerQuestNode *)self)->Children_iSize;
    do {
      value1 = *value6;
      value2 = 0xffffffff;
      index2 = 0;
      if (*(uint32_t *)(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller + 0x68) == 0) {
finish:
        value2 = 0xffffffff;
        index2 = 0;
        if (*(uint32_t *)(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller + 0x50) != 0) {
          index3 = 0;
          do {
            if (value2 != 0xffffffff) goto done;
            if (*(int64_t *)(index3 + *(int64_t *)(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller + 0x40)) == value1) {
              value2 = index2;
            }
            index2 = index2 + 1;
            index3 = index3 + 8;
          } while (index2 < *(uint32_t *)(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller + 0x50));
          if (value2 != 0xffffffff) goto done;
        }
        value2 = 0xffffffff;
        index2 = 0;
        if (*(uint32_t *)(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller + 0x80) != 0) {
          index3 = 0;
          do {
            if (value2 != 0xffffffff) goto done;
            if (*(int64_t *)(index3 + *(int64_t *)(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller + 0x70)) == value1) {
              value2 = index2;
            }
            index2 = index2 + 1;
            index3 = index3 + 8;
          } while (index2 < *(uint32_t *)(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller + 0x80));
          if (value2 != 0xffffffff) goto done;
        }
      }
      else {
        index3 = 0;
        do {
          if (value2 != 0xffffffff) goto done;
          if (*(int64_t *)(index3 + *(int64_t *)(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller + 0x58)) == value1) {
            value2 = index2;
          }
          index2 = index2 + 1;
          index3 = index3 + 8;
        } while (index2 < *(uint32_t *)(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller + 0x68));
        if (value2 == 0xffffffff) goto finish;
done:
        index = index + 1;
      }
      value6 = value6 + 1;
      value4 = value4 - 1;
    } while (value4 != 0);
  }
  return index;
}
}   // namespace ns_BGSStoryManagerQuestNode_GetQuestsStarted

// @f4 0x1407f63f0  shared/radiant story/BGSStoryManagerQuestNode.cpp:474
namespace ns_BGSStoryManagerQuestNode_Revert {
// Reverts the quest node: the last-run time of each child quest goes back to zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// A BSTArray's layout over the shared headers: its heap block, then its element count.
template <class T>
class BSTArray
{
public:
    uint32_t size() const { return base.size; }
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESQuest;

// src: RTTI (BGSLoadFormBuffer)
class BGSLoadFormBuffer;

// src: RTTI (BGSStoryManagerQuestNode; bases BGSStoryManagerNodeBase, BGSStoryManagerTreeForm, TESForm); members
// after CommonLibF4 BGSStoryManagerTreeForm.h
class BGSStoryManagerQuestNode
{
public:
    virtual ~BGSStoryManagerQuestNode();
    void Revert(BGSLoadFormBuffer* buffer);   // the node's Revert

    unsigned char unknown008[0x40];
    BSTArray<TESQuest*> children;       // 048
    unsigned char unknown060[0x68];     // perQuestFlags, perQuestHoursUntilReset, numQuestsToStart
    BSTArray<float> childrenLastRun;    // 0C8
};

void BGSStoryManagerQuestNode::Revert(BGSLoadFormBuffer* buffer)
{
    for (uint32_t i = 0; i < children.size(); ++i)
        childrenLastRun[i] = 0.0f;
}
}   // namespace ns_BGSStoryManagerQuestNode_Revert

// @f4 0x1407f6420  shared/radiant story/BGSStoryManagerQuestNode.cpp:482
namespace ns_BGSStoryManagerQuestNode_SaveGame {
// src: PC_PDB_2019 0x1407f6420 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

class TESQuest;

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, both SaveData overloads used
// here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (0x140043fe0, 0x1400088c0, 0x1400086d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: element access and the count)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    uint32_t GetSize() const { return size; }
};

// src: PDB 1.10.155 (SaveGame); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    uint8_t unknown008[0x18];
};

class BGSStoryManagerTreeForm : public TESForm
{
private:
    uint8_t unknown020[0x8];
};

class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm
{
private:
    uint8_t unknown028[0x20];
};

// src: PDB 1.10.155 (base, members, SaveGame)
class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSTArray<TESQuest*, BSTArrayHeapAllocator> Children;
    uint8_t unknown060[0x68];
    BSTArray<float, BSTArrayHeapAllocator> ChildrenLastRunA;
};

// Saves the node, then the number of quests under it and, for each, when it last ran. The metadata argument is
// unused by these writes and the game's code shows no value for it: written 0.
void BGSStoryManagerQuestNode::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    BGSStoryManagerNodeBase::SaveGame(apSaveGameBuffer);

    unsigned int uisize = Children.GetSize();
    apSaveGameBuffer->SaveData(&uisize, sizeof(uisize), 0);
    for (unsigned int i = 0; i < uisize; ++i)
        apSaveGameBuffer->SaveData(&ChildrenLastRunA[i], sizeof(float), 0);
}
}   // namespace ns_BGSStoryManagerQuestNode_SaveGame

// @f4 0x1407f64e0  shared/radiant story/BGSStoryManagerQuestNode.cpp:493
extern "C" void TESForm_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t size, uint32_t count);

struct Cls {
    uint8_t unk00[0x58];
    uint32_t unk58;
    uint8_t unk5c[0x6c];
    float* unk_c8;
};

extern "C" void BGSStoryManagerQuestNode_LoadGame(Cls* self, void* stream)
{
    TESForm_LoadGame(self);
    uint32_t count = 0;
    float value = 0.0f;
    BGSLoadGameBuffer_LoadDataEndian(stream, &count, 4, 4);
    uint32_t i = 0;
    if (count > 0) {
        do {
            BGSLoadGameBuffer_LoadDataEndian(stream, &value, 4, 4);
            if (i < self->unk58) {
                self->unk_c8[i] = value;
            }
            ++i;
        } while (i < count);
    }
}

// @f4 0x1407f6580  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_BGSStoryManagerQuestNode_lambda_44efb4e8_operator_call {
struct BGSBaseAlias {
    virtual void Slot0() = 0;
    virtual void Load() = 0;
    virtual void InitItem() = 0;
    virtual void QType() = 0;
    virtual void QExternalQuest() = 0;
    virtual void ClearExternalQuest() = 0;
    virtual void Notify() = 0;
};

// BGSStoryManagerQuestNode_lambda_44efb4e8_operator_call: notify the optional object, then report success.
int BGSStoryManagerQuestNode_lambda_44efb4e8_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias) apAlias->Notify();
    return BSContainer::Continue;
}
}   // namespace ns_BGSStoryManagerQuestNode_lambda_44efb4e8_operator_call

// @f4 0x1407f65b0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSStoryManagerQuestNode_lambda_44efb4e8_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1407f65e0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_AlwaysMatchExtractValueFunctor {

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, uint32_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_AlwaysMatchExtractValueFunctor

// @f4 0x1407f66b0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_float {
class TESQuest;

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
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

    // Copies the removed value out through the caller's pointer.
    struct AlwaysMatchExtractValueFunctor
    {
        value_type* pValue;
        bool operator()(const value_type& aValue)
        {
            *pValue = aValue;
            return true;
        }
    };

    template <class Predicate>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey,
                             Predicate& arFunctor);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
template <class Predicate>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue,
                                                        const key_type& arKey, Predicate& arFunctor)
{
    bool removed = false;
    if (apTable) {
        entry_type* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry->pNext) {
            entry_type* previous = 0;
            do {
                if (entry->key == arKey) {
                    removed = arFunctor(entry->value);
                    if (removed) {
                        entry_type* next = entry->pNext;
                        if (next == pTerminator) {
                            if (previous)
                                previous->pNext = pTerminator;
                            entry->pNext = 0;
                        } else {
                            entry->pNext = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->pNext = 0;
                        }
                        ++uiFree;
                        break;
                    }
                    entry = pTerminator;
                } else {
                    previous = entry;
                    entry = entry->pNext;
                }
            } while (entry != pTerminator && !removed);
        }
    }
    return removed;
}

typedef BSTScatterTableKernel<BSTScatterTableTraits<TESQuest*, float, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESQuest*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest*, float, BSTScatterTableDefaultKVStorage> >, 8> >
    QuestFloatKernel;

// src: PC_PDB_2019 0x1407f66b0
template bool QuestFloatKernel::ConditionalRemoveAt<QuestFloatKernel::AlwaysMatchExtractValueFunctor>(
    QuestFloatKernel::entry_type* apTable, unsigned int auiHashValue, TESQuest* const& arKey,
    QuestFloatKernel::AlwaysMatchExtractValueFunctor& arFunctor);
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_float

// @f4 0x1407f67c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSStoryManagerQuestNode {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BGSStoryManagerQuestNode(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSStoryManagerQuestNode

// @f4 0x1407f6890  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESQuest_uint {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESQuest_uint(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_TESQuest_uint

// @f4 0x1407f6950  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESQuest_float {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESQuest_float(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_TESQuest_float

// @f4 0x1407f6a10  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESQuest_uint(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESQuest_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESQuest_uint(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_NoOpPreviousValueFunctor

// @f4 0x1407f6b80  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_float_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESQuest_float(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESQuest_float_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESQuest_float(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_float_NoOpPreviousValueFunctor

// @f4 0x1407f6cf0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_uint_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_TESQuest_NoOpPreviousValueFunctor(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_TESQuest_uint(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_TESQuest_uint_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_TESQuest_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESQuest_uint(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_uint_BSTScatterTableKernel

// @f4 0x1407f6d80  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_float_BSTScatterTableKernel {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESQuest_float_NoOpPreviousValueFunctor(void* map, void* table, uint32_t hash, uint64_t* key, uint64_t a3, uint64_t a4);
void BSTScatterTableBase_Rehash_TESQuest_float(void* map);
}

struct Map {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* table;
};

void BSTScatterTableBase_SetAtImpl_TESQuest_float_BSTScatterTableKernel(Map* map, uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    uint32_t h = hash;
    while (!BSTScatterTableKernel_SetAt_TESQuest_float_NoOpPreviousValueFunctor(map, map->table, h, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESQuest_float(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_float_BSTScatterTableKernel

// @f4 0x1407f6e10  bscore/BSTArray.inl:43
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESQuest_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}

// @f4 0x1407f7030  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSStoryManagerQuestNode_117_ctor {
class BGSStoryManagerQuestNode;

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
ConcreteFormFactory<BGSStoryManagerQuestNode, 117>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(117, this);
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerQuestNode_117_ctor

// @f4 0x1407f7150  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_dtor {
struct TESQuest;  // TESQuest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESQuest_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestPtrArray::BSTArray_TESQuest_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_dtor

// @f4 0x1407f7210  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESQuest_uint {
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

void BSTScatterTableKernel_NoOpFunctor_TESQuest_uint(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESQuest_uint(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESQuest_uint(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_TESQuest_uint

// @f4 0x1407f72d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESQuest_float {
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

void BSTScatterTableKernel_NoOpFunctor_TESQuest_float(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESQuest_float(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESQuest_float(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_TESQuest_float

// @f4 0x1407f73f0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSStoryManagerQuestNode_117_dtor {
class BGSStoryManagerQuestNode;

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
ConcreteFormFactory<BGSStoryManagerQuestNode, 117>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(117);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerQuestNode_117_dtor

// @f4 0x1407f7420
namespace ns_BGSStoryManagerQuestNode_dtor {
struct BGSStoryManagerQuestNode;


struct Member68_Object
{
	char data[0x30];
};

struct Member98_Object
{
	char data[0x30];
};

#pragma pack(push, 1)
struct BGSStoryManagerQuestNode
{
	void** pVtable;
	char pad08[0x38];
	Member40_Object k40;
	BSTArrayHeapAllocator k48;
	unsigned int Children_iSize;
	char pad5c[0xc];
	Member68_Object k68;
	Member98_Object k98;
	BSTArrayHeapAllocator kc8;
	unsigned int ChildrenLastRunA_iSize;
};
#pragma pack(pop)

extern void* BGSStoryManagerNodeBase_vftable[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSTScatterTableBase_dtor_TESQuest_float(void*);
void BSTScatterTableBase_dtor_TESQuest_uint(void*);
void BGSStoryManagerNodeBase_ClearData(BGSStoryManagerQuestNode*);
void TESCondition_dtor(void*);
void TESForm_dtor(BGSStoryManagerQuestNode*);

void BGSStoryManagerQuestNode_dtor(BGSStoryManagerQuestNode* apThis)
{
	if (apThis->kc8.data)
	{
	apThis->kc8.Deallocate();
	apThis->ChildrenLastRunA_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->ChildrenLastRunA_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->kc8);
	BSTScatterTableBase_dtor_TESQuest_float(&apThis->k98);
	BSTScatterTableBase_dtor_TESQuest_uint(&apThis->k68);
	if (apThis->k48.data)
	{
	apThis->k48.Deallocate();
	apThis->Children_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->Children_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k48);
	apThis->pVtable = BGSStoryManagerNodeBase_vftable;
	BGSStoryManagerNodeBase_ClearData(apThis);
	TESCondition_dtor(&apThis->k40);
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSStoryManagerQuestNode_dtor

// @f4 0x1407f7520
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESQuest_BSTScatterTableDefaultKVStorage {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESQuest_BSTScatterTableDefaultKVStorage(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESQuest_BSTScatterTableDefaultKVStorage

// @f4 0x1407f7570
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESQuest_float {
extern uint32_t MemoryManager_Instance_uiinitFence;   // pool init state
extern uint8_t MemoryManager_Instance_cbuffer[];  // pool
void MemoryManager_UpdateInitState(void* pool, uint32_t* initState);
void MemoryManager_Deallocate(void* pool, void* block, uint32_t flags);

struct PooledEntryHolder {
    ~PooledEntryHolder() { entry = 0; }

    void* unk00;
    void* unk08;
    void* entry;
};

// src: reasoned name (scalar deleting destructor returning the block to the pool)
PooledEntryHolder* BSTScatterTableEntry_scalar_deleting_dtor_TESQuest_float(PooledEntryHolder* holder, uint32_t flags)
{
    holder->~PooledEntryHolder();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, holder, 0);
    }
    return holder;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESQuest_float

// @f4 0x1407f75c0
namespace ns_ConcreteFormFactory_BGSStoryManagerQuestNode_117_scalar_deleting_dtor {
class BGSStoryManagerQuestNode;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(void* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

template<class Form, uint8_t FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};

class StoryManagerQuestNodeFactory : public ConcreteFormFactory<BGSStoryManagerQuestNode, 0x75>
{
public:
    StoryManagerQuestNodeFactory* ConcreteFormFactory_BGSStoryManagerQuestNode_117_scalar_deleting_dtor(uint32_t deletionFlags);
};

StoryManagerQuestNodeFactory* StoryManagerQuestNodeFactory::ConcreteFormFactory_BGSStoryManagerQuestNode_117_scalar_deleting_dtor(uint32_t deletionFlags)
{
    ConcreteFormFactory<BGSStoryManagerQuestNode, 0x75>::~ConcreteFormFactory();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerQuestNode_117_scalar_deleting_dtor

// @f4 0x1407f7630
namespace ns_BGSStoryManagerQuestNode_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSStoryManagerQuestNode_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSStoryManagerQuestNode_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSStoryManagerQuestNode_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSStoryManagerQuestNode_scalar_deleting_dtor

// @f4 0x1407f7790  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESQuest_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESQuest_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESQuest_BSTScatterTableDefaultKVStorage

// @f4 0x1407f77e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESQuest_float {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESQuest_float(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESQuest_float

// @f4 0x1407f7830  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_Clear {
struct TESQuest;  // TESQuest

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_Clear

// @f4 0x1407f7900  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSStoryManagerQuestNode_117_Create {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}


// BGSStoryManagerQuestNode: a form class (0xE0 bytes).
class BGSStoryManagerQuestNode {
public:
    // BGSStoryManagerQuestNode::BGSStoryManagerQuestNode  // src: modding community (Buffout 4 PDB)
    TESForm* BGSStoryManagerQuestNode_ctor();
};

// ConcreteFormFactory<BGSStoryManagerQuestNode, 117>: makes the forms of type 117.
class BGSStoryManagerQuestNodeFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new BGSStoryManagerQuestNode.
TESForm* BGSStoryManagerQuestNodeFormFactory::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0xE0, 0, false);  // sizeof(BGSStoryManagerQuestNode)
    if (memory) {
        return static_cast<BGSStoryManagerQuestNode*>(memory)->BGSStoryManagerQuestNode_ctor();
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerQuestNode_117_Create

// @f4 0x1407f7950  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESQuest_uint(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1407f7990  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESQuest_float {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESQuest_float(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESQuest_float

// @f4 0x1407f7a30  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSStoryManagerQuestNode_2 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_BGSStoryManagerQuestNode_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSStoryManagerQuestNode_2

// @f4 0x1407f7a90  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESQuest_float {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_TESQuest_float(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESQuest_float

// @f4 0x1407f7af0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESQuest_uint {
struct HandleMap_Entry {
    void* key;
    unsigned int value;
    HandleMap_Entry* next;
};

struct HandleMap {
    unsigned int pad00;
    unsigned int capacity;
    char pad08[0x8];
    HandleMap_Entry* sentinel;
    char pad18[0x8];
    HandleMap_Entry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned int* hash, const void* key, unsigned int seed);

// src: reasoned name (hash lookup that copies the stored value out when the key is present)
bool HandleMap_GetAt(HandleMap* map, void* const* aKey, unsigned int* aValue)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HandleMap_Entry* result = 0;
    if (map->entries) {
        HandleMap_Entry* e = &map->entries[hash & (map->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == *aKey) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != map->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        *aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESQuest_uint

// @f4 0x1407f7b90  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESQuest_float {
struct TESQuest;

struct BSTScatterEntry {
    TESQuest* key;
    uint8_t pad08[0x8];
    BSTScatterEntry* next;
};

struct BSTScatterTable {
    uint8_t pad00[0x4];
    uint32_t capacity;
    uint8_t pad08[0x8];
    BSTScatterEntry* sentinel;
    uint8_t pad18[0x8];
    BSTScatterEntry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

// src: PC_PDB_2019 0x1407f7b90
bool BSTScatterTableBase_GetAtImpl_TESQuest_float(BSTScatterTable* table, TESQuest* const& aKey, float& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    BSTScatterEntry* result = 0;
    if (table->entries) {
        BSTScatterEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry) {
            if (entry->next) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->sentinel);
            }
        }
    }
    bool found = result != 0;
    if (found)
        aValue = *(float*)&result->pad08[0];
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESQuest_float

// @f4 0x1407f7c30  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSStoryManagerQuestNode_117_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSStoryManagerQuestNode;

const ENUM_FORM_ID kSMQN = static_cast<ENUM_FORM_ID>(0x75);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSStoryManagerQuestNode, kSMQN>*)
{
    return kSMQN;
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerQuestNode_117_GetFormID

// @f4 0x1407f7c40  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSStoryManagerQuestNode_117_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSStoryManagerQuestNode_117_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerQuestNode_117_GetFormName

// @f4 0x1407f7c50  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESQuest_uint {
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

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TESQuest_uint(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESQuest_uint

// @f4 0x1407f7cb0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESQuest_float {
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

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TESQuest_float(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESQuest_float

// @f4 0x1407f7ea0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_MoveItems {
struct TESQuest;  // TESQuest

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESQuestPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESQuest*));
}
}   // namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407f7ed0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESQuest_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESQuest_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESQuest_uint

// @f4 0x1407f7ee0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESQuest_float {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESQuest_float()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESQuest_float

// @f4 0x1407f7ef0  shared/radiant story/BGSStoryManagerQuestNode.h:52
namespace ns_BGSStoryManagerQuestNode_QChildCount {
// Stand-in for the object whose int field at 0x58 is read.
class TESFileArray;
struct BGSStoryManagerQuestNode {
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    BGSStoryManagerBranchNode* pParent;
    BGSStoryManagerNodeBase* pPrevSibling;
    void* unk38;
    TESConditionItem* Conditions;
    void* Children_pBuffer;
    void* unk50;
    int Children_iSize;
};

int BGSStoryManagerQuestNode_QChildCount(const BGSStoryManagerQuestNode* self)
{
    return self->Children_iSize;
}
}   // namespace ns_BGSStoryManagerQuestNode_QChildCount

// @f4 0x1407f7f00  bscore/BSTScatterTable.h:1615
// Returns the object it is given unchanged.
void* BSTScatterTableDefaultKVStorage_TESQuest_unsigned_int_QKey(void* self)
{
    return self;
}

// @f4 0x1407f7f10  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_TESQuest_float_QKey {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* BSTScatterTableDefaultKVStorage_TESQuest_float_QKey(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESQuest_float_QKey

// @f4 0x1407f7f20  bscore/BSTScatterTable.h:77
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_TESQuest_uint(void* object)
{
    return object;
}

// @f4 0x1407f7f30  bscore/BSTScatterTable.h:77
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_TESQuest_float_BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}

// @f4 0x1407f7f40  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESQuest_uint {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_TESQuest_uint[];

void* BSTScatterTableKernel_QTerminatorAddr_TESQuest_uint()
{
    return BSTScatterTableKernel_deadbeef_TESQuest_uint;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESQuest_uint

// @f4 0x1407f7f50  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_TESQuest_float[];

void* BSTScatterTableKernel_QTerminatorAddr_TESQuest_float()
{
    return BSTScatterTableKernel_deadbeef_TESQuest_float;
}

// @f4 0x1407f7f60  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESQuest_unsigned_int_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESQuest_unsigned_int_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESQuest_unsigned_int_QValue

// @f4 0x1407f7f70  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESQuest_float_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESQuest_float_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESQuest_float_QValue

// @f4 0x1407f7f80  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESQuest_uint {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESQuest_uint(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESQuest_uint

// @f4 0x1407f7f90  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESQuest_float {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESQuest_float(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESQuest_float

// @f4 0x1407f7fa0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESQuest_uint {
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
extern "C" void BSTScatterTableKernel_SetAt_TESQuest_BSTScatterTableHeapAllocator(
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
    void BSTScatterTableBase_Rehash_TESQuest_uint();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESQuest_uint() {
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
                BSTScatterTableKernel_SetAt_TESQuest_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESQuest_uint

// @f4 0x1407f80b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESQuest_float {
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
extern "C" void BSTScatterTableKernel_SetAt_TESQuest_float_BSTScatterTableHeapAllocator(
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
    void BSTScatterTableBase_Rehash_TESQuest_float();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESQuest_float() {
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
                BSTScatterTableKernel_SetAt_TESQuest_float_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESQuest_float

// @f4 0x1407f81c0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_Remove {
void BSTArray_TESQuest_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_Remove

// @f4 0x1407f8220  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_TESQuest_uint {
// BSTHashMapBase_RemoveAt_TESQuest_uint: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_TESQuest_uint(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_TESQuest_uint(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_TESQuest_uint

// @f4 0x1407f8280  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_TESQuest_float {
// BSTHashMapBase_RemoveAt_TESQuest_float: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_float(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_TESQuest_float(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_TESQuest_float(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_float(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_TESQuest_float

// @f4 0x1407f82e0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_TESQuest_BSTScatterTableHeapAllocator {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_TESQuest_BSTScatterTableHeapAllocator(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_TESQuest_BSTScatterTableHeapAllocator

// @f4 0x1407f8310  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_TESQuest_float {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_float(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_TESQuest_float(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_float(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_TESQuest_float

// @f4 0x1407f8340  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_TESQuest_uint {
// BSTScatterTableBase_RemoveAtImpl_TESQuest_uint: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_TESQuest_uint(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_TESQuest_uint(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_TESQuest_uint

// @f4 0x1407f83a0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_TESQuest_float {

struct ScatterTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* buckets;

    bool BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_float(ScatterEntry* storage, uint32_t hash, const char* const& key,
                       uint32_t* const& removedValue);
    bool BSTScatterTableBase_RemoveAtImpl_TESQuest_float(const char* const& key, uint32_t* removedValue);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

bool ScatterTable::BSTScatterTableBase_RemoveAtImpl_TESQuest_float(const char* const& aKey, uint32_t* removedValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);

    uint32_t* const output = removedValue;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESQuest_float(buckets, hash, aKey, output);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_TESQuest_float

// @f4 0x1407f8430  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESQuest_uint(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESQuest_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESQuest_uint(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_BSTScatterTableHeapAllocator

// @f4 0x1407f8580  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_float_BSTScatterTableHeapAllocator {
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
    bool BSTScatterTableKernel_SetAt_TESQuest_float_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_TESQuest_float(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESQuest_float_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_TESQuest_float(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_float_BSTScatterTableHeapAllocator

// @f4 0x1407f86d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESQuest_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESQuest_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESQuest_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESQuest_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESQuest_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_uint_BSTScatterTableHeapAllocator

// @f4 0x1407f8760  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_float_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESQuest_float_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESQuest_float(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESQuest_float_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESQuest_float_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESQuest_float(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_float_BSTScatterTableHeapAllocator

// @f4 0x142a6b400  shared/radiant story/BGSStoryManagerQuestNode.cpp:31
extern unsigned char sSMQuestNodeFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sSMQuestNodeFactory();

void init_sSMQuestNodeFactory()
{
    IFormFactory_RegisterFormFactory(0x75, sSMQuestNodeFactory);
    atexit_atonexit(atexit_sSMQuestNodeFactory);
}
