// Functions of shared/tesforms/objects/TESObjectSTAT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/IFormFactory.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/PoolState.h"
#include "shared/ScrapBuffer.h"
#include "shared/BGSNavmeshableObject.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "types/BGSMaterialObject.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSLocationRefType.h"
#include "types/NavMesh.h"
#include "types/TESObjectSTATData.h"
#include "types/BSFadeNode.h"

// @f4 0x140346230  shared/tesforms/objects/TESObjectSTAT.cpp:197
namespace ns_TESObjectSTATData_LoadFrom {
class BGSMaterialObject;

namespace BSStreamer
{
class ScrapAllocator {};

template <class A> class BaseT
{
public:
    char pad00[0x10];
    mutable const uint8_t* pCurrent;    // 0x10
    uint16_t usVersion;                 // 0x18
    char pad1a[6];
};

class ScrapStreamer : public BaseT<ScrapAllocator>
{
public:
    template <class T> const ScrapStreamer& operator>>(T& arValue) const
    {
        uint8_t* pDest = (uint8_t*)&arValue;
        for (uint32_t i = 0; i < sizeof(T); ++i)
            pDest[i] = *pCurrent++;
        return *this;
    }
};
}

struct TESObjectSTATData
{
    void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

    BGSMaterialObject* pMaterialObj;    // 0x00
    float fMaterialThresholdAngle;      // 0x08
    float fLeafAmplitude;               // 0x0c
    float fLeafFrequency;               // 0x10
};

// src: PC_PDB_2019 0x140346230
void TESObjectSTATData::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
    uint32_t uiid = 0;
    arStreamer >> fMaterialThresholdAngle;
    arStreamer >> uiid;
    if (arStreamer.usVersion >= 107)
    {
        arStreamer >> fLeafAmplitude;
        arStreamer >> fLeafFrequency;
    }
    pMaterialObj = (BGSMaterialObject*)(uint64_t)uiid;
}
}   // namespace ns_TESObjectSTATData_LoadFrom

// @f4 0x140346350  shared/tesforms/objects/TESObjectSTAT.cpp:64
namespace ns_TESObjectSTAT_ctor {
class TESBoundObject
{
public:
    TESBoundObject() throw();
    virtual ~TESBoundObject();
    unsigned char pad08[0x12];
    unsigned char formType;       // 0x1a
    unsigned char pad1b[0x4d];
};

class BGSModelMaterialSwap
{
public:
    BGSModelMaterialSwap() throw();
    virtual ~BGSModelMaterialSwap();
    unsigned char pad08[0x38];
};

class BGSPropertySheet
{
public:
    BGSPropertySheet() throw() : pProperties(0) {}
    virtual ~BGSPropertySheet();
    void* pProperties;
};

class BGSForcedLocRefType
{
public:
    BGSForcedLocRefType() throw();
    virtual ~BGSForcedLocRefType();
    unsigned char pad08[8];
};


struct TESObjectSTATData
{
    TESObjectSTATData() throw() : pMaterialObj(0), fMaterialThresholdAngle(90.0f), fLeafAmplitude(1.0f), fLeafFrequency(1.0f) {}
    BGSMaterialObject* pMaterialObj;
    float fMaterialThresholdAngle;
    float fLeafAmplitude;
    float fLeafFrequency;
    unsigned int pad;
};

// src: PC_PDB_2019 0x140346350
class TESObjectSTAT : public TESBoundObject, public BGSModelMaterialSwap, public BGSPropertySheet, public BGSForcedLocRefType, public BGSNavmeshableObject
{
public:
    TESObjectSTAT() throw();
    virtual ~TESObjectSTAT();
    TESObjectSTATData data;
};

TESObjectSTAT::TESObjectSTAT() throw()
{
    formType = 0x24;
}
}   // namespace ns_TESObjectSTAT_ctor

