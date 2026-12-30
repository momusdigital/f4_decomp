// Functions of shared/tesforms/gameplay/BGSCollisionLayer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "shared/ArrayCount.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/IFormFactory.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScrapBuffer.h"
#include "shared/ScatterEntry.h"
#include "types/ScrapHeap.h"

// @f4 0x1404a6c00  shared/tesforms/gameplay/BGSCollisionLayer.cpp:35
namespace ns_BGSCollisionLayer_ctor {
extern "C" void* BGSCollisionLayer_vftable_TESForm;
extern "C" void* BGSCollisionLayer_vftable_TESDescription;

void TESForm_ctor(void* object);
void TESDescription_ctor(void* subobject);
void BSFixedString_ctor(void* subobject);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);

struct BGSCollisionLayer
{
    void** formVtable;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
    void** descriptionVtable;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t uiCollisionIdx;
    uint32_t uiDebugColor;
    uint32_t uiFlags;
    uint32_t unk44;
    uint64_t Name;
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
};

BGSCollisionLayer* BGSCollisionLayer_ctor(BGSCollisionLayer* object)
{
    TESForm_ctor(object);
    TESDescription_ctor(&object->descriptionVtable);
    object->formVtable = &BGSCollisionLayer_vftable_TESForm;
    object->descriptionVtable = &BGSCollisionLayer_vftable_TESDescription;
    object->uiCollisionIdx = -1;
    object->uiDebugColor = 0;
    object->uiFlags = 0;
    BSFixedString_ctor(&object->Name);
    BSTArrayHeapAllocator_ctor(&object->storage);
    BSTArrayBase_ctor(&object->count);
    object->cFormType = 0x88;
    return object;
}
}   // namespace ns_BGSCollisionLayer_ctor

// @f4 0x1404a6c70  shared/tesforms/gameplay/BGSCollisionLayer.cpp:41
namespace ns_BGSCollisionLayer_dtor {
extern "C" uint8_t BGSCollisionLayer_vftable_TESForm[];  // src: RTTI - BGSCollisionLayer vtable
extern "C" uint8_t BGSCollisionLayer_vftable_TESDescription[];  // src: RTTI - BGSCollisionLayer TESDescription vtable
extern "C" uint8_t BaseFormComponent_vftable[];  // src: RTTI - BaseFormComponent vtable
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void TESForm_dtor(void* form);

// The collision layer's element array: allocator block, element count, and the
// teardown the description base performs.  src: reasoned name
struct LayerArray
{
    BSTArrayHeapAllocator m_kAlloc;  // 0x00
    BSTArrayBase m_kBase;            // 0x10

    ~LayerArray() throw()
    {
        if (m_kAlloc.data != 0)
        {
            m_kAlloc.Deallocate();
            m_kBase.size = 0;
        }
        BSTArrayBase_dtor(&m_kBase);
        BSTArrayHeapAllocator_dtor(&m_kAlloc);
    }
};

// The editor-id string member.  src: reasoned name
struct LayerString
{
    void* m_pData;  // 0x00

    ~LayerString() throw()
    {
        BSFixedString_dtor(this);
    }
};

// The component base; its teardown only restores the component vtable.
// src: reasoned name
struct LayerBaseComponent
{
    void* m_pDescriptionVtable;  // 0x00

    ~LayerBaseComponent() throw()
    {
        m_pDescriptionVtable = BaseFormComponent_vftable;
    }
};

// The description base: the editor string, the array and their teardown.
// src: reasoned name
struct LayerDescriptionBase : LayerBaseComponent
{
    uint8_t m_auGap08[0x20];      // 0x08
    LayerString m_kEditorString;  // 0x28
    LayerArray m_kArray;          // 0x30

    __forceinline ~LayerDescriptionBase() throw()
    {
        if (m_kArray.m_kAlloc.data != 0)
        {
            m_kArray.m_kAlloc.Deallocate();
            m_kArray.m_kBase.size = 0;
        }
    }
};

// The form base whose destructor completes the teardown.  src: reasoned name
struct LayerFormBase
{
    void* m_pFormVtable;      // 0x00
    uint8_t m_auGap08[0x18];  // 0x08

