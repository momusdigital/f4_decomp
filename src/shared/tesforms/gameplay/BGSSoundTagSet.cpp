// Functions of shared/tesforms/gameplay/BGSSoundTagSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <string.h>
#include "BSFixedString.h"
#include <new>
#include "NiPoint3.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/MapEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScrapBuffer.h"
#include "shared/TableEntry.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/FixedStr.h"
#include "shared/FixedString.h"
#include "MemoryManager.h"
#include "types/BGSSoundDescriptorForm.h"

// @f4 0x1402deb70  shared/tesforms/gameplay/BGSSoundTagSet.cpp:26
namespace ns_BGSSoundTagSet_ctor {
extern char BSTScatterTableKernel_deadbeef_BSFixedString_BGSSoundDescriptorForm;

#pragma pack(push, 1)
// Stand-in for the base class; its constructor is TESForm_ctor.
class BGSSoundTagBase_TESForm_ctor
{
public:
    BGSSoundTagBase_TESForm_ctor() throw();
    virtual ~BGSSoundTagBase_TESForm_ctor();

    char pad08[0x1a - 0x8];
    uint8_t flags;              // 0x1a
    char pad1b[0x2c - 0x1b];
};

struct SoundTagData
{
    uint64_t field2c;           // 0x2c
    uint32_t field34;           // 0x34
    void* field38;              // 0x38
    char pad40[8];
    uint64_t field48;           // 0x48

    SoundTagData() throw() : field2c(0), field34(0), field38(&BSTScatterTableKernel_deadbeef_BSFixedString_BGSSoundDescriptorForm), field48(0) {}
};

// src: RTTI (class name)
class BGSSoundTagSet : public BGSSoundTagBase_TESForm_ctor
{
public:
    BGSSoundTagSet() throw();
    virtual ~BGSSoundTagSet();

    SoundTagData data;
};
#pragma pack(pop)

BGSSoundTagSet::BGSSoundTagSet() throw()
{
    flags = 0x99;
}
}   // namespace ns_BGSSoundTagSet_ctor

// @f4 0x1402debc0  shared/tesforms/gameplay/BGSSoundTagSet.cpp:32
namespace ns_BGSSoundTagSet_dtor {
extern const void* const BGSSoundTagSet_vftable[];
extern void BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm(void*);
extern void TESForm_dtor(void*);

// src: REASONED uses the class dispatch identified by RTTI, then destroys the member and base in order.
void DestroyBGSSoundTagSet(uint8_t* object) {
    *reinterpret_cast<const void* const**>(object) = BGSSoundTagSet_vftable;
    BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm(object + 0x28);
    TESForm_dtor(object);
}
}   // namespace ns_BGSSoundTagSet_dtor

// @f4 0x1402debf0  shared/tesforms/gameplay/BGSSoundTagSet.cpp:134
namespace ns_BGSSoundTagSet_LookupTag {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x28];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arTag)
{
    void* value = 0;
    Entry* e = table->table.find(arTag);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BGSSoundTagSet_LookupTag

// @f4 0x1402dec80  shared/tesforms/gameplay/BGSSoundTagSet.cpp:72
namespace ns_BGSSoundTagSet_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_TNAM = 0x4D414E54,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadBoundData(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf032();
    virtual void vf033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString* BSFixedString_ctor();                               // constructor (empty)
    BSFixedString* BSFixedString_ctor_2(const BSFixedString& arOther);   // copy constructor
    void BSFixedString_dtor();                                         // destructor
    BSFixedString& BSFixedString_operator_shl(const char* apString);           // operator=(const char*)

    const char* m_data;
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

class BGSSoundDescriptorForm;

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>)
struct SoundTagEntry
{
    BSFixedString key;                  // 00
    BGSSoundDescriptorForm* value;      // 08
    SoundTagEntry* next;                // 10
};

// src: PC_PDB_2019 (BSTScatterTableBase of the BSTHashMap; layout from the code)
struct SoundTagTable
{
    void BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm();                                         // Rehash (grows the table)

    static uint32_t CalcHash(const BSFixedString& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.m_data, 0);
        return hash;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    SoundTagEntry* GetFreeEntry(SoundTagEntry* apEntries)
    {
        SoundTagEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                SoundTagEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            m_freeCount = freeCount - 1;
        }
        return free;
    }