// @f4 0x140346420  shared/tesforms/objects/TESObjectSTAT.cpp:75
namespace ns_TESObjectSTAT_dtor {
extern "C" void* TESObjectSTAT_vftable_TESBoundObject;
extern "C" void* TESObjectSTAT_vftable_BGSModelMaterialSwap;
extern "C" void* TESObjectSTAT_vftable_BGSPropertySheet;
extern "C" void* TESObjectSTAT_vftable_BGSForcedLocRefType;
extern "C" void* BaseFormComponent_vftable;
extern "C" void BGSPropertySheet_dtor(void* self);
extern "C" void BGSModelMaterialSwap_dtor(void* self);
extern "C" void TESBoundObject_dtor(void* self);

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct TESObjectSTAT {
    void* vtbl00;
    uint8_t unk08[0x60];
    void* vtbl68;
    uint8_t unk70[0x38];
    void* vtbl_a8;
    uint8_t unk_b0[8];
    void* vtbl_b8;
    uint8_t unk_c0[8];
    void* spEmbeddedNavmesh;
};

extern "C" void TESObjectSTAT_dtor(TESObjectSTAT* self)
{
    self->vtbl00 = &TESObjectSTAT_vftable_TESBoundObject;
    self->vtbl68 = &TESObjectSTAT_vftable_BGSModelMaterialSwap;
    self->vtbl_a8 = &TESObjectSTAT_vftable_BGSPropertySheet;
    self->vtbl_b8 = &TESObjectSTAT_vftable_BGSForcedLocRefType;
    RefCounted* rc = static_cast<RefCounted*>(self->spEmbeddedNavmesh);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            delete reinterpret_cast<NavMesh*>(rc);
        }
    }
    self->vtbl_b8 = &BaseFormComponent_vftable;
    BGSPropertySheet_dtor(&self->vtbl_a8);
    BGSModelMaterialSwap_dtor(&self->vtbl68);
    TESBoundObject_dtor(self);
}
}   // namespace ns_TESObjectSTAT_dtor

// @f4 0x1403464c0  shared/tesforms/objects/TESObjectSTAT.cpp:83
namespace ns_TESObjectSTAT_Load {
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
class BGSPropertySheet
{
public:
    virtual ~BGSPropertySheet();
    static void Load(BGSPropertySheet* sheet, TESFile* file);

    void* m_properties;     // 08
};


// src: RTTI (BGSForcedLocRefType)
class BGSForcedLocRefType
{
public:
    virtual ~BGSForcedLocRefType();

    BGSLocationRefType* m_forcedType;   // 08 FTYP
};

// src: symbol map (BGSNavmeshableObject::LoadEmbeddedNavmesh)
class BGSNavmeshableObject
{
public:
    void LoadEmbeddedNavmesh(TESFile* file);

    NavMesh* m_navmesh;        // 00
};



// src: RTTI (TESObjectSTAT)
class TESObjectSTAT : public TESBoundObject, public TESModel, public BGSPropertySheet, public BGSForcedLocRefType,
                      public BGSNavmeshableObject
{
public:
    virtual bool Load(TESFile* file);

    TESObjectSTATData m_data;       // d0 DNAM
};

// src: symbol map (TESObjectSTAT::Load)
bool TESObjectSTAT::Load(TESFile* apFile)
{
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
            BGSLocalizedString temp;
            temp.BGSLocalizedString_ctor();
            temp.LoadChunk(*apFile);
            TESFullName_SetSparseFullName(this, temp);
            temp.BSFixedStringCS_dtor();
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
            uint32_t formID = 0;
            apFile->GetChunkData(&formID, sizeof(formID));
            static_cast<TESModel*>(this)->m_materialSwap = (BGSMaterialSwap*)(uintptr_t)formID;
            break;
        }
        case CHUNK_PRPS:
            BGSPropertySheet::Load(this, apFile);
            break;
        case CHUNK_FTYP: {
            uint32_t formID = 0;
            apFile->GetChunkData(&formID, sizeof(formID));
            m_forcedType = (BGSLocationRefType*)(uintptr_t)formID;
            break;
        }
        case CHUNK_DNAM:
            apFile->GetChunkDataStructStream(m_data);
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
        LoadEmbeddedNavmesh(apFile);
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    return true;
}
}   // namespace ns_TESObjectSTAT_Load

