// Functions of shared/tesforms/gameplay/BGSImpactDataSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include <DirectXMath.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <type_traits>
#include <atomic>
#include <stddef.h>
#include "shared/BGSPreloadable.h"
#include "shared/BlockTree.h"
#include "shared/BucketNode.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "shared/TreeBlock.h"
#include "BSFixedString.h"
#include "shared/ScrapBuffer.h"
#include "types/BGSImpactData.h"
#include "types/BGSMaterialType.h"
#include "types/FORM.h"
#include "types/TESObjectCELL.h"
#include "types/TESModel.h"
#include "enums/BSContainer.h"
#include "enums/OBJECT_TYPE.h"

// @f4 0x1404ac700  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSImpactDataSet_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1404ac710  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSImpactDataSet_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSImpactDataSet_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSImpactDataSet_lambda_3917b636_operator_call

// @f4 0x1404ac760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSImpactDataSet_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSImpactDataSet_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSImpactDataSet_lambda_4b841932_operator_call

// @f4 0x1404ac7b0  shared/tesforms/gameplay/BGSImpactDataSet.cpp:44
namespace ns_BGSImpactDataSet_ctor {
extern void* BGSImpactDataSet_vftable_TESForm;
extern void* BGSImpactDataSet_vftable_BGSPreloadable;
extern unsigned char BSTScatterTableKernel_deadbeef_BGSImpactData;
void TESForm_ctor(void* form);
void TESForm_InitializeData(void* form);

// Material-to-impact hash map (scatter table) embedded at +0x28.
struct ImpactMap {
    void Init() { capacity = 0; free = 0; good = 0; sentinel = &BSTScatterTableKernel_deadbeef_BGSImpactData; entries = 0; }
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    void* sentinel;
    uint64_t unk20;
    void* entries;
};

// src: RTTI BGSImpactDataSet (TESForm at +0, BGSPreloadable at +0x20)
struct BGSImpactDataSet {
    void* vtblForm;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    void* vtblPreloadable;
    ImpactMap impactMap;
};

BGSImpactDataSet* BGSImpactDataSet_ctor(BGSImpactDataSet* self)
{
    TESForm_ctor(self);
    self->vtblForm = &BGSImpactDataSet_vftable_TESForm;
    self->vtblPreloadable = &BGSImpactDataSet_vftable_BGSPreloadable;
    self->impactMap.Init();
    self->formType = 0x68;
    TESForm_InitializeData(self);
    return self;
}
}   // namespace ns_BGSImpactDataSet_ctor

// @f4 0x1404ac810  shared/tesforms/gameplay/BGSImpactDataSet.cpp:52
namespace ns_BGSImpactDataSet_dtor {
struct TESFileArray;

struct TESForm {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

struct BGSPreloadable {
    const void* dispatch;
};

struct ImpactMapEntry {
    const BGSMaterialType* material;
    BGSImpactData* impact;
    ImpactMapEntry* next;
};

struct ImpactTableState {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ImpactMapEntry* sentinel;
    uint64_t allocatorReserved;
    ImpactMapEntry* entries;
};

struct ImpactMap {
    uint64_t reserved;
    ImpactTableState table;
};

struct BGSImpactDataSet : TESForm, BGSPreloadable {
    ImpactMap impactMap;
};

extern const void* const BGSImpactDataSet_vftable_TESForm[];
extern const void* const BGSImpactDataSet_vftable_BGSPreloadable[];
extern const void* const BaseFormComponent_vftable[];
void BSTScatterTableBase_dtor_BGSImpactData(ImpactTableState* table);
void TESForm_dtor(TESForm* form);

// RTTI: BGSImpactDataSet and BaseFormComponent.
extern "C" void BGSImpactDataSet_dtor(BGSImpactDataSet* data)
{
    data->TESForm::dispatch = BGSImpactDataSet_vftable_TESForm;
    data->BGSPreloadable::dispatch = BGSImpactDataSet_vftable_BGSPreloadable;
    BSTScatterTableBase_dtor_BGSImpactData(&data->impactMap.table);
    data->BGSPreloadable::dispatch = BaseFormComponent_vftable;
    TESForm_dtor(data);
}
}   // namespace ns_BGSImpactDataSet_dtor

// @f4 0x1404aca30  shared/tesforms/gameplay/BGSImpactDataSet.cpp:92
namespace ns_BGSImpactDataSet_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_PNAM = 0x4D414E50,
};


// A file-ID hash map of TESFile (0x30 bytes); this function does not use it.
struct FileMap
{
    uint64_t m_header;      // 00
    uint32_t m_unused;      // 08
    uint32_t m_size;        // 0c
    uint32_t m_free;        // 10
    uint32_t m_lastFree;    // 14
    void* m_end;            // 18
    uint64_t m_allocator;   // 20
    void* m_entries;        // 28
};

class BSFile;
class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    int m_lastError;                    // 000
    TESFile* pThreadSafeParent;         // 008
    FileMap ThreadSafeFileMap;          // 010
    void* spPageCache;                  // 040
    BSFile* m_pLockedFile;                // 048
    BSFile* m_pFile;                      // 050
    void* pFormUserDataBitArray;        // 058
    void* pFormVersionBitArray;         // 060
    void* pFormIDBitArray;              // 068
    char m_Filename[260];               // 070
    char m_Path[260];                   // 174
    char* m_pBuffer;                    // 278
    uint32_t m_uiBufferAllocSize;       // 280
    uint32_t m_firstCellOffset;         // 284
    uint32_t m_currCellOffset;          // 288
    TESObjectCELL* m_pCurrCell;                  // 290
    uint32_t m_currRefOffset;           // 298
    FORM m_currentform;                 // 29c
    uint32_t m_currentchunkID;          // 2b4
    uint32_t m_chunkSize;               // 2b8 (m_actualChunkSize)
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

class TESFileArray;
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
    virtual void Load();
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
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    TESFileArray* SourceFiles;          // 08
    uint32_t iFormFlags;        // 10
    uint32_t m_formID;          // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t m_formType;         // 1a
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID



void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);   // CRC32 of a 64-bit key

inline uint32_t CalcHash(const BGSMaterialType* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)key, 0);
    return hash;
}

// stand-in: BSTHashMap<const BGSMaterialType*, BGSImpactData*>  src: modding community (BGSImpactDataSet::impactMap)
class ImpactDataMap
{
public:
    // One slot of the table: the key, the value and the next entry of its chain.
    struct Entry
    {
        BGSMaterialType* m_key;
        BGSImpactData* m_value;
        Entry* m_next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_BGSImpactData(Entry* entries);       // takes a free entry, or 0 when the table is full
    void BSTScatterTableBase_Rehash_BGSImpactData();                       // grows the table

    // Stores the pair; false when the table has no free entry left.
    bool BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_NoOpPreviousValueFunctor(Entry* entries, uint32_t hash, BGSMaterialType* const& key, BGSImpactData* const& value, bool& replaced)
    {
        if (!entries)
            return false;
        Entry* entry = &entries[hash & (m_size - 1)];
        if (!entry->m_next) {
            entry->m_key = key;
            entry->m_next = m_end;
            entry->m_value = value;
            --m_free;
            return true;
        }
        for (Entry* it = entry; it != m_end; it = it->m_next) {
            if (it->m_key == key) {
                it->m_value = value;
                return true;
            }
        }
        Entry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSImpactData(entries);
        if (!freeEntry)
            return false;
        Entry* home = &entries[CalcHash(entry->m_key) & (m_size - 1)];
        if (home == entry) {
            freeEntry->m_key = key;
            freeEntry->m_next = entry->m_next;
            freeEntry->m_value = value;
            entry->m_next = freeEntry;
        } else {
            while (home->m_next != entry)
                home = home->m_next;
            memcpy_s(freeEntry, sizeof(Entry), entry, sizeof(Entry));
            home->m_next = freeEntry;
            entry->m_key = key;
            entry->m_next = m_end;
            entry->m_value = value;
        }
        return true;
    }

    __forceinline void Insert(BGSMaterialType* const& key, BGSImpactData* const& value)
    {
        const uint32_t hash = CalcHash(key);
        bool replaced;
        while (!BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_NoOpPreviousValueFunctor(m_entries, hash, key, value, replaced))
            BSTScatterTableBase_Rehash_BGSImpactData();
    }

    uint32_t m_unused;  // 00
    uint32_t m_size;    // 04
    uint32_t m_free;    // 08
    uint32_t m_lastFree;// 0c
    Entry* m_end;       // 10
    uint64_t m_allocator; // 18
    Entry* m_entries;   // 20
};

class BGSImpactDataSet : public TESForm, public BGSPreloadable
{
public:
    bool Load(TESFile* file);