    // BSTScatterTable insert (or assign), inlined.  src: reasoned name
    __forceinline void Insert(const BSFixedString& arKey, BGSSoundDescriptorForm* apValue)
    {
        const uint32_t hash = CalcHash(arKey);
        for (;;) {
            SoundTagEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                SoundTagEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    SoundTagEntry* sentinel = m_sentinel;
                    entry->key.BSFixedString_ctor_2(arKey);
                    entry->value = apValue;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                SoundTagEntry* iter = entry;
                do {
                    if (iter->key.m_data == arKey.m_data) {
                        iter->value = apValue;
                        return;
                    }
                    iter = iter->next;
                } while (iter != m_sentinel);
                SoundTagEntry* free = GetFreeEntry(entries);
                if (free) {
                    SoundTagEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        SoundTagEntry* next = entry->next;
                        free->key.BSFixedString_ctor_2(arKey);
                        free->value = apValue;
                        free->next = next;
                        entry->next = free;
                    } else {
                        SoundTagEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(SoundTagEntry), entry, sizeof(SoundTagEntry));
                        prev->next = free;
                        SoundTagEntry* sentinel = m_sentinel;
                        entry->key.BSFixedString_ctor_2(arKey);
                        entry->value = apValue;
                        entry->next = sentinel;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    SoundTagEntry* m_sentinel;      // 10
    uint8_t pad18[0x20 - 0x18];
    SoundTagEntry* m_entries;       // 20
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, BGSSoundDescriptorForm*, BSTDefaultScatterTable>)
struct SoundTagMap
{
    uint8_t pad00[0x08];
    SoundTagTable m_table;          // 08
};

// One TNAM chunk: the descriptor's form ID followed by the tag string.  src: reasoned name
struct SoundTagHelper
{
    BSFixedString tag;              // 00
    uint32_t uiDescriptorFormID;    // 08
};

// src: PC_PDB_2019
class BGSSoundTagSet : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    SoundTagMap SoundTags;          // 20
};

// src: PC_PDB_2019 (BGSSoundTagSet::Load)
bool BGSSoundTagSet::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(false);
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->GetChunkData(editorID, apFile->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_TNAM: {
            SoundTagHelper helper;
            helper.tag.BSFixedString_ctor();
            const uint32_t size = apFile->m_chunkSize;
            helper.uiDescriptorFormID = 0;
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(size, 8);
            char* data = buffer.m_data;
            apFile->GetChunkData(data, size);
            memcpy_s(&helper.uiDescriptorFormID, sizeof(helper.uiDescriptorFormID), data, sizeof(helper.uiDescriptorFormID));
            helper.tag.BSFixedString_operator_shl(data + 4);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            SoundTags.m_table.Insert(helper.tag, (BGSSoundDescriptorForm*)(uintptr_t)helper.uiDescriptorFormID);
            helper.tag.BSFixedString_dtor();
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    return true;
}
}   // namespace ns_BGSSoundTagSet_Load

// @f4 0x1402df060  shared/tesforms/gameplay/BGSSoundTagSet.cpp:105
namespace ns_BGSSoundTagSet_InitItemImpl {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class TESFile;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    TESFile* GetFile(int32_t aiIndex);
    void SetInitialized(bool abInitialized);

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint8_t pad14[0x20 - 0x14];
};


namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(uint32_t auiFormID);
}