    ~LayerFormBase() throw()
    {
        TESForm_dtor(this);
    }
};

// The collision layer form.  src: RTTI (??_7BGSCollisionLayer@@6B@)
struct BGSCollisionLayer : LayerFormBase, LayerDescriptionBase
{
    ~BGSCollisionLayer() throw();
};

// Destroys the layer: restores the vtables and runs the base-class teardown.
// src: RTTI (BGSCollisionLayer)
BGSCollisionLayer::~BGSCollisionLayer() throw()
{
    this->m_pFormVtable = BGSCollisionLayer_vftable_TESForm;
    this->m_pDescriptionVtable = BGSCollisionLayer_vftable_TESDescription;
}
}   // namespace ns_BGSCollisionLayer_dtor

// @f4 0x1404a6d00  shared/tesforms/gameplay/BGSCollisionLayer.cpp:48
namespace ns_BGSCollisionLayer_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DESC = 0x43534544,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_GNAM = 0x4D414E47,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_INTV = 0x56544E49,
    CHUNK_CNAM = 0x4D414E43,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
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
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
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
    uint32_t QLength() const;

    const char* m_data;
};

class ScrapHeap
{
public:
    void* Allocate(size_t size, uint32_t alignment);         // Allocate
    void Deallocate(void* memory);                             // Deallocate
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (TESDescription)
class TESDescription
{
public:
    virtual ~TESDescription();
    static void LoadDescriptionData(TESDescription* description, TESFile* file);

    uint8_t pad08[0x18 - 0x08];
};

class BGSCollisionLayer;

// src: symbol map (BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>)
class CollisionLayerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_SetSize(uint32_t count);                           // SetSize

    BGSCollisionLayer** data_() const { return static_cast<BGSCollisionLayer**>(data); }
};

// src: RTTI (BGSCollisionLayer)
class BGSCollisionLayer : public TESForm, public TESDescription
{
public:
    virtual bool Load(TESFile* file);

    uint32_t m_collisionIndex;          // 38 BNAM
    uint32_t m_debugColor;              // 3c FNAM
    uint32_t m_flags;                   // 40 GNAM
    BSFixedString m_name;               // 48 MNAM
    CollisionLayerArray m_collidesWith; // 50 CNAM
};

// src: symbol map (BGSCollisionLayer::Load)
bool BGSCollisionLayer::Load(TESFile* apFile)
{
    FormTypeScope outer(0x62);
    LoadForm(apFile);
    uint32_t uicollideASize = (uint32_t)-1;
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
        case CHUNK_DESC:
            TESDescription::LoadDescriptionData(this, apFile);
            break;
        case CHUNK_BNAM:
            apFile->GetChunkData(&m_collisionIndex, sizeof(m_collisionIndex));
            break;
        case CHUNK_FNAM:
            apFile->GetChunkData(&m_debugColor, sizeof(m_debugColor));
            break;
        case CHUNK_GNAM:
            apFile->GetChunkData(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_MNAM: {
            char buffer[0x104];
            apFile->GetChunkData(buffer, sizeof(buffer));
            BSFixedString name;
            m_name.BSFixedString_operator_assign_2(*name.BSFixedString_ctor_char(buffer));
            name.BSFixedString_dtor();
            break;
        }
        case CHUNK_INTV:
            apFile->GetChunkData(&uicollideASize, sizeof(uicollideASize));
            break;
        case CHUNK_CNAM:
            if (uicollideASize) {
                uint32_t* formIDs = (uint32_t*)GetMemoryManager().GetThreadScrapHeap()->Allocate(uicollideASize * sizeof(uint32_t), 8);
                apFile->GetChunkData(formIDs, uicollideASize * 4);
                m_collidesWith.BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_SetSize(uicollideASize);
                for (uint32_t i = 0; i < uicollideASize; ++i)
                    m_collidesWith.data_()[i] = (BGSCollisionLayer*)(uintptr_t)formIDs[i];
                GetMemoryManager().GetThreadScrapHeap()->Deallocate(formIDs);
            }
            break;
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
}   // namespace ns_BGSCollisionLayer_Load

// @f4 0x1404a7290  shared/tesforms/gameplay/BGSCollisionLayer.cpp:150
namespace ns_BGSCollisionLayer_ClearData {
// Clears a collision layer form's data: frees its list of layers it collides with.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// A BSTArray's layout over the shared headers: its heap block, then its element count.
struct CollisionLayerArray
{
    // Frees the heap block and empties the array.
    void FreeBlock()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI (BGSCollisionLayer)
class BGSCollisionLayer
{
public:
    void ClearData();

    unsigned char unknown000[0x50];
    CollisionLayerArray collidesWith;
};

void BGSCollisionLayer::ClearData()
{
    collidesWith.FreeBlock();
}
}   // namespace ns_BGSCollisionLayer_ClearData

// @f4 0x1404a72c0  shared/tesforms/gameplay/BGSCollisionLayer.cpp:167
void TESForm_SetDelete();

void BGSCollisionLayer_SetDelete(void)
{
    TESForm_SetDelete();
    return;
}

// @f4 0x1404a72d0  shared/tesforms/gameplay/BGSCollisionLayer.cpp:156
struct Cls {
    uint8_t unk00[0x50];
    void** data;
    uint8_t unk58[8];
    uint32_t count;
};

extern "C" uint64_t BGSCollisionLayer_GenerateBitField(Cls* self)
{
    uint64_t result = 0;
    uint32_t count = self->count;
    if (count != 0) {
        void** p = self->data;
        uint64_t n = count;
        do {
            void* entry = *p;
            uint32_t shift = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(entry) + 0x38);
            result |= 1ULL << shift;
            p += 1;
            --n;
        } while (n != 0);
    }
    return result;
}

// @f4 0x1404a7310  shared/tesforms/gameplay/BGSCollisionLayer.cpp:184
namespace ns_BGSCollisionLayer_GetCollisionLayerFromIndex {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arResult, unsigned int auiData, unsigned int auiSeed);
}