// @f4 0x140346830  shared/tesforms/objects/TESObjectSTAT.cpp:131
namespace ns_TESObjectSTAT_InitItemImpl {
class TESFile;

// The base of every game record.  src: modding community (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    bool IsDeleted() const { return ((formFlags >> 3) & 1) != 0; }

    uint64_t SourceFiles_pArray;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t unk1b;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

class TESObjectSTAT : public TESForm {
public:
    void TESObjectSTAT_InitItemImpl();
    void TESForm_SetInitialized(bool notify);

    uint8_t unk020[0xb0];
    TESForm* data_pMaterialObj;
};

// Resolves the linked form id read from the plugin (type 0x82 only), then refreshes.
void TESObjectSTAT::TESObjectSTAT_InitItemImpl() {
    if (IsDeleted()) {
        return;
    }
    if (data_pMaterialObj) {
        TESForm* form;
        {
            uint32_t uitempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data_pMaterialObj));
            TESForm::AddCompileIndex(uitempint, GetFile(-1));
            form = TESForm_GetFormByNumericID(uitempint);
        }
        if (form && form->formType == 0x82) {
            data_pMaterialObj = form;
            TESForm_SetInitialized(true);
            return;
        }
        data_pMaterialObj = 0;
    }
    TESForm_SetInitialized(true);
}
}   // namespace ns_TESObjectSTAT_InitItemImpl

// @f4 0x1403468c0  shared/tesforms/objects/TESObjectSTAT.cpp:168
// Does nothing (an empty override or callback).
void TESObjectSTAT_ClearData()
{
}

// @f4 0x1403468d0  shared/tesforms/objects/TESObjectSTAT.cpp:176
void TESForm_SetInGameFormFlags(unsigned __int64, unsigned int, unsigned int);

void TESObjectSTAT_SetIsSkyObject(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	TESForm_SetInGameFormFlags(auiArg0, 0x20, (unsigned char)auiArg1);
}

// @f4 0x1403468f0  shared/tesforms/objects/TESObjectSTAT.cpp:186
struct Flags
{
	char pad00[0x18];
	unsigned char ucLow : 5;
	unsigned char ucField : 1;
};

bool TESObjectSTAT_QIsSkyObject(const Flags* apThis)
{
	return apThis->ucField;
}

// @f4 0x140346900  shared/tesforms/objects/TESObjectSTAT.cpp:210
namespace ns_TESObjectSTAT_Clone3D {
class TESObjectREFR;
extern "C" void TESBoundObject_Clone3D_TESObject(void* self);

struct TESObjectSTAT {
    uint8_t unk00[0xdc];
    uint32_t data_fLeafAmplitude;
    uint32_t data_fLeafFrequency;
};

extern "C" void TESObjectSTAT_Clone3D(TESObjectSTAT* self, TESObjectREFR* apRequester, void** arsp3d)
{
    TESBoundObject_Clone3D_TESObject(self);
    void* p = *arsp3d;
    if (p != nullptr) {
        typedef void* (__fastcall *Fn30)(void*);
        void* r = reinterpret_cast<BSFadeNode*>(p)->IsFadeNode();
        if (r != nullptr) {
            typedef void* (__fastcall *Fn220)(void*);
            void* r2 = reinterpret_cast<BSFadeNode*>(r)->IsLeafAnimNode();
            if (r2 != nullptr) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(r2) + 0x1c4) = self->data_fLeafAmplitude;
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(r2) + 0x1c8) = self->data_fLeafFrequency;
            }
        }
    }
}
}   // namespace ns_TESObjectSTAT_Clone3D

