// Functions of shared/tesforms/gameplay/BGSMaterialSwap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <float.h>
#include <string.h>
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "shared/ArrayCount.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/HashMap.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScrapBuffer.h"
#include "TESFileContainer.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/IFormFactory.h"
#include "MemoryManager.h"
#include "types/ScrapHeap.h"

// @f4 0x1402d62f0  shared/tesforms/gameplay/BGSMaterialSwap.cpp:25
namespace ns_BGSMaterialSwap_ctor {
class TESFileArray;



class TESForm : public BaseFormComponent {
public:
    TESForm();

protected:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage>* endEntry)
        : BSTDefaultScatterTable<Key, Value>(endEntry) {}
};

class BGSMaterialSwap : public TESForm {
public:
    struct Entry;
    BGSMaterialSwap();

private:
    enum { FORM_TYPE = 0x91 };
    BSTHashMap<BSFixedString, Entry> materialSwaps;
};

extern "C" const BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>
    BSTScatterTableKernel_deadbeef_BGSMaterialSwap;

// src: PC_PDB_2019 0x1402d62f0
BGSMaterialSwap::BGSMaterialSwap() : materialSwaps(&BSTScatterTableKernel_deadbeef_BGSMaterialSwap)
{
    static_assert(sizeof(BGSMaterialSwap) == 0x50, "material swap form layout");
    static_assert(offsetof(BGSMaterialSwap, cFormType) == 0x1a, "form type layout");
    cFormType = FORM_TYPE;
}
}   // namespace ns_BGSMaterialSwap_ctor

// @f4 0x1402d6340  shared/tesforms/gameplay/BGSMaterialSwap.cpp:31
namespace ns_BGSMaterialSwap_dtor {
extern "C" void* BGSMaterialSwap_vftable;
extern "C" void BSTScatterTableKernel_NoOpFunctor_BGSMaterialSwap(void);
extern "C" void BSTScatterTableBase_KillTable_BGSMaterialSwap(void* self, void* fn, uint8_t flag);
extern "C" void TESForm_dtor(void* self);

extern "C" void BGSMaterialSwap_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &BGSMaterialSwap_vftable;
    BSTScatterTableBase_KillTable_BGSMaterialSwap(p + 0x28, &BSTScatterTableKernel_NoOpFunctor_BGSMaterialSwap, 1);
    TESForm_dtor(self);
}
}   // namespace ns_BGSMaterialSwap_dtor

// @f4 0x1402d6380  shared/tesforms/gameplay/BGSMaterialSwap.cpp:36
namespace ns_BGSMaterialSwap_ClearData {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NameEntry {
    BSFixedString key;
    BSFixedString value;
    uint64_t unk10;
    NameEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_BGSMaterialSwap(NameEntry* entry, BSFixedString* value);

struct BGSMaterialSwap {
    void BGSMaterialSwap_ClearData();

    uint8_t unk00[0x2c];
    uint32_t capacity;
    uint32_t free;
    uint32_t SwapMap_uiLastFree;
    uint8_t unk38[0x10];
    NameEntry* SwapMap_pTable;
};

// Destroys every used entry and resets the free counters.
void BGSMaterialSwap::BGSMaterialSwap_ClearData() {
    NameEntry* entry = SwapMap_pTable;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_BGSMaterialSwap(entry, &entry->value);
                entry->next = 0;
                entry->value.~BSFixedString();
                entry->key.~BSFixedString();
            }
            ++entry;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    SwapMap_uiLastFree = capacity;
}
}   // namespace ns_BGSMaterialSwap_ClearData

// @f4 0x1402d6420  shared/tesforms/gameplay/BGSMaterialSwap.cpp:43
namespace ns_BGSMaterialSwap_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_CNAM = 0x4D414E43,
};

class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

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

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)
    BSFixedString* BSFixedString_ctor_char(const char* string);             // constructor
    BSFixedString& BSFixedString_operator_assign_2(BSFixedString& other);           // move assignment
    void BSFixedString_dtor();                                         // destructor
    void BSFixedString_ctor();                                         // default constructor
    uint32_t QLength() const;

    const char* m_data;
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}


// src: RTTI (BGSMaterialSwap)
class BGSMaterialSwap : public TESForm
{
public:
    // src: symbol map (BGSMaterialSwap::Entry)
    struct Entry
    {
        BSFixedString m_swapMaterial;   // 00
        float m_colorRemappingIndex;    // 08
    };

    // src: symbol map (BSTScatterTable<BSFixedString, BGSMaterialSwap::Entry>)
    struct SwapTable
    {
        bool BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_NoOpPreviousValueFunctor(void* entries, uint32_t hash, const BSFixedString& key, const Entry& value,
                           NoOpPreviousValueFunctor& functor);    // SetAt
        void BSTScatterTableBase_Rehash_BGSMaterialSwap();                                     // Rehash

        static uint32_t CalcHash(const BSFixedString& key)
        {
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
            return hash;
        }

        __forceinline void Insert(const BSFixedString& key, const Entry& value)
        {
            const uint32_t hash = CalcHash(key);
            NoOpPreviousValueFunctor functor;
            while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_NoOpPreviousValueFunctor(m_entries, hash, key, value, functor))
                BSTScatterTableBase_Rehash_BGSMaterialSwap();
        }

        uint8_t pad00[0x20];
        void* m_entries;    // 20
    };

    virtual bool Load(TESFile* file);
    void SetSwapMaterial(const BSFixedString& originalMaterial, const char* swapMaterial);
    void SetColorRemappingIndex(const BSFixedString& originalMaterial, float index);

    uint8_t pad20[0x28 - 0x20];
    SwapTable m_swapMap;    // 28
};

