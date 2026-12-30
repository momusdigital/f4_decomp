// Functions of shared/tesforms/objects/BGSStaticCollection in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <string.h>
#include <functional>
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include <atomic>
#include "shared/BSTAtomicValue.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BlockPool.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/DispatchView.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/NodeQueue.h"
#include "shared/PointerBlockPool.h"
#include "shared/PointerEntry.h"
#include "shared/PoolBlock.h"
#include "shared/PoolState.h"
#include "shared/QueueNode.h"
#include "shared/RefBase.h"
#include "shared/RefStub.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/ScrapBuffer.h"
#include "shared/TableEntry.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "shared/ArrayCount.h"
#include "Setting.h"
#include "shared/TESModel.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BGSMaterialSwap.h"
#include "types/NiNode.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "enums/BSContainer.h"

// @f4 0x1402fc770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStaticCollection_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSStaticCollection_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSStaticCollection_lambda_3917b636_operator_call

// @f4 0x1402fc7c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStaticCollection_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStaticCollection_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSStaticCollection_lambda_4b841932_operator_call

// @f4 0x1402fc810  shared/tesforms/objects/BGSStaticCollection.cpp:146
namespace ns_BGSStaticCollection_ctor {
uint64_t TESBoundObject_ctor();
uint64_t BGSModelMaterialSwap_ctor(uint64_t);

extern unsigned char BGSStaticCollection_vftable_TESBoundObject[];
extern unsigned char BGSStaticCollection_vftable_BGSModelMaterialSwap[];

uint64_t BGSStaticCollection_ctor(uint64_t self)
{
    TESBoundObject_ctor();
    BGSModelMaterialSwap_ctor(self + 0x68);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSStaticCollection_vftable_TESBoundObject);
    *reinterpret_cast<uint8_t*>(self + 0x1a) = 0x25;
    *reinterpret_cast<uint64_t*>(self + 0x68) = reinterpret_cast<uintptr_t>(BGSStaticCollection_vftable_BGSModelMaterialSwap);
    *reinterpret_cast<uint64_t*>(self + 0xa8) = 0;
    return self;
}
}   // namespace ns_BGSStaticCollection_ctor

// @f4 0x1402fc870  shared/tesforms/objects/BGSStaticCollection.cpp:154
namespace ns_BGSStaticCollection_dtor {
// The static-collection vtable and its BGSModelMaterialSwap sub-vtable.  src: RTTI
extern "C" char BGSStaticCollection_vftable_TESBoundObject[];
extern "C" char BGSStaticCollection_vftable_BGSModelMaterialSwap[];

// The engine's per-thread construction mode.  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS;

// The static collection being constructed.  src: RTTI
struct BGSStaticCollection {
    void* vtable;       // +0x00
    char pad08[0x08];
    uint32_t iFormFlags;     // +0x10
    char pad14[0x54];
    void* vtable68;     // +0x68
};

void BGSStaticCollection_ClearDataMap(BGSStaticCollection* self, int mode);
void TESForm_ClearData(BGSStaticCollection* self);
void BGSModelMaterialSwap_dtor(void* materialSwap);
void TESBoundObject_dtor(BGSStaticCollection* self);

// Saves the thread construction mode and restores it when released.  src: reasoned name
struct ModeGuard {
    uint32_t saved;

    explicit ModeGuard(uint32_t mode)
    {
        saved = etMemContextS;
        etMemContextS = mode;
    }

    void Release()
    {
        etMemContextS = saved;
    }
};

// Builds the collection's bases and resets the thread construction mode.  src: reasoned name
void BGSStaticCollection_dtor(BGSStaticCollection* self)
{
    self->vtable = BGSStaticCollection_vftable_TESBoundObject;
    self->vtable68 = BGSStaticCollection_vftable_BGSModelMaterialSwap;

    ModeGuard guard(0x62);

    bool alreadyBuilt = ((self->iFormFlags >> 14) & 1) != 0;
    if (!alreadyBuilt)
        BGSStaticCollection_ClearDataMap(self, 0);

    TESForm_ClearData(self);

    guard.Release();

    BGSModelMaterialSwap_dtor((char*)self + 0x68);
    TESBoundObject_dtor(self);
}
}   // namespace ns_BGSStaticCollection_dtor

// @f4 0x1402fc910  shared/tesforms/objects/BGSStaticCollection.cpp:161
namespace ns_BGSStaticCollection_ClearData {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BGSStaticCollection
{
    char pad00[0x10];
    uint32_t iFormFlags;         // 0x10

    bool IsLoaded() const { return (iFormFlags >> 14) & 1; }
};

void BGSStaticCollection_ClearDataMap(BGSStaticCollection* form, uint32_t arg) throw();
void TESForm_ClearData(BGSStaticCollection* form) throw();

void BGSStaticCollection_ClearData(BGSStaticCollection* form)
{
    ScopedMemoryContext scope(0x62);
    if (!form->IsLoaded())
        BGSStaticCollection_ClearDataMap(form, 0);
    TESForm_ClearData(form);
}
}   // namespace ns_BGSStaticCollection_ClearData

// @f4 0x1402fc980  shared/tesforms/objects/BGSStaticCollection.cpp:177
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BGSStaticCollection_Load {
#define NIPOINT3COPY_SPECIAL_MEMBERS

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
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_MODD = 0x44444F4D,
    CHUNK_MOSD = 0x44534F4D,
    CHUNK_MODC = 0x43444F4D,
    CHUNK_MODS = 0x53444F4D,
    CHUNK_PRPS = 0x53505250,
    CHUNK_FTYP = 0x50595446,
    CHUNK_ONAM = 0x4D414E4F,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);    // reads a versioned struct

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
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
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

class BGSMaterialSwap;

class TESModel
{
public:
    virtual ~TESModel();
    void LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
    BGSMaterialSwap* m_materialSwap;    // 30 MODS
    float m_colorRemappingIndex;        // 38 MODC
};


class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void fn05();
    virtual void fn06();
    virtual void GetFullNameLength();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

// src: symbol map (BGSLocalizedString)
struct BGSLocalizedString
{
    void BGSLocalizedString_ctor();                       // constructor
    void LoadChunk(TESFile& file);          // LoadChunk
    void BSFixedStringCS_dtor();                       // destructor (BSFixedStringCS)

    const char* m_data;
};

// src: symbol map (TESFullName::SetSparseFullName)
void TESFullName_SetSparseFullName(TESForm* form, const BGSLocalizedString& name);

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

// src: symbol map (BGSPropertySheet::Load)
void* AllocateDefaultAlignedBytes(size_t size);

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

extern const NiPoint3 NiPoint3_ZERO;    // NiPoint3::ZERO

// src: symbol map (BSSimpleList<T>)
template <class T>
class BSSimpleList
{
public:
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void* memory);

    BSSimpleList() : m_next(0) {}
    void Init() { ::new (this) BSSimpleList; }

    void AddHead(const T& item, BSSimpleList* (*allocator)(T, void*), void* userData);

    T m_item;
    BSSimpleList* m_next;
};

class BGSStaticCollection : public TESBoundObject, public TESModel
{
public:
    // src: symbol map (BGSStaticCollection::REF_COL_DATA)
    struct REF_COL_DATA
    {
        REF_COL_DATA() : m_location(NiPoint3_ZERO), m_angle(NiPoint3_ZERO), m_scale(-1.0f) {}

        NiPoint3 m_location;    // 00
        NiPoint3 m_angle;       // 0c
        float m_scale;          // 18
    };

    typedef BSSimpleList<REF_COL_DATA> DataList;

    // src: symbol map (BSTScatterTable<TESBoundObject*, BSSimpleList<REF_COL_DATA>*>)
    struct DataTable
    {
        bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection(void* entries, uint32_t hash, TESBoundObject* const& key, DataList* const& value,
                           NoOpPreviousValueFunctor& functor);    // SetAt
        void BSTScatterTableBase_Rehash_BGSStaticCollection();                                     // Rehash

        static uint32_t CalcHash(TESBoundObject* key)
        {
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, (uint64_t)key, 0);
            return hash;
        }

        __forceinline void Insert(TESBoundObject* const& key, DataList* const& value, NoOpPreviousValueFunctor& functor)
        {
            const uint32_t hash = CalcHash(key);
            while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection(m_entries, hash, key, value, functor))
                BSTScatterTableBase_Rehash_BGSStaticCollection();
        }

        uint32_t pad00;         // 00
        uint32_t m_capacity;    // 04
        uint32_t m_free;        // 08
        uint32_t m_good;        // 0c
        const void* m_sentinel; // 10
        uint8_t pad18[0x20 - 0x18];
        void* m_entries;        // 20
    };

    // src: symbol map (BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*>)
    struct DataMap
    {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* memory);

        DataMap()
        {
            m_table.m_capacity = 0;
            m_table.m_free = 0;
            m_table.m_good = 0;
            m_table.m_sentinel = &BSTScatterTableKernel_deadbeef_BGSStaticCollection;
            m_table.m_entries = 0;
        }

        uint8_t pad00[0x08];
        DataTable m_table;      // 08
    };

    static const uint32_t BSTScatterTableKernel_deadbeef_BGSStaticCollection;    // the empty-entry sentinel

    virtual bool Load(TESFile* file);

    DataMap* m_dataMap;     // a8
};

// src: symbol map (BGSStaticCollection::Load)
bool BGSStaticCollection::Load(TESFile* apFile)
{
    FormTypeScope outer(0x62);
    uint32_t iloadingID = 0;
    union {
        uint32_t uiid;
        NoOpPreviousValueFunctor previous;
    } temp;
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
        case CHUNK_FULL: {
            BGSLocalizedString name;
            name.BGSLocalizedString_ctor();
            name.LoadChunk(*apFile);
            TESFullName_SetSparseFullName(this, name);
            name.BSFixedStringCS_dtor();
            break;
        }
        case CHUNK_MODL:
        case CHUNK_MODT:
        case CHUNK_MODD:
        case CHUNK_MOSD:
            static_cast<TESModel*>(this)->LoadModelChunk(apFile);
            break;
        case CHUNK_MODC: {
            float fval = 0.0f;
            apFile->GetChunkData(&fval, sizeof(fval));
            static_cast<TESModel*>(this)->m_colorRemappingIndex = fval;
            break;
        }
        case CHUNK_MODS: {
            temp.uiid = 0;
            if (apFile->m_chunkSize) apFile->GetChunkData(&temp.uiid, sizeof(temp.uiid));
            else apFile->GetChunkData(&temp.uiid, sizeof(temp.uiid));
            {
            TESModel* pModel = this;
            pModel->m_materialSwap = (apFile->m_chunkSize) ? (BGSMaterialSwap*)(uintptr_t)temp.uiid : (BGSMaterialSwap*)(uintptr_t)temp.uiid;
            }
            break;
        }
        case CHUNK_ONAM:
            iloadingID = 0;
            apFile->GetChunkData(&iloadingID, sizeof(iloadingID));
            break;
        case CHUNK_DATA:
            if (iloadingID) {
                const uint32_t count = apFile->m_chunkSize / sizeof(REF_COL_DATA);
                if (count) {
                    ScrapBuffer buffer;
                    buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_chunkSize, 8);
                    REF_COL_DATA* data = (REF_COL_DATA*)buffer.m_data;
                    apFile->GetChunkData(data, count * sizeof(REF_COL_DATA));
                    DataList* list = (DataList*)DataList::operator new(sizeof(DataList));
                    DataList* plist;
                    if (list) { plist = list; ::new (list) DataList; } else { list = 0; plist = 0; }
                    for (uint32_t i = 0; i < count; ++i)
                        list->AddHead(data[i], 0, 0);
                    if (!m_dataMap)
                        m_dataMap = new DataMap;
                    TESBoundObject* baseObject = (TESBoundObject*)(uintptr_t)iloadingID;
                    m_dataMap->m_table.Insert(baseObject, plist, temp.previous);
                    buffer.MemoryManager_AutoScrapBuffer_dtor();
                }
                iloadingID = 0;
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
}   // namespace ns_BGSStaticCollection_Load
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1402fd430  shared/tesforms/objects/BGSStaticCollection.cpp:830
namespace ns_BGSStaticCollection_ClearDataMap {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AnimGraph;
void BSTScatterTableBase_KillTable_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2(AnimGraph* graph, void* result, bool flag);
void BSTScatterTableBase_dtor_BGSStaticCollection(AnimGraph* graph);

struct AnimHolder {
    uint64_t unk00;
    uint8_t graph[8];
};

struct BGSStaticCollection {
    void BGSStaticCollection_ClearDataMap();

    uint8_t unk00[0xa8];
    AnimHolder* holder;
};

// Shuts down and frees the animation holder.
void BGSStaticCollection::BGSStaticCollection_ClearDataMap() {
    if (holder) {
        uint8_t result[8];
        BSTScatterTableBase_KillTable_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2(reinterpret_cast<AnimGraph*>(holder->graph), result, true);
        AnimHolder* old = holder;
        if (old) {
            BSTScatterTableBase_dtor_BGSStaticCollection(reinterpret_cast<AnimGraph*>(old->graph));
            GetMemoryManager()->Deallocate(old, false);
        }
        holder = 0;
    }
}
}   // namespace ns_BGSStaticCollection_ClearDataMap