// @f4 0x140346970  shared/tesforms/objects/TESObjectSTAT.cpp:36
namespace ns_GetComponentsTESObjectSTAT {
// GetComponentsTESObjectSTAT  // src: PDB 1.10.155



BaseFormComponent* __fastcall GetComponentsTESObjectSTAT(TESForm* apForm, unsigned int auiType)
{
    if (auiType == 0x524C4643)
    {
        if (apForm != nullptr)
            return (BaseFormComponent*)apForm + 23;
    }
    else if (auiType == 0x534D4D43)
    {
        if (apForm != nullptr)
            return (BaseFormComponent*)apForm + 13;
    }
    else if (auiType == 0x53525043)
    {
        if (apForm != nullptr)
            return (BaseFormComponent*)apForm + 21;
    }
    return nullptr;
}
}   // namespace ns_GetComponentsTESObjectSTAT

// @f4 0x1403469c0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESObjectSTAT_lambda_4865bca1_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1403469d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectSTAT_lambda_4865bca1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectSTAT_lambda_4865bca1_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectSTAT_lambda_4865bca1_operator_call

// @f4 0x140346a50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectSTAT_lambda_3d3fbd40_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectSTAT_lambda_3d3fbd40_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectSTAT_lambda_3d3fbd40_operator_call

// @f4 0x140346ae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectSTAT_lambda_27d86ce5_operator_call {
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

bool TESObjectSTAT_lambda_27d86ce5_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectSTAT_lambda_27d86ce5_operator_call

// @f4 0x140346b30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectSTAT_lambda_27d86ce5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectSTAT_lambda_27d86ce5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESObjectSTAT_lambda_27d86ce5_helper_func_cdecl

// @f4 0x140346bb0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectSTAT_lambda_cdbfddc7_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140346bd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectSTAT_lambda_cdbfddc7_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESObjectSTAT_lambda_cdbfddc7_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectSTAT_lambda_cdbfddc7_helper_func_cdecl

// @f4 0x140346c80  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESObjectSTAT_36_ctor {
class TESObjectSTAT;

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
ConcreteFormFactory<TESObjectSTAT, 36>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(36, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectSTAT_36_ctor

// @f4 0x140346d68
namespace ns_TESObjectSTAT_vector_deleting_dtor {
struct TESObjectSTATPrimaryBase {
    virtual ~TESObjectSTATPrimaryBase();
    char pad[0x60];
};

struct TESObjectSTATSecondaryBase {
    virtual ~TESObjectSTATSecondaryBase();
};

class TESObjectSTAT : public TESObjectSTATPrimaryBase, public TESObjectSTATSecondaryBase {
public:
    // src: RTTI 0x140346d68
    virtual ~TESObjectSTAT();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESObjectSTAT>();
}   // namespace ns_TESObjectSTAT_vector_deleting_dtor

// @f4 0x140346d90
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectSTAT_36_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectSTAT;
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

ConcreteFormFactory<TESObjectSTAT, 36>* ConcreteFormFactory_TESObjectSTAT_36_scalar_deleting_dtor(ConcreteFormFactory<TESObjectSTAT, 36>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectSTAT, 36>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectSTAT_36_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140346e00
namespace ns_ConcreteObjectFormFactory_TESObjectSTAT_36_8_3_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESObjectSTAT_36_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESObjectSTAT; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESObjectSTAT(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESObjectSTAT_36_vftable;
    IFormFactory_UnregisterFormFactory(36);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectSTAT_36_8_3_scalar_deleting_dtor

// @f4 0x140346e70
namespace ns_TESObjectSTAT_scalar_deleting_dtor {
// candidate for TESObjectSTAT_scalar_deleting_dtor (0x140346e70, 85 bytes) - TESObjectSTAT scalar deleting destructor

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void TESObjectSTAT_dtor(__int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

void* TESObjectSTAT_scalar_deleting_dtor(void* self, int flags)
{
    TESObjectSTAT_dtor((__int64)self);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)&MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, (__int64)self, 0);
    }
    return self;
}
}   // namespace ns_TESObjectSTAT_scalar_deleting_dtor

// @f4 0x140346ed0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESObjectSTAT_36_Create {
// Create: ConcreteFormFactory<TESObjectSTAT, 0x24>, virtual function slot 1. Allocates
// a 0xe8-byte TESObjectSTAT from the pool and constructs it; null when the pool is exhausted.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, unsigned __int64 a_size, unsigned int a_alignment, bool a_aligned);

class TESObjectSTAT
{
public:
    unsigned char pad00[0xe8];
};

TESObjectSTAT* TESObjectSTAT_ctor(void* a_memory);

template <class T, int FORM_TYPE>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();

    T* Create();
};

template <class T, int FORM_TYPE>
T* ConcreteFormFactory<T, FORM_TYPE>::Create()
{
    if (MemoryManager_Instance_uiinitFence.state != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false);
    return memory ? TESObjectSTAT_ctor(memory) : 0;
}

template TESObjectSTAT* ConcreteFormFactory<TESObjectSTAT, 0x24>::Create();
}   // namespace ns_ConcreteFormFactory_TESObjectSTAT_36_Create