// Exchanges two values.  src: reasoned name
template <class T>
inline void BSTSwap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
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
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.pData, 0);
        return hash;
    }

    uint32_t size() const { return m_capacity - m_freeCount; }

    // Exchanges the contents (allocator excluded) with another table.  src: reasoned name
    void swap(BSTScatterTableBase& arOther)
    {
        BSTSwap(m_capacity, arOther.m_capacity);
        BSTSwap(m_freeCount, arOther.m_freeCount);
        BSTSwap(m_freeIndex, arOther.m_freeIndex);
        BSTSwap(m_sentinel, arOther.m_sentinel);
        BSTSwap(m_entries, arOther.m_entries);
    }

    // BSTScatterTable iterator: skips the free entries.  src: reasoned name
    struct iterator
    {
        explicit iterator(const BSTScatterTableBase& arTable) : m_entry(0), m_end(0)
        {
            if (arTable.m_entries) {
                m_entry = arTable.m_entries;
                m_end = arTable.m_entries + arTable.m_capacity;
            }
            while (arTable.m_entries && m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator(Entry* apEntry, Entry* apEnd) : m_entry(apEntry), m_end(apEnd)
        {
            while (m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator& operator++()
        {
            do
                ++m_entry;
            while (m_entry < m_end && !m_entry->next);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return m_entry != arOther.m_entry; }
        Entry* operator->() const { return m_entry; }

        Entry* m_entry;
        Entry* m_end;
    };

    iterator begin() const
    {
        return iterator(*this);
    }
    iterator end() const
    {
        Entry* pend;
        if (m_entries)
            pend = m_entries + m_capacity;
        else
            pend = 0;
        return iterator(pend, pend);
    }

    // src: symbol map (the constructor and destructor as placeholders: the function has no handler)
    void BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(uint32_t auiCount);     // BSTScatterTableBase(uint32_t)
    void BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm();                      // ~BSTScatterTableBase()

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

    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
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
};

typedef BSTScatterTableTraits<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SoundTagTraits;

// src: PC_PDB_2019 (the 8 bytes in front of the scatter table)
struct BSTHashMapHeader
{
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, BGSSoundDescriptorForm*, BSTDefaultScatterTable>)
class SoundTagMap : public BSTHashMapHeader, public BSTScatterTable<SoundTagTraits>
{
public:
    typedef BSTScatterTable<SoundTagTraits> Table;

    void swap(SoundTagMap& arOther)
    {
        Table* pthis = this;
        Table* pother = &arOther;
        pthis->Table::swap(*pother);
    }
};

// src: PC_PDB_2019
class BGSSoundTagSet : public TESForm
{
public:
    virtual void InitItemImpl();

    SoundTagMap SoundTags;          // 20
};

// src: PC_PDB_2019 0x1402df060
void BGSSoundTagSet::InitItemImpl()
{
    if (!IsInitialized()) {
        uint32_t uitempID = 0;
        SoundTagMap initMap;
        initMap.BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(SoundTags.size());
        for (SoundTagMap::iterator it = SoundTags.begin(), itEnd = SoundTags.end(); it != itEnd; ++it) {
            BGSSoundDescriptorForm* pdescriptor = it->value;
            uitempID = (uint32_t)(uintptr_t)pdescriptor;
            if (uitempID) {
                AddCompileIndex(uitempID, GetFile(-1));
                pdescriptor = BGSAudio::GetSoundDescriptor(uitempID);
                if (!pdescriptor)
                    continue;
            }
            initMap.SetAt(it->key, pdescriptor);
        }
        SoundTags.swap(initMap);
        SetInitialized(true);
        initMap.BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm();
    }
}
}   // namespace ns_BGSSoundTagSet_InitItemImpl

// @f4 0x1402df260  shared/tesforms/gameplay/BGSSoundTagSet.cpp:126
namespace ns_BGSSoundTagSet_ClearData {
// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

// The object that embeds the table.  src: reasoned name
struct BGSSoundTagSet
{
    uint64_t unk00;                 // 0x00
    uint64_t SourceFiles;                 // 0x08
    uint64_t unk10;                 // 0x10
    uint64_t unk18;                 // 0x18
    uint64_t unk20;                 // 0x20
    HashMap table;        // 0x28
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSoundDescriptorForm(MapEntry* entry, uint64_t* value);
void BSFixedString_dtor(MapEntry* entry);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

void BGSSoundTagSet_ClearData(BGSSoundTagSet* owner)
{
    MapEntry* entry = owner->table.buckets;
    if (entry != 0) {
        uint32_t remaining = owner->table.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSoundDescriptorForm(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = owner->table.buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
        owner->table.count = 0;
        owner->table.unk08 = 0;
        owner->table.buckets = 0;
        owner->table.unk0c = 0;
    } else {
        owner->table.count = 0;
        owner->table.unk08 = 0;
        owner->table.unk0c = 0;
    }
}
}   // namespace ns_BGSSoundTagSet_ClearData

// @f4 0x1402df330  shared/tesforms/gameplay/BGSSoundTagSet.cpp:40
namespace ns_BGSSoundTagSet_TagMapTESFileHelper_ctor_BSFixedString {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct LocalBSFixedString {
    void* data;
    uint32_t unk08;
};


extern "C" LocalBSFixedString* BGSSoundTagSet_TagMapTESFileHelper_ctor_BSFixedString(LocalBSFixedString* self, const LocalBSFixedString* asTag, BGSSoundDescriptorForm* apDescriptor)
{
    BSFixedString_ctor_2(self, asTag);
    if (apDescriptor != nullptr) {
        self->unk08 = apDescriptor->iFormID;
    } else {
        self->unk08 = 0;
    }
    return self;
}
}   // namespace ns_BGSSoundTagSet_TagMapTESFileHelper_ctor_BSFixedString

// @f4 0x1402df380  shared/tesforms/gameplay/BGSSoundTagSet.cpp:45
namespace ns_BGSSoundTagSet_TagMapTESFileHelper_Load {
// src: reasoned name unknown; kept as the placeholder.

struct ScrapBuffer
{
    uint8_t* data;
};

struct TESFile
{
    uint8_t unk00[0x2b8];
    uint32_t m_actualChunkSize;
};

struct TagMapTESFileHelper
{
    void* sTag;
    uint32_t uiDescriptorFormID;
    void Load(TESFile& source);
};

void MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint32_t size, uint32_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void TESFile_GetChunkData_uint(TESFile* source, uint8_t* out, uint32_t size);
void BSFixedString_operator_shl(TagMapTESFileHelper* target, const uint8_t* data);

// Serializes the source into a temporary buffer, copies its leading 32-bit
// header into the target and hands the remaining bytes to the target loader.
void TagMapTESFileHelper::Load(TESFile& arFile)
{
    uint32_t size = arFile.m_actualChunkSize;
    ScrapBuffer buf;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&buf, size, 8);
    uint8_t* data = buf.data;
    TESFile_GetChunkData_uint(&arFile, data, size);
    memcpy_s(&uiDescriptorFormID, 4, data, 4);
    BSFixedString_operator_shl(this, data + 4);
    MemoryManager_AutoScrapBuffer_dtor(&buf);
}
}   // namespace ns_BGSSoundTagSet_TagMapTESFileHelper_Load

// @f4 0x1402df430  shared/tesforms/gameplay/BGSSoundTagSet.cpp:111
namespace ns_BGSSoundTagSet_lambda_41efea92_operator_call {
class TESFile;

class TESForm {
public:
    TESFile* GetFile(int32_t idx);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

namespace BGSAudio {
    BGSSoundDescriptorForm* GetSoundDescriptor(uint32_t formID);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& outHash, uint64_t value, uint32_t seed);
}

struct BSFixedString {
    uint64_t data;
};


struct SoundTagTable {
    uint8_t pad00[0x20];
    void* entries;
};

struct BGSSoundTagSet {
    uint8_t pad00[0x08];
    SoundTagTable table;
};

extern bool BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(SoundTagTable* table, void* entries, uint32_t hash, const BSFixedString& asTag,
                          BGSSoundDescriptorForm* const& apDescriptor, NoOpPreviousValueFunctor& prev);
extern void BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm(SoundTagTable* table);

static inline uint32_t CalcTagHash(const BSFixedString& asTag) {
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, asTag.data, 0);
    return hash;
}

struct SoundTagResolveFunctor {
    uint32_t* pFormID;
    TESForm* pForm;
    BGSSoundTagSet* pTagSet;

    // src: PC_PDB_2019 0x1402df430
    uint32_t operator()(const BSFixedString& asTag, BGSSoundDescriptorForm* apDescriptor) const;
};

// src: PC_PDB_2019 0x1402df430
uint32_t SoundTagResolveFunctor::operator()(const BSFixedString& asTag, BGSSoundDescriptorForm* apDescriptor) const {
    TESForm* form = pForm;
    uint32_t* formIDPtr = pFormID;
    uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apDescriptor));
    *formIDPtr = formID;
    if (formID != 0 && form != nullptr) {
        TESFile* file = form->GetFile(-1);
        TESForm::AddCompileIndex(*formIDPtr, file);
        apDescriptor = BGSAudio::GetSoundDescriptor(*formIDPtr);
        if (apDescriptor == nullptr) {
            return 1;
        }
    }

    SoundTagTable* table = &pTagSet->table;
    uint32_t hash = CalcTagHash(asTag);
    NoOpPreviousValueFunctor noop;
    if (!BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(table, table->entries, hash, asTag, apDescriptor, noop)) {
        do {
            BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm(table);
        } while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(table, table->entries, hash, asTag, apDescriptor, noop));
    }
    return 1;
}
}   // namespace ns_BGSSoundTagSet_lambda_41efea92_operator_call