// src: symbol map (BGSMaterialSwap::Load)
bool BGSMaterialSwap::Load(TESFile* apFile)
{
    const uint8_t formType = apFile->GetTESForm();
    char cmat[0x104];
    memset(cmat, 0, sizeof(cmat));
    if (formType != 0x91)
        return false;
    LoadForm(apFile);
    SetInitialized(false);
    FormTypeScope outer(0x62);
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
        case CHUNK_BNAM: {
            apFile->GetChunkData(cmat, sizeof(cmat));
            Entry kdata;
            kdata.m_swapMaterial.BSFixedString_ctor();
            kdata.m_colorRemappingIndex = 3.402823466e+38F;
            BSFixedString key;
            m_swapMap.Insert(*key.BSFixedString_ctor_char(cmat), kdata);
            key.BSFixedString_dtor();
            kdata.m_swapMaterial.BSFixedString_dtor();
            break;
        }
        case CHUNK_SNAM: {
            char cswap[0x104];
            apFile->GetChunkData(cswap, sizeof(cswap));
            BSFixedString key;
            SetSwapMaterial(*key.BSFixedString_ctor_char(cmat), cswap);
            key.BSFixedString_dtor();
            break;
        }
        case CHUNK_CNAM: {
            float findex = 3.402823466e+38F;
            apFile->GetChunkData(&findex, sizeof(findex));
            BSFixedString key;
            SetColorRemappingIndex(*key.BSFixedString_ctor_char(cmat), findex);
            key.BSFixedString_dtor();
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
    outer.Restore();
    return true;
}
}   // namespace ns_BGSMaterialSwap_Load

// @f4 0x1402d67e0  shared/tesforms/gameplay/BGSMaterialSwap.cpp:106
namespace ns_BGSMaterialSwap_GetSwapMaterial {
class BSFixedString {
public:
    const char *data;
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString &operator=(const BSFixedString &) throw();
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
}

namespace BSContainer { enum ForEachResult { Stop, Continue }; }

template <class Key, class Value, template<class, class> class Policy = BSTDefaultScatterTable>
class BSTHashMap {
public:
    struct Slot {
        Key key;
        Value value;
        Slot *next;
    };
    struct Iterator {
        Slot *cur;
        Slot *end;
        bool AtEmpty() const { return cur < end && !cur->next; }
    };
    unsigned char policyData[12];
    unsigned capacity, free, good;
    Slot *sentinel;
    void *policy;
    Slot *entries;

    static unsigned GetHash(const Key &key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
        return crc;
    }

    static __forceinline Slot *FindIn(Slot *table, unsigned mask, unsigned hash, const Key &key, const Slot *stop) {
        Slot *found = 0;
        if (table) {
            Slot *slot = &table[mask & hash];
            if (slot && slot->next) {
                do {
                    if (slot->key.data == key.data) {
                        found = slot;
                        break;
                    }
                    slot = slot->next;
                } while (slot && slot != stop);
            }
        }
        return found;
    }
    __forceinline bool GetAtImpl(const Key &key, Value *apValue) const {
        // Q14: this guard leaves no code; it keeps the key's parameter home unshared (the CRC takes the fourth home)
        if (!apValue)
            return false;
        unsigned hash = GetHash(key);
        Slot *found = FindIn(entries, capacity - 1, hash, key, sentinel);
        bool result = found != 0;
        if (result)
            *apValue = found->value;
        return result;
    }
    __forceinline bool GetAt(const Key &key, Value &value) const {
        return GetAtImpl(key, &value);
    }

    template <class F>
    __forceinline void ForEach(F &f) const {
        Slot *it = 0, *last = 0;
        if (entries) {
            Iterator i;
            i.cur = entries;
            i.end = entries + capacity;
            while (i.AtEmpty())
                ++i.cur;
            it = i.cur;
            last = i.end;
        }
        Slot *end = entries ? entries + capacity : 0;
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != end) {
            if (result != BSContainer::Continue)
                break;
            result = f(it->key, it->value.swap);
            do {
                ++it;
            } while (it < last && !it->next);
        }
    }
};

struct SwapLambda;
extern BSContainer::ForEachResult BGSMaterialSwap_lambda_8b297e85_operator_call(SwapLambda *self, const BSFixedString &arcBasePattern,
                                                const BSFixedString &arkData) throw();

struct SwapLambda {
    const BSFixedString &arkPath;
    BSFixedString &arkResult;
    bool &abFound;
    __forceinline BSContainer::ForEachResult operator()(const BSFixedString &a, const BSFixedString &b) {
        return BGSMaterialSwap_lambda_8b297e85_operator_call(this, a, b);
    }
};

class BGSMaterialSwap : public TESForm {
public:
    struct Entry {
        BSFixedString swap;
        float colorRemapIndex;
        Entry() : colorRemapIndex(3.402823466e+38f) {}
    };
    BSTHashMap<BSFixedString, Entry> SwapMap;
    bool GetSwapMaterial(const BSFixedString &arcBase, BSFixedString &arcSwap) const;
};

// src: PC_PDB_2019 0x1402d67e0
bool BGSMaterialSwap::GetSwapMaterial(const BSFixedString &arcBase, BSFixedString &arcSwap) const {
    bool bfound;
    Entry kdata;
    bfound = SwapMap.GetAt(arcBase, kdata);
    arcSwap = kdata.swap;
    if (!bfound) {
        SwapLambda lambda = {arcBase, arcSwap, bfound};
        SwapMap.ForEach(lambda);
    }
    return bfound;
}
}   // namespace ns_BGSMaterialSwap_GetSwapMaterial