// @f4 0x1402fd4c0  shared/tesforms/objects/BGSStaticCollection.cpp:861
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BGSStaticCollection_AddRefToDataMap {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A(const __m128& kV) { *this = kV; }
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const NiPoint3A& operator=(const NiPoint3A& pt) { *this = pt; return *this; }
    const NiPoint3A& operator=(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; return *this; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    NiPoint3A operator-(NiPoint3A pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
    unsigned char pad_000c[0x4];
};
class TESBoundObject;
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESObjectREFR
{
public:
    uint8_t headerState[0xb8];
    TESObjectCELL* pParentCell;
    struct OBJ_REFR
    {
        NiPoint3A Angle;
        NiPoint3A Location;
        TESBoundObject* pObjectReference;
    } data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
};

class TESBoundObject;

namespace BSCRC32
{
	void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiFlags);
}

extern const uint64_t BSTScatterTableKernel_deadbeef_BGSStaticCollection; // src: sentinel used by scatter-table chains

template <class TKeyType>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class TKeyType, class TValueType, class TStorageType>
struct BSTScatterTableEntry
{
	TKeyType key;
	TValueType value;
	BSTScatterTableEntry<TKeyType, TValueType, TStorageType>* next;
};


template <class TKeyType, class TValueType, class TStorageType, class THashPolicyType, class TAllocatorType, unsigned int TParam>
struct BSTScatterTableTraits
{
	typedef TKeyType KeyType;
	typedef TValueType ValueType;
	typedef BSTScatterTableEntry<TKeyType, TValueType, TStorageType> EntryType;
};

template <class TMapKeyType, class TMapValueType, template <class, class> class TMapTableType>
class BSTHashMap;

template <class TTraitsType>
class BSTScatterTableBase
{
	template <class TMapKeyType, class TMapValueType, template <class, class> class TMapTableType>
	friend class BSTHashMap;

public:
	typedef typename TTraitsType::EntryType EntryType;

	BSTScatterTableBase()
	{
		uiTableSize = 0;
		uiFreeCount = 0;
		uiFreeIndex = 0;
		pEmptyEntry = &BSTScatterTableKernel_deadbeef_BGSStaticCollection;
		pEntries = 0;
	}

private:
	void Rehash();

public:
	unsigned int allocatorState;
	unsigned int uiTableSize;
	unsigned int uiFreeCount;
	unsigned int uiFreeIndex;
	const void* pEmptyEntry;
	uint64_t allocatorStorage;
	EntryType* pEntries;
};

template <class TTraitsType>
class BSTScatterTableKernel : public BSTScatterTableBase<TTraitsType>
{
public:
	typedef TTraitsType TraitsType;

	struct NoOpPreviousValueFunctor
	{
		void operator()(const typename TTraitsType::ValueType&) const {}
	};

	template <class TFunctorType>
	bool SetAt(typename TTraitsType::EntryType* apEntries, unsigned int aiHash, const typename TTraitsType::KeyType& arKey, const typename TTraitsType::ValueType& arValue, TFunctorType& arFunctor);
	bool TrySetAt(unsigned int aiHash, const typename TTraitsType::KeyType& arKey, const typename TTraitsType::ValueType& arValue, NoOpPreviousValueFunctor& arFunctor)
	{
		return SetAt(this->pEntries, aiHash, arKey, arValue, arFunctor);
	}
};

template <class TTraitsType>
template <class TFunctorType>
bool BSTScatterTableKernel<TTraitsType>::SetAt(typename TTraitsType::EntryType* apEntries, unsigned int aiHash, const typename TTraitsType::KeyType& arKey, const typename TTraitsType::ValueType& arValue, TFunctorType& arFunctor)
{
    typedef typename TTraitsType::EntryType EntryType;
    if (!apEntries || !this->uiTableSize)
        return false;
    EntryType* pIdeal = &apEntries[aiHash & (this->uiTableSize - 1)];
    if (!pIdeal->next)
    {
        pIdeal->key = arKey;
        pIdeal->value = arValue;
        pIdeal->next = reinterpret_cast<EntryType*>(const_cast<void*>(this->pEmptyEntry));
        --this->uiFreeCount;
        return true;
    }
    EntryType* pCur = pIdeal;
    while (pCur && pCur != this->pEmptyEntry)
    {
        if (pCur->key == arKey)
        {
            arFunctor(pCur->value);
            pCur->value = arValue;
            return true;
        }
        pCur = pCur->next;
    }
    if (!this->uiFreeCount)
        return false;
    EntryType* pFree = 0;
    unsigned int uiScan = this->uiFreeIndex;
    const unsigned int uiMask = this->uiTableSize - 1;
    for (unsigned int i = 0; i < this->uiTableSize; ++i)
    {
        if (!apEntries[uiScan].next)
        {
            pFree = &apEntries[uiScan];
            this->uiFreeIndex = uiScan;
            break;
        }
        uiScan = (uiScan + 1) & uiMask;
    }
    if (!pFree)
        return false;
    unsigned int uiIdealHash = 0;
    BSCRC32::GenerateCRC(uiIdealHash, reinterpret_cast<unsigned __int64>(pIdeal->key), 0);
    EntryType* pIdealHome = &apEntries[uiIdealHash & uiMask];
    if (pIdealHome == pIdeal)
    {
        pFree->key = arKey;
        pFree->value = arValue;
        pFree->next = pIdeal->next;
        pIdeal->next = pFree;
        --this->uiFreeCount;
        return true;
    }
    EntryType* pPrev = pIdealHome;
    while (pPrev && pPrev != this->pEmptyEntry && pPrev->next != pIdeal)
        pPrev = pPrev->next;
    if (!pPrev || pPrev == this->pEmptyEntry)
        return false;
    typename TTraitsType::KeyType dispKey = pIdeal->key;
    typename TTraitsType::ValueType dispVal = pIdeal->value;
    pPrev->next = pIdeal->next;
    pIdeal->key = arKey;
    pIdeal->value = arValue;
    pIdeal->next = reinterpret_cast<EntryType*>(const_cast<void*>(this->pEmptyEntry));
    return SetAt(apEntries, uiIdealHash, dispKey, dispVal, arFunctor);
}

class BGSStaticCollection;

template <class TKeyType, class TValueType>
struct BSTDefaultScatterTable : public BSTScatterTableKernel<BSTScatterTableTraits<TKeyType, TValueType, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TKeyType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TKeyType, TValueType, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class TKeyType, class TValueType, template <class, class> class TTableType>
class BSTHashMap
{
public:
	typedef BSTScatterTableEntry<TKeyType, TValueType, BSTScatterTableDefaultKVStorage> EntryType;
	typedef BSTScatterTableKernel<BSTScatterTableTraits<TKeyType, TValueType, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TKeyType>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TKeyType, TValueType, BSTScatterTableDefaultKVStorage> >, 8> > KernelType;

	static void* operator new(size_t uiSize)
	{
		return MemoryManager::Instance().Allocate(uiSize, 0, false);
	}

	bool Get(TKeyType apKey, TValueType& arValue) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);

		EntryType* pEntry = 0;
		EntryType* pCurrent = 0;
		if (scatterTable.pEntries)
			pCurrent = &scatterTable.pEntries[uiHash & (scatterTable.uiTableSize - 1)];
		if (pCurrent && pCurrent->next)
		{
				do
				{
					if (pCurrent->key == apKey)
					{
						pEntry = pCurrent;
						break;
					}
					pCurrent = pCurrent->next;
				} while (pCurrent && pCurrent != scatterTable.pEmptyEntry);
		}

		const bool bFound = pEntry != 0;
		if (bFound)
			arValue = pEntry->value;
		return bFound;
	}

	bool SetAt(TKeyType apKey, const TValueType& arValue)
	{
		KernelType* table = &scatterTable;
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);

		const unsigned int hash = uiHash;
		typename KernelType::NoOpPreviousValueFunctor functor;
		while (!table->TrySetAt(hash, apKey, arValue, functor))
			table->Rehash();
		return true;
	}

private:
	uint64_t allocatorState;
	TTableType<TKeyType, TValueType> scatterTable;
};

// src: PC_PDB_2019 base layout and bound-object component names
class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
    struct Bounds
    {
        int16_t minX, minY, minZ;
        int16_t maxX, maxY, maxZ;
    };

    struct ObjectTemplateItems
    {
        void* items;
        void* properties;
        unsigned int itemCount;
    };

    struct PreviewTransform
    {
        void* component;
        void* transform;
    };

    struct SoundTagComponent
    {
        void* component;
        void* tags;
    };

    Bounds boundData;
    ObjectTemplateItems objectTemplate;
    PreviewTransform previewTransform;
    SoundTagComponent soundTagComponent;
};

// src: PC_PDB_2019 base layout and model component names
class TESModel : public BaseFormComponent
{
    BSFixedString model;
    void* textureIDs;
    void* materialIDs;
    void* addonIDs;
    unsigned int modelFlags;
};


class BGSModelMaterialSwap : public TESModel
{
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};

static_assert(sizeof(TESBoundObject) == 0x68, "Bound object layout");
static_assert(sizeof(BGSModelMaterialSwap) == 0x40, "Model material swap layout");

class BGSStaticCollection : public TESBoundObject, public BGSModelMaterialSwap
{
public:
	struct REF_COL_DATA
	{
		REF_COL_DATA()
		{
			Location = NiPoint3::ZERO;
			Angle = NiPoint3::ZERO;
			fScale = -1.0f;
		}
		REF_COL_DATA(const NiPoint3& loc, const NiPoint3& ang, float scale)
			: Location(loc), Angle(ang), fScale(scale) {}

		NiPoint3 Location;
		NiPoint3 Angle;
		float fScale;
	};

	typedef BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*, BSTDefaultScatterTable> DataMapType;

	void AddRefToDataMap(TESObjectREFR* apRef, const NiPoint3& aPivot);

	DataMapType* pDataMap;
};

// src: PC_PDB_2019 0x140303dc0
typedef BSSimpleList<BGSStaticCollection::REF_COL_DATA> RefList;
void BSSimpleList_BGSStaticCollection_REF_COL_DATA_AddHead(RefList* list, const BGSStaticCollection::REF_COL_DATA& item,
                  RefList* (*allocate)(BGSStaticCollection::REF_COL_DATA, void*), void* context);

// src: PC_PDB_2019 0x1402fd4c0
void BGSStaticCollection::AddRefToDataMap(TESObjectREFR* apRef, const NiPoint3& aPivot)
{
	if (!apRef)
		return;

	if (!pDataMap)
		pDataMap = new DataMapType();

	BSSimpleList<REF_COL_DATA>* plist;
	if (!pDataMap->Get(apRef->data.pObjectReference, plist) || !plist)
	{
		RefList* storage = static_cast<RefList*>(MemoryManager::Instance().Allocate(sizeof(RefList), 0, false));
		if (storage)
		{
			plist = storage;
			new (storage) RefList;
			plist->m_pkNext = 0;
		}
		else
			plist = 0;

		pDataMap->SetAt(apRef->data.pObjectReference, plist);
	}

	BSSimpleList_BGSStaticCollection_REF_COL_DATA_AddHead(plist, REF_COL_DATA(apRef->data.Location - aPivot, apRef->data.Angle, static_cast<float>(apRef->usRefScale) * 0.01f), 0, 0);
}
}   // namespace ns_BGSStaticCollection_AddRefToDataMap
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1402fd7c0  shared/tesforms/objects/BGSStaticCollection.cpp:892
namespace ns_BGSStaticCollection_RemoveObjectFromDataMap {
class MemoryManager;
extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class TESBoundObject;
class BGSStaticCollection {
public:
  struct REF_COL_DATA {
    float location[3], angle[3];
    float scale;
  };
  typedef BSSimpleList<REF_COL_DATA> RefList;
  struct DataMap;
  char boundObjectState[0x68];
  char modelMaterialSwapState[0x40];
  DataMap *pDataMap;
  void RemoveObjectFromDataMap(TESBoundObject *apObject);
};
typedef BGSStaticCollection::RefList RefList;
extern void BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(RefList *self) throw();

static __forceinline void DeleteList(RefList *p) throw() {
  BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(p);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
}

struct BGSStaticCollection::DataMap {
  struct Entry {
    TESBoundObject *key;
    RefList *value;
    Entry *next;
  };
  void *mapState;
  unsigned int traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned int Hash(TESBoundObject *const &key) {
    unsigned int hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key, 0);
    return hash;
  }
  __forceinline bool find(TESBoundObject *const &key, Entry *&found) const {
    unsigned int hash = Hash(key);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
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
    return found != 0;
  }
  __forceinline bool GetAt(TESBoundObject *const &key, RefList *&value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline bool RemoveAt(TESBoundObject *const &key) {
    unsigned int hash = Hash(key);
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == sentinel) {
              if (prev)
                prev->next = sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++freeCount;
            return true;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != sentinel);
      }
    }
    return false;
  }
};

// src: PC_PDB_2019 0x1402fd7c0
void BGSStaticCollection::RemoveObjectFromDataMap(TESBoundObject *apObject) {
  if (apObject) {
    RefList *plist;
    if (pDataMap->GetAt(apObject, plist) && plist) {
      DeleteList(plist);
      pDataMap->RemoveAt(apObject);
    }
  }
}
}   // namespace ns_BGSStaticCollection_RemoveObjectFromDataMap

// @f4 0x1402fd960  shared/tesforms/objects/BGSStaticCollection.cpp:906
namespace ns_BGSStaticCollection_ForEach {
struct EntryKey;
struct ObjectEntry;
struct EntryTable
{
    uint32_t liveCount;
    uint32_t capacity;
    void* allocator;
    void* freeEntry;
    void* endOfChain;
    ObjectEntry* entries;
};

struct EntryRegistry
{
    uint64_t generation;
    EntryTable entries;
};

struct BGSStaticCollection
{
    EntryRegistry* Registry() const
    {
        const size_t registryOffset = 0xa8;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<EntryRegistry* const*>(storage + registryOffset);
    }
};

typedef std::function<void(EntryKey*, ObjectEntry*)> EntryVisitor;
void BSTScatterTableBase_ForEachImpl_lambda_49257cc9(EntryTable* entries, EntryVisitor** visitor);

// Visits the registered entries and destroys the consumed callback.
void BGSStaticCollection_ForEach(BGSStaticCollection* owner, EntryVisitor* aFunc)
{
    if (EntryRegistry* registry = owner->Registry())
    {
        EntryVisitor* callback = aFunc;
        BSTScatterTableBase_ForEachImpl_lambda_49257cc9(&registry->entries, &callback);
    }
    aFunc->~EntryVisitor();
}
}   // namespace ns_BGSStaticCollection_ForEach

// @f4 0x1402fdee0  shared/tesforms/objects/BGSStaticCollection.cpp:327
namespace ns_BGSStaticCollection_GenerateNIFID {
typedef __int64 (*Callback)(__int64);
extern unsigned char str_Meshes_UCNL_s[];
void BSsprintf_char_uint64(__int64, int, __int64, __int64);
__int64 BSResource_ID_ctor_char_BSResourceID(__int64, __int64);
void BSModelDB_NameContext_ctor(__int64, __int64);
void BSModelDB_NameContext_dtor(__int64);

void BGSStaticCollection_GenerateNIFID(__int64 obj, __int64 arOutID, bool abMerged)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        __int64 item26;
        __int64 item27;
        __int64 item28;
        __int64 item29;
        __int64 item30;
        __int64 item31;
        __int64 item32;
        __int64 item33;
        __int64 item34;
        __int64 item35;
        __int64 item36;
    } locals;
    __int64 ptr2;
    __int64 value2;
    __int64 ptr = *(__int64*)(obj + 0x68);
    __int64 value = obj + 104;
    if (abMerged != 0) {
        BSModelDB_NameContext_ctor((__int64)&locals.third, ((Callback)*(__int64*)(ptr + 0x38))(value));
        ptr2 = BSResource_ID_ctor_char_BSResourceID((__int64)&locals, (__int64)locals.item36);
        *(int*)(arOutID + 8) = (unsigned int)*(int*)(ptr2 + 8);
        value2 = ((__int64)(unsigned int)*(int*)(ptr2 + 4) << 32) | (unsigned int)*(int*)ptr2;
        *(int*)arOutID = (unsigned int)value2;
        *(int*)(arOutID + 4) = (unsigned int)(__int64)((unsigned __int64)value2 >> 32);
        BSModelDB_NameContext_dtor((__int64)&locals.third);
        return;
    }
    BSsprintf_char_uint64((__int64)&locals.third, 260, (__int64)str_Meshes_UCNL_s, ((Callback)*(__int64*)(ptr + 0x38))(value));
    __int64 ptr3 = BSResource_ID_ctor_char_BSResourceID((__int64)&locals, (__int64)&locals.third);
    *(int*)(arOutID + 8) = (unsigned int)*(int*)(ptr3 + 8);
    __int64 value3 = ((__int64)(unsigned int)*(int*)(ptr3 + 4) << 32) | (unsigned int)*(int*)ptr3;
    *(int*)arOutID = (unsigned int)value3;
    *(int*)(arOutID + 4) = (unsigned int)(__int64)((unsigned __int64)value3 >> 32);
}
}   // namespace ns_BGSStaticCollection_GenerateNIFID

// @f4 0x1402fe850  shared/tesforms/objects/BGSStaticCollection.cpp:314
namespace ns_BGSStaticCollection_BuildCreatedNIFName {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int32_t fileType) throw();
};

class BGSStaticCollection : public TESForm
{
public:
    void BuildCreatedNIFName(char* apFilename, unsigned int aiMaxSize);

    uint8_t pad08[0x14];
    uint32_t formId;
};

extern "C" bool TESFile_GetSmallFile(TESFile* file) throw();
extern "C" int BSsprintf_char_uint64(char* dst, size_t maxSize, const char* format, ...);

extern char str_NONE[];
extern char str_SCOL_s_CM_08X_NIF[];

// src: PC_PDB_2019 0x1402fe850
void BGSStaticCollection::BuildCreatedNIFName(char* apFilename, unsigned int aiMaxSize)
{
    TESFile* file = GetFile(0);
    const char* fileName;
    unsigned int mask;
    if (file) {
        fileName = (const char*)file + 0x70;
        if (TESFile_GetSmallFile(file)) {
            mask = 0xfff;
            goto format;
        }
    }
    else {
        fileName = &str_NONE[0];
    }
    mask = 0xffffff;
format:
    BSsprintf_char_uint64(apFilename, aiMaxSize, &str_SCOL_s_CM_08X_NIF[0], fileName, formId & mask);
}
}   // namespace ns_BGSStaticCollection_BuildCreatedNIFName