// @f4 0x140346f20  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESObjectSTAT_36_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectSTAT factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectSTATFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x24);
}
}   // namespace ns_ConcreteFormFactory_TESObjectSTAT_36_GetFormID

// @f4 0x140346f30  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESObjectSTAT_36_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectSTAT_36_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESObjectSTAT_36_GetFormName

// @f4 0x140346f40  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESObjectSTAT_36_8_3_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectSTAT factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectSTATFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectSTAT_36_8_3_GetObjectCategory

// @f4 0x140346f50  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESObjectSTAT_36_8_3_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectSTAT_36_8_3_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectSTAT_36_8_3_GetObjectName

// @f4 0x140346f60  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESObjectSTAT_36_8_3_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectSTAT factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_TESObjectSTAT_36_8_3_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(8);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectSTAT_36_8_3_GetObjectType

// @f4 0x140346f70  shared/tesforms/objects/TESObjectSTAT.h:127
float TESObjectSTAT_QLeafAmplitude(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0xdc);
}

// @f4 0x140346f80  shared/tesforms/objects/TESObjectSTAT.h:129
struct Obj {
    char m_pad_0x0[0xe0];
    float m_value;
};

float TESObjectSTAT_QLeafFrequency(Obj* self) { return self->m_value; }

// @f4 0x140346f90  bsshader/BSLeafAnimNode.h:52
void BSLeafAnimNode_SetFrequency(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x1c8) = value;
}

// @f4 0x140346fa0  bsshader/BSLeafAnimNode.h:48
void BSLeafAnimNode_SetReferenceAmplitude(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x1c4) = value;
}

// @f4 0x1429c64a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObjectSTAT[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectSTAT()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectSTAT, 0);
}

// @f4 0x1429c64b0  shared/tesforms/objects/TESObjectSTAT.cpp:59
namespace ns_init_STATregister {
extern unsigned char STATregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsTESObjectSTAT();

void init_STATregister()
{
    RegisterComponentAccessFunction_ctor(STATregister, 0x24, GetComponentsTESObjectSTAT);
}
}   // namespace ns_init_STATregister

// @f4 0x1429c64d0  shared/tesforms/objects/TESObjectSTAT.cpp:56
extern void* sStaticFactory;
extern void* ConcreteObjectFormFactory_TESObjectSTAT_36_8_3_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sStaticFactory();
int atexit_atonexit(void (*apFunc)());

void init_sStaticFactory()
{
	IFormFactory_RegisterFormFactory(0x24, &sStaticFactory);
	sStaticFactory = ConcreteObjectFormFactory_TESObjectSTAT_36_8_3_vftable;
	atexit_atonexit(atexit_sStaticFactory);
}