// @f4 0x1402df520  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_41efea92 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int BGSSoundTagSet_lambda_41efea92_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_41efea92(Table* table, void* aFunctor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = BGSSoundTagSet_lambda_41efea92_operator_call(aFunctor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_41efea92

// @f4 0x1402df5c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSSoundTagSet {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BGSSoundTagSet(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BGSSoundTagSet(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSoundTagSet

// @f4 0x1402df630  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BGSSoundDescriptorForm {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_BGSSoundDescriptorForm(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402df6f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_NoOpPreviousValueFunctor {
typedef void* PtrT;
extern "C" void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_BSFixedString_BGSSoundDescriptorForm(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const PtrT* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_BGSSoundDescriptorForm(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    PtrT value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const PtrT& newValue) {
        BSFixedString_ctor_2(&key, &newKey); value = newValue; next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const PtrT* value);
};

// src: PC_PDB_2019 0x1402df6f0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const PtrT* aValue) {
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
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_BGSSoundDescriptorForm(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_BGSSoundDescriptorForm(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_BGSSoundDescriptorForm(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_NoOpPreviousValueFunctor

// @f4 0x1402df860  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableKernel

// @f4 0x1402df900  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_BSFixedString_BGSSoundDescriptorForm_ctor {
void BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(void* apThis);

void* BSTDefaultScatterTable_BSFixedString_BGSSoundDescriptorForm_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_BSFixedString_BGSSoundDescriptorForm_ctor

// @f4 0x1402df940  bscore/bsthashmap.h:455
void BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(void*);

void* BSTHashMap_ctor_BSFixedString_BGSSoundDescriptorForm(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}

// @f4 0x1402df980  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTDefaultScatterTable {
void BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(void*);

void* BSTHashMapBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTDefaultScatterTable(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTDefaultScatterTable

// @f4 0x1402df9c0  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_BSFixedString_BGSSoundDescriptorForm {
void BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(void* apThis);

void* BSTScatterTable_ctor_BSFixedString_BGSSoundDescriptorForm(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402dfa00  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator {
extern char BSTScatterTableKernel_deadbeef_BSFixedString_BGSSoundDescriptorForm;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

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
Table* BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(Table* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize) {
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
    table->field_10 = &BSTScatterTableKernel_deadbeef_BSFixedString_BGSSoundDescriptorForm;
    Entry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries != 0) {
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
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator

// @f4 0x1402dfb00  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSSoundDescriptorForm {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BGSSoundDescriptorForm(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSSoundDescriptorForm

// @f4 0x1402dfb30  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BGSSoundDescriptorForm {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BGSSoundDescriptorForm(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BGSSoundDescriptorForm(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSSoundDescriptorForm

// @f4 0x1402dfbf0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_ctor {
class BGSSoundTagSet;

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
ConcreteFormFactory<BGSSoundTagSet, 153>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(153, this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_ctor

// @f4 0x1402dfc70  shared/tesforms/gameplay/BGSSoundTagSet.h:77
extern "C" {
    void BSFixedString_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint64_t unk_field_4;
};

void* BGSSoundTagSet_TagMapTESFileHelper_ctor(void* self) {
    BSFixedString_ctor(self);
    ((TargetObject*)self)->unk_field_2 = 0;
    return self;
}

// @f4 0x1402dfcd0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm {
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

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSoundDescriptorForm(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSoundDescriptorForm(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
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
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402dfde0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_dtor {
class BGSSoundTagSet;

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
ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(153);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_dtor

// @f4 0x1402dfea0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_BGSSoundDescriptorForm(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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

// @f4 0x1402dff00
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundTagSet;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSSoundTagSet, 153>* ConcreteFormFactory_BGSSoundTagSet_153_scalar_deleting_dtor(ConcreteFormFactory<BGSSoundTagSet, 153>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dff70
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundTagSet;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSSoundTagSet, 153>* ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_scalar_deleting_dtor(ConcreteFormFactory<BGSSoundTagSet, 153>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dffe0
namespace ns_BGSSoundTagSet_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BGSSoundTagSet_vftable[];
void BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm(void* ptr);
void TESForm_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BGSSoundTagSet_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = BGSSoundTagSet_vftable;
    BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm(reinterpret_cast<uint8_t*>(self) + 40);
    TESForm_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BGSSoundTagSet_scalar_deleting_dtor

// @f4 0x1402e0050  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_BGSSoundDescriptorForm {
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

// BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*>: one slot of the hash table.
struct BSFixedStringBGSSoundDescriptorFormEntry {
    void* key;
    void* value;
    BSFixedStringBGSSoundDescriptorFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*>>
struct BSFixedStringBGSSoundDescriptorFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSFixedString_BGSSoundDescriptorForm(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBGSSoundDescriptorFormEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSFixedString_BGSSoundDescriptorForm(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BSFixedStringBGSSoundDescriptorFormEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402e0110  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_BGSSoundDescriptorForm {

struct Callback;
struct EventSource;
struct EventBinding
{
    FixedString name;
    Callback* callback;
    EventSource* source;
};

FixedString* BSFixedString_ctor_2(FixedString* destination, const FixedString& source);

void BSTScatterTableKernel_ConstructEntry_BSFixedString_BGSSoundDescriptorForm(EventBinding* apEntry, EventSource* apNext,
                   const FixedString& aKey, Callback* const& aValue)
{
    if (apEntry)
    {
        BSFixedString_ctor_2(&apEntry->name, aKey);
        apEntry->callback = aValue;
        apEntry->source = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402e0160  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();

class TESFileArray;
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BGSSoundDescriptorForm;
extern char BSTScatterTableKernel_deadbeef_BSFixedString_BGSSoundDescriptorForm;

template<class Key, class Value>
class BSTHashMap {
    struct Entry;
    unsigned char policyData[12];
    unsigned capacity, free, good;
    const void* sentinel;
    struct Allocator {
        void* policy;
        Entry* entries;
        Allocator() : entries(0) {}
    } allocator;
public:
    BSTHashMap() : capacity(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_BSFixedString_BGSSoundDescriptorForm) {}
};

class BGSSoundTagSet : public TESForm {
    BSTHashMap<BSFixedString, BGSSoundDescriptorForm*> soundTags;
public:
    BGSSoundTagSet() { formType = 153; }
    virtual ~BGSSoundTagSet();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1402e0160
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSSoundTagSet, 153>::Create();
}   // namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_Create

// @f4 0x1402e01e0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_BGSSoundDescriptorForm {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_BGSSoundDescriptorForm(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402e0270  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSSoundTagSet_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSSoundTagSet_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSSoundTagSet_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSoundTagSet_2

// @f4 0x1402e02d0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BGSSoundDescriptorForm {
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

bool BSTScatterTableBase_GetAtImpl_BSFixedString_BGSSoundDescriptorForm(HashTable *table, const void **aKey, uint64_t *aValue)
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402e0370  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundTagSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundTagSetFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x99);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_GetFormID

// @f4 0x1402e0380  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSSoundTagSet_153_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_GetFormName

// @f4 0x1402e0390  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_BGSSoundDescriptorForm {
// BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*>: one slot of the hash table.
struct BSFixedStringBGSSoundDescriptorFormEntry {
    void* key;
    void* value;
    BSFixedStringBGSSoundDescriptorFormEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BGSSoundDescriptorForm*: the counts of a hash table.
struct BSFixedStringBGSSoundDescriptorFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBGSSoundDescriptorFormEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_BGSSoundDescriptorForm(BSFixedStringBGSSoundDescriptorFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBGSSoundDescriptorFormEntry* BSFixedStringBGSSoundDescriptorFormEntryKernel::BSTScatterTableKernel_GetNewEntry_BSFixedString_BGSSoundDescriptorForm(BSFixedStringBGSSoundDescriptorFormEntry* apTable)
{
    BSFixedStringBGSSoundDescriptorFormEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402e03f0  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundTagSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundTagSetFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}

// @f4 0x1402e0400  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_GetObjectName

// @f4 0x1402e0410  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSSoundTagSet factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(122);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_GetObjectType

// @f4 0x1402e0420  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSFixedString_BGSSoundDescriptorForm {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSFixedString_BGSSoundDescriptorForm(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402e0440  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSSoundTagSet(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1402e0460  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BGSSoundTagSet_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSSoundTagSet_2(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSSoundTagSet_2

// @f4 0x1402e0480  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSFixedString_BGSSoundDescriptorForm(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1402e0490  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BGSSoundDescriptorForm(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x1402e04b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSoundDescriptorForm {
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSoundDescriptorForm()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402e04c0  shared/tesforms/gameplay/BGSSoundTagSet.h:79
namespace ns_BGSSoundTagSet_TagMapTESFileHelper_QDescriptorAsForm {
// Stand-in for the pointed-to type until include/ defines it.
struct TagMapTESFileHelper {
    uint8_t unknown0[8];
    int uiDescriptorFormID;
    int QDescriptorAsForm();
};

// Reads the value through argument 1.
int TagMapTESFileHelper::QDescriptorAsForm() { return uiDescriptorFormID; }
}   // namespace ns_BGSSoundTagSet_TagMapTESFileHelper_QDescriptorAsForm

// @f4 0x1402e04d0  bscore/BSTScatterTable.h:1615
// Returns the pointer it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BGSSoundDescriptorForm(void* object)
{
    return object;
}

// @f4 0x1402e04e0  bscore/BSTScatterTable.h:77
// Returns the pointer it is given, unchanged.
void* BSTScatterTableEntry_QKey_BSFixedString_BGSSoundDescriptorForm(void* object)
{
    return object;
}

// @f4 0x1402e04f0  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BSFixedString_BGSSoundDescriptorForm(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x1402e0500  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BSFixedString_BGSSoundDescriptorForm {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BSFixedString_BGSSoundDescriptorForm(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402e0510  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFixedString_BGSSoundDescriptorForm {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BSFixedString_BGSSoundDescriptorForm[];

void* BSTScatterTableKernel_QTerminatorAddr_BSFixedString_BGSSoundDescriptorForm()
{
    return BSTScatterTableKernel_deadbeef_BSFixedString_BGSSoundDescriptorForm;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402e0520  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSFixedString_BGSSoundDescriptorForm {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSFixedString_BGSSoundDescriptorForm(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402e0530  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFixedString_BGSSoundDescriptorForm {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSFixedString_BGSSoundDescriptorForm(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402e0540  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm {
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
struct FormPairRehashMapTag;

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
typedef BSTScatterTable<uint64_t, uint64_t, FormPairRehashMapTag> FormPairScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(
    FormPairScatterTable* table,
    FormPairScatterTable::Entry* entries,
    uint32_t hash,
    FormPairScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, FormPairRehashMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, FormPairRehashMapTag>::Grow() {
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
                BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm

// @f4 0x1402e0690  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_BGSSoundDescriptorForm(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_BGSSoundDescriptorForm(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator

// @f4 0x1402e07e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator

// @f4 0x1429c0e00  shared/tesforms/gameplay/BGSSoundTagSet.cpp:20
extern void* sSoundTagSetFactory;
extern void* ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sSoundTagSetFactory();
int atexit_atonexit(void (*apFunc)());

void init_sSoundTagSetFactory()
{
	IFormFactory_RegisterFormFactory(0x99, &sSoundTagSetFactory);
	sSoundTagSetFactory = ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_vftable;
	atexit_atonexit(atexit_sSoundTagSetFactory);
}