// @f4 0x1402fe8f0  shared/tesforms/objects/BGSStaticCollection.cpp:278
namespace ns_BGSStaticCollection_lambda_ecc785d9_operator_call {
// Files one loaded static-collection entry list under its resolved base object;
// lists whose base object no longer exists are destroyed and freed.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uintptr_t>(kKey), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    template <class> friend class BSTScatterTableKernel;

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Out-of-line template body so same-TU IPA matches the game's BSTHashMap.h header.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex) const;
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESBoundObject : public TESForm
{
};

class BGSStaticCollection : public TESBoundObject
{
public:
    struct REF_COL_DATA
    {
        char cPad00[0x1c];
    };

    char cPad008[0xa0];
    BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*>* pDataMap;    // 0xa8
};

class RefColDataList : public BSSimpleList<BGSStaticCollection::REF_COL_DATA>
{
public:
    void BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor();   // ~BSSimpleList<BGSStaticCollection::REF_COL_DATA>
};

// src: reasoned (BGSStaticCollection::InitItem ForEach functor for loaded REF_COL_DATA lists)
struct LoadRefColDataFunctor
{
    BSContainer::ForEachResult operator()(TESBoundObject* apObjectKey, BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList);

    BGSStaticCollection* pCollection;
};

BSContainer::ForEachResult LoadRefColDataFunctor::operator()(TESBoundObject* apObjectKey, BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList)
{
    unsigned int uiFormID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apObjectKey));
    TESForm::AddCompileIndex(uiFormID, pCollection->GetFile(-1));
    TESBoundObject* pObject = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(uiFormID));
    if (pObject)
    {
        pCollection->pDataMap->SetAt(pObject, apList);
    }
    else if (apList)
    {
        static_cast<RefColDataList*>(apList)->BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor();
        MemoryManager::Instance().Deallocate(apList, false);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSStaticCollection_lambda_ecc785d9_operator_call

// @f4 0x1402fea50  shared/tesforms/objects/BGSStaticCollection.cpp:358
namespace ns_BGSStaticCollection_lambda_fc72efbd_operator_call {
// A reference-counted object: the count at +0x08, the release slot at +0x08.
// src: reasoned name
class BSFadeNode {
public:
    virtual void slot0();      // +0x00
    virtual void DeleteThis(); // +0x08
    long m_uiRefCount;          // +0x08
};

// A raw pointer slot.  src: reasoned name
struct NiPointer {
    BSFadeNode* m_pObject;   // +0x00
};

// The lookup source: the table at +0x00 and two bytes at +0x08/+0x09.
// src: reasoned name
struct LookupSource {
    void* m_pTable0;    // +0x00
    uint8_t m_uc8;      // +0x08
    uint8_t m_uc9;      // +0x09
};

// Looks the object up.  src: traced callee
extern "C" BSFadeNode* BGSStaticCollection_Build3D(void* pTable, uint8_t uc9, uint8_t uc8);

// Stores the looked-up object into the slot, keeping the reference counts.
// src: reasoned name
void BGSStaticCollection_lambda_fc72efbd_operator_call(LookupSource* self, NiPointer* arDest)
{
    BSFadeNode* pNew = BGSStaticCollection_Build3D(self->m_pTable0, self->m_uc9, self->m_uc8);

    BSFadeNode* pOld = arDest->m_pObject;
    if (pOld != pNew)
    {
        if (pNew != NULL)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        arDest->m_pObject = pNew;

        if (pOld != NULL &&
            _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            pOld->DeleteThis();
    }
}
}   // namespace ns_BGSStaticCollection_lambda_fc72efbd_operator_call

// @f4 0x1402fead0  shared/tesforms/objects/BGSStaticCollection.cpp:501
namespace ns_BGSStaticCollection_lambda_6d69de54_operator_call {
struct ModelCache;
struct ModelCacheOwner;

class TESFileArray;
class TESBoundObject
{
public:
    virtual ~TESBoundObject();

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint64_t reserved20[9];
};


// Bound object of form type 0x24, which keeps its model right after the bound-object data.
class ModelledObject : public TESBoundObject
{
public:
    TESModel model;
};

ModelCache** BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow(ModelCacheOwner* owner);
void TESModelDB_TESQueuedHandles_AddRequest(ModelCache* cache, TESModel* model, void* request);

// Visitor that queues the model of every visited object.
struct ModelVisitor
{
    ModelCacheOwner* owner;
    void* request;

    uint32_t BGSStaticCollection_lambda_6d69de54_operator_call(TESBoundObject* object);
};

// Returns 1 so that the visit continues.
uint32_t ModelVisitor::BGSStaticCollection_lambda_6d69de54_operator_call(TESBoundObject* apObj)
{
    TESModel* model;
    if (apObj->formType == 0x24)
    {
        model = &static_cast<ModelledObject*>(apObj)->model;
    }
    else
    {
        model = dynamic_cast<TESModel*>(apObj);
    }
    if (model)
    {
        TESModelDB_TESQueuedHandles_AddRequest(*BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow(owner), model, request);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSStaticCollection_lambda_6d69de54_operator_call

// @f4 0x1402ffcc0  shared/tesforms/objects/BGSStaticCollection.cpp:705
namespace ns_BGSStaticCollection_lambda_cbeb122f_operator_call {
// src: PC_PDB_2019 0x1402ffcc0 (declaration types; members are read and written at byte offsets)

extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);
void bhkNPCollisionObject_GetCollisionFilterInfo(uint64_t, uint8_t*);

uint32_t BGSStaticCollection_lambda_cbeb122f_operator_call(uint64_t self, uint64_t apCol)
{
    uint64_t l18[2];
    uint32_t colInfo;
    uint64_t t0;
    uint32_t t1;
    uint32_t addUninitialized;
    if ((apCol != (uint64_t)0)) {
        bhkNPCollisionObject_GetCollisionFilterInfo(apCol, (uint8_t*)&colInfo);
        if (((colInfo & 0x7f) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self)))) {
            t0 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x8);
            t1 = *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
            *(uint64_t*)(l18) = (uint64_t)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            *(uint64_t*)((uint8_t*)l18 + 0x8) = t0;
            addUninitialized = BSTArrayBase_AddUninitialized((uint8_t*)(t0 + (uint64_t)0x10), ((uint8_t*)l18), t1, 8);
            if ((addUninitialized != 0xffffffffu)) {
                if (((*(uint64_t*)((uint8_t*)(uint8_t*)t0) + ((uint64_t)addUninitialized * (uint64_t)8)) != (uint64_t)0)) {
                    *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t0) + ((uint64_t)addUninitialized * (uint64_t)8))) = apCol;
                    return BSContainer::Continue;
                } else {
                    return BSContainer::Continue;
                }
            } else {
                return BSContainer::Continue;
            }
        } else {
            return BSContainer::Continue;
        }
    } else {
        return BSContainer::Continue;
    }
}
}   // namespace ns_BGSStaticCollection_lambda_cbeb122f_operator_call

// @f4 0x140300120  shared/tesforms/objects/BGSStaticCollection.cpp:909
struct VisitContext;

struct ListNode
{
    void* value;
    ListNode* previous;
    uint32_t flags;
    void* owner;
    ListNode* next;
};

struct ListVisitor
{
    const std::function<void(VisitContext*, ListNode&) >* callback;
};

uint32_t BGSStaticCollection_lambda_49257cc9_operator_call(const ListVisitor* visitor, VisitContext* context, ListNode* node)
{
    while (node)
    {
        (*visitor->callback)(context, *node);
        node = node->next;
    }
    return 1;
}

// @f4 0x1403001a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStaticCollection_lambda_8d373547_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSStaticCollection_lambda_8d373547_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSStaticCollection_lambda_8d373547_operator_call

// @f4 0x140300220  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStaticCollection_lambda_49af9ff8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSStaticCollection_lambda_49af9ff8_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSStaticCollection_lambda_49af9ff8_operator_call

// @f4 0x1403002e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStaticCollection_lambda_719add22_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStaticCollection_lambda_719add22_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSStaticCollection_lambda_719add22_operator_call

// @f4 0x140300330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStaticCollection_lambda_719add22_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStaticCollection_lambda_719add22_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSStaticCollection_lambda_719add22_helper_func_cdecl

// @f4 0x1403003b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStaticCollection_lambda_339158d6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSStaticCollection_lambda_339158d6_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStaticCollection_lambda_339158d6_operator_call

// @f4 0x1403003d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStaticCollection_lambda_339158d6_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSStaticCollection_lambda_339158d6_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStaticCollection_lambda_339158d6_helper_func_cdecl

// @f4 0x140300400  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BGSStaticCollection_lambda_9ad1a97a_operator_call {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* BGSStaticCollection_lambda_9ad1a97a_operator_call()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BGSStaticCollection_lambda_9ad1a97a_operator_call

// @f4 0x140300460  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BGSStaticCollection_lambda_9ad1a97a_helper_func_cdecl {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* BGSStaticCollection_lambda_9ad1a97a_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BGSStaticCollection_lambda_9ad1a97a_helper_func_cdecl

// @f4 0x1403004d0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_55e06a7d {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
namespace BSModelDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry BSResource_REntryCache_deadbeef_NiNode;
ResourceEntry **BSResource_REntryCache_Search_NiNode(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_NiNode(Cache *);

// src: PC_PDB_2019 0x1403004d0
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_NiNode(this, arID, &BSResource_REntryCache_deadbeef_NiNode);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_NiNode;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_NiNode(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_NiNode)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_55e06a7d

// @f4 0x140300890  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESBoundObject_BGSStaticCollection: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESBoundObject_BGSStaticCollection(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1403008b0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESBoundObject_BSIntToType_BGSStaticCollection {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_TESBoundObject_BSIntToType_BGSStaticCollection(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_TESBoundObject_BSIntToType_BGSStaticCollection

// @f4 0x140300910  bscore/BSTScatterTable.h:606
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

// @f4 0x140300aa0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_2e21cd35 {
struct Item;
struct Context;

uint32_t BGSStaticCollection_lambda_2e21cd35_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_2e21cd35(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSStaticCollection_lambda_2e21cd35_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_2e21cd35

// @f4 0x140300ba0  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_bhkNPCollisionObject {

// The collision layer and group bits of a collision object.  src: PC_PDB_2019 (CFilter layout)
class CFilter {
public:
    CFilter() : uiFilter(0) {}

    uint32_t GetLayer() const { return uiFilter & 0x7f; }

    uint32_t uiFilter;
};

// A collision object of the physics system.  src: f4decomp_symbols.json (bhkNPCollisionObject::GetCollisionFilterInfo)
class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<bhkNPCollisionObject*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(bhkNPCollisionObject* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(bhkNPCollisionObject*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<bhkNPCollisionObject**>(data) + index) bhkNPCollisionObject*(item);
        }
    }
};

// The lambda visited on every object: collects the objects on one collision layer.
struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(bhkNPCollisionObject* const& apObject) const
    {
        bhkNPCollisionObject* pObject = apObject;
        if (pObject) {
            CFilter filter = pObject->GetCollisionFilterInfo();
            if (filter.GetLayer() == *layer) {
                objects->Add(pObject);
            }
        }
        return BSContainer::kContinue;
    }

    const uint32_t* layer;
    Unknown_Array* objects;
};



// BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x140300ba0
class Unknown_Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        bhkNPCollisionObject* cBuffer[32];
        Page* pNext;
    };

    // Visits every object from the head on; stops when the functor does not continue.
    BSContainer::ForEachResult BSTObjectArena_ForEach_bhkNPCollisionObject(const Unknown_Lambda& aFunctor) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    bhkNPCollisionObject** pCurrAddPos;
    bhkNPCollisionObject** pCurrHeadPos;
    uint32_t Size;
};