    uint64_t m_impactMapHeader; // 28
    ImpactDataMap m_impactMap;  // 30
};

// One PNAM entry: a material and the impact used on it.  src: reasoned name
struct ImpactDataPair
{
    uint32_t m_material;
    uint32_t m_impact;
};

// src: PC_PDB_2019 0x1404aca30
bool BGSImpactDataSet::Load(TESFile* apFile)
{
    FormTypeScope outer(0x62);
    if (apFile->GetTESForm() != 0x68) {
        outer.Restore();
        return false;
    }
    LoadForm(apFile);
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
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_PNAM: {
            ImpactDataPair filedata;
            apFile->GetChunkData(&filedata, sizeof(filedata));
            BGSMaterialType* ptype = 0;
            BGSImpactData* pdata = 0;
            AddCompileIndex(filedata.m_material, apFile);
            TESForm* form = TESForm_GetFormByNumericID(filedata.m_material);
            if (form)
                ptype = form->m_formType == 0x66 ? (BGSMaterialType*)form : 0;
            AddCompileIndex(filedata.m_impact, apFile);
            form = TESForm_GetFormByNumericID(filedata.m_impact);
            if (form)
                pdata = form->m_formType == 0x67 ? (BGSImpactData*)form : 0;
            if (ptype && pdata)
                m_impactMap.Insert(ptype, pdata);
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
}   // namespace ns_BGSImpactDataSet_Load

// @f4 0x1404acd20  shared/tesforms/gameplay/BGSImpactDataSet.cpp:211
namespace ns_BGSImpactDataSet_InitItemImpl {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
    private:
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on each item until it returns Stop.
    template <class F>
    __forceinline void ForEach(F arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class BGSMaterialType;

// src: reasoned (the data handler: the material types at 0x9f8)
class TESDataHandler
{
public:
    char cData[0x9f8];
    BSTArray<BGSMaterialType*> kMaterialTypes;   // 0x9f8
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the data handler

void SetDwordBitAt10Mask8(unsigned int* apFlags, bool abSet) throw();   // marks the form initialized

// The impacts of a set by material type.
class ImpactMap
{
};

// src: PC_PDB_2019 (BGSImpactDataSet: its impacts at 0x28)
class BGSImpactDataSet : public TESForm
{
public:
    virtual void InitItemImpl();

    enum
    {
        kInitialized = 8,
    };

    char cData20[0x28 - 0x20];
    ImpactMap kImpacts;   // 0x28
};

// Visits the material types for an impact set.
struct ImpactMaterialVisitor
{
    __forceinline BSContainer::ForEachResult operator()(BGSMaterialType* apMaterial) { return ImpactDataSetUtilFunctor_operator_call(apMaterial); }

    BSContainer::ForEachResult ImpactDataSetUtilFunctor_operator_call(BGSMaterialType* apMaterial) throw();   // checks the set's impact for one material

    ImpactMap* pImpacts;
};

// Checks the set's impacts against every material type once.
// src: PC_PDB_2019 0x1404acd20
void BGSImpactDataSet::InitItemImpl()
{
    ScopedMemoryContext kContext(0x62);
    const bool bInitialized = (iFormFlags >> 3) & 1;   // kInitialized
    if (bInitialized)
        return;
    TESDataHandler* pDataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    ImpactMaterialVisitor kVisitor = { &kImpacts };
    pDataHandler->kMaterialTypes.ForEach(kVisitor);
    SetDwordBitAt10Mask8(reinterpret_cast<unsigned int*>(this), true);
}
}   // namespace ns_BGSImpactDataSet_InitItemImpl

// @f4 0x1404acde0  shared/tesforms/gameplay/BGSImpactDataSet.cpp:251
namespace ns_BGSImpactDataSet_GetImpactData_BGSMaterialType {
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
    uint8_t pad0[0x30];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, uint64_t apType)
{
    void* value = 0;
    Entry* e = table->table.find(apType);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BGSImpactDataSet_GetImpactData_BGSMaterialType

// @f4 0x1404ace70  shared/tesforms/gameplay/BGSImpactDataSet.cpp:263
extern "C" {
    void* BGSMaterialType_GetMaterialFromID(int32_t param_ecx, int32_t param_edx);
    void BGSImpactDataSet_GetImpactData_BGSMaterialType(void* param_rcx, void* param_rdx);
}

void BGSImpactDataSet_GetImpactData_uint(void* self, int32_t param_edx) {
    void* result = BGSMaterialType_GetMaterialFromID(param_edx, param_edx);
    BGSImpactDataSet_GetImpactData_BGSMaterialType(self, result);
}

// @f4 0x1404acea0  shared/tesforms/gameplay/BGSImpactDataSet.cpp:273
namespace ns_BGSImpactDataSet_TestHavokLayer {
// src: PC_PDB_2019 0x1404acea0


class BGSImpactData
{
public:
	unsigned char pad00[0x20];
	TESModel Model;                   // 20
};

class BGSDebris
{
public:
	static void TestHavokLayer(const char* apModel);
};

struct ImpactEntry
{
	void* pMaterial;                  // 00
	BGSImpactData* pImpactData;       // 08
	ImpactEntry* pNext;               // 10
};

struct ImpactTable
{
	unsigned long long uiPad00;
	unsigned int uiFree;              // 08
	unsigned int uiCapacity;          // 0C
	unsigned long long uiPad10;
	ImpactEntry* pSentinel;           // 18
	unsigned long long uiPad20;
	ImpactEntry* pEntries;            // 28

	struct Iterator
	{
		ImpactEntry* pCurrent;
		ImpactEntry* pEnd;
		Iterator() : pCurrent(0), pEnd(0) {}
		void Start(ImpactEntry* apFirst, ImpactEntry* apLast)
		{
			pCurrent = apFirst;
			pEnd = apLast;
			bool bFound = false;
			while (!bFound && pCurrent < pEnd)
			{
				if (pCurrent->pNext)
					bFound = true;
				else
					++pCurrent;
			}
		}
		void Advance()
		{
			do
				++pCurrent;
			while (pCurrent < pEnd && !pCurrent->pNext);
		}
	};
};

class BGSImpactDataSet
{
public:
	unsigned char pad00[0x28];
	ImpactTable ImpactMap;            // 28

	void TestHavokLayer();
};

void BGSImpactDataSet::TestHavokLayer()
{
	ImpactTable::Iterator it;
	if (ImpactMap.pEntries)
		it.Start(ImpactMap.pEntries, ImpactMap.pEntries + ImpactMap.uiCapacity);
	ImpactEntry* pStop = ImpactMap.pEntries ? ImpactMap.pEntries + ImpactMap.uiCapacity : 0;
	while (it.pCurrent != pStop)
	{
		BGSImpactData* pData = 0;
		if (it.pCurrent)
			pData = it.pCurrent->pImpactData;
		it.Advance();
		if (pData && pData->Model.cModel.QLength())
			BGSDebris::TestHavokLayer(pData->Model.GetModel());
	}
}
}   // namespace ns_BGSImpactDataSet_TestHavokLayer

// @f4 0x1404ad1c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSImpactDataSet_lambda_4d49f386_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSImpactDataSet_lambda_4d49f386_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSImpactDataSet_lambda_4d49f386_operator_call

// @f4 0x1404ad240  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSImpactDataSet_lambda_9f77fee0_operator_call {
struct HandleOwner {
    char header[0x200];
    char handleTable[8];
};

extern HandleOwner* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* object, uint32_t handle);

// src: reasoned name (visitor: adds each non-null object to the owner's table under its handle, keeps iterating)
bool RegisterHandleVisitor(const uint32_t* handle, void** aHandle)
{
    if (*aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->handleTable, *aHandle, *handle);
    }
    return false;
}
}   // namespace ns_BGSImpactDataSet_lambda_9f77fee0_operator_call

// @f4 0x1404ad2d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSImpactDataSet_lambda_430c314f_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSImpactDataSet_lambda_430c314f_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSImpactDataSet_lambda_430c314f_operator_call

// @f4 0x1404ad320  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSImpactDataSet_lambda_430c314f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSImpactDataSet_lambda_430c314f_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSImpactDataSet_lambda_430c314f_helper_func_cdecl

// @f4 0x1404ad3a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSImpactDataSet_lambda_29158408_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSImpactDataSet_lambda_29158408_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSImpactDataSet_lambda_29158408_operator_call

// @f4 0x1404ad3c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSImpactDataSet_lambda_29158408_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSImpactDataSet_lambda_29158408_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSImpactDataSet_lambda_29158408_helper_func_cdecl

// @f4 0x1404ad3f0  bscore/bstbtree.h:359
extern void BSTBTreePolicy_ClearNode_BGSImpactData(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BGSImpactData(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BGSImpactData(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}

// @f4 0x1404ad450  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_BGSTextureSet {
extern void BSTBTreePolicy_ClearNode_BGSTextureSet(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BGSTextureSet(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BGSTextureSet(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BGSTextureSet

// @f4 0x1404ad4b0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BGSImpactData {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_BGSImpactData(TreeOwner* owner, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
    TreeNode* node = *appNode;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_BGSImpactData(owner, child, arFunctor, abFreeMemory);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BGSImpactData(owner, child, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BGSImpactData

// @f4 0x1404ad590  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BGSTextureSet {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_BGSTextureSet(TreeOwner* owner, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
    TreeNode* node = *appNode;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_BGSTextureSet(owner, child, arFunctor, abFreeMemory);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BGSTextureSet(owner, child, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BGSTextureSet

// @f4 0x1404ad670  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_ImpactDataSetUtilFunctor {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int ImpactDataSetUtilFunctor_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && ImpactDataSetUtilFunctor_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_ImpactDataSetUtilFunctor

// @f4 0x1404ad6e0  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BGSImpactDataSet(HashMapCtl* map, BucketNode** table, unsigned int want,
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

// @f4 0x1404ad750  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_BGSImpactData_PreviousValueInvokedDetect {
struct BGSImpactData;
namespace ImpactDataSet {
typedef BGSImpactData *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void BSTBTreePolicy_ShiftRight_BGSImpactData(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode_BGSImpactData(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSImpactData(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode_BGSImpactData();
  bool BSTBTreePolicy_InsertEntry_BGSImpactData_PreviousValueInvokedDetect(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry_BGSImpactData_PreviousValueInvokedDetect(TreeNode *apNode, unsigned &aruiHeightModified,
                              Promotion &arAccum, const Entry &arKey, void *arValue,
                              ExistingValue &arPreviousValue, bool abRequireUnique) {
  unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (arKey.key <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi] == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  Promotion accum;
  accum.right = 0;
  TreeNode *child = apNode->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry_BGSImpactData_PreviousValueInvokedDetect(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.key = arKey;
    aruiHeightModified = 1;
  }
  if (size < 6) {
    apNode->BSTBTreePolicy_ShiftRight_BGSImpactData(hi, size);
    new (apNode->keys + hi) Entry(accum.key);
    apNode->children[hi + 1] = accum.right;
    apNode->size = size + 1;
    aruiHeightModified = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode_BGSImpactData();
  if (hi < 3) {
    arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSImpactData(apNode, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(apNode->children + hi + 2, bytes, apNode->children + hi + 1, bytes);
    }
    new (apNode->keys + hi) Entry(accum.key);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, sizeof(Key) * 3, apNode->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, apNode->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSImpactData(apNode, 3);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BGSImpactData(0, apNode, 4, prefix);
      new (right->keys + prefix) Entry(accum.key);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.key.key = accum.key.key;
      arAccum.right = accum.right;
    }
    if (dest < 3)
      right->BSTBTreePolicy_MoveToNode_BGSImpactData(dest, apNode, 3 + dest, 3 - dest);
  }
  apNode->size = 3;
  right->size = 3;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}

} // namespace ImpactDataSet
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSImpactData_PreviousValueInvokedDetect

// @f4 0x1404ada30  bscore/bstbtree.h:531
struct BGSTextureSet;
namespace TextureScrapSet {
typedef BGSTextureSet *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void BSTBTreePolicy_ShiftRight_BGSTextureSet(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode_BGSTextureSet(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSTextureSet(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode_BGSTextureSet();
  bool BSTBTreePolicy_InsertEntry_BGSTextureSet_PreviousValueInvokedDetect(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry_BGSTextureSet_PreviousValueInvokedDetect(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry_BGSTextureSet_PreviousValueInvokedDetect(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->BSTBTreePolicy_ShiftRight_BGSTextureSet(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode_BGSTextureSet();
  if (hi < 3) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSTextureSet(node, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 3, node->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, node->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSTextureSet(node, 3);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BGSTextureSet(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->BSTBTreePolicy_MoveToNode_BGSTextureSet(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace TextureScrapSet

// @f4 0x1404add10  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_BGSImpactData_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct LocalA {
    void* f0;
    void* f8;
};

struct LocalS {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_BGSImpactData_PreviousValueInvokedDetect(Cls*, Node*, int*, LocalA*, void*, void*, LocalS*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_BGSImpactData_BSTScrapSet(Cls* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* cur = *arpNode;
    LocalA accum;
    accum.f8 = 0;
    int status = 0;
    LocalS pvhid;
    pvhid.f0 = arPreviousValue;
    pvhid.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_BGSImpactData_PreviousValueInvokedDetect(self, cur, &status, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = accum.f0;
        n->f38 = accum.f8;
        *arpNode = n;
    }
    self->f8 += pvhid.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSImpactData_BSTScrapSet

// @f4 0x1404addf0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_BGSTextureSet_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct LocalA {
    void* f0;
    void* f8;
};

struct LocalS {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_BGSTextureSet_PreviousValueInvokedDetect(Cls*, Node*, int*, LocalA*, void*, void*, LocalS*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_BGSTextureSet_BSTScrapSet(Cls* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* cur = *arpNode;
    LocalA accum;
    accum.f8 = 0;
    int status = 0;
    LocalS pvhid;
    pvhid.f0 = arPreviousValue;
    pvhid.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_BGSTextureSet_PreviousValueInvokedDetect(self, cur, &status, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = accum.f0;
        n->f38 = accum.f8;
        *arpNode = n;
    }
    self->f8 += pvhid.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSTextureSet_BSTScrapSet

// @f4 0x1404aded0  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSImpactData {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BGSImpactData_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BGSImpactData(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BGSImpactData_BSTScrapSet(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSImpactData

// @f4 0x1404adf70  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSTextureSet {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BGSTextureSet_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BGSTextureSet(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BGSTextureSet_BSTScrapSet(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSTextureSet

// @f4 0x1404ae010  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BGSImpactData {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BGSImpactData(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSImpactData
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1404ae0d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSImpactData(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_NoOpPreviousValueFunctor(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSImpactData(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_NoOpPreviousValueFunctor

// @f4 0x1404ae240  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BGSImpactData_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_BGSImpactData(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_BGSImpactData_NoOpFunctor(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BGSImpactData(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BGSImpactData_NoOpFunctor

// @f4 0x1404ae260  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BGSTextureSet_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_BGSTextureSet(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_BGSTextureSet_NoOpFunctor(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BGSTextureSet(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BGSTextureSet_NoOpFunctor

// @f4 0x1404ae280  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSMaterialType_BGSImpactData_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSImpactData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSMaterialType_BGSImpactData_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSImpactData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSMaterialType_BGSImpactData_BSTScatterTableKernel

// @f4 0x1404ae310  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BGSImpactData {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BGSImpactData(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BGSImpactData

// @f4 0x1404ae360  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BGSTextureSet {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BGSTextureSet(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BGSTextureSet

// @f4 0x1404ae3b0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BGSImpactData {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BGSImpactData(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BGSImpactData

// @f4 0x1404ae400  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BGSTextureSet {
struct ScratchHeap;

struct PoolBlock
{
    typedef std::aligned_storage<48, 8>::type LeadingSlots;
    typedef std::aligned_storage<48, 8>::type TrailingSlots;

    LeadingSlots leadingSlots;
    PoolBlock* next;
    TrailingSlots trailingSlots;
    uint32_t used;
};

struct ScratchPool
{
    ScratchHeap* heap;
    uint32_t count;
    uint32_t blockCapacity;
    PoolBlock* firstBlock;
    PoolBlock* spareBlock;
};

void BSTObjectArenaScrapAllocBase_ctor(ScratchPool* pool);
PoolBlock* BSTObjectArenaScrapAlloc_Allocate(ScratchPool* pool, uint32_t bytes);

ScratchPool* BSTBTreePolicy_ctor_BGSTextureSet(ScratchPool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->blockCapacity = 6;
    pool->count = 0;
    pool->firstBlock = 0;
    pool->spareBlock = 0;

    PoolBlock* block = BSTObjectArenaScrapAlloc_Allocate(pool, 128);
    block->used = 0;
    block->next = 0;
    pool->firstBlock = block;
    return pool;
}
}   // namespace ns_BSTBTreePolicy_ctor_BGSTextureSet

// @f4 0x1404ae490  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BGSImpactData {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BGSImpactData(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSImpactData

// @f4 0x1404ae4e0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BGSTextureSet {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BGSTextureSet(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSTextureSet

// @f4 0x1404ae600  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_BGSImpactData_ctor {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_BGSImpactData_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_BGSImpactData_ctor

// @f4 0x1404ae650  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_BGSTextureSet_ctor {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_BGSTextureSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_BGSTextureSet_ctor

// @f4 0x1404ae6a0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSImpactDataSet_104_ctor {
class BGSImpactDataSet;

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
ConcreteFormFactory<BGSImpactDataSet, 104>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(104, this);
}
}   // namespace ns_ConcreteFormFactory_BGSImpactDataSet_104_ctor

// @f4 0x1404ae7e0  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BGSImpactData {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_BGSImpactData(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_BGSImpactData();
};

void Tree::BSTBTreePolicy_dtor_BGSImpactData() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_BGSImpactData(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_BGSImpactData(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BGSImpactData

// @f4 0x1404ae8a0  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BGSTextureSet {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_BGSTextureSet(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_BGSTextureSet();
};

void Tree::BSTBTreePolicy_dtor_BGSTextureSet() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_BGSTextureSet(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_BGSTextureSet(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BGSTextureSet

// @f4 0x1404ae9c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSImpactData {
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

void BSTScatterTableKernel_NoOpFunctor_BGSImpactData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSImpactData(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSImpactData(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSImpactData

// @f4 0x1404aead0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSImpactDataSet_104_dtor {
class BGSImpactDataSet;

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
ConcreteFormFactory<BGSImpactDataSet, 104>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(104);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSImpactDataSet_104_dtor

// @f4 0x1404aec70  shared/tesforms/gameplay/BGSImpactDataSet.cpp:169
namespace ns_ImpactDataSetUtilFunctor_operator_call {

struct BGSMaterialType {
  char formAndModel[0x50];
  BGSMaterialType *parent;
};
struct ImpactEntry {
  const BGSMaterialType *key;
  BGSImpactData *value;
  ImpactEntry *next;
};
struct ImpactMap;
struct OverwriteExisting {};
extern void BSCRC32_GenerateCRC_uint64(unsigned *, const BGSMaterialType *, unsigned);
extern bool BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_NoOpPreviousValueFunctor(ImpactMap *, ImpactEntry *, unsigned,
                          const BGSMaterialType *const *,
                          BGSImpactData *const *, const OverwriteExisting &);
extern void BSTScatterTableBase_Rehash_BGSImpactData(ImpactMap *);

struct ImpactMap {
  unsigned flags, capacity, freeCount, nextFree;
  ImpactEntry *sentinel;
  void *allocator;
  ImpactEntry *entries;
  bool lookup(BGSMaterialType *key, BGSImpactData *&value) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    ImpactEntry *found = 0;
    if (entries) {
      ImpactEntry *entry = entries + (size_t(capacity - 1) & hash);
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
    bool present = found != 0;
    if (present)
      value = found->value;
    return present;
  }
  unsigned hashMaterial(const BGSMaterialType *material) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, material, 0);
    return hash;
  }
  void insert(unsigned hash, const BGSMaterialType *const &key,
              BGSImpactData *const &value) {
    OverwriteExisting policy;
    while (!BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_NoOpPreviousValueFunctor(this, entries, hash, &key, &value, policy))
      BSTScatterTableBase_Rehash_BGSImpactData(this);
  }
};
struct ImpactVisitor {
  void *methods;
  ImpactMap map;
};
static inline BGSMaterialType *findAndCache(ImpactVisitor **cache, BGSMaterialType *input, BGSImpactData *&value) {
  const BGSMaterialType *key = input;
  BGSMaterialType *ancestor = input->parent;
  if (ancestor && !(*cache)->map.lookup(input, value)) {
    while (ancestor && !(*cache)->map.lookup(ancestor, value))
      ancestor = ancestor->parent;
    if (ancestor && value) {
      {
        ImpactMap &map = (*cache)->map;
        unsigned hash = map.hashMaterial(input);
        map.insert(hash, key, value);
      }
      return ancestor;
    }
  }
  return 0;
}
int ImpactDataSetUtilFunctor_operator_call(ImpactVisitor **cache, BGSMaterialType *apForm) {
  BGSImpactData *pfounddata;
  BGSMaterialType *ancestor = findAndCache(cache, apForm, pfounddata);
  if (ancestor) {
      BGSMaterialType *current = apForm->parent;
      const BGSMaterialType *nextKey = current;
      while (current && current != ancestor) {
        {
          ImpactMap &map = (*cache)->map;
          unsigned hash = map.hashMaterial(current);
          map.insert(hash, nextKey, pfounddata);
        }
        current = current->parent;
        nextKey = current;
      }
  }
  return BSContainer::Continue;
}
}   // namespace ns_ImpactDataSetUtilFunctor_operator_call

// @f4 0x1404aef10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSImpactData {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<BGSMaterialType*, BGSImpactData*>: one slot of the hash table.
struct BGSMaterialTypeBGSImpactDataEntry {
    void* key;
    void* value;
    BGSMaterialTypeBGSImpactDataEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSMaterialTypeBGSImpactDataEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSImpactData(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSMaterialTypeBGSImpactDataEntry* BGSMaterialTypeBGSImpactDataEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSImpactData(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSImpactData

// @f4 0x1404aef60
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSImpactDataSet_104_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSImpactDataSet;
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

ConcreteFormFactory<BGSImpactDataSet, 104>* ConcreteFormFactory_BGSImpactDataSet_104_scalar_deleting_dtor(ConcreteFormFactory<BGSImpactDataSet, 104>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSImpactDataSet, 104>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSImpactDataSet_104_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404aefd0
namespace ns_ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_scalar_deleting_dtor {
struct MemoryManager;
struct ImpactDataSetFactory
{
    const void** vtable;
};

extern const void* ConcreteFormFactory_BGSImpactDataSet_104_vftable[]; // impact data set factory vtable
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(ImpactDataSetFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ImpactDataSetFactory* ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_scalar_deleting_dtor(ImpactDataSetFactory* factory, uint32_t deleteFlags)
{
    factory->vtable = ConcreteFormFactory_BGSImpactDataSet_104_vftable;
    IFormFactory_UnregisterFormFactory(0x68);
    IFormFactory_dtor(factory);

    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_scalar_deleting_dtor

// @f4 0x1404af040
namespace ns_BGSImpactDataSet_scalar_deleting_dtor {
struct ImpactEntryTable;
struct BGSImpactDataSet;
struct MemoryManager;

extern const void* const BGSImpactDataSet_vftable_TESForm[];
extern const void* const BGSImpactDataSet_vftable_BGSPreloadable[];
extern const void* const BaseFormComponent_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableBase_dtor_BGSImpactData(ImpactEntryTable* table);
void TESForm_dtor(BGSImpactDataSet* form);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ImpactEntryTable
{
    uint32_t policy;
};

struct BGSImpactDataSet
{
    const void* const* formDispatch;
    uint64_t formState[3];
    const void* const* componentDispatch;
    uint64_t componentState;
    ImpactEntryTable entries;

    void Destroy()
    {
        formDispatch = BGSImpactDataSet_vftable_TESForm;
        componentDispatch = BGSImpactDataSet_vftable_BGSPreloadable;
        BSTScatterTableBase_dtor_BGSImpactData(&entries);
        componentDispatch = BaseFormComponent_vftable;
        TESForm_dtor(this);
    }
};

BGSImpactDataSet* BGSImpactDataSet_scalar_deleting_dtor(BGSImpactDataSet* form, unsigned int flags)
{
    form->Destroy();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, form, false);
    }
    return form;
}
}   // namespace ns_BGSImpactDataSet_scalar_deleting_dtor

// @f4 0x1404af0d0
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BGSImpactData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_BGSImpactData(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BGSImpactData

// @f4 0x1404af120
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BGSTextureSet {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_BGSTextureSet(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BGSTextureSet

// @f4 0x1404af190  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSImpactData {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSImpactData(Output* output, SourceTable* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->unknown000[auiIndex], 8);
    output->unknown008 = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSImpactData

// @f4 0x1404af1e0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSTextureSet {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSTextureSet(Output* output, SourceTable* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->unknown000[auiIndex], 8);
    output->unknown008 = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSTextureSet

// @f4 0x1404af230  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSImpactData {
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

// BSTScatterTableEntry<BGSMaterialType*, BGSImpactData*>: one slot of the hash table.
struct BGSMaterialTypeBGSImpactDataEntry {
    void* key;
    void* value;
    BGSMaterialTypeBGSImpactDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType*, BGSImpactData*>>
struct BGSMaterialTypeBGSImpactDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSImpactData(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMaterialTypeBGSImpactDataEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSImpactData(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BGSMaterialTypeBGSImpactDataEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSImpactData

// @f4 0x1404af320  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BGSImpactData {
extern void BSTBTreePolicy_ClearNode_BGSImpactData(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BGSImpactData(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BGSImpactData(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BGSImpactData

// @f4 0x1404af380  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BGSTextureSet {
extern void BSTBTreePolicy_ClearNode_BGSTextureSet(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BGSTextureSet(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BGSTextureSet(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BGSTextureSet

// @f4 0x1404af4a0  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSImpactData(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1404af4e0  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BGSImpactData {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BGSImpactData(void* apArg1, void* apNode, uint8_t abFreeMemory)
{
    void* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apNode + 0x68)) = 0;
        *((void**)((uintptr_t)apNode + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BGSImpactData

// @f4 0x1404af520  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BGSTextureSet {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BGSTextureSet(void* apArg1, void* apNode, uint8_t abFreeMemory)
{
    void* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apNode + 0x68)) = 0;
        *((void**)((uintptr_t)apNode + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BGSTextureSet

// @f4 0x1404af5e0  bscore/BSTScatterTable.h:301
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSImpactDataSet_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSImpactDataSet_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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

// @f4 0x1404af640  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSImpactData {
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

bool BSTScatterTableBase_GetAtImpl_BGSImpactData(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSImpactData

// @f4 0x1404af6e0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSImpactDataSet_104_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSImpactDataSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSImpactDataSetFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x68);
}
}   // namespace ns_ConcreteFormFactory_BGSImpactDataSet_104_GetFormID

// @f4 0x1404af6f0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSImpactDataSet_104_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSImpactDataSet_104_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSImpactDataSet_104_GetFormName

// @f4 0x1404af700  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSImpactData {
// BSTScatterTableEntry<BGSMaterialType*, BGSImpactData*>: one slot of the hash table.
struct BGSMaterialTypeBGSImpactDataEntry {
    void* key;
    void* value;
    BGSMaterialTypeBGSImpactDataEntry* next;
};

// BSTScatterTableKernel for keys BGSMaterialType* and values BGSImpactData*: the counts of a hash table.
struct BGSMaterialTypeBGSImpactDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMaterialTypeBGSImpactDataEntry* BSTScatterTableKernel_GetNewEntry_BGSImpactData(BGSMaterialTypeBGSImpactDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMaterialTypeBGSImpactDataEntry* BGSMaterialTypeBGSImpactDataEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSImpactData(BGSMaterialTypeBGSImpactDataEntry* apTable)
{
    BGSMaterialTypeBGSImpactDataEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSImpactData

// @f4 0x1404af760  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSImpactDataSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSImpactDataSetFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_GetObjectCategory

// @f4 0x1404af770  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_GetObjectName

// @f4 0x1404af780  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_GetObjectType {
class BGSImpactDataSet;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSImpactDataSet, 104, 45, 6> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSImpactDataSet, 104, 45, 6>::GetObjectType() const
{
    return OBJECT_IMPACTDATASET;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_GetObjectType

// @f4 0x1404af790  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BGSMaterialType {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BGSMaterialType(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSMaterialType

// @f4 0x1404af7b0  bscore/bsthashmap.h:394
namespace ns_BSTHashMapBase_GetValue_BGSMaterialType {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue_BGSMaterialType(uint64_t* a, StandInStruct* aWhere, uint64_t* aValue)
{
    uint64_t* ptr = (uint64_t*)aWhere->field0;
    if (ptr != 0)
    {
        *aValue = ptr[1];
    }
}
}   // namespace ns_BSTHashMapBase_GetValue_BGSMaterialType

// @f4 0x1404af7d0  bscore/BSTScatterTable.h:1369
namespace ns_BSTScatterTableBase_GetValueImpl_BGSMaterialType {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTScatterTableBase_GetValueImpl_BGSMaterialType(uint64_t* a, StandInStruct* aWhere, uint64_t* aValue)
{
    uint64_t* ptr = (uint64_t*)aWhere->field0;
    if (ptr != 0)
    {
        *aValue = ptr[1];
    }
}
}   // namespace ns_BSTScatterTableBase_GetValueImpl_BGSMaterialType

// @f4 0x1404af7f0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSImpactDataSet(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1404af810  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSImpactDataSet_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1404af830  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSImpactData(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1404af840  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BGSImpactData(ArrayObject* obj, void** data)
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

// @f4 0x1404af860  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BGSImpactData {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BGSImpactData(uint64_t* apDestNode, uint32_t auiDestIndex, const uint64_t* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount != 0) {
        size_t bytes = auiCount * sizeof(uint64_t);
        size_t to = auiDestIndex;
        size_t from = auiSourceIndex;
        memcpy_s(&apDestNode[to], bytes, &apSourceNode[from], bytes);
        memcpy_s(&apDestNode[to + 7], bytes, &apSourceNode[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BGSImpactData

// @f4 0x1404af8e0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BGSTextureSet {
void BSTBTreePolicy_MoveToNode_BGSTextureSet(uint64_t* apDestNode, uint32_t auiDestIndex,
                   const uint64_t* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount)
    {
        size_t to = auiDestIndex;
        size_t from = auiSourceIndex;
        const size_t bytes = static_cast<size_t>(auiCount) * sizeof(*apSourceNode);
        memcpy_s(apDestNode + to, bytes, apSourceNode + from, bytes);

        const size_t channelStride = 7;
        from += channelStride;
        to += channelStride;
        memcpy_s(apDestNode + to, bytes, apSourceNode + from, bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BGSTextureSet

// @f4 0x1404af960  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BGSImpactData {
// A free-list node.  Its link pointer lives at +0x30 and its use flag at +0x68.
struct PoolNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    PoolNode* next;   // +0x30
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;   // +0x68
};

struct NodePool
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t count;   // +0x0c
    uint32_t unk10;
    uint32_t unk14;
    PoolNode* head;   // +0x18

    void* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);  // src: modding community
};

// src: reasoned name -- reclaims the head free-list node, or allocates a fresh one.
PoolNode* BSTBTreePolicy_NewNode_BGSImpactData(NodePool* self)
{
    PoolNode* node = self->head;
    PoolNode* result;
    if (node)
    {
        result = node;
        self->head = node->next;
    }
    else
    {
        result = (PoolNode*)self->BSTObjectArenaScrapAlloc_Allocate(0x80);
        self->count += 6;
    }
    result->next = nullptr;
    result->unk68 = 0;
    return result;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BGSImpactData

// @f4 0x1404af9b0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BGSTextureSet {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BGSTextureSet(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BGSTextureSet

// @f4 0x1404afa00  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSImpactData {
void BSTScatterTableKernel_NoOpFunctor_BGSImpactData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSImpactData

// @f4 0x1404afa10  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BGSMaterialType_BGSImpactData_QKey(void* self) { return self; }

// @f4 0x1404afa20  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSImpactData(void* self) { return self; }

// @f4 0x1404afa30  bscore/bstscrapset.h:41
// Returns the object itself.
void* BSTScrapSet_Entry_QKey_BGSImpactData(void* self) { return self; }

// @f4 0x1404afa40  bscore/bstscrapset.h:41
// Returns the object itself.
void* BSTScrapSet_Entry_QKey_BGSTextureSet(void* self) { return self; }

// @f4 0x1404afa50  bscore/bstbtree.h:180
unsigned __int64 BSTBTreePolicy_Node_QLeftEntryNode_BGSImpactData(const unsigned __int64* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 6];
}

// @f4 0x1404afa60  bscore/bstbtree.h:180
unsigned __int64 BSTBTreePolicy_Node_QLeftEntryNode_BGSTextureSet(const unsigned __int64* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 6];
}

// @f4 0x1404afa70  bscore/bstbtree.h:184
namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BGSImpactData {
struct Object
{
    void* BSTBTreePolicy_Node_QRightEntryNode_BGSImpactData(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QRightEntryNode_BGSImpactData(uint32_t auiIndex) const
{
    return items[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BGSImpactData

// @f4 0x1404afa80  bscore/bstbtree.h:184
namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BGSTextureSet {
struct Object
{
    void* BSTBTreePolicy_Node_QRightEntryNode_BGSTextureSet(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QRightEntryNode_BGSTextureSet(uint32_t auiIndex) const
{
    return items[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BGSTextureSet

// @f4 0x1404afa90  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSImpactData {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSImpactData[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSImpactData()
{
    return BSTScatterTableKernel_deadbeef_BGSImpactData;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSImpactData

// @f4 0x1404afaa0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BGSMaterialType_BGSImpactData_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BGSMaterialType_BGSImpactData_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSMaterialType_BGSImpactData_QValue

// @f4 0x1404afab0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSImpactData {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSImpactData(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSImpactData

// @f4 0x1404afac0  bscore/bstscrapset.h:43
// Returns the object itself.
void* BSTScrapSet_Entry_QValue_BGSImpactData(void* self) { return self; }

// @f4 0x1404afad0  bscore/bstscrapset.h:43
// Returns the object itself.
void* BSTScrapSet_Entry_QValue_BGSTextureSet(void* self) { return self; }

// @f4 0x1404afae0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSImpactData {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BGSImpactData(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSImpactData
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1404afc20  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_BSTScatterTableHeapAllocator {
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
    bool BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSImpactData(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSImpactData(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_BSTScatterTableHeapAllocator

// @f4 0x1404afd90  bscore/bstbtree.h:291
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BGSImpactData_BSTScrapSet {
struct TreeNode {
    uint64_t keys[6];
    TreeNode* children[7];
    uint32_t keyCount;
};

struct TreeSplit {
    uint64_t key;
    TreeNode* right;
    TreeSplit() : right(0) {}
};

struct TreePosition {
    uint8_t* slot;
    uint32_t added;
    TreePosition(uint8_t* where) : slot(where), added(1) {}
};

struct Tree;
void* BSTObjectArenaScrapAlloc_Allocate(Tree* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_BGSImpactData_PreviousValueInvokedDetect(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const uint64_t& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct Tree {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_BGSImpactData_BSTScrapSet(Tree* tree, const uint64_t& arKey, const uint64_t& arValue) {
    if (tree->root == 0) {
        TreeNode* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode* oldRoot = tree->root;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_BGSImpactData_PreviousValueInvokedDetect(tree, oldRoot, splitNeeded, split, arKey, arValue, position, true);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BGSImpactData_BSTScrapSet

// @f4 0x1404afeb0  bscore/bstbtree.h:291
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BGSTextureSet_BSTScrapSet {
struct Tree;

struct TreeNode {
    uint64_t keys[6];
    TreeNode* children[7];
    uint32_t keyCount;
};

struct TreeSplit {
    uint64_t key;
    TreeNode* right;
    TreeSplit() : right(0) {}
};

struct TreePosition {
    uint8_t* slot;
    uint32_t added;
    TreePosition(uint8_t* where) : slot(where), added(1) {}
};

struct LocalTree;
void* BSTObjectArenaScrapAlloc_Allocate(Tree*,uint32_t);
bool BSTBTreePolicy_InsertEntry_BGSTextureSet_PreviousValueInvokedDetect(LocalTree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const uint64_t& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct LocalTree {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaScrapAlloc_Allocate((Tree*)this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_BGSTextureSet_BSTScrapSet(LocalTree* tree, const uint64_t& arKey, const uint64_t& arValue) {
    if (tree->root == 0) {
        TreeNode* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode* oldRoot = tree->root;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_BGSTextureSet_PreviousValueInvokedDetect(tree, oldRoot, splitNeeded, split, arKey, arValue, position, true);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BGSTextureSet_BSTScrapSet

// @f4 0x1404affd0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSMaterialType_BGSImpactData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSImpactData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSMaterialType_BGSImpactData_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSMaterialType_BGSImpactData_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSImpactData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSMaterialType_BGSImpactData_BSTScatterTableHeapAllocator

// @f4 0x1404b0130  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_BGSImpactData {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_BGSImpactData(uint64_t* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode + auiStart + 1, count * sizeof(uint64_t), apNode + auiStart, count * sizeof(uint64_t));
    memmove_s(apNode + auiStart + 8, count * sizeof(uint64_t), apNode + auiStart + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BGSImpactData

// @f4 0x1404b01a0  bscore/bstbtree.h:883
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_BGSTextureSet(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}

// @f4 0x1429cfdd0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSImpactDataSet[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSImpactDataSet()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSImpactDataSet, 0);
}

// @f4 0x1429cfde0  shared/tesforms/gameplay/BGSImpactDataSet.cpp:36
extern void* sImpactDataSetFactory;
extern void* ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sImpactDataSetFactory();
int atexit_atonexit(void (*apFunc)());

void init_sImpactDataSetFactory()
{
	IFormFactory_RegisterFormFactory(0x68, &sImpactDataSetFactory);
	sImpactDataSetFactory = ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_vftable;
	atexit_atonexit(atexit_sImpactDataSetFactory);
}