// @f4 0x1402d6990  shared/tesforms/gameplay/BGSMaterialSwap.cpp:307
namespace ns_BGSMaterialSwap_SetSwapMaterial {
class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString&) throw();
    BSFixedString& operator<<(const char*) throw();
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
}

extern bool BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_NoOpPreviousValueFunctor(void* self, void* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const void* aValue, void* arPreviousValueHandler) throw();
extern void BSTScatterTableBase_Rehash_BGSMaterialSwap(void* self) throw();

template <class Key, class Value>
struct BSTScatterTableKernel {
    struct Slot {
        Key key;
        Value value;
        Slot* next;
    };
    struct NoOpPreviousValueFunctor {};
    struct const_iterator {
        const Slot* pEntry;
        const_iterator(const Slot* p = 0) : pEntry(p) {}
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
    };

    static unsigned GetHash(const Key& key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
        return crc;
    }

    // Forced inline: listing +0x0041..+0x00a4 inlines BSTScatterTable::find, GetAtImpl, and SetAt with no call.
    __forceinline const_iterator find(const Key& key) const {
        unsigned hash = GetHash(key);
        const Slot* found = 0;
        if (entries) {
            const Slot* slot = &entries[(capacity - 1) & hash];
            if (slot && slot->next) {
                do {
                    if (slot->key.data == key.data) {
                        found = slot;
                        break;
                    }
                    slot = slot->next;
                } while (slot && slot != sentinel);
            }
        }
        return const_iterator(found);
    }

    __forceinline const_iterator end() const {
        return const_iterator(0);
    }

    __forceinline bool GetAtImpl(const Key& key, Value* apValue) const {
        // Null out-pointer guard folds away on &value and keeps key's parameter home unshared so rbx saves at [rsp+0x10] and the second CRC takes [rsp+0x78].
        if (!apValue)
            return false;
        const_iterator it = find(key);
        if (it != end()) {
            *apValue = it.pEntry->value;
            return true;
        }
        return false;
    }

    __forceinline bool GetAt(const Key& key, Value& value) const {
        return GetAtImpl(key, &value);
    }

    __forceinline void SetAtImpl(const Key& key, const Value* apValue) {
        if (!apValue)
            return;
        unsigned hash = GetHash(key);
        NoOpPreviousValueFunctor kPrevious;
        while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_NoOpPreviousValueFunctor(this, entries, hash, key, apValue, &kPrevious))
            BSTScatterTableBase_Rehash_BGSMaterialSwap(this);
    }

    __forceinline void SetAt(const Key& key, const Value& value) {
        SetAtImpl(key, &value);
    }

    unsigned char policyTail[4];
    unsigned capacity, free, good;
    Slot* sentinel;
    void* policy;
    Slot* entries;
};

struct BSTHashMapPolicy {
    unsigned char policyHead[8];
};

template <class Key, class Value, template <class, class> class Policy = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapPolicy, public BSTScatterTableKernel<Key, Value> {};

class BGSMaterialSwap : public TESForm {
public:
    struct Entry {
        BSFixedString swap;
        float colorRemapIndex;
        Entry() : colorRemapIndex(3.402823466e+38f) {}
    };
    BSTHashMap<BSFixedString, Entry> SwapMap;
    void SetSwapMaterial(const BSFixedString& arcBaseMaterial, const char* apSwapMaterial);
};

// src: PC_PDB_2019 0x1402d6990
void BGSMaterialSwap::SetSwapMaterial(const BSFixedString& arcBaseMaterial, const char* apSwapMaterial) {
    Entry kentry;
    SwapMap.GetAt(arcBaseMaterial, kentry);
    kentry.swap << apSwapMaterial;
    SwapMap.SetAt(arcBaseMaterial, kentry);
}
}   // namespace ns_BGSMaterialSwap_SetSwapMaterial

// @f4 0x1402d6bb0  shared/tesforms/gameplay/BGSMaterialSwap.cpp:328
namespace ns_BGSMaterialSwap_SetColorRemappingIndex {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);
    BSFixedString& operator=(const char* apString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }
    void BSFixedString_ctor();                                         // default constructor
    void BSFixedString_dtor();                                         // destructor

    void* pData;                // 00 (BSStringPool::Entry*)
};

// The value a string key is hashed by (its pool entry).  src: reasoned name
inline uint64_t GetHashValue(const BSFixedString& arKey)
{
    return (uint64_t)arKey.pData;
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
        BSCRC32::GenerateCRC(hash, GetHashValue(arKey), 0);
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
};


// src: PC_PDB_2019
class BGSMaterialSwap : public TESForm
{
public:
    // src: PC_PDB_2019 (BGSMaterialSwap::Entry)
    struct Entry
    {
        // Default entry: no swap, no color remapping.  src: reasoned name
        void Construct()
        {
            SwapMaterial.BSFixedString_ctor();
            fColorRemappingIndex = FLT_MAX;
        }

        BSFixedString SwapMaterial;     // 00
        float fColorRemappingIndex;     // 08
    };

    typedef BSTScatterTableTraits<BSFixedString, Entry, BSTScatterTableDefaultKVStorage,
                                  BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, Entry,
                                                                                    BSTScatterTableDefaultKVStorage> >,
                                  8>
        SwapTraits;

    // src: PC_PDB_2019 (BSTHashMap<BSFixedString, Entry, BSTDefaultScatterTable>; layout from the code)
    struct SwapHashMap
    {
        uint8_t pad00[0x08];
        BSTScatterTable<SwapTraits> m_table;    // 08
    };

    void SetColorRemappingIndex(const BSFixedString& arcBaseMaterial, float afIndex);

    SwapHashMap SwapMap;            // 20
};