BSContainer::ForEachResult Unknown_Arena::BSTObjectArena_ForEach_bhkNPCollisionObject(const Unknown_Lambda& aFunctor) const
{
    Page* pPage = pHead;
    uint32_t count = Size;
    bhkNPCollisionObject** pPos = pCurrHeadPos;
    bhkNPCollisionObject** pEnd = pPage->cBuffer + 32;
    while (count) {
        --count;
        aFunctor(*pPos);
        ++pPos;
        if (pPos >= pEnd) {
            pPage = pPage->pNext;
            if (pPage) {
                pPos = pPage->cBuffer;
                pEnd = pPage->cBuffer + 32;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_bhkNPCollisionObject

// @f4 0x140300ca0  bscore/BSTObjectArena.h:401
// Pushes one value through the consumer.  src: reasoned name
extern "C" int BGSStaticCollection_lambda_e6d70c67_operator_call(void* aDestination, unsigned int aValue);

// One 0x80-byte bucket of values, followed by the next bucket.
// src: reasoned name
struct ValueBucket
{
    unsigned int m_uiValues[0x20];  // +0x00
    ValueBucket* m_pNext;           // +0x80
};

// The cursor the values are read from.
// src: reasoned name
struct ValueCursor
{
    char pad0[0x08];
    ValueBucket* m_pNode;          // +0x08
    char pad10[0x30 - 0x10];
    unsigned int* m_pCurrent;      // +0x30
    unsigned int m_uiCount;        // +0x38
};

// Feeds the pending values to the consumer, stopping on the first failure.
// src: reasoned name
int BSTObjectArena_ForEach_COL_LAYER(ValueCursor* self, void* aDestination)
{
    ValueBucket* node = self->m_pNode;
    unsigned int count = self->m_uiCount;
    unsigned int* current = self->m_pCurrent;
    unsigned int* end = node->m_uiValues + 0x20;

    int result = 1;
    while (count != 0)
    {
        --count;
        if (result != 1)
            break;

        result = BGSStaticCollection_lambda_e6d70c67_operator_call(aDestination, *current);
        ++current;

        if (current >= end)
        {
            node = node->m_pNext;
            if (node)
            {
                current = node->m_uiValues;
                end = node->m_uiValues + 0x20;
            }
        }
    }
    return result;
}

// @f4 0x140300d50  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_49257cc9 {
// src: PC_PDB_2019 0x140300d50
// Walks every occupied entry of the static-collection reference table and hands each
// (base object, reference data) pair to a std::function-style callback.

struct TESBoundObject;

struct REF_COL_DATA
{
    uint8_t placement[0x20];
};

struct RefColNode
{
    REF_COL_DATA item;
    RefColNode* next;
};

// Callable implementation object held by the callback (VC++ 2012 std::function layout).
struct CallbackImpl
{
    virtual void Copy() = 0;
    virtual void Move() = 0;
    virtual void Call(TESBoundObject*& object, REF_COL_DATA& data) = 0;
};

struct RefCallback
{
    uint8_t space[0x18];
    CallbackImpl* impl;

    void operator()(TESBoundObject* object, REF_COL_DATA& data) const
    {
        if (!impl)
            std::_Xbad_function_call();
        impl->Call(object, data);
    }
};

struct ForEachRefFunctor
{
    const RefCallback& callback;

    void operator()(TESBoundObject* object, RefColNode* list) const
    {
        for (RefColNode* node = list; node; node = node->next)
            callback(object, node->item);
    }
};

struct RefTableEntry
{
    TESBoundObject* key;
    RefColNode* value;
    RefTableEntry* next;
};

struct RefCollectionTable
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t free;
    uint32_t pad0c;
    RefTableEntry* sentinel;
    uint64_t pad18;
    RefTableEntry* entries;

    struct Iterator
    {
        RefTableEntry* current;
        RefTableEntry* end;
        Iterator() : current(0), end(0) {}
        void Start(RefTableEntry* a, RefTableEntry* b)
        {
            current = a;
            end = b;
            bool found = false;
            while (!found && current < end)
            {
                if (current->next)
                    found = true;
                else
                    ++current;
            }
        }
        void Advance()
        {
            do
                ++current;
            while (current < end && !current->next);
        }
    };

    void BSTScatterTableBase_ForEachImpl_lambda_49257cc9(const ForEachRefFunctor& functor) const;
};

void RefCollectionTable::BSTScatterTableBase_ForEachImpl_lambda_49257cc9(const ForEachRefFunctor& aFunctor) const
{
    Iterator it;
    if (entries)
        it.Start(entries, entries + capacity);
    RefTableEntry* stop = 0;
    if (entries)
        stop = entries + capacity;
    for (; it.current != stop; it.Advance())
        aFunctor(it.current->key, it.current->value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_49257cc9

// @f4 0x140300e30  bscore/BSTScatterTable.h:1505
#pragma push_macro("LocalArgsType")
#pragma push_macro("LocalBSModelDB")
#pragma push_macro("LocalDBTraits")
#pragma push_macro("LocalTESBoundObject")
#pragma push_macro("LocalTESForm")
#pragma push_macro("LocalTESModelDB")
#pragma push_macro("LocalTESModel")
#pragma push_macro("LocalTESObjectSTAT")
#pragma push_macro("LocalTESQueuedHandles")
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6d69de54 {
// addr: 0x140300e30
// src: public symbol PC_PDB_2019 0x140300e30

#define LocalTESForm TESForm
#define LocalTESBoundObject TESBoundObject
#define LocalTESModel TESModel
#define LocalTESObjectSTAT TESObjectSTAT
#define LocalDBTraits DBTraits
#define LocalArgsType ArgsType
#define LocalTESQueuedHandles TESQueuedHandles
#define LocalBSModelDB BSModelDB
#define LocalTESModelDB TESModelDB

// src: PC_PDB_2019 (TESForm, reduced)
class LocalTESForm
{
public:
    virtual ~LocalTESForm();
    unsigned char auc08[0x1a - 0x08];
    unsigned char formType;
    unsigned char auc1b[0x20 - 0x1b];
};

// src: PC_PDB_2019 (TESBoundObject, reduced)
class TESBoundObject : public LocalTESForm
{
public:
    unsigned char auc20[0x68 - 0x20];
};

// src: PC_PDB_2019 (TESModel, reduced)
class LocalTESModel
{
public:
    virtual ~LocalTESModel();
};

// src: PC_PDB_2019 (TESObjectSTAT, reduced)
class LocalTESObjectSTAT : public TESBoundObject, public LocalTESModel
{
};

namespace LocalBSModelDB
{
// src: PC_PDB_2019 (BSModelDB::DBTraits)
struct LocalDBTraits
{
    struct LocalArgsType;
};
}

namespace LocalTESModelDB
{
// src: PC_PDB_2019 (TESModelDB::TESQueuedHandles)
class LocalTESQueuedHandles
{
public:
    void AddRequest(LocalTESModel* apModel, const LocalBSModelDB::LocalDBTraits::LocalArgsType& arArgs);
};
}

struct HandlesSource;
struct HandlesOwner
{
    LocalTESModelDB::LocalTESQueuedHandles* pHandles;
};
extern HandlesOwner& BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow(HandlesSource* apSource);

// src: PC_PDB_2019 (BSTScatterTableEntry)
struct Entry
{
    TESBoundObject* pKey;   // 0x00
    void* pValue;                     // 0x08
    Entry* pNext;           // 0x10
};

// src: PC_PDB_2019 (BSTScatterTableBase)
struct Table
{
    unsigned int pad00;               // 0x00
    unsigned int uiSize;              // 0x04
    unsigned char pad08[0x18];        // 0x08
    Entry* pTable;          // 0x20
};

struct Functor
{
    HandlesSource* pSource;
    const LocalBSModelDB::LocalDBTraits::LocalArgsType* pArgs;
};

static inline bool IsSlotUnused(const Entry* apEntry, const Entry* apEnd) // src: public symbol PC_PDB_2019 0x140300e30
{
    return apEntry < apEnd && !apEntry->pNext;
}

void BSTScatterTableBase_ForEachImpl_lambda_6d69de54(const Table* apTable, const Functor& aFunctor)
{
    const Entry* pEntry = 0;
    const Entry* pEnd = 0;
    if (apTable->pTable)
    {
        pEntry = apTable->pTable;
        pEnd = pEntry + apTable->uiSize;
        while (IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const Entry* pLast;
    if (apTable->pTable)
        pLast = apTable->pTable + apTable->uiSize;
    else
        pLast = 0;
    while (pEntry != pLast)
    {
        TESBoundObject* pObject = pEntry->pKey;
        LocalTESModel* pModel;
        if (pObject->formType == 0x24)
            pModel = static_cast<LocalTESObjectSTAT*>(pObject);
        else
            pModel = dynamic_cast<LocalTESModel*>(pObject);
        if (pModel)
            BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow(aFunctor.pSource).pHandles->AddRequest(pModel, *aFunctor.pArgs);
        do
        {
            ++pEntry;
        } while (IsSlotUnused(pEntry, pEnd));
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6d69de54
#pragma pop_macro("LocalArgsType")
#pragma pop_macro("LocalBSModelDB")
#pragma pop_macro("LocalDBTraits")
#pragma pop_macro("LocalTESBoundObject")
#pragma pop_macro("LocalTESForm")
#pragma pop_macro("LocalTESModelDB")
#pragma pop_macro("LocalTESModel")
#pragma pop_macro("LocalTESObjectSTAT")
#pragma pop_macro("LocalTESQueuedHandles")

// @f4 0x140300f10  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ecc785d9 {
extern "C" uint32_t BGSStaticCollection_lambda_ecc785d9_operator_call(void* visitor, uint64_t key, uint64_t val);

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BGSStaticCollection_lambda_ecc785d9_operator_call(aFunctor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ecc785d9

// @f4 0x140300fb0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f59c794c {
extern "C" uint32_t BGSStaticCollection_lambda_f59c794c_operator_call(void* visitor, uint64_t key, uint64_t val);

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BGSStaticCollection_lambda_f59c794c_operator_call(aFunctor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f59c794c

// @f4 0x140301050  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection {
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

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection

// @f4 0x1403010d0  gamebryo/corelibs/nimain/NiExtraData.h:166
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_9ad1a97a {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}


void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock) throw();

// Holds the write lock for the lifetime of the scope.
struct ScopedWriteLock
{
    BSReadWriteLock* lock;

    explicit ScopedWriteLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~ScopedWriteLock()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct CachedEntry;
struct EntryKey;

CachedEntry* BSXFlags_ctor(void* memory) throw();

// Sorted cache of entries guarded by a lock.
struct NiExtraDataContainer
{
    CachedEntry** ExtraA_pBuffer;  // 0x00
    uint64_t pad08[2];
    BSReadWriteLock lock;   // 0x18

    CachedEntry* NiExtraDataContainer_GetOrCreate_lambda_9ad1a97a(const EntryKey* key);
};

int NiExtraDataContainer_FindIndex(NiExtraDataContainer* cache, const EntryKey* key) throw();
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(NiExtraDataContainer* cache, CachedEntry* entry) throw();
void NiExtraDataContainer_CheckLargeSize(NiExtraDataContainer* cache) throw();

// Returns the entry for the key, creating and adding a new one (then re-sorting) when it is missing.
CachedEntry* NiExtraDataContainer::NiExtraDataContainer_GetOrCreate_lambda_9ad1a97a(const EntryKey* arKey)
{
    ScopedWriteLock locker(&lock);
    CachedEntry* entry;
    int index = NiExtraDataContainer_FindIndex(this, arKey);
    if (index >= 0)
    {
        entry = ExtraA_pBuffer[(uint32_t)index];
    }
    else
    {
        void* memory = GameHeapAlloc(0x20);
        entry = memory ? BSXFlags_ctor(memory) : 0;
        if (entry)
        {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, entry);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return entry;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_9ad1a97a

// @f4 0x140301190  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_9ad1a97a {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_9ad1a97a(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_9ad1a97a(subMap, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_9ad1a97a

// @f4 0x1403012d0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140301390  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2(Container* container, int aFunctor, bool abFreeMemory)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* storage = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2

// @f4 0x140301490  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSStaticCollection(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSStaticCollection(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection

// @f4 0x140301600  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection {
void BSTScatterTableBase_Rehash_BGSStaticCollection(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSStaticCollection(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection

// @f4 0x140301690  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0b16fda2 {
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

int BGSStaticCollection_lambda_0b16fda2_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_0b16fda2(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = BGSStaticCollection_lambda_0b16fda2_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_0b16fda2(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0b16fda2

// @f4 0x140301790  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpBodyCinfo {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ScratchArena
{
    char* slabStart;
    char* previousSlab;
    int32_t maxBumpSize;
    char* cursor;
    char* limit;
};

char* hkLifoAllocator_allocateFromNewSlab(ScratchArena* arena, int32_t bytes);

char* hkAllocateStack_hknpBodyCinfo(int32_t n)
{
    ScratchArena* arena = static_cast<ScratchArena*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (n * 96 + 127) & -128;
    char* current = arena->cursor;
    char* next = current + bytes;
    if (bytes > arena->maxBumpSize || next > arena->limit)
    {
        return hkLifoAllocator_allocateFromNewSlab(arena, bytes);
    }
    arena->cursor = next;
    return current;
}
}   // namespace ns_hkAllocateStack_hknpBodyCinfo

// @f4 0x1403017f0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpBodyCinfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hknpBodyCinfo {
    uint8_t data[96];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpBodyCinfo>(hknpBodyCinfo* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpBodyCinfo)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hknpBodyCinfo

// @f4 0x140301980  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_ctor

// @f4 0x1403019a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_ctor

// @f4 0x1403019c0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BGSStaticCollection {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_BGSStaticCollection(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_ctor_BGSStaticCollection

// @f4 0x140301a80  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140301ac0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140301b00  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140301c30  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSStaticCollection_37_ctor {
class BGSStaticCollection;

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
ConcreteFormFactory<BGSStaticCollection, 37>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(37, this);
}
}   // namespace ns_ConcreteFormFactory_BGSStaticCollection_37_ctor

// @f4 0x140301ca0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hknpBodyCinfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hknpBodyCinfo {
    uint8_t data[0x60];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpBodyCinfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpBodyCinfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpBodyCinfo_ctor

// @f4 0x140301d20  bsshader/BSMeshCombiner.h:36
namespace ns_BSMeshCombiner_ctor {
// addr: 0x140301d20
// src: reasoned from BSTArray pair layout and callee store widths

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);

struct ArrayPairMember
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;

    void Init()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct BSMeshCombiner
{
    ArrayPairMember first;
    ArrayPairMember second;
    uint8_t                  bGenerateExtra;

    BSMeshCombiner* BSMeshCombiner_ctor();
};

BSMeshCombiner* BSMeshCombiner::BSMeshCombiner_ctor()
{
    first.Init();
    second.Init();
    bGenerateExtra = 0;
    return this;
}
}   // namespace ns_BSMeshCombiner_ctor

// @f4 0x140301d70  shared/tesforms/objects/BGSStaticCollection.cpp:78
namespace ns_BGSStaticCollection_RootFacade_HandleArray_ctor {

// Callees of the handle-array constructor, bound by their addresses.
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* arrayBase);
void BSTArrayBase_InitialReserve(void* arrayBase, void* functor, unsigned int count, unsigned int itemSize);

// The heap allocator and the element-count base of a handle array.  src: PDB 1.10.155
struct HandleArrayData {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase arrayBase;
};

// BGSStaticCollection::RootFacade::HandleArray  // src: PDB 1.10.155
struct BGSStaticCollection {
    struct RootFacade {
        struct HandleArray {
            unsigned int refCount;
            HandleArrayData handles;
            HandleArray(unsigned int handleCount);  // src: PDB 1.10.155
        };
    };
};

typedef BGSStaticCollection::RootFacade::HandleArray HandleArray;

HandleArray::HandleArray(unsigned int auiHandleCount)
{
    HandleArrayData* handleData = &this->handles;
    this->refCount = 0;
    BSTArrayHeapAllocator_ctor(handleData);
    BSTArrayBase_ctor(&handleData->arrayBase);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&handleData->allocator);
    BSTArrayBase_InitialReserve(&handleData->arrayBase, &functor, auiHandleCount, 8);
}
}   // namespace ns_BGSStaticCollection_RootFacade_HandleArray_ctor

// @f4 0x140301ea0  shared/tesforms/objects/BGSStaticCollection.cpp:450
namespace ns_QueuedBGSStaticCollection_ctor {
class QueuedFile;
struct QueuedBGSStaticCollection;

struct QueuedBGSStaticCollection
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x20];
    unsigned int m88; // +0x88
    uint8_t pad8c[0x34];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x7];
    unsigned int mc8; // +0xc8
    uint8_t padcc[0x4];
    void* md0; // +0xd0
};

extern unsigned char BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile[];
extern unsigned char BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB[];
extern unsigned char QueuedBGSStaticCollection_vftable_QueuedFile[];
extern unsigned char QueuedBGSStaticCollection_vftable_BSResource[];
void BSTArrayBase_ctor(void*);
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(void*, void*, void*, unsigned char);

void* QueuedBGSStaticCollection_ctor(QueuedBGSStaticCollection* apArg1, void* aePriority, QueuedFile* apParent)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(apArg1, aePriority, apParent, 1);
    apArg1->m0 = BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile;
    (&apArg1->m60)[0] = BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB;
    apArg1->m88 = 0x80000000;
    BSTArrayBase_ctor(&apArg1->mc0);
    apArg1->mc8 = 0xffffffff;
    apArg1->m0 = QueuedBGSStaticCollection_vftable_QueuedFile;
    (&apArg1->m60)[0] = QueuedBGSStaticCollection_vftable_BSResource;
    apArg1->md0 = 0;
    return apArg1;
}
}   // namespace ns_QueuedBGSStaticCollection_ctor

// @f4 0x140302090  shared/tesforms/objects/BGSStaticCollection.cpp:103
namespace ns_BGSStaticCollection_RootFacade_ctor {
extern "C" void BSFadeNode_ctor(void* self);
extern "C" void* BGSStaticCollection_RootFacade_vftable;

struct RootFacade {
    void* vtable;
    uint8_t unk08[0x1b8];
    void* spHandleA_pPtr;
    void* RootHandle_pEntry;
};

extern "C" RootFacade* BGSStaticCollection_RootFacade_ctor(RootFacade* self)
{
    BSFadeNode_ctor(self);
    self->vtable = &BGSStaticCollection_RootFacade_vftable;
    self->spHandleA_pPtr = nullptr;
    self->RootHandle_pEntry = nullptr;
    return self;
}
}   // namespace ns_BGSStaticCollection_RootFacade_ctor

// @f4 0x1403020d0  bsmain/BSQueuedResourceCollection.h:310
namespace ns_BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_dtor {
class IOTask {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t QueuedFile_QueueMe(uint64_t);

extern unsigned char BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_vftable[];

void BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_vftable);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value191 == 0)) {
        QueuedFile_QueueMe(value191);
    }
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value331 == 0)) {
        const uint32_t atomicValue421 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value331 + 0x30)->fetch_sub(1) - 1);
        if (!(atomicValue421 != 0)) {
            const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value331);
            reinterpret_cast<IOTask*>(value331)->Invoke(1);
        }
    }
}
}   // namespace ns_BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_dtor

// @f4 0x140302120  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor {
// src: PC_PDB_2019 0x140302120
// BSSimpleList<BGSStaticCollection::REF_COL_DATA>::~BSSimpleList (Shared/TESForms/Objects/BGSStaticCollection.cpp):
// RemoveAll inlined. Written free because the shared BSSimpleList template does not declare the destructor yet.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};


// NiPoint3::ZERO (built at startup)
extern const NiPoint3 NiPoint3_ZERO;

class BGSStaticCollection
{
public:
    struct REF_COL_DATA
    {
        REF_COL_DATA() : kLocation(NiPoint3_ZERO), kAngle(NiPoint3_ZERO), fScale(-1.0f) {}

        NiPoint3 kLocation;
        NiPoint3 kAngle;
        float    fScale;
    };
};

void BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList)
{
    while (apList->m_pkNext)
    {
        BSSimpleList<BGSStaticCollection::REF_COL_DATA>* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        BSSimpleList<BGSStaticCollection::REF_COL_DATA>* pNode = apList->m_pkNext;
        if (pNode) {
            BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(pNode);
            MemoryManager::GetSingleton().Deallocate(pNode, false);
        }
        apList->m_pkNext = pNext;
    }
    apList->m_item = BGSStaticCollection::REF_COL_DATA();
}
}   // namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor

// @f4 0x140302200  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_dtor {
extern void BSMeshCombiner_DescEntry_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSMeshCombiner_DescEntry_dtor(data);
                data += 0x60;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_dtor