class BGSCollisionLayer;

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned int, BGSCollisionLayer*>)
struct CollisionLayerMapEntry
{
    unsigned int key;                 // 00
    BGSCollisionLayer* value;         // 08
    CollisionLayerMapEntry* pNext;    // 10
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, BGSCollisionLayer*>, reduced)
struct CollisionLayerMap
{
    bool GetAt(unsigned int auiKey, BGSCollisionLayer*& arValue) const
    {
        CollisionLayerMapEntry* pEntry = find(auiKey);
        if (pEntry)
        {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    CollisionLayerMapEntry* find(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        CollisionLayerMapEntry* pResult = 0;
        if (pEntries)
        {
            CollisionLayerMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == auiKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char unk00[0x0c];
    unsigned int uiCapacity;              // 0c
    unsigned int uiFree;                  // 10
    unsigned int uiLastFree;              // 14
    CollisionLayerMapEntry* pSentinel;    // 18
    void* pAllocatorData;                 // 20
    CollisionLayerMapEntry* pEntries;     // 28
};

extern CollisionLayerMap CollisionLayerMap_2;

class BGSCollisionLayer
{
public:
    static const BGSCollisionLayer* GetCollisionLayerFromIndex(unsigned int auiIndex);
};

// src: PC_PDB_2019 0x1404a7310
const BGSCollisionLayer* BGSCollisionLayer::GetCollisionLayerFromIndex(unsigned int auiIndex)
{
    BGSCollisionLayer* pLayer = 0;
    CollisionLayerMap_2.GetAt(auiIndex, pLayer);
    return pLayer;
}
}   // namespace ns_BGSCollisionLayer_GetCollisionLayerFromIndex

// @f4 0x1404a7390  bscore/BSScrapArray.inl:84
void BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_BGSCollisionLayer_ctor(void* apThis)
{
	BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}

// @f4 0x1404a73b0  bscore/BSTArray.inl:121
namespace ns_BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_ctor {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class BGSCollisionLayer;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<BGSCollisionLayer*> on the heap allocator.
class Unknown_Source : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSCollisionLayer* const* begin() const
    {
        BGSCollisionLayer* const* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BGSCollisionLayer* const*>(data);
        }
        return first;
    }
    BGSCollisionLayer* const* end() const
    {
        BGSCollisionLayer* const* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSCollisionLayer* const*>(data) + size;
        }
        return last;
    }
};

// A BSScrapArray<BGSCollisionLayer*>.
class Unknown : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x1404a73b0 (converting copy constructor)
    Unknown* BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_ctor(const Unknown_Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSCollisionLayer*));
    }

    void Add(BGSCollisionLayer* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSCollisionLayer*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSCollisionLayer**>(pBuffer) + index) BGSCollisionLayer*(item);
        }
    }
};