// src: PC_PDB_2019 0x1402d6bb0
void BGSMaterialSwap::SetColorRemappingIndex(const BSFixedString& arcBaseMaterial, float afIndex)
{
    Entry kentry;
    kentry.Construct();
    SwapMap.m_table.GetAt(arcBaseMaterial, kentry);
    kentry.fColorRemappingIndex = afIndex;
    SwapMap.m_table.SetAt(arcBaseMaterial, kentry);
    kentry.SwapMaterial.BSFixedString_dtor();
}
}   // namespace ns_BGSMaterialSwap_SetColorRemappingIndex

// @f4 0x1402d7580  bscore/BSTArray.inl:629
namespace ns_BSTArray_char_BSScrapArrayAllocator_Add_char {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_char_BSScrapArrayAllocator_Add_char(ScrapArray<void*>* array, void* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_Add_char

// @f4 0x1402d7650  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8b297e85 {
// src: PDB 1.10.155 - BGSMaterialSwap::Entry held in a scatter-table slot.
struct MaterialSwapKey {
	unsigned char data[8];  // 00
};

struct Entry {
	unsigned char data[0x10];  // 00
};

struct MaterialSwapEntry {
	MaterialSwapKey key;       // 00
	Entry value;   // 08
	MaterialSwapEntry* pNext;  // 18
};

struct MaterialSwapTable {
	unsigned char gap00[4];    // 00
	unsigned int uiSize;       // 04
	unsigned char gap08[0x18]; // 08
	MaterialSwapEntry* pTable; // 20
};

struct ScatterIterator {
	MaterialSwapEntry* entry;  // 00
	MaterialSwapEntry* stop;   // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(MaterialSwapEntry* current, MaterialSwapEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(MaterialSwapTable* table)
{
	MaterialSwapEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(MaterialSwapTable* table)
{
	MaterialSwapEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

// src: PDB 1.10.155 - lambda_8b297e853be91dc3c22f6b8186142a5b::operator()
extern "C" int BGSMaterialSwap_lambda_8b297e85_operator_call(MaterialSwapKey* functor, MaterialSwapKey* key, Entry* value);

// src: PDB 1.10.155 - BSTScatterTableBase::ForEachImpl<lambda_8b297e>
void BSTScatterTableBase_ForEachImpl_lambda_8b297e85(MaterialSwapTable* table, MaterialSwapKey* aFunctor)
{
	ScatterIterator current = tableBegin(table);
	ScatterIterator last = tableEnd(table);
	int result = 1;
	for (;;) {
		if (current.entry == last.entry)
			break;
		if (result != 1)
			break;
		result = BGSMaterialSwap_lambda_8b297e85_operator_call(aFunctor, &current.entry->key, &current.entry->value);
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8b297e85

// @f4 0x1402d76f0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSMaterialSwap {
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const void* data;
};

class BGSMaterialSwap {
public:
    struct Entry {
        BSFixedString material;
        float colorRemappingIndex;
    };
};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

public:
    template <class Value>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;

private:
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* result = nullptr;
        if (apTable) {
            const Entry* entry = apTable + (auiHashValue & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>
    ScatterEntry;
typedef BSTScatterTableTraits<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage,
                             BSTScatterTableDefaultHashPolicy<BSFixedString>,
                             BSTScatterTableHeapAllocator<ScatterEntry>, 8> ScatterTraits;

// src: PC_PDB_2019 0x1402d76f0
template <>
template <>
bool BSTScatterTableKernel<ScatterTraits>::GetAt(const ScatterEntry* apTable, unsigned int auiHashValue,
                                                const BSFixedString& aKey, BGSMaterialSwap::Entry& aValue) const
{
    const ScatterEntry* entry = FindEntry(apTable, auiHashValue, aKey);
    const bool found = entry != nullptr;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSMaterialSwap

// @f4 0x1402d7780  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSMaterialSwap {
struct MapEntry;

struct String;
struct Object2;

typedef void (*Callback)(Object2* entry, String* value);
void BSFixedString_dtor(MapEntry*);
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct String {
    uint64_t unk00;
};

struct Object2 {
    String stringA;
    String stringB;
    uint64_t unk10;
    uint64_t next;
};

struct Table {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    Object2* entries;
};

int BSTScatterTableBase_KillTable_BGSMaterialSwap(Table* table, Callback aFunctor, bool abFreeMemory)
{
    Object2* entry = table->entries;
    if (entry != 0) {
        uint32_t remaining = table->count;
        while (remaining--) {
            if (entry->next != 0) {
                aFunctor(entry, &entry->stringB);
                entry->next = 0;
                BSFixedString_dtor((MapEntry*)&entry->stringB);
                BSFixedString_dtor((MapEntry*)&entry->stringA);
            }
            ++entry;
        }
        if (abFreeMemory) {
            Object2* released = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate((void*)&MemoryManager_Instance_cbuffer, released, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->unk08 = table->count;
    table->unk0c = table->count;
    return table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSMaterialSwap

// @f4 0x1402d7870  bscore/bstarrayalg.h:428
namespace ns_RemoveAllEqual_BGSMaterialSwap {
// addr: 0x1402d7870
// src: public symbol RemoveAllEqual for an array of BGSMaterialSwap pointers, PC_PDB_2019 0x1402d7870

class BGSMaterialSwap;

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct MaterialSwapArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct MaterialSwapIterator
{
    BGSMaterialSwap** ptr;
};

struct ArrayEqualFunctor
{
    uint8_t unk00;
};

uint32_t RemoveAllEqual_BGSMaterialSwap(MaterialSwapArray& arArray, BGSMaterialSwap* const& arValue, const ArrayEqualFunctor& arFunctor)
{
    uint32_t uiOldSize = arArray.size;
    MaterialSwapIterator it;
    it.ptr = 0;
    if (arArray.size)
        it.ptr = (BGSMaterialSwap**)arArray.data;
    while (it.ptr != (arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + arArray.size)) {
        if (*it.ptr == arValue) {
            uint32_t uiIndex = (uint32_t)(it.ptr - (BGSMaterialSwap**)arArray.data);
            if (arArray.size == 1) {
                if (arArray.data)
                    arArray.size = 0;
            } else {
                uint32_t uiCount = arArray.size - uiIndex - 1;
                arArray.MoveItems(arArray.data, uiIndex, uiIndex + 1, uiCount, sizeof(BGSMaterialSwap*));
                --arArray.size;
            }
            it.ptr = arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + uiIndex;
        } else {
            ++it.ptr;
        }
    }
    return uiOldSize - arArray.size;
}
}   // namespace ns_RemoveAllEqual_BGSMaterialSwap

// @f4 0x1402d7950  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_NoOpPreviousValueFunctor {
extern "C" {
void* __fastcall BSFixedString_ctor_2(void* dst, const void* src);
void* __fastcall BSFixedString_operator_assign(void* dst, const void* src);
void* __fastcall BSTScatterTableKernel_GetNewEntry_BGSMaterialSwap(void* table, void* entries);
void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall BSTScatterTableKernel_ConstructEntry_BGSMaterialSwap(void* dst, void* next, const void* key, const void* val);
}

struct BSFixedString {
    const char* pData;
    __forceinline BSFixedString(const BSFixedString& o) { BSFixedString_ctor_2(this, &o); }
    __forceinline BSFixedString& operator=(const BSFixedString& o) { BSFixedString_operator_assign(this, &o); return *this; }
};

struct Entry {
    BSFixedString name;
    uint32_t f08;
    __forceinline Entry(const Entry& o) : name(o.name), f08(o.f08) {}
    __forceinline Entry& operator=(const Entry& o) {
        name = o.name;
        f08 = o.f08;
        return *this;
    }
};

struct ScatterEntry {
    BSFixedString key;
    Entry val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const BSFixedString& k, const Entry& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // Inserts or updates a fixed-string key/value entry in the scatter table.
    // src: PC_PDB_2019 0x1402d7950
    bool SetAt(ScatterEntry* entries, uint32_t hash, const BSFixedString& key, const Entry& val);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const BSFixedString& aKey, const Entry& aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            new (slot) ScatterEntry(aKey, aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = slot;
            const char* k = aKey.pData;
            bool found = false;
            do {
                if (cur->key.pData == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                cur->val = aValue;
                result = true;
            } else {
                ScatterEntry* spare = reinterpret_cast<ScatterEntry*>(BSTScatterTableKernel_GetNewEntry_BGSMaterialSwap(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_uint64(&homeHash, reinterpret_cast<uint64_t>(slot->key.pData), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        BSTScatterTableKernel_ConstructEntry_BGSMaterialSwap(spare, slot->next, &aKey, &aValue);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        BSTScatterTableKernel_ConstructEntry_BGSMaterialSwap(slot, sentinel, &aKey, &aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_NoOpPreviousValueFunctor

// @f4 0x1402d7ac0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSMaterialSwap_Entry_BSTScatterTableKernel {

struct Entry
{
    BSFixedString cSwapMaterial;
    uint32_t fColorRemappingIndex;
};

struct NameMapEntry
{
    BSFixedString key;
    Entry value;
    NameMapEntry* next;
};

struct NameMap
{
    uint32_t growthLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    NameMapEntry* chainEnd;
    void* allocator;
    NameMapEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_NoOpPreviousValueFunctor(NameMap* map, NameMapEntry* entries, uint32_t hash, const BSFixedString& key, const Entry& value, bool* inserted);
void BSTScatterTableBase_Rehash_BGSMaterialSwap(NameMap* map);

inline uint32_t HashName(const BSFixedString& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.pData, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSFixedString_BGSMaterialSwap_Entry_BSTScatterTableKernel(NameMap* map, const BSFixedString& aKey, const Entry& aValue, bool* arPreviousValue)
{
    const uint32_t hash = HashName(aKey);
    if (!BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, arPreviousValue))
    {
        do
        {
            BSTScatterTableBase_Rehash_BGSMaterialSwap(map);
        } while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, arPreviousValue));
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSMaterialSwap_Entry_BSTScatterTableKernel

// @f4 0x1402d7b60  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_char_ctor_BGSMaterialSwap {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_char_ctor_BGSMaterialSwap();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_char_ctor_BGSMaterialSwap()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_char_ctor_BGSMaterialSwap

// @f4 0x1402d7b90  bscore/BSTArray.inl:43
namespace ns_BSTArray_char_BSScrapArrayAllocator_ctor_BGSMaterialSwap {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_char_BSScrapArrayAllocator_ctor_BGSMaterialSwap();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_char_BSScrapArrayAllocator_ctor_BGSMaterialSwap()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_ctor_BGSMaterialSwap

// @f4 0x1402d7cc0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BGSMaterialSwap {
// A one-pointer string value whose copy constructor is out of line.  src: reasoned name
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    void* data;
};

// A string paired with a 32-bit value.  src: reasoned name
struct CountedString {
    BSFixedString text;  // +0x00
    uint32_t value;      // +0x08
};

// A destination record: a name, a counted string and the owning path.  src: reasoned name
struct Destination {
    BSFixedString name;   // +0x00
    CountedString tail;   // +0x08
    void* owner;          // +0x18

    Destination(void* owner, const BSFixedString& name, const CountedString& source);
};

// Builds a destination from the owning path, a name and a counted string.  src: reasoned name
Destination::Destination(void* owner, const BSFixedString& name, const CountedString& source)
    : name(name), tail(source), owner(owner)
{
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSMaterialSwap

// @f4 0x1402d7d50  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSMaterialSwap_145_ctor {
class BGSMaterialSwap;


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
ConcreteFormFactory<BGSMaterialSwap, 145>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(145, this);
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialSwap_145_ctor

// @f4 0x1402d7dd0
namespace ns_BGSMaterialSwap_Entry_ctor {
void BSFixedString_ctor_2(void*, void*);

void* BGSMaterialSwap_Entry_ctor(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_2(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BGSMaterialSwap_Entry_ctor

// @f4 0x1402d7e00  shared/tesforms/gameplay/BGSMaterialSwap.h:83
namespace ns_BGSMaterialSwap_Entry_ctor_2 {
struct Entry
{
	char pad00[0x8];
	unsigned int fColorRemappingIndex;
};
void BSFixedString_ctor(Entry* apThis);

Entry* BGSMaterialSwap_Entry_ctor_2(Entry* apThis)
{
	BSFixedString_ctor(apThis);
	apThis->fColorRemappingIndex = 0x7f7fffff;
	return apThis;
}
}   // namespace ns_BGSMaterialSwap_Entry_ctor_2

// @f4 0x1402d7e20
namespace ns_BSScrapArray_char_dtor_BGSMaterialSwap {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<char*, BSScrapArrayAllocator>
struct CharPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_char_dtor_BGSMaterialSwap();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CharPtrArrayScrap::BSScrapArray_char_dtor_BGSMaterialSwap()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_char_dtor_BGSMaterialSwap

// @f4 0x1402d7e50  bscore/BSTArray.inl:155
namespace ns_BSTArray_char_BSScrapArrayAllocator_dtor_BGSMaterialSwap {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_char_BSScrapArrayAllocator_dtor_BGSMaterialSwap();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_char_BSScrapArrayAllocator_dtor_BGSMaterialSwap()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_dtor_BGSMaterialSwap

// @f4 0x1402d7ef0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BGSMaterialSwap_Entry_dtor {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_BSFixedString_BGSMaterialSwap_Entry_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BGSMaterialSwap_Entry_dtor

// @f4 0x1402d7f10  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_BGSMaterialSwap {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableEntry_dtor_BGSMaterialSwap(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BGSMaterialSwap

// @f4 0x1402d7f60  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSMaterialSwap_145_dtor {
class BGSMaterialSwap;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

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
ConcreteFormFactory<BGSMaterialSwap, 145>::~ConcreteFormFactory()
{
    UnregisterFormFactory(145);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialSwap_145_dtor

// @f4 0x1402d7ff0
namespace ns_BGSMaterialSwap_Entry_operator_assign {
void BSFixedString_operator_assign(void*, void*);

void* BGSMaterialSwap_Entry_operator_assign(void* apArg1, void* apArg2)
{
    BSFixedString_operator_assign(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BGSMaterialSwap_Entry_operator_assign

// @f4 0x1402d8080
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMaterialSwap {

// BGSMaterialSwap::Entry, the mapped value stored in the material swap table.  // src: PDB 1.10.155
struct Entry {
    BSFixedString cSwapMaterial;
    float fColorRemappingIndex;
};

// One bucket of a scatter table: key, mapped value, chain link.  // src: PDB 1.10.155
struct BSTScatterTableEntry {
    BSFixedString Key;
    Entry Value;
    BSTScatterTableEntry* pNext;
};

void MemoryManager_Deallocate(void* allocator, void* p, bool a3);             // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(void* state, unsigned int* fence);              // MemoryManager::UpdateInitState
void BSFixedString_dtor(BSFixedString* a1);                             // BSFixedString::~BSFixedString

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>::
// scalar deleting destructor  // src: PDB 1.10.155
BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSMaterialSwap(BSTScatterTableEntry* self, int a2)
{
    self->pNext = nullptr;
    BSFixedString_dtor(&self->Value.cSwapMaterial);
    BSFixedString_dtor(&self->Key);

    if ((a2 & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMaterialSwap

// @f4 0x1402d80f0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSMaterialSwap_145_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSMaterialSwap;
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

ConcreteFormFactory<BGSMaterialSwap, 145>* ConcreteFormFactory_BGSMaterialSwap_145_scalar_deleting_dtor(ConcreteFormFactory<BGSMaterialSwap, 145>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSMaterialSwap, 145>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialSwap_145_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d8160
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSMaterialSwap;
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

ConcreteFormFactory<BGSMaterialSwap, 145>* ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_scalar_deleting_dtor(ConcreteFormFactory<BGSMaterialSwap, 145>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSMaterialSwap, 145>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d81d0
namespace ns_BGSMaterialSwap_scalar_deleting_dtor {
struct MaterialPath;
struct MaterialReplacement;
struct MemoryManager;

typedef void (*ScrubMaterialSwap)(MaterialPath* path, MaterialReplacement* replacement);

struct MaterialSwapTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    void* chainEnd;
    void* allocator;
    void* entries;
};

class TESFileArray;
struct BGSMaterialSwap
{
    const void* const* vtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
    void* formData;
    MaterialSwapTable swaps;
};

extern const void* BGSMaterialSwap_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BGSMaterialSwap(MaterialPath* path, MaterialReplacement* replacement);
void BSTScatterTableBase_KillTable_BGSMaterialSwap(MaterialSwapTable* table, ScrubMaterialSwap scrub, bool freeStorage);
void TESForm_dtor(BGSMaterialSwap* materialSwap);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BGSMaterialSwap* BGSMaterialSwap_scalar_deleting_dtor(BGSMaterialSwap* materialSwap, uint32_t deleteFlags)
{
    materialSwap->vtable = &BGSMaterialSwap_vftable;
    BSTScatterTableBase_KillTable_BGSMaterialSwap(&materialSwap->swaps, BSTScatterTableKernel_NoOpFunctor_BGSMaterialSwap, true);
    TESForm_dtor(materialSwap);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, materialSwap, false);
    }
    return materialSwap;
}
}   // namespace ns_BGSMaterialSwap_scalar_deleting_dtor

// @f4 0x1402d8250  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_Add {
struct BGSMaterialSwap;  // BGSMaterialSwap

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_Add(BGSMaterialSwap* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSMaterialSwapPtrArray::BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_Add(BGSMaterialSwap* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSMaterialSwap*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSMaterialSwap**>(data)[index]) BGSMaterialSwap*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_Add

// @f4 0x1402d82b0  bscore/BSTArray.inl:602
namespace ns_BSTArray_char_BSScrapArrayAllocator_Add_BGSMaterialSwap {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_char_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& amValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(amValue));
    new (array->elements + index) void*(amValue);
    return index;
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_Add_BGSMaterialSwap

// @f4 0x1402d8310  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_AddUninitialized {
struct BGSMaterialSwap;  // BGSMaterialSwap

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMaterialSwapPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSMaterialSwap*));
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1402d8350  bscore/BSTArray.inl:731
namespace ns_BSTArray_char_BSScrapArrayAllocator_AddUninitialized_BGSMaterialSwap {
class ScrapHeap;

// BSTArray<char*, BSScrapArrayAllocator>
struct CharPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char*));
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_AddUninitialized_BGSMaterialSwap

// @f4 0x1402d8390  bscore/BSTScatterTable.h:1665
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSMaterialSwap(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(count) * 32, 0, false);
}

// @f4 0x1402d8420  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_Clear {
struct BGSMaterialSwap;  // BGSMaterialSwap

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSMaterialSwapPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_Clear

// @f4 0x1402d8450  bscore/BSTArray.inl:1188
namespace ns_BSTArray_char_BSScrapArrayAllocator_Clear_BGSMaterialSwap {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_char_BSScrapArrayAllocator_Clear_BGSMaterialSwap(bool enable);
};

void NiCamera::BSTArray_char_BSScrapArrayAllocator_Clear_BGSMaterialSwap(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_Clear_BGSMaterialSwap

// @f4 0x1402d84b0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSMaterialSwap {
// BGSMaterialSwap::Entry  // src: PDB 1.10.155
struct Entry
{
    BSFixedString cSwapMaterial;
    uint32_t fColorRemappingIndex;
};

// BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry>  // src: PDB 1.10.155
struct MaterialSwapTableEntry
{
    BSFixedString Key;
    Entry Value;
    void* pNext;
};

// BSFixedString copy constructor. // src: PDB 1.10.155
extern "C" void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

// Copies the key and value into a material-swap scatter-table entry and links it into its chain.
// src: PDB 1.10.155 (BSTScatterTableKernel<...>::ConstructEntry)
void BSTScatterTableKernel_ConstructEntry_BGSMaterialSwap(MaterialSwapTableEntry* apEntry, void* apNext,
                   const BSFixedString* aKey, const Entry* aValue)
{
    if (apEntry != nullptr)
    {
        Entry* pValue = &apEntry->Value;
        BSFixedString_ctor_2(&apEntry->Key, aKey);
        BSFixedString_ctor_2(&pValue->cSwapMaterial, &aValue->cSwapMaterial);
        pValue->fColorRemappingIndex = aValue->fColorRemappingIndex;
        apEntry->pNext = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSMaterialSwap

// @f4 0x1402d8510  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSMaterialSwap_145_Create {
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

extern char BSTScatterTableKernel_deadbeef_BGSMaterialSwap;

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
    BSTHashMap() : capacity(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_BGSMaterialSwap) {}
};

class BGSMaterialSwap : public TESForm {
    struct Entry;
    BSTHashMap<BSFixedString, Entry> swapMap;
public:
    BGSMaterialSwap() { formType = 145; }
    virtual ~BGSMaterialSwap();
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
// src: PC_PDB_2019 0x1402d8510
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSMaterialSwap, 145>::Create();
}   // namespace ns_ConcreteFormFactory_BGSMaterialSwap_145_Create

// @f4 0x1402d8590  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSMaterialSwap {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSMaterialSwap(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSMaterialSwap

// @f4 0x1402d85d0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BGSMaterialSwap {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableKernel_DestructEntry_BGSMaterialSwap(Object* apEntry)
{
    apEntry->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(apEntry) + 8));
    BSFixedString_dtor(apEntry);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BGSMaterialSwap

// @f4 0x1402d8650  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BGSMaterialSwap {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BGSMaterialSwap(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BGSMaterialSwap(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BGSMaterialSwap(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSMaterialSwap

// @f4 0x1402d8700  bscore/BSTScatterTable.h:1133
// A wrapper whose first field is the object passed to the setup helper.
struct Source {
    void* object;
};

// The receiver keeps the cached state at offset 0x20.
struct Target {
    int unk00;
    int unk04;
    void* unk08;
    void* unk10;
    void* unk18;
    void* cached;
};

extern "C" {
void BSCRC32_GenerateCRC_uint64(int* result, void* object, int flags);
void BSTScatterTableKernel_GetAt_BGSMaterialSwap(Target* target, void* cached, int result, Source* source, void* extra);
}

extern "C" void BSTScatterTableBase_GetAtImpl_BGSMaterialSwap(Target* target, Source* source, void* extra)
{
    int result;
    BSCRC32_GenerateCRC_uint64(&result, source->object, 0);
    BSTScatterTableKernel_GetAt_BGSMaterialSwap(target, target->cached, result, source, extra);
}

// @f4 0x1402d8760  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSMaterialSwap_145_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMaterialSwap factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMaterialSwapFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x91);
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialSwap_145_GetFormID

// @f4 0x1402d8770  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSMaterialSwap_145_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSMaterialSwap_145_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialSwap_145_GetFormName

// @f4 0x1402d8780  bscore/BSTArray.inl:865
int64_t BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}

// @f4 0x1402d8790  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSMaterialSwap {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_BGSMaterialSwap(Table* t, Entry* apTable) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &apTable[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSMaterialSwap

// @f4 0x1402d87e0  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMaterialSwap factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMaterialSwapFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}

// @f4 0x1402d87f0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_GetObjectName

// @f4 0x1402d8800  shared/formcomponents/TESForm.h:234
class MaterialSwapFactory
{
public:
    uint32_t ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_GetObjectType() const;
};

uint32_t MaterialSwapFactory::ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_GetObjectType() const
{
    return 111;
}

// @f4 0x1402d8810  bscore/BSTScatterTable.h:171
// A 32-byte element; +0x18 is an optional pointer.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x18];
    void* m_field18;  // +0x18
};

// Returns the first element in [begin, end) whose +0x18 pointer is null, or
// end when none is.  src: reasoned name
Element* BSTScatterTableKernel_GetOccupied_BGSMaterialSwap(Element* begin, Element* end)
{
    for (;;) {
        bool stop = begin >= end || begin->m_field18 != NULL;
        if (stop)
            break;
        ++begin;
    }
    return begin;
}

// @f4 0x1402d8830  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BGSMaterialSwap {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSMaterialSwap(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSMaterialSwap

// @f4 0x1402d8850  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BGSMaterialSwap_2 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSMaterialSwap_2(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSMaterialSwap_2

// @f4 0x1402d8870  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSMaterialSwap(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1402d8880  bscore/BSTScatterTable.h:701
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_BGSMaterialSwap(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}

// @f4 0x1402d88a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_MoveItems

// @f4 0x1402d88d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSMaterialSwap {
void BSTScatterTableKernel_NoOpFunctor_BGSMaterialSwap()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSMaterialSwap

// @f4 0x1402d88e0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BSFixedString_BGSMaterialSwap_Entry_QKey(void* self) { return self; }

// @f4 0x1402d88f0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSMaterialSwap(void* self) { return self; }

// @f4 0x1402d8900  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSMaterialSwap {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSMaterialSwap[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSMaterialSwap()
{
    return BSTScatterTableKernel_deadbeef_BGSMaterialSwap;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSMaterialSwap

// @f4 0x1402d8910  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSMaterialSwap {
struct Object
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* BSTScatterTableDefaultKVStorage_QValue_BGSMaterialSwap(Object* object)
{
    return &object->value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSMaterialSwap

// @f4 0x1402d8920  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSMaterialSwap {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSMaterialSwap(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSMaterialSwap

// @f4 0x1402d8930  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSMaterialSwap {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BGSMaterialSwap(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 24> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSMaterialSwap
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402d8a40  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_Remove {
struct PointerArray
{
    void** entries;
    void* allocator;
    uint32_t size;
};

void BSTArrayBase_MoveItems(uint32_t* size, void** entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t elementSize);

void BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_Remove(PointerArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->size)
    {
        if (array->entries)
            array->size = 0;
    }
    else
    {
        BSTArrayBase_MoveItems(&array->size, array->entries, aiIndex, aiIndex + aiHowMany,
                      array->size - aiIndex - aiHowMany, sizeof(*array->entries));
        array->size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_Remove

// @f4 0x1402d8aa0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1402d8b50  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_BSTScatterTableHeapAllocator

// @f4 0x1402d8cf0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSMaterialSwap_Entry_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSMaterialSwap(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BGSMaterialSwap_Entry_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSMaterialSwap_Entry_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSMaterialSwap(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSMaterialSwap_Entry_BSTScatterTableHeapAllocator

// @f4 0x1402d8d90  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BGSMaterialSwap {
extern "C" {
    void BSFixedString_operator_assign(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

void BSTScatterTableDefaultKVStorage_SetValue_BGSMaterialSwap(TargetObject* self, SourceObject* aValue) {
    TargetObject* target_plus_8 = (TargetObject*)((uint8_t*)self + 8);

    BSFixedString_operator_assign(target_plus_8);

    uint32_t val = aValue->unk_field_8;
    ((uint32_t*)target_plus_8)[2] = val;

}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BGSMaterialSwap

// @f4 0x1402d8dc0  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_BGSMaterialSwap {
extern "C" {
    void BSFixedString_operator_assign(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

void BSTScatterTableEntry_SetValue_BGSMaterialSwap(TargetObject* self, SourceObject* aValue) {
    TargetObject* target_plus_8 = (TargetObject*)((uint8_t*)self + 8);

    BSFixedString_operator_assign(target_plus_8);

    uint32_t val = aValue->unk_field_8;
    ((uint32_t*)target_plus_8)[2] = val;

}
}   // namespace ns_BSTScatterTableEntry_SetValue_BGSMaterialSwap

// @f4 0x1429c0d00  shared/tesforms/gameplay/BGSMaterialSwap.cpp:20
extern void* sMaterialSwapFactory;
extern void* ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sMaterialSwapFactory();
int atexit_atonexit(void (*apFunc)());

void init_sMaterialSwapFactory()
{
	IFormFactory_RegisterFormFactory(0x91, &sMaterialSwapFactory);
	sMaterialSwapFactory = ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_vftable;
	atexit_atonexit(atexit_sMaterialSwapFactory);
}