// @f4 0x140302270  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_dtor {
// An intrusively reference-counted object held by pointer in the array.
struct NiRefObject {
    virtual void Unk00();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

// One array element: a smart pointer to a reference-counted object and a second word.
struct RefCountedItemEntry {
    NiRefObject* item;
    uint64_t unk08;
};

// A BSTArray of entries holding reference-counted objects.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_dtor(RefCountedItemArray* array)
{
    RefCountedItemEntry* items = (RefCountedItemEntry*)array->allocator.data;
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            uint64_t remaining = count;
            do {
                NiRefObject* item = items->item;
                if (item) {
                    item->DecRefCount();
                }
                ++items;
            } while (--remaining);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_dtor

// @f4 0x1403022e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_dtor

// @f4 0x140302350  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_NiNode {
void BSTArray_Clear_NiNode(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_NiNode(void* apArg1)
{
    BSTArray_Clear_NiNode(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_NiNode

// @f4 0x1403024e0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct NiRefObject {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long m_uiRefCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&m_uiRefCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr {
    NiRefObject* ptr;
    ~SmartPtr() {
        if (ptr) ptr->DecRef();
    }
};
struct Page { SmartPtr items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; SmartPtr* headPtr; SmartPtr* curItem; uint32_t count;
    void PopFront() {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }
    ~ChunkQueue();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~SmartPtr(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140302610  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_dtor {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140302740  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSStaticCollection {
struct CacheKey;
struct CacheValue;
struct MemoryManager;

extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_BGSStaticCollection(CacheKey** key, CacheValue** value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct CacheEntry
{
    CacheKey* key;
    CacheValue* value;
    CacheEntry* next;

    void Clear()
    {
        if (next)
        {
            BSTScatterTableKernel_NoOpFunctor_BGSStaticCollection(&key, &value);
            next = 0;
        }
    }
};

struct CacheTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    CacheEntry* chainEnd;
    void* allocator;
    CacheEntry* entries;
};

inline void ReleaseEntries(CacheEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_dtor_BGSStaticCollection(CacheTable* table)
{
    CacheEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining--)
        {
            entry->Clear();
            ++entry;
        }
        ReleaseEntries(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->lastFreeIndex = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFreeIndex = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSStaticCollection

// @f4 0x140302870  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSStaticCollection_37_dtor {
class BGSStaticCollection;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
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
ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory()
{
    UnregisterFormFactory(37);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSStaticCollection_37_dtor

// @f4 0x1403028d0  VC/functional:516
namespace ns_std_Func_class_dtor_TESBoundObject {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_TESBoundObject(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_TESBoundObject

// @f4 0x140302900  VC/functional:637
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_TESBoundObject();
};

void ObjectStub::std_function_dtor_TESBoundObject()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}

// @f4 0x140302b10
namespace ns_BSMeshCombiner_dtor {
void BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_dtor(uint64_t);
void BSMeshCombiner_DescEntry_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSMeshCombiner_dtor(int64_t *self)

{
  int64_t value1;
  uint64_t value2;

  BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_dtor((uint64_t)(self + 3));
  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        BSMeshCombiner_DescEntry_dtor((uint64_t)(value1));
        value1 = value1 + 0x60;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSMeshCombiner_dtor

// @f4 0x140302b90
namespace ns_BSMeshCombiner_DescEntry_dtor {
// addr: 0x140302b90
// src: PC_PDB_2019 0x140302b90
// src: public symbol name BSMeshCombiner::DescEntry::~DescEntry

void BSTArrayBase_dtor(void* self);   // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct ShapeEntry
{
    ~ShapeEntry()
    {
        NiRefObject* p = shape;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->refCount);
            if (newCount == 0)
                p->DeleteThis();
        }
    }

    NiRefObject* shape;
    uint64_t unk08;
};

struct ShapeArray
{
    ~ShapeArray()
    {
        ShapeEntry* items = (ShapeEntry*)alloc.data;
        if (items)
        {
            int n = base.size;
            if (n)
            {
                uint64_t left = (uint32_t)n;
                for (uint64_t i = 0; i < left; ++i)
                    items[i].~ShapeEntry();
            }
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct DescEntry
{
    void BSMeshCombiner_DescEntry_dtor();

    uint64_t uldesc;
    uint8_t shapes[3 * sizeof(ShapeArray)];
    uint32_t uiNumVerts;
    float fExtraLeafAnimData[2];
    bool bHasExtraLeafAnimData;
};

void DescEntry::BSMeshCombiner_DescEntry_dtor()
{
    int count = 3;
    ShapeArray* p = (ShapeArray*)shapes + count;
    while (--count >= 0)
        (--p)->~ShapeArray();
}
}   // namespace ns_BSMeshCombiner_DescEntry_dtor

// @f4 0x140302c20  shared/tesforms/objects/BGSStaticCollection.cpp:80
namespace ns_BGSStaticCollection_RootFacade_HandleArray_dtor {
struct LocalBSTArray {
    BSTArrayBase base;
};

void BSTArray_Clear_NiNode(LocalBSTArray* array, uint8_t flag);
void BSTArrayBase_dtor(void* functor);
void BSTArrayHeapAllocator_dtor(LocalBSTArray* array);

struct HandleArray {
    uint64_t unk00;
    LocalBSTArray HandleA;
};

void BGSStaticCollection_RootFacade_HandleArray_dtor(HandleArray* holder)
{
    LocalBSTArray* array = &holder->HandleA;
    BSTArray_Clear_NiNode(array, 1);
    BSTArrayBase_dtor((uint8_t*)array + 0x10);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BGSStaticCollection_RootFacade_HandleArray_dtor

// @f4 0x140302cf0  shared/tesforms/objects/BGSStaticCollection.cpp:105
namespace ns_BGSStaticCollection_RootFacade_dtor {
// addr: 0x140302cf0
// src: PC_PDB_2019 0x140302cf0
// src: RTTI class BGSStaticCollection::RootFacade
extern "C" void BSResource_EntryQueue_Push_NiNode(void* queue, void* entry);
extern "C" void BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection(void* handleArray);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSFadeNode_dtor(void* self);
extern "C" char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern void* BGSStaticCollection_RootFacade_vftable[];
struct RootFacade {
    void** vt;
    char pad[0x1b8];
    void* spHandleA;
    void* RootHandle;
};
void BGSStaticCollection_RootFacade_dtor(RootFacade* self) {
    self->vt = BGSStaticCollection_RootFacade_vftable;
    void* entry = self->RootHandle;
    if (entry) {
        char* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            unsigned t = *(unsigned*)(db + 0x8b700) + 0x1ff;
            unsigned long long idx = t ^ (t & 0xfffffe00u);
            BSResource_EntryQueue_Push_NiNode(db + (idx + idx * 2 + 0x110e0) * 8, entry);
        }
    }
    BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection(self->spHandleA);
    BSFadeNode_dtor(self);
}
}   // namespace ns_BGSStaticCollection_RootFacade_dtor

// @f4 0x140302da0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BGSStaticCollection {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection(RefObject* object);

RefPtr* BSTSmartPointer_operator_assign_BGSStaticCollection(RefPtr* self, RefPtr* aRhs)
{
    RefObject* newObject = aRhs->object;
    RefObject* oldObject = self->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        self->object = newObject;
        BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection(oldObject);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSStaticCollection

// @f4 0x140302dd0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_QueuedBGSStaticCollection {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct IOTask {
    virtual ~IOTask();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    IOTask* object;

    RefPtr* BSTSmartPointer_operator_assign_QueuedBGSStaticCollection(IOTask* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_QueuedBGSStaticCollection(IOTask* apRhs)
{
    IOTask* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_QueuedBGSStaticCollection

// @f4 0x140302e30  bsmain/Setting.h:1061
namespace ns_SettingT_INISettingCollection_operator_assign_bool {
struct LocalFlaggedObject {
    void* unk00;
    uint8_t flag;
};

void SettingHandlerMap_SettingUpdated(LocalFlaggedObject* self);

LocalFlaggedObject* SettingT_INISettingCollection_operator_assign_bool(LocalFlaggedObject* self, bool abValue)
{
    self->flag = (uint8_t)abValue;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}
}   // namespace ns_SettingT_INISettingCollection_operator_assign_bool

// @f4 0x140302e60  Havok/common/base/types/hkrefptr.inl:73
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a

    void AddRef()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    }

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void hkRefPtr_hkLocalFrame_operator_assign_BGSStaticCollection(const PackedRefPointer& other);
};

// Copy assignment: takes a reference on the new object, then drops the old one.
void PackedRefPointer::hkRefPtr_hkLocalFrame_operator_assign_BGSStaticCollection(const PackedRefPointer& other)
{
    PackedRefObject* newObject = other.object;
    if (newObject && newObject->ownerCount)
        newObject->AddRef();
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = other.object;
}

// @f4 0x140302f40  bsmain/Setting.h:213
namespace ns_Setting_operator_assign_bool {
struct LocalFlaggedObject;

struct FlaggedObject {
    void* unk00;
    uint8_t flag;
};
void SettingHandlerMap_SettingUpdated(LocalFlaggedObject*);

FlaggedObject* Setting_operator_assign_bool(FlaggedObject* self, bool abValue)
{
    self->flag = (uint8_t)abValue;
    SettingHandlerMap_SettingUpdated((LocalFlaggedObject*)self);
    return self;
}
}   // namespace ns_Setting_operator_assign_bool

// @f4 0x140302f80
namespace ns_hknpBodyCinfo_operator_assign {
struct hkReferencedObject { virtual void Delete(unsigned);virtual void slot1();virtual void getClassType();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

struct Name{const char* text;void hkStringPtr_operator_assign(const Name&);};
struct hknpBodyCinfo{void* shape;unsigned reserved,motion;unsigned char quality;unsigned short material;unsigned filter,flags;float distance;Name name;unsigned long long user;__m128 position,orientation;unsigned char spu;hkReferencedObject* frame;hknpBodyCinfo& operator=(const hknpBodyCinfo&);};
// src: PC_PDB_2019 0x140302f80
hknpBodyCinfo& hknpBodyCinfo::operator=(const hknpBodyCinfo& other){shape=other.shape;reserved=other.reserved;motion=other.motion;quality=other.quality;material=other.material;filter=other.filter;flags=other.flags;distance=other.distance;name.hkStringPtr_operator_assign(other.name);user=other.user;position=other.position;orientation=other.orientation;spu=other.spu;if(other.frame)other.frame->Add();if(frame)frame->Drop();frame=other.frame;return *this;}
}   // namespace ns_hknpBodyCinfo_operator_assign

// @f4 0x140303090
namespace ns_hknpMaterial_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
	unsigned char u11;
	unsigned short u12;
	unsigned short u14;
	unsigned short u16;
	unsigned char u18;
	unsigned char u19;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x1];
	unsigned short u26;
	unsigned short u28;
	unsigned short u2a;
	unsigned char u2c;
	char pad2d[0x3];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x6];
	unsigned __int64 u40;
	unsigned char u48;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
	unsigned char u11;
	unsigned short u12;
	unsigned short u14;
	unsigned short u16;
	unsigned char u18;
	unsigned char u19;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x1];
	unsigned short u26;
	unsigned short u28;
	unsigned short u2a;
	unsigned char u2c;
	char pad2d[0x3];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x6];
	unsigned __int64 u40;
	unsigned char u48;
};

void hkStringPtr_operator_assign();

Object* hknpMaterial_operator_assign(Object* apThis, Arg1* apArg1)
{
	hkStringPtr_operator_assign();
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = (unsigned char)apArg1->u10;
	apThis->u11 = (unsigned char)apArg1->u11;
	apThis->u12 = (unsigned short)apArg1->u12;
	apThis->u14 = (unsigned short)apArg1->u14;
	apThis->u16 = (unsigned short)apArg1->u16;
	apThis->u18 = (unsigned char)apArg1->u18;
	apThis->u19 = (unsigned char)apArg1->u19;
	apThis->u1a = (unsigned short)apArg1->u1a;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = (unsigned char)apArg1->u24;
	apThis->u26 = (unsigned short)apArg1->u26;
	apThis->u28 = (unsigned short)apArg1->u28;
	apThis->u2a = (unsigned short)apArg1->u2a;
	apThis->u2c = (unsigned char)apArg1->u2c;
	apThis->u30 = apArg1->u30;
	apThis->u38 = (unsigned short)apArg1->u38;
	apThis->u40 = apArg1->u40;
	apThis->u48 = (unsigned char)apArg1->u48;
	return apThis;
}
}   // namespace ns_hknpMaterial_operator_assign

// @f4 0x140303170  shared/tesforms/objects/BGSStaticCollection.h:125
extern "C" {
    int32_t memcmp_2(const void* param1, const void* param2, size_t param3);
}

bool BGSStaticCollection_REF_COL_DATA_operator_eq(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x1c;
    int32_t result = memcmp_2(param_rdi, param_rsi, compare_size);

    return (result == 0);
}

// @f4 0x140303190  Havok/common/base/container/string/hkStringPtr.inl:30
namespace ns_hkStringPtr_operator_eq {
struct Holder
{
    uint64_t bits;      // low bit is a flag
};

int hkString_strCmp(const char* a, const char* b) throw();

static inline int Compare(const char* a, const char* b)
{
    int order;
    if (a)
    {
        if (b)
            order = hkString_strCmp(a, b);
        else
            order = 1;
    }
    else
        order = b ? -1 : 0;
    return order;
}

int hkStringPtr_operator_eq(Holder* holder, const char* cptr)
{
    const char* text = (const char*)(holder->bits & ~(uint64_t)1);
    return Compare(text, cptr) == 0;
}
}   // namespace ns_hkStringPtr_operator_eq

// @f4 0x1403031e0  Havok/physics/physics/dynamics/material/hknpMaterial.inl:11
namespace ns_hknpMaterial_operator_eq {
int32_t hkString_strCmp(void* a_lhs, void* a_rhs);
int32_t hkString_memCmp(const void* a_lhs, const void* a_rhs, uint32_t a_size);

struct TaggedPointer
{
	void* Get() const { return reinterpret_cast<void*>(bits & ~static_cast<uint64_t>(1)); }

	uint64_t bits;  // 00
};

inline int32_t Compare(const TaggedPointer& a_lhs, const TaggedPointer& a_rhs)
{
	void* rhs = a_rhs.Get();
	void* lhs = a_lhs.Get();
	if (lhs) {
		if (rhs)
			return hkString_strCmp(lhs, rhs);
		return 1;
	}
	return rhs ? -1 : 0;
}

struct NamedKey
{
	bool hknpMaterial_operator_eq(const NamedKey& a_rhs) const;

	TaggedPointer name;      // 00
	uint8_t       data[0x40];  // 08
};

bool NamedKey::hknpMaterial_operator_eq(const NamedKey& other) const
{
	return Compare(name, other.name) == 0 && hkString_memCmp(data, other.data, sizeof(data)) == 0;
}
}   // namespace ns_hknpMaterial_operator_eq

// @f4 0x140303270  shared/tesforms/objects/BGSStaticCollection.h:126
extern "C" {
    int32_t memcmp_2(const void* param1, const void* param2, size_t param3);
}

extern "C" bool BGSStaticCollection_REF_COL_DATA_operator_ne(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x1c;
    int32_t result = memcmp_2(param_rdi, param_rsi, compare_size);

    return (result != 0);
}

// @f4 0x1403032d0  bsmain/BSQueuedResourceCollection.h:291
namespace ns_BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class IOTask
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         iKey;       // 08
	void*         pLeft;       // 10
	void*         pRight;       // 18
	void*         ppRoot;       // 20
	void*         uiParentAndBlack;       // 28
	volatile long m_refCount;  // 30
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd8 bytes): takes the owner's word at +0x18 and pointer at +0x10.
IOTask* QueuedBGSStaticCollection_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner3032d0
{
	void*                         unk00;     // 00
	NiPointer<IOTask> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<IOTask>& BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<IOTask>& LazyObjectOwner3032d0::BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow()
{
	if (!m_object.m_object) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Instance_cbuffer.Allocate(0xd8, 0, false);
		IOTask* object = memory ? QueuedBGSStaticCollection_ctor(memory, m_value, m_pointer) : 0;
		IOTask* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace ns_BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow

// @f4 0x140303400  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_TESBoundObject {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_operator_call_TESBoundObject(void* apArg1, void* apArg2, void* apItem)
{
    if (apItem != 0)
    {
        BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(apItem, apArg2, apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_TESBoundObject

// @f4 0x140303450  VC/functional:516
// addr: 0x140303450
// src: reasoned name
void std_Func_class_operator_call_TESBoundObject(void* self, void* arg)
{
    void* impl = *reinterpret_cast<void**>(static_cast<char*>(self) + 0x18);
    if (!impl)
        std::_Xbad_function_call();
    void** vt = *reinterpret_cast<void***>(impl);
    typedef void (*Invoker)(void*, void*);
    (reinterpret_cast<Invoker>(vt[2]))(impl, &arg);
}

// @f4 0x1403034a0
namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_QueuedBGSStaticCollection {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

namespace
{
    class QueuedBGSStaticCollection
    {
    public:
        virtual ~QueuedBGSStaticCollection();

        long& ReferenceCount()
        {
            const size_t referenceCountOffset = 0x30;
            return *reinterpret_cast<long*>(reinterpret_cast<char*>(this) + referenceCountOffset);
        }
    };
}

void QueuedFile_QueueMe(QueuedBGSStaticCollection* collection);

struct StaticCollectionOperations;
extern const StaticCollectionOperations BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_vftable;

struct StaticCollectionRequest
{
    const StaticCollectionOperations* operations;
    QueuedBGSStaticCollection* queued;

    void Destroy()
    {
        operations = &BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_vftable;
        if (queued)
            QueuedFile_QueueMe(queued);

        QueuedBGSStaticCollection* collection = queued;
        if (collection && _InterlockedDecrement(&collection->ReferenceCount()) == 0)
            delete collection;
    }
};

StaticCollectionRequest* BSAutoQueuedResourceCollection_scalar_deleting_dtor_QueuedBGSStaticCollection(StaticCollectionRequest* request, unsigned int flags)
{
    request->Destroy();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, request, false);
    }
    return request;
}
}   // namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_QueuedBGSStaticCollection

// @f4 0x140303530
namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSSimpleList_BGSStaticCollection_REF_COL_DATA_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_scalar_deleting_dtor

// @f4 0x140303590
namespace ns_BSTHashMap_scalar_deleting_dtor_TESBoundObject {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_BGSStaticCollection(void*, int);

void* BSTHashMap_scalar_deleting_dtor_TESBoundObject(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BGSStaticCollection((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_TESBoundObject

// @f4 0x1403035f0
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSStaticCollection(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140303640
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSStaticCollection_37_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSStaticCollection;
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

ConcreteFormFactory<BGSStaticCollection, 37>* ConcreteFormFactory_BGSStaticCollection_37_scalar_deleting_dtor(ConcreteFormFactory<BGSStaticCollection, 37>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSStaticCollection_37_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403036b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSStaticCollection {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSStaticCollection;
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

ConcreteFormFactory<BGSStaticCollection, 37>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSStaticCollection(ConcreteFormFactory<BGSStaticCollection, 37>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSStaticCollection
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140303720
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BSTriShape_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_BSTriShape_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BSTriShape_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140303790
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_NiNode_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_NiNode_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_NiNode_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140303800
namespace ns_BSResource_RHandleType_scalar_deleting_dtor_NiPointer {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSModelDB;

struct HandleBucket
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

struct HandleRegistry
{
    unsigned char pad[0x88700];
    HandleBucket buckets[512];
    unsigned uiStep;
};

struct LocalHandleList
{
    void* hHandle;
    LocalHandleList* pNext;
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
void BSResource_EntryQueue_Push_NiNode(HandleBucket* bucket, void* entry);
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
void MemoryManager_Deallocate(void* cbuffer, void* self, bool freeMemory);

// BSModelDB::HandleListHead::HandleList::`scalar deleting destructor'  // src: PC_PDB_2019 0x1401c7e90
// src: PC_PDB_2019 0x140303800 (BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits> > scalar deleting destructor)
void* RHandleType_CArgs_ScalarDeletingDestructor(LocalHandleList* self, unsigned int flags)
{
    void* entry = self->hHandle;
    if (entry != nullptr)
    {
        HandleRegistry* registry =
            (HandleRegistry*)BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            unsigned current = registry->uiStep;
            const unsigned* pCurrent = &current;
            const unsigned& queueStep = *pCurrent + 0x1ff;
            unsigned index = queueStep & 0x1ff;
            BSResource_EntryQueue_Push_NiNode(&registry->buckets[index], entry);
        }
    }
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSResource_RHandleType_scalar_deleting_dtor_NiPointer

// @f4 0x1403038b0
namespace ns_BGSStaticCollection_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSStaticCollection_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSStaticCollection_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSStaticCollection_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSStaticCollection_scalar_deleting_dtor

// @f4 0x140303910
namespace ns_BSMeshCombiner_DescEntry_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSMeshCombiner_DescEntry_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSMeshCombiner_DescEntry_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSMeshCombiner_DescEntry_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSMeshCombiner_DescEntry_scalar_deleting_dtor

// @f4 0x140303970
namespace ns_BGSStaticCollection_RootFacade_HandleArray_scalar_deleting_dtor {
extern "C" void BSTArray_Clear_NiNode(void* self, uint8_t flag);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void* BGSStaticCollection_RootFacade_HandleArray_scalar_deleting_dtor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTArray_Clear_NiNode(p + 8, 1);
    BSTArrayBase_dtor(p + 0x18);
    BSTArrayHeapAllocator_dtor(p + 8);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BGSStaticCollection_RootFacade_HandleArray_scalar_deleting_dtor

// @f4 0x1403039f0
namespace ns_QueuedBGSStaticCollection_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void QueuedBGSStaticCollection_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* QueuedBGSStaticCollection_scalar_deleting_dtor(void* object, uint32_t flags)
{
    QueuedBGSStaticCollection_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_QueuedBGSStaticCollection_scalar_deleting_dtor

// @f4 0x140303a50
namespace ns_BGSStaticCollection_RootFacade_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSStaticCollection_RootFacade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSStaticCollection_RootFacade_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSStaticCollection_RootFacade_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BGSStaticCollection_RootFacade_scalar_deleting_dtor

// @f4 0x140303ab0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_BSMeshCombiner_ShapeEntry_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** BSMeshCombiner_ShapeEntry_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSMeshCombiner_ShapeEntry_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140303b40  bsmain/BSQueuedResourceCollection.h:167
extern void BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_bool(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t BSFixedString_ctor(uint64_t);
extern void BSFixedString_dtor(uint64_t);

void BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_BGSStaticCollection(uint64_t self,int64_t *amHandle)
{
  uint64_t value1;
  bool value2;
  uint8_t buffer10 [8];
  uint32_t kind;

  value2 = false;
  if (*amHandle != 0) {
    kind = *(uint32_t *)(*amHandle + 0xc) & 0x70000000;
    value2 = (kind == 0x10000000 || kind == 0x20000000);
  }
  value1 = BSFixedString_ctor((uint64_t)(buffer10));
  BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_bool((uint64_t)(self), (uint64_t)(amHandle), (uint64_t)(value2), (uint64_t)(value1));
  BSFixedString_dtor((uint64_t)(buffer10));
  return;
}

// @f4 0x140303bb0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_NiNode {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_0
{
	unsigned __int64 u0;
};

unsigned int BSTArray_Add_NiNode(Object* apThis, Arg1* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 8);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = amValue->u0;
	amValue->u0 = 0;
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_NiNode

// @f4 0x140303c10  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Add_BGSStaticCollection {
void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Add_BGSStaticCollection(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Add_BGSStaticCollection

// @f4 0x140303c40  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Add {
struct SourceObject
{
    void* unknown000;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct ResultObject
{
    void* unknown000;
};

struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

extern "C" long _InterlockedIncrement(long* addend);

extern "C" ResultObject* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve();

uint32_t BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Add(TargetObject* object, SourceObject* arElem)
{
    ResultObject* result = BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve();
    if (result != NULL)
    {
        result->unknown000 = arElem->unknown000;
        RefCounted* value = (RefCounted*)arElem->unknown000;
        if (value != NULL)
            _InterlockedIncrement(&value->refCount);
        result->unknown000 = value;
    }
    return object->unknown038 - 1;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140303c80  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Add {
struct NiNode
{
    long long pad;
    volatile long refCount;   // 0x8
};

struct Ptr
{
    NiNode* ptr;
};

struct Array
{
    char pad[0x38];
    uint32_t size;  // 0x38

    uint32_t BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Add(Ptr* src);
};

Ptr* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve(Array* self);

uint32_t Array::BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Add(Ptr* arElem)
{
    Ptr* slot = BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve(this);
    if (slot)
    {
        slot->ptr = arElem->ptr;
        NiNode* o = arElem->ptr;
        if (o)
            _InterlockedIncrement(&o->refCount);
        slot->ptr = o;
    }
    return size - 1;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140303cc0  bscore/BSTObjectArena.h:185
void* BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Reserve(void*, void*);

int BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Add(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}

// @f4 0x140303cf0  shared/tesforms/objects/BGSStaticCollection.cpp:82
namespace ns_BGSStaticCollection_RootFacade_HandleArray_AddHandle {
// BGSStaticCollection_RootFacade_HandleArray_AddHandle: appends an owning pointer to the array at +0x08, taking it over from a_item
// and leaving a_item empty.




unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor* a_functor,
                           unsigned int a_capacity, unsigned int a_valueSize);

struct OwnedPtr
{
    OwnedPtr(OwnedPtr& a_rhs) : ptr(a_rhs.ptr)
    {
        a_rhs.ptr = 0;
    }

    void* ptr;
};

struct OwnedPtrArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct HandleArray
{
    void* unk00;
    OwnedPtrArray HandleA;
    void AddHandle(OwnedPtr* a_item);
};

void HandleArray::AddHandle(OwnedPtr* aHandle)
{
    OwnedPtrArray& items = HandleA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&items.allocator);
    unsigned int index = BSTArrayBase_AddUninitialized(&items.base, &functor, items.allocator.capacity, sizeof(OwnedPtr));
    OwnedPtr* slot = static_cast<OwnedPtr*>(items.allocator.data) + index;
    new (slot) OwnedPtr(*aHandle);
}
}   // namespace ns_BGSStaticCollection_RootFacade_HandleArray_AddHandle

// @f4 0x140303d50  shared/tesforms/objects/BGSStaticCollection.cpp:108
namespace ns_BGSStaticCollection_RootFacade_AddHandle {
struct ItemArray {
    uint8_t m_pad00[8];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
struct ArrayOwner { uint8_t m_pad000[0x1c0]; ItemArray* m_array; };

void MoveIntoArray(ArrayOwner* self, void** aHandle)
{
    ItemArray* array = self->m_array;
    BSTArrayHeapAllocator* allocator = &array->allocator;
    uint32_t capacity = allocator->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    BSTArrayBase* base = (BSTArrayBase*)((char*)allocator + 0x10);

    uint32_t index = base->AddUninitialized(functor, capacity, 8);

    void** slot = (void**)allocator->data + index;
    if (slot != NULL) {
        *slot = *aHandle;
        *aHandle = NULL;
    }
}
}   // namespace ns_BGSStaticCollection_RootFacade_AddHandle

// @f4 0x140303fc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiNode {
struct BSResource_RHandleTypeBSResource_EntryNiPointerNiNodeBSResource_EntryDBTraitsBSModelDB_DBTraitsBSResource_EntryDBBSModelDB_DBTraits_CArgsBSResource_EntryDBBSModelDB_DBTraits;  // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits>>

// BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>
struct BSResource_RHandleTypeBSResource_EntryNiPointerNiNodeBSResource_EntryDBTraitsBSModelDB_DBTraitsBSResource_EntryDBBSModelDB_DBTraits_CArgsBSResource_EntryDBBSModelDB_DBTraitsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_RHandleTypeBSResource_EntryNiPointerNiNodeBSResource_EntryDBTraitsBSModelDB_DBTraitsBSResource_EntryDBBSModelDB_DBTraits_CArgsBSResource_EntryDBBSModelDB_DBTraitsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiNode

// @f4 0x140304000  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSStaticCollection {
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

// BSTScatterTableEntry<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>: one slot of the hash table.
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry {
    void* key;
    void* value;
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>>
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSStaticCollection(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSStaticCollection(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSStaticCollection

// @f4 0x140304050  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x140304100  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Clear {
extern "C" void BSMeshCombiner_DescEntry_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSMeshCombiner_DescEntry_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Clear

// @f4 0x140304170  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem16* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem16* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Clear

// @f4 0x1403041f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_Clear {
// Reference-counted render shape: vtable at offset 0, intrusive count at offset 8 // src: PDB 1.10.155
struct BSTriShape
{
    virtual void FirstVirtual() {}
    virtual void ReleaseRef() {}
    long uiRefCount;
};

// BSTArrayHeapAllocator::Deallocate // src: PDB 1.10.155
struct ShapeArray;
void BSTArrayHeapAllocator_Deallocate(ShapeArray* apArray);

// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct ShapeArray
{
    BSTriShape** pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator>::Clear // src: PDB 1.10.155
void BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_Clear(ShapeArray* this_, bool abFreeMemory)
{
    BSTriShape** pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                BSTriShape* pObject = *pBuffer;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->ReleaseRef();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_Clear

// @f4 0x140304270  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_NiNode {

class NiNode;

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelDB> ModelHandle;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

template <>
inline ModelHandle::~RHandleType() {
    ModelEntry* pEntry = this->pEntry;
    if (pEntry) {
        ModelDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140304270
template <>
void BSTArray<ModelHandle, BSTArrayHeapAllocator>::Clear(bool abFreeMemory) {
    ModelHandle* pData = (ModelHandle*)this->data;
    if (pData) {
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize; ++i)
            pData[i].~ModelHandle();
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_NiNode

// @f4 0x140304320  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 32 pointers, then the link to the next page.
struct PointerQueuePage
{
	NiPointer<NiRefObject>      m_items[32];  // 000
	PointerQueuePage* m_next;       // 100
};

// A queue of reference-counted pointers kept in a chain of pages, with a list of spare pages for reuse.
struct PointerQueue
{
	void*                        unk00;       // 00
	PointerQueuePage*  m_frontPage; // 08
	PointerQueuePage** m_tailLink;  // 10
	PointerQueuePage*  m_backPage;  // 18
	PointerQueuePage*  m_freePages; // 20
	NiPointer<NiRefObject>*      m_back;      // 28
	NiPointer<NiRefObject>*      m_front;     // 30
	unsigned int                 m_count;     // 38

	void BSTObjectArenaScrapAlloc_Deallocate(PointerQueuePage* a_page);

	void RemoveFrontPage(bool a_freeMemory)
	{
		PointerQueuePage* next = m_frontPage->m_next;
		if (m_frontPage == m_backPage) { m_back = 0; m_front = 0; m_tailLink = &m_frontPage; m_backPage = 0; }
		else { m_front = next->m_items; }
		if (a_freeMemory) { BSTObjectArenaScrapAlloc_Deallocate(m_frontPage); }
		else { m_frontPage->m_next = m_freePages; m_freePages = m_frontPage; }
		m_frontPage = next;
	}

	void BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear(bool a_freeMemory);
};

// Empties the queue: releases every pointer front to back, returns each emptied page to the spare list (or frees it
// when a_freeMemory is set), then resets the queue and, when a_freeMemory is set, frees the spare pages too.
void PointerQueue::BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear(bool abFreeMemory)
{
	while (m_count) {
		m_front->Release();
		++m_front;
		if (m_front >= m_frontPage->m_items + 32) {
			RemoveFrontPage(abFreeMemory);
		}
		--m_count;
	}

	while (m_frontPage) {
		RemoveFrontPage(abFreeMemory);
	}

	m_backPage = 0;
	m_back = 0;
	m_front = 0;
	m_tailLink = &m_frontPage;

	if (abFreeMemory) {
		while (m_freePages) {
			PointerQueuePage* next = m_freePages->m_next;
			BSTObjectArenaScrapAlloc_Deallocate(m_freePages);
			m_freePages = next;
		}
	}
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140304480  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Clear {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 32 pointers, then the link to the next page.
struct PointerQueuePage
{
	NiPointer<NiRefObject>      m_items[32];  // 000
	PointerQueuePage* m_next;       // 100
};

// A queue of reference-counted pointers kept in a chain of pages, with a list of spare pages for reuse.
struct PointerQueue
{
	void*                        unk00;       // 00
	PointerQueuePage*  m_frontPage; // 08
	PointerQueuePage** m_tailLink;  // 10
	PointerQueuePage*  m_backPage;  // 18
	PointerQueuePage*  m_freePages; // 20
	NiPointer<NiRefObject>*      m_back;      // 28
	NiPointer<NiRefObject>*      m_front;     // 30
	unsigned int                 m_count;     // 38

	void BSTObjectArenaScrapAlloc_Deallocate(PointerQueuePage* a_page);

	void RemoveFrontPage(bool a_freeMemory)
	{
		PointerQueuePage* next = m_frontPage->m_next;
		if (m_frontPage == m_backPage) { m_back = 0; m_front = 0; m_tailLink = &m_frontPage; m_backPage = 0; }
		else { m_front = next->m_items; }
		if (a_freeMemory) { BSTObjectArenaScrapAlloc_Deallocate(m_frontPage); }
		else { m_frontPage->m_next = m_freePages; m_freePages = m_frontPage; }
		m_frontPage = next;
	}

	void BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Clear(bool a_freeMemory);
};

// Empties the queue: releases every pointer front to back, returns each emptied page to the spare list (or frees it
// when a_freeMemory is set), then resets the queue and, when a_freeMemory is set, frees the spare pages too.
void PointerQueue::BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Clear(bool abFreeMemory)
{
	while (m_count) {
		m_front->Release();
		++m_front;
		if (m_front >= m_frontPage->m_items + 32) {
			RemoveFrontPage(abFreeMemory);
		}
		--m_count;
	}

	while (m_frontPage) {
		RemoveFrontPage(abFreeMemory);
	}

	m_backPage = 0;
	m_back = 0;
	m_front = 0;
	m_tailLink = &m_frontPage;

	if (abFreeMemory) {
		while (m_freePages) {
			PointerQueuePage* next = m_freePages->m_next;
			BSTObjectArenaScrapAlloc_Deallocate(m_freePages);
			m_freePages = next;
		}
	}
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1403045e0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Clear {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Clear(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140304730  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_NiPointer_NiAVObject {

struct SmartPointerQueue;
void BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject(SmartPointerQueue* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_NiPointer_NiAVObject(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue::BSTObjectArena_ClearFront_NiPointer_NiAVObject(bool abFreeMemory)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject(this, abFreeMemory);
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_NiPointer_NiAVObject

// @f4 0x140304790  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ClearFront {

struct SmartPointerQueue;
void BSTObjectArena_RemoveHeadPage_NiPointer_NiNode(SmartPointerQueue* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ClearFront(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue::BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage_NiPointer_NiNode(this, abFreeMemory);
	--m_count;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x1403047f0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_ClearFront {
struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem(ChunkQueue* q, bool abFreeMemory)
{
    q->curItem += 1;
    Page* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x1403048a0  shared/tesforms/objects/BGSStaticCollection.cpp:122
namespace ns_BGSStaticCollection_RootFacade_CopyMembers {
// Stand-in pointee with an atomic refcount at +0x00 (lock-inc'd here).  src: reasoned
class HandleArray {
public:
    volatile long refCount;
};

// Stand-in owner of BGSStaticCollection_RootFacade_CopyMembers.  src: reasoned (staging file, no RTTI for it yet)
class RootFacade {
public:
    uint8_t          unknown_00[0x1C0];
    HandleArray* spHandleA;   // +0x1C0, refcounted pointer
    uint64_t         RootHandle;   // +0x1C8, copied by the tail call

    void BGSStaticCollection_RootFacade_CopyMembers(RootFacade* other);
};

// Placeholder callees (Q9 debt): bound by address, signatures inferred from this call site.
extern void BSFadeNode_CopyMembers(RootFacade* holder);
extern void BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection(HandleArray* thing);
extern void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager(void* destField, void* srcField);

void RootFacade::BGSStaticCollection_RootFacade_CopyMembers(RootFacade* apDest)
{
    BSFadeNode_CopyMembers(this);
    HandleArray* src = spHandleA;
    HandleArray* old = apDest->spHandleA;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        apDest->spHandleA = src;
        BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection(old);
    }
    return BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager(&apDest->RootHandle, &RootHandle);
}
}   // namespace ns_BGSStaticCollection_RootFacade_CopyMembers

// @f4 0x140304900  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSStaticCollection_37_Create {
extern uint8_t BGSStaticCollection_vftable_TESBoundObject[];
extern uint8_t BGSStaticCollection_vftable_BGSModelMaterialSwap[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void TESBoundObject_ctor(uint64_t);
void BGSModelMaterialSwap_ctor(uint64_t);

uint64_t * ConcreteFormFactory_BGSStaticCollection_37_Create(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0xb0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    TESBoundObject_ctor((uint64_t)(destination1));
    BGSModelMaterialSwap_ctor((uint64_t)(destination1 + 0xd));
    *destination1 = (uint64_t)BGSStaticCollection_vftable_TESBoundObject;
    *(uint8_t *)((int64_t)destination1 + 0x1a) = 0x25;
    destination1[0xd] = (uint64_t)BGSStaticCollection_vftable_BGSModelMaterialSwap;
    destination1[0x15] = 0;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_ConcreteFormFactory_BGSStaticCollection_37_Create

// @f4 0x140304990  shared/tesforms/objects/BGSStaticCollection.cpp:113
namespace ns_BGSStaticCollection_RootFacade_CreateClone {
// The derived vtable of the created facade.  src: RTTI
extern "C" char BGSStaticCollection_RootFacade_vftable[];

// The memory manager's one-time construction flag.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// The engine memory manager singleton.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer[];

// Builds the memory manager on first use.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* manager, void* once);

// Allocates a block through the memory manager.  src: traced callee
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t align, bool flag);

// Initialises the new facade and copies the base from the source.
// src: traced callee
extern "C" void BSFadeNode_ctor(void* facade);
extern "C" void BSFadeNode_CopyMembers(void* self, void* facade, void* arg);

// Releases the replaced reference.  src: traced callee
extern "C" void BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection(void* object);

// Copies the second reference member.  src: traced callee
extern "C" void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager(void* dest, void* source);

// A reference-counted object: the count leads the object.
// src: reasoned name
struct RefCounted {
    volatile long count;  // 0x00
};

// A facade owning two reference members at 0x1c0 and 0x1c8.  src: reasoned name
struct RootFacade {
    void* vtable;            // 0x000
    uint8_t pad08[0x1b8];    // 0x008
    void* spHandleA_pPtr;          // 0x1c0
    void* RootHandle_pEntry;          // 0x1c8
};

// Creates a copy of the facade and fills it from the source.
// src: reasoned name
RootFacade* RootFacade_Clone(RootFacade* self, void* arCloning)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    RootFacade* facade = (RootFacade*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1d0, 0x10, true);
    if (facade != NULL) {
        BSFadeNode_ctor(facade);
        void*& vtable = facade->vtable;
        vtable = BGSStaticCollection_RootFacade_vftable;
        facade->spHandleA_pPtr = NULL;
        facade->RootHandle_pEntry = NULL;
    } else {
        facade = NULL;
    }

    BSFadeNode_CopyMembers(self, facade, arCloning);

    void* source = self->spHandleA_pPtr;
    void* old = facade->spHandleA_pPtr;
    if (source != old) {
        if (source != NULL)
            _InterlockedIncrement(&((RefCounted*)source)->count);
        facade->spHandleA_pPtr = source;
        BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection(old);
    }

    BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager(&facade->RootHandle_pEntry, &self->RootHandle_pEntry);
    return facade;
}
}   // namespace ns_BGSStaticCollection_RootFacade_CreateClone

// @f4 0x140304a70  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSStaticCollection {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSStaticCollection(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSStaticCollection

// @f4 0x140304ac0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_DestructItems {
struct Element96 { char bytes[0x60]; };
void BSMeshCombiner_DescEntry_dtor(Element96* e);
struct Element96Array { Element96* data; void DestroyRange(uint32_t index, uint32_t count); };
void Element96Array::DestroyRange(uint32_t aiStartIndex, uint32_t aiCount) { Element96* p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) BSMeshCombiner_DescEntry_dtor(&p[i]); }
}   // namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_DestructItems

// @f4 0x140304b00  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_DestructItems {
// BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_DestructItems: destroys a run of entries of an array (from the given position, the given count): each entry's object
// pointer lets go of its reference. NiRefObject and NiPointer are private stand-ins with CommonLibF4's names
// (NiRefObject.h, NiSmartPointer.h); the array and its entries are in own words.



struct ObjectEntry
{
    NiPointer<NiRefObject> object;
    uint8_t unknown008[0x8];
};

struct ObjectEntryArray
{
    void BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_DestructItems(uint32_t index, uint32_t count);

    ObjectEntry* data;
};

void ObjectEntryArray::BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    ObjectEntry* first = data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
        first[i].~ObjectEntry();
}
}   // namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_DestructItems

// @f4 0x140304b50  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_DestructItems {
struct NiRefObject  // src: reasoned
{
	virtual ~NiRefObject() {}
	virtual void DeleteThis() {}
	long m_uiRefCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &m_uiRefCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

template <typename T>
struct RefPtr  // src: reasoned
{
	T* ptr;

	~RefPtr()
	{
		if ( ptr )
		{
			ptr->DecRef();
		}
	}
};

template <typename T>
struct ArrayView  // src: reasoned
{
	T* data;

	void BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_DestructItems( uint32_t startIndex, uint32_t count );  // src: reasoned
};

template <typename T>
void ArrayView<T>::BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_DestructItems( uint32_t aiStartIndex, uint32_t aiCount )
{
	T* item = &data[aiStartIndex];
	for ( uint32_t i = 0; i < aiCount; ++i )
	{
		item->~T();
		++item;
	}
}

template void ArrayView< RefPtr<NiRefObject> >::BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_DestructItems( uint32_t startIndex, uint32_t count );
}   // namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_DestructItems

// @f4 0x140304ba0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_NiNode {
class NiNode;
namespace BSModelDB { struct DBTraits; }
namespace BSResource {
template<class Value, class Args> class Entry;
template<class Traits> class EntryDB;
template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
typedef EntryDB<BSModelDB::DBTraits> ModelDB;
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
template<class T> class EntryQueue {
    unsigned lock;
    T* head;
    T** tail;
public:
    void Push(T*) throw();
};
template<class T, unsigned Count> struct EntryBucketQueue {
    EntryQueue<T> Buckets[Count];
    volatile unsigned uiStep;
    void PushAbsolute(T* apEntry, unsigned step) {
        Buckets[step % Count].Push(apEntry);
    }
    void Push(T* apEntry, unsigned auiStepDelay) {
        PushAbsolute(apEntry, uiStep + auiStepDelay);
    }
};
template<> class EntryDB<BSModelDB::DBTraits> {
    unsigned char databaseInterface[0x100];
    unsigned char baseState[0x80];
    unsigned char ECache[0x80];
    unsigned char EStreamer[0x88500];
public:
    EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
};
}
extern BSResource::ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::ModelEntry*) throw();

namespace BSResource {
template<class T, class DB> class RHandleType {
    T* pEntry;
public:
    ~RHandleType() {
        T* entry = pEntry;
        if (entry) {
            DB* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
                db->ReleaseQueue.Push(entry, 511);
            }
        }
    }
};
}
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::ModelDB> ModelHandle;
template<>
// src: PC_PDB_2019 0x140304ba0
void BSTArray<ModelHandle, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    ModelHandle* next = static_cast<ModelHandle*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ModelHandle();
}
}   // namespace ns_BSTArray_DestructItems_NiNode

// @f4 0x140304cc0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2

// @f4 0x140304d20  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSStaticCollection {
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

bool BSTScatterTableBase_GetAtImpl_BGSStaticCollection(HashTable *table, const void **aKey, uint64_t *aValue)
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSStaticCollection

// @f4 0x140304dc0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSStaticCollection_37_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSStaticCollection factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSStaticCollectionFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x25);
}
}   // namespace ns_ConcreteFormFactory_BGSStaticCollection_37_GetFormID

// @f4 0x140304dd0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSStaticCollection_37_GetFormName {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_BGSStaticCollection_37_GetFormName(const Object* object)
{
    return object->value;
}
}   // namespace ns_ConcreteFormFactory_BGSStaticCollection_37_GetFormName

// @f4 0x140304de0  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_BGSStaticCollection_REF_COL_DATA_GetItem(void* self) { return self; }

// @f4 0x140304df0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSStaticCollection {
// BSTScatterTableEntry<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>: one slot of the hash table.
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry {
    void* key;
    void* value;
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* next;
};

// BSTScatterTableKernel for keys TESBoundObject* and values BSSimpleList<BGSStaticCollection::REF_COL_DATA>*: the counts of a hash table.
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* BSTScatterTableKernel_GetNewEntry_BGSStaticCollection(TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSStaticCollection(TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* apTable)
{
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSStaticCollection

// @f4 0x140304e60  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSStaticCollection factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSStaticCollectionFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectCategory

// @f4 0x140304e70  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectName {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectName(const Object* object)
{
    return object->value;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectName

// @f4 0x140304e80  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSStaticCollection factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSStaticCollectionFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x45);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectType

// @f4 0x140304e90  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_TESBoundObject {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_TESBoundObject(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESBoundObject

// @f4 0x140304eb0  shared/tesforms/objects/BGSStaticCollection.cpp:68
namespace ns_BGSStaticCollection_RootFacade_GetRTTI {
// src: reasoned name

extern unsigned char BGSStaticCollection_RootFacade_ms_RTTI[];

void* BGSStaticCollection_RootFacade_GetRTTI()
{
    return BGSStaticCollection_RootFacade_ms_RTTI;
}
}   // namespace ns_BGSStaticCollection_RootFacade_GetRTTI

// @f4 0x140304ec0  gamebryo/corelibs/nimain/NiAVObject.inl:334
namespace ns_NiAVObject_GetWorldScale {
struct NiAVObject {
    char m_pad_0x0[0xac];
    float m_kWorld_m_fScale;
    float GetWorldScale();
};

float NiAVObject::GetWorldScale() { return m_kWorld_m_fScale; }
}   // namespace ns_NiAVObject_GetWorldScale

// @f4 0x140304ed0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESBoundObject_Hash_BGSStaticCollection {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_TESBoundObject_Hash_BGSStaticCollection(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESBoundObject_Hash_BGSStaticCollection

// @f4 0x140304f40  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_RHandleType {
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_RHandleType(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_RHandleType

// @f4 0x140304fa0  bsshader/BSFadeNode.h:85
namespace ns_BSFadeNode_IsFadeNode {
class BGSStaticCollection
{
public:
    class RootFacade;
};

BGSStaticCollection::RootFacade* BSFadeNode_IsFadeNode(BGSStaticCollection::RootFacade* self)
{
    return self;
}
}   // namespace ns_BSFadeNode_IsFadeNode

// @f4 0x140304fb0  bsshader/BSFadeNode.h:88
// Virtual slot 68 of BGSStaticCollection::RootFacade: always reports zero.
int BSFadeNode_IsLeafAnimNode_BGSStaticCollection()
{
    return 0;
}

// @f4 0x140304fc0  bsshader/BSFadeNode.h:87
// Virtual slot 69 of BGSStaticCollection::RootFacade: a no-op that returns 0.
int BSFadeNode_IsLeafAnimNode_BGSStaticCollection_2() { return 0; }

// @f4 0x140304fd0  bsshader/BSFadeNode.h:86
namespace ns_BSFadeNode_IsTreeNode {
class BGSStaticCollection
{
public:
    class RootFacade;
};

int BSFadeNode_IsTreeNode(const BGSStaticCollection::RootFacade*)
{
    return 0;
}
}   // namespace ns_BSFadeNode_IsTreeNode

// @f4 0x140304fe0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSStaticCollection {
void BSTScatterTableKernel_NoOpFunctor_BGSStaticCollection()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSStaticCollection

// @f4 0x140304ff0  bscore/BSTObjectArena.h:66
void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x140305000  bscore/BSTObjectArena.h:66
void* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x140305010  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0x80); }
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x140305020  bscore/BSTObjectArena.h:68
void* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x140305030  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_PageEndT(Obj* apPage) { return (Obj*)(apPage + 0x80); }
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x140305040  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QEmpty

// @f4 0x140305050  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QEmpty

// @f4 0x140305060  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QEmpty

// @f4 0x140305070  gamebryo/corelibs/nimain/NiAVObject.h:161
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t NiAVObject_QIsMeshLOD() const;
};

// The 1-bit field at bit 12.
uint32_t Flags::NiAVObject_QIsMeshLOD() const
{
    return (bits >> 12) & 1;
}

// @f4 0x140305080  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_TESBoundObject(void* self) { return self; }

// @f4 0x140305090  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESBoundObject(void* self) { return self; }

// @f4 0x1403050a0  bshavok/bhkNPCollisionObject.h:192
struct bhkNPCollisionObject
{
    uint8_t unk00[0x20];
    uint64_t spSystem; // 0x20
    uint64_t QPhysicsSystem() const;
};

// Returns the 64-bit field at offset 0x20.
uint64_t bhkNPCollisionObject::QPhysicsSystem() const
{
    return spSystem;
}

// @f4 0x1403050b0  gamebryo/corelibs/nimain/NiCloningProcess.h:157
// A record of 32-bit values; only the field at offset 0x68 is read here.
struct ScaledRecord {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
};

// Returns the record's field at offset 0x68.
float NiCloningProcess_QScaleU(ScaledRecord* record)
{
    return record->unk68;
}

// @f4 0x1403050c0  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BGSStaticCollection(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x1403050d0  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QSize(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x1403050e0  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QSize(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x1403050f0  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QSize(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x140305100  bscore/BSTScatterTable.h:1243
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSStaticCollection(const Record* record)
{
    return record->unk04 - record->unk08;
}

// @f4 0x140305110  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESBoundObject {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSStaticCollection[];

void* BSTScatterTableKernel_QTerminatorAddr_TESBoundObject()
{
    return BSTScatterTableKernel_deadbeef_BGSStaticCollection;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESBoundObject

// @f4 0x140305120  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESBoundObject {
struct Object
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* BSTScatterTableDefaultKVStorage_QValue_TESBoundObject(Object* object)
{
    return &object->value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESBoundObject

// @f4 0x140305130  bscore/BSTScatterTable.h:78
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESBoundObject(UnkObject* self) {
    return &self->unk08;
}

// @f4 0x140305140  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSStaticCollection {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BGSStaticCollection(unsigned char* table)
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
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSStaticCollection
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140305270  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection {
// BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection: drops one reference to a shared array block. The last reference clears the
// array, tears down its count and allocator, and returns the block to the pool.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct ArrayAllocator
{
    void* data;
    unsigned int capacity;
};


void BSTArrayHeapAllocator_dtor(ArrayAllocator* a_alloc);
void BSTArrayBase_dtor(ArrayCount* a_count);

struct SharedArray
{
    ArrayAllocator alloc;
    ArrayCount count;
};

void BSTArray_Clear_NiNode(SharedArray* a_array, bool a_freeMemory);

struct HandleArray
{
    volatile long refCount;
    SharedArray HandleA;
};

void BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection(HandleArray* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->refCount) == 0) {
        BSTArray_Clear_NiNode(&apPtr->HandleA, true);
        BSTArrayBase_dtor(&apPtr->HandleA.count);
        BSTArrayHeapAllocator_dtor(&apPtr->HandleA.alloc);
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection

// @f4 0x1403052e0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSSimpleList {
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
void BSTScatterTableKernel_ConditionalRemoveAt_BSSimpleList(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSSimpleList(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSSimpleList(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSSimpleList

// @f4 0x140305330  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSSimpleList {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSSimpleList(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSSimpleList(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSSimpleList(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSSimpleList

// @f4 0x140305350  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_RemoveAll {
// src: PC_PDB_2019 0x140305350


// NiPoint3::ZERO (built at startup)
extern const NiPoint3 NiPoint3_ZERO;

class BGSStaticCollection
{
public:
    struct REF_COL_DATA
    {
        REF_COL_DATA() : kLocation(NiPoint3_ZERO), kAngle(NiPoint3_ZERO), fScale(-1.0f) {}

        NiPoint3 kLocation;
        NiPoint3 kAngle;
        float    fScale;
    };
};

void BSSimpleList_BGSStaticCollection_REF_COL_DATA_scalar_deleting_dtor(BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apNode, unsigned int auiFlags);

// BSSimpleList<BGSStaticCollection::REF_COL_DATA>::RemoveAll (member of the shared template, written free)
void BSSimpleList_BGSStaticCollection_REF_COL_DATA_RemoveAll(BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList, void (*apDeallocateFn)(BSSimpleList<BGSStaticCollection::REF_COL_DATA>*, void*), void* apArg)
{
    while (apList->m_pkNext)
    {
        BSSimpleList<BGSStaticCollection::REF_COL_DATA>* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        if (apDeallocateFn)
            apDeallocateFn(apList->m_pkNext, apArg);
        else if (apList->m_pkNext)
            BSSimpleList_BGSStaticCollection_REF_COL_DATA_scalar_deleting_dtor(apList->m_pkNext, 1);
        apList->m_pkNext = pNext;
    }
    apList->m_item = BGSStaticCollection::REF_COL_DATA();
}
}   // namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_RemoveAll

// @f4 0x140305410  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject

// @f4 0x140305490  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_NiNode {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_NiPointer_NiNode(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_NiNode

// @f4 0x140305510  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(Object* object, bool abFreeMemory)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x140305590  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSSimpleList {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_BSSimpleList(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(HashedNameTable* table, const char** aKey)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_BSSimpleList(table, table->buckets, hash, aKey, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSSimpleList

// @f4 0x1403055e0  bsresource/BSResourceEntryDB.h:1483
struct Resource;
struct ResourceKey;
struct ResourceCache;
struct ResourcePtr
{
    Resource* resource;
};

typedef void (*ResourceInitializer)(Resource* resource);

Resource* BSResource_REntryCache_Acquire_NiNode_BSModelDB(ResourceCache* cache, const ResourceKey& key, ResourceInitializer initialize);
void BSResource_REntryCache_NoOpFunctor_NiNode(Resource* resource);
ResourcePtr* BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(ResourcePtr* pointer, Resource* replacement);
uint32_t BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(Resource* resource);

struct ResourceManager
{
    ResourceCache* Cache()
    {
        const size_t cacheOffset = 0x180;
        return reinterpret_cast<ResourceCache*>(reinterpret_cast<char*>(this) + cacheOffset);
    }

    uint32_t BSResource_EntryDB_BSModelDB_DBTraits_RequestUserCreate(const ResourceKey& key, ResourcePtr& output);
};

uint32_t ResourceManager::BSResource_EntryDB_BSModelDB_DBTraits_RequestUserCreate(const ResourceKey& key, ResourcePtr& output)
{
    const uint32_t missingResource = 8;
    uint32_t status = missingResource;
    Resource* resource = BSResource_REntryCache_Acquire_NiNode_BSModelDB(Cache(), key, BSResource_REntryCache_NoOpFunctor_NiNode);
    if (resource)
    {
        if (output.resource == resource)
            BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(&output, 0);
        status = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(resource);
    }
    BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(&output, resource);
    return status;
}

// @f4 0x140305650  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1403056e0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140305770  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140305800  bscore/BSTObjectArena.h:72
// One 32-entry block of a ChunkedQueue.
struct ChunkedQueueBlock {
    uint32_t items[32];
    ChunkedQueueBlock* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue {
    ChunkedQueueAllocator allocator;
    ChunkedQueueBlock** tailLink;
    ChunkedQueueBlock* writeBlock;
    ChunkedQueueBlock* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock* headBlock;
    uint32_t count;

    uint32_t* AddEntry();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue::AddEntry()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}

// @f4 0x1403058a0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSStaticCollection(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSStaticCollection(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2

// @f4 0x1403059f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSStaticCollection(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSStaticCollection(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_BSSimpleList_BGSStaticCollection_2

// @f4 0x140305ba0  VC/functional:516
namespace ns_std_Func_class_Tidy_TESBoundObject {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_TESBoundObject(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_TESBoundObject

// @f4 0x140305bd0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1429c26b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStaticCollection {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStaticCollection;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStaticCollection(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStaticCollection);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStaticCollection

// @f4 0x1429c26c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStaticCollection {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStaticCollection;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStaticCollection(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStaticCollection);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStaticCollection

// @f4 0x1429c26d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStaticCollection {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStaticCollection;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStaticCollection(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStaticCollection);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStaticCollection

// @f4 0x1429c26e0  shared/tesforms/objects/BGSStaticCollection.cpp:143
namespace ns_init_BGSStaticCollection_RootFacade_ms_RTTI {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void NiRTTI_ctor(void* object, const char* name, void* data);

extern unsigned char BGSStaticCollection_RootFacade_ms_RTTI[];
extern unsigned char BSFadeNode_ms_RTTI[];

void init_BGSStaticCollection_RootFacade_ms_RTTI()
{
    NiRTTI_ctor(BGSStaticCollection_RootFacade_ms_RTTI, "BSFadeNode", BSFadeNode_ms_RTTI);
}
}   // namespace ns_init_BGSStaticCollection_RootFacade_ms_RTTI

// @f4 0x1429c2700  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSStaticCollection[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSStaticCollection()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSStaticCollection, 0);
}

// @f4 0x1429c2710  shared/tesforms/objects/BGSStaticCollection.cpp:58


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bCombineStaticCollectionArtOnClone;   // INISetting "bCombineStaticCollectionArtOnClone:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bCombineStaticCollectionArtOnClone();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCombineStaticCollectionArtOnClone:General": registers it with the INISettingCollection.
// src: STRING "bCombineStaticCollectionArtOnClone:General" (the key of the setting at bCombineStaticCollectionArtOnClone)
void InitINISetting_bCombineStaticCollectionArtOnClone_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bCombineStaticCollectionArtOnClone);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bCombineStaticCollectionArtOnClone);
}

// @f4 0x1429c2770  shared/tesforms/objects/BGSStaticCollection.cpp:56
namespace ns_init_bMergeSCOLHavokShapes {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bMergeSCOLHavokShapes;   // INISetting "bMergeHavokShape:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bMergeSCOLHavokShapes();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bMergeHavokShape:General": registers it with the INISettingCollection.
// src: STRING "bMergeHavokShape:General" (the key of the setting at bMergeSCOLHavokShapes)
void InitINISetting_bMergeHavokShape_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bMergeSCOLHavokShapes);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bMergeSCOLHavokShapes);
}
}   // namespace ns_init_bMergeSCOLHavokShapes

// @f4 0x1429c27d0  shared/tesforms/objects/BGSStaticCollection.cpp:53
namespace ns_init_bUsePreCreatedSCOL {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUsePreCreatedSCOL;   // INISetting "bUsePreCreatedSCOL:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUsePreCreatedSCOL();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUsePreCreatedSCOL:General": registers it with the INISettingCollection.
// src: STRING "bUsePreCreatedSCOL:General" (the key of the setting at bUsePreCreatedSCOL)
void InitINISetting_bUsePreCreatedSCOL_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUsePreCreatedSCOL);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUsePreCreatedSCOL);
}
}   // namespace ns_init_bUsePreCreatedSCOL

// @f4 0x1429c2830  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStaticCollection {
extern float fHk2BSScaleSC_BGSStaticCollection;
extern float fBS2HkScaleSC_BGSStaticCollection;

float init_bhkConvert_fBS2HkScaleSC_BGSStaticCollection()
{
    fBS2HkScaleSC_BGSStaticCollection = 1.0f / fHk2BSScaleSC_BGSStaticCollection;
    return 1.0f / fHk2BSScaleSC_BGSStaticCollection;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStaticCollection

// @f4 0x1429c2850  shared/tesforms/objects/BGSStaticCollection.cpp:51
namespace ns_init_sStaticCollFactory {
extern void* sStaticCollFactory;
extern void* ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sStaticCollFactory();
int atexit_atonexit(void (*apFunc)());

void init_sStaticCollFactory()
{
	IFormFactory_RegisterFormFactory(0x25, &sStaticCollFactory);
	sStaticCollFactory = ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_vftable;
	atexit_atonexit(atexit_sStaticCollFactory);
}
}   // namespace ns_init_sStaticCollFactory

// @f4 0x1429c2880  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStaticCollection {
extern "C" float fBS2HkScaleSC_BGSStaticCollection;
extern "C" float vBS2HkScaleSC_BGSStaticCollection;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSStaticCollection;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSStaticCollection;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSStaticCollection()
{
    float v = fBS2HkScaleSC_BGSStaticCollection;
    vBS2HkScaleSC_BGSStaticCollection = v;
    vBS2HkScaleSC_m128_f32_1_BGSStaticCollection = v;
    vBS2HkScaleSC_m128_f32_2_BGSStaticCollection = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStaticCollection

// @f4 0x1429c28b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStaticCollection {
extern "C" float fHk2BSScaleSC_BGSStaticCollection;
extern "C" float vHk2BSScaleSC_BGSStaticCollection;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSStaticCollection;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSStaticCollection;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSStaticCollection()
{
    float v = fHk2BSScaleSC_BGSStaticCollection;
    vHk2BSScaleSC_BGSStaticCollection = v;
    vHk2BSScaleSC_m128_f32_1_BGSStaticCollection = v;
    vHk2BSScaleSC_m128_f32_2_BGSStaticCollection = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStaticCollection

// @f4 0x142b63610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStaticCollection {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStaticCollection()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStaticCollection

// @f4 0x142b63620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStaticCollection {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStaticCollection()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStaticCollection

// @f4 0x142b63630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStaticCollection {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStaticCollection()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStaticCollection

// @f4 0x142b63640
namespace ns_atexit_bCombineStaticCollectionArtOnClone {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bCombineStaticCollectionArtOnClone:General".
extern SettingT<INISettingCollection> bCombineStaticCollectionArtOnClone;

// Exit-time destructor of the INI setting "bCombineStaticCollectionArtOnClone:General".  src: STRING "bCombineStaticCollectionArtOnClone:General" (the setting's key)
void DestroyINISetting_bCombineStaticCollectionArtOnClone_General()
{
    bCombineStaticCollectionArtOnClone.~SettingT();
}
}   // namespace ns_atexit_bCombineStaticCollectionArtOnClone

// @f4 0x142b63680
namespace ns_atexit_bMergeSCOLHavokShapes {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bMergeHavokShape:General".
extern SettingT<INISettingCollection> bMergeSCOLHavokShapes;

// Exit-time destructor of the INI setting "bMergeHavokShape:General".  src: STRING "bMergeHavokShape:General" (the setting's key)
void DestroyINISetting_bMergeHavokShape_General()
{
    bMergeSCOLHavokShapes.~SettingT();
}
}   // namespace ns_atexit_bMergeSCOLHavokShapes

// @f4 0x142b636c0
namespace ns_atexit_bUsePreCreatedSCOL {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUsePreCreatedSCOL:General".
extern SettingT<INISettingCollection> bUsePreCreatedSCOL;

// Exit-time destructor of the INI setting "bUsePreCreatedSCOL:General".  src: STRING "bUsePreCreatedSCOL:General" (the setting's key)
void DestroyINISetting_bUsePreCreatedSCOL_General()
{
    bUsePreCreatedSCOL.~SettingT();
}
}   // namespace ns_atexit_bUsePreCreatedSCOL