Unknown* Unknown::BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_ctor(const Unknown_Source& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(this);
    InitialReserve(aCopy.size);
    BGSCollisionLayer* const* item = aCopy.begin();
    BGSCollisionLayer* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_ctor

// @f4 0x1404a74d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSCollisionLayer {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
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
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt_BGSCollisionLayer(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt_BGSCollisionLayer(HashEntry* apTable, uint32_t auiHashValue, const uint32_t& aKey, void*& aValue) const
{
    HashEntry* entry;
    Find(entry, apTable, auiHashValue, aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSCollisionLayer

// @f4 0x1404a7540  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSCollisionLayer {
struct Node {
    uint8_t unknown0[8];
    void* f8;
    void* f10;
};

struct Cont {
    uint8_t unknown0[4];
    int count;
    int f8;
    int fC;
    uint8_t unknown10[0x10];
    Node* list;
};

struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);

// Invokes the callback on each active node, optionally returns the list to the cache, and syncs the counts.
void BSTScatterTableBase_KillTable_BGSCollisionLayer(Cont* cont, void (*aFunctor)(Node*, void*), bool abFreeMemory)
{
    Node* node = cont->list;
    if (node) {
        int i = cont->count;
        if (i != 0) {
            do {
                --i;
                if (node->f10) {
                    aFunctor(node, &node->f8);
                    node->f10 = 0;
                }
                ++node;
            } while (i != 0);
        }
        if (abFreeMemory) {
            Node* head = cont->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, head, 0);
            cont->count = 0;
            cont->list = 0;
        }
    } else {
        cont->count = 0;
    }
    int c = cont->count;
    cont->f8 = c;
    cont->fC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSCollisionLayer

// @f4 0x1404a7600  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSCollisionLayer_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSCollisionLayer(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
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
bool BSTScatterTableKernel_SetAt_BGSCollisionLayer_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSCollisionLayer(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCollisionLayer_NoOpPreviousValueFunctor

// @f4 0x1404a7770  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCollisionLayer_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSCollisionLayer_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSCollisionLayer(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BGSCollisionLayer_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSCollisionLayer_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSCollisionLayer(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCollisionLayer_BSTScatterTableKernel

// @f4 0x1404a7810  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_ctor {
struct ConditionStorage
{
    void* entries;
    uint32_t capacity;
};

struct ConditionCount
{
    uint32_t size;
};

struct ConditionArray
{
    ConditionStorage storage;
    ConditionCount count;
};

ConditionStorage* BSTArrayHeapAllocator_ctor(ConditionStorage* storage);
ConditionCount* BSTArrayBase_ctor(ConditionCount* count);

ConditionArray* BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_ctor(ConditionArray* conditions)
{
    BSTArrayHeapAllocator_ctor(&conditions->storage);
    BSTArrayBase_ctor(&conditions->count);
    return conditions;
}
}   // namespace ns_BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_ctor

// @f4 0x1404a7940  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSCollisionLayer_136_ctor {
class BGSCollisionLayer;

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
ConcreteFormFactory<BGSCollisionLayer, 136>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(136, this);
}
}   // namespace ns_ConcreteFormFactory_BGSCollisionLayer_136_ctor

// @f4 0x1404a79b0
namespace ns_BSScrapArray_BGSCollisionLayer_dtor {
struct BGSCollisionLayer;  // BGSCollisionLayer
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSCollisionLayer*, BSScrapArrayAllocator>
struct BGSCollisionLayerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSCollisionLayer_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSCollisionLayerPtrArrayScrap::BSScrapArray_BGSCollisionLayer_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSCollisionLayer_dtor

// @f4 0x1404a79e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_dtor

// @f4 0x1404a7a10  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_dtor {
struct BGSCollisionLayer;  // BGSCollisionLayer
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>
struct BGSCollisionLayerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCollisionLayerPtrArray::BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_dtor

// @f4 0x1404a7aa0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSCollisionLayer {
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

void BSTScatterTableKernel_NoOpFunctor_BGSCollisionLayer(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSCollisionLayer(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSCollisionLayer(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSCollisionLayer

// @f4 0x1404a7b90  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSCollisionLayer_136_dtor {
class BGSCollisionLayer;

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
ConcreteFormFactory<BGSCollisionLayer, 136>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(136);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSCollisionLayer_136_dtor

// @f4 0x1404a7c58
namespace ns_BGSCollisionLayer_vector_deleting_dtor {
struct BGSCollisionLayerPrimaryBase {
    virtual ~BGSCollisionLayerPrimaryBase();
    char pad[0x18];
};

struct BGSCollisionLayerSecondaryBase {
    virtual ~BGSCollisionLayerSecondaryBase();
};

class BGSCollisionLayer : public BGSCollisionLayerPrimaryBase, public BGSCollisionLayerSecondaryBase {
public:
    // src: RTTI 0x1404a7c58
    virtual ~BGSCollisionLayer();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<BGSCollisionLayer>();
}   // namespace ns_BGSCollisionLayer_vector_deleting_dtor

// @f4 0x1404a7c70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCollisionLayer {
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

// BSTScatterTableEntry<uint, BGSCollisionLayer*>: one slot of the hash table.
struct UintBGSCollisionLayerEntry {
    uint32_t key;
    void* value;
    UintBGSCollisionLayerEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSCollisionLayerEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSCollisionLayer(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSCollisionLayerEntry* UintBGSCollisionLayerEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSCollisionLayer(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCollisionLayer

// @f4 0x1404a7cc0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSCollisionLayer_136_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSCollisionLayer;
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

ConcreteFormFactory<BGSCollisionLayer, 136>* ConcreteFormFactory_BGSCollisionLayer_136_scalar_deleting_dtor(ConcreteFormFactory<BGSCollisionLayer, 136>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCollisionLayer, 136>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSCollisionLayer_136_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a7d30
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSCollisionLayer {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSCollisionLayer;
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

ConcreteFormFactory<BGSCollisionLayer, 136>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSCollisionLayer(ConcreteFormFactory<BGSCollisionLayer, 136>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCollisionLayer, 136>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSCollisionLayer
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a7da0
namespace ns_BGSCollisionLayer_scalar_deleting_dtor {
struct HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

class BGSCollisionLayer
{
public:
    void BGSCollisionLayer_dtor();
    void* ScalarDeletingDestructor(uint32_t flags);
};

// src: RTTI (slot 0 of the BGSCollisionLayer vtable)
// Runs the destructor, then frees the block when bit 0 of flags is set.
void* BGSCollisionLayer::ScalarDeletingDestructor(uint32_t flags)
{
    BGSCollisionLayer_dtor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSCollisionLayer_scalar_deleting_dtor

// @f4 0x1404a7e00  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_Add {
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
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_Add

// @f4 0x1404a7e60  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x1404a7ec0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_AddUninitialized {
struct BGSCollisionLayer;  // BGSCollisionLayer
class ScrapHeap;

// BSTArray<BGSCollisionLayer*, BSScrapArrayAllocator>
struct BGSCollisionLayerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCollisionLayerPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCollisionLayer*));
}
}   // namespace ns_BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1404a7f00  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_AddUninitialized {
struct BGSCollisionLayer;  // BGSCollisionLayer

// BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>
struct BGSCollisionLayerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCollisionLayerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCollisionLayer*));
}
}   // namespace ns_BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1404a7f40  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCollisionLayer {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<uint, BGSCollisionLayer*>: one slot of the hash table.
struct UintBGSCollisionLayerEntry {
    uint32_t key;
    void* value;
    UintBGSCollisionLayerEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSCollisionLayer*>>
struct UintBGSCollisionLayerEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSCollisionLayer(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSCollisionLayerEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSCollisionLayer(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(UintBGSCollisionLayerEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCollisionLayer

// @f4 0x1404a7f90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_Clear

// @f4 0x1404a7fc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_Clear {
struct BGSCollisionLayer;  // BGSCollisionLayer

// BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>
struct BGSCollisionLayerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCollisionLayerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_Clear

// @f4 0x1404a8020  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSCollisionLayer_136_Create {
class MemoryManager;
class BGSCollisionLayer;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSCollisionLayer* BGSCollisionLayer_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSCollisionLayer, static_cast<ENUM_FORM_ID>(136)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSCollisionLayer* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSCollisionLayer* ConcreteFormFactory<BGSCollisionLayer, static_cast<ENUM_FORM_ID>(136)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x68;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSCollisionLayer_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSCollisionLayer_136_Create

// @f4 0x1404a8070  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSCollisionLayer(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1404a80f0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSCollisionLayer_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSCollisionLayer_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSCollisionLayer_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSCollisionLayer_2

// @f4 0x1404a8150  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSCollisionLayer {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BGSCollisionLayer(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSCollisionLayer

// @f4 0x1404a81e0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSCollisionLayer_136_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSCollisionLayer factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSCollisionLayerFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x88);
}
}   // namespace ns_ConcreteFormFactory_BGSCollisionLayer_136_GetFormID

// @f4 0x1404a81f0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSCollisionLayer_136_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSCollisionLayer_136_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSCollisionLayer_136_GetFormName

// @f4 0x1404a8200  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCollisionLayer {
// BSTScatterTableEntry<uint, BGSCollisionLayer*>: one slot of the hash table.
struct UintBGSCollisionLayerEntry {
    uint32_t key;
    void* value;
    UintBGSCollisionLayerEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSCollisionLayer*: the counts of a hash table.
struct UintBGSCollisionLayerEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSCollisionLayerEntry* BSTScatterTableKernel_GetNewEntry_BGSCollisionLayer(UintBGSCollisionLayerEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSCollisionLayerEntry* UintBGSCollisionLayerEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSCollisionLayer(UintBGSCollisionLayerEntry* apTable)
{
    UintBGSCollisionLayerEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCollisionLayer

// @f4 0x1404a8260  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSCollisionLayer factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSCollisionLayerFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}

// @f4 0x1404a8270  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_GetObjectName

// @f4 0x1404a8280  shared/formcomponents/TESForm.h:234
class CollisionLayerFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_GetObjectType() const;
};

// The factory's registered object type for BGSCollisionLayer.
unsigned int CollisionLayerFormFactory::ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_GetObjectType() const
{
    return 99;
}

// @f4 0x1404a8290  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSCollisionLayer(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1404a82b0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSCollisionLayer_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1404a82d0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSCollisionLayer(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1404a82e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_InitialReserve

// @f4 0x1404a8340  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_BGSCollisionLayer()
{
}

// @f4 0x1404a8350  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSCollisionLayer_QKey(void* self) { return self; }

// @f4 0x1404a8360  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSCollisionLayer(void* self) { return self; }

// @f4 0x1404a8370  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSCollisionLayer[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSCollisionLayer()
{
    return BSTScatterTableKernel_deadbeef_BGSCollisionLayer;
}

// @f4 0x1404a8380  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSCollisionLayer_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSCollisionLayer_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSCollisionLayer_QValue

// @f4 0x1404a8390  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSCollisionLayer {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSCollisionLayer(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSCollisionLayer

// @f4 0x1404a83a0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSCollisionLayer {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSCollisionLayer_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BGSCollisionLayer(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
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
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSCollisionLayer_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSCollisionLayer
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1404a84c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSCollisionLayer_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSCollisionLayer(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSCollisionLayer_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSCollisionLayer(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCollisionLayer_BSTScatterTableHeapAllocator

// @f4 0x1404a8610  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSCollisionLayer_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSCollisionLayer(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSCollisionLayer_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSCollisionLayer_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSCollisionLayer(map);
    }
}

// @f4 0x1404a86a0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BGSCollisionLayer_BSTArrayHeapAllocator_SetSize

// @f4 0x1429cfbd0  shared/tesforms/gameplay/BGSCollisionLayer.cpp:30
namespace ns_init_CollisionLayerMap {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_CollisionLayerMap();

void init_CollisionLayerMap()
{
    atexit_atonexit(atexit_CollisionLayerMap);
}
}   // namespace ns_init_CollisionLayerMap

// @f4 0x1429cfbe0  shared/tesforms/gameplay/BGSCollisionLayer.cpp:28
extern void* sCollisionLayerFactory;
extern void* ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sCollisionLayerFactory();
int atexit_atonexit(void (*apFunc)());

void init_sCollisionLayerFactory()
{
	IFormFactory_RegisterFormFactory(0x88, &sCollisionLayerFactory);
	sCollisionLayerFactory = ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_vftable;
	atexit_atonexit(atexit_sCollisionLayerFactory);
}

// @f4 0x142b6b830
namespace ns_atexit_CollisionLayerMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CollisionLayerMap_at_8;
void BSTScatterTableBase_dtor_BGSCollisionLayer(void *object);

void atexit_CollisionLayerMap() { BSTScatterTableBase_dtor_BGSCollisionLayer(&CollisionLayerMap_at_8); }
}   // namespace ns_atexit_CollisionLayerMap
