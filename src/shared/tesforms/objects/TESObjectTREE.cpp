// Functions of shared/tesforms/objects/TESObjectTREE in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/ScrapBuffer.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/OBJ_TREE.h"

// @f4 0x140346fb0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESObjectTREE_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140346fd0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESObjectTREE_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESObjectTREE_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140347010  shared/tesforms/objects/TESObjectTREE.cpp:72
namespace ns_TESObjectTREE_ctor {
uint64_t TESBoundObject_ctor();
uint64_t BGSModelMaterialSwap_ctor(uint64_t);
uint64_t BGSLocalizedString_ctor(uint64_t);
uint64_t TESProduceForm_ctor(uint64_t);

extern unsigned char TESFullName_vftable[];
extern unsigned char TESObjectTREE_vftable_TESBoundObject[];
extern unsigned char TESObjectTREE_vftable_BGSModelMaterialSwap[];
extern unsigned char TESObjectTREE_vftable_TESFullName[];
extern unsigned char TESObjectTREE_vftable_TESProduceForm[];

uint64_t TESObjectTREE_ctor(uint64_t self)
{
    TESBoundObject_ctor();
    BGSModelMaterialSwap_ctor(self + 0x68);
    *reinterpret_cast<uint64_t*>(self + 0xa8) = reinterpret_cast<uintptr_t>(TESFullName_vftable);
    BGSLocalizedString_ctor(self + 0xb0);
    TESProduceForm_ctor(self + 0xb8);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESObjectTREE_vftable_TESBoundObject);
    *reinterpret_cast<uint64_t*>(self + 0x108) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x68) = reinterpret_cast<uintptr_t>(TESObjectTREE_vftable_BGSModelMaterialSwap);
    *reinterpret_cast<uint8_t*>(self + 0x1a) = 0x28;
    *reinterpret_cast<uint64_t*>(self + 0xa8) = reinterpret_cast<uintptr_t>(TESObjectTREE_vftable_TESFullName);
    *reinterpret_cast<uint32_t*>(self + 0xd8) = 0x3f800000;
    *reinterpret_cast<uint64_t*>(self + 0xb8) = reinterpret_cast<uintptr_t>(TESObjectTREE_vftable_TESProduceForm);
    *reinterpret_cast<uint32_t*>(self + 0xdc) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0xe0) = 0x3cf5c28f;
    *reinterpret_cast<uint32_t*>(self + 0xe4) = 0x3f19999a;
    *reinterpret_cast<uint32_t*>(self + 0xe8) = 0x3e4ccccd;
    *reinterpret_cast<uint32_t*>(self + 0xec) = 0x3ecccccd;
    *reinterpret_cast<uint32_t*>(self + 0xf0) = 0x3d99999a;
    *reinterpret_cast<uint32_t*>(self + 0xf4) = 0x3ccccccd;
    *reinterpret_cast<uint32_t*>(self + 0xf8) = 0x3d0f5c29;
    *reinterpret_cast<uint32_t*>(self + 0xfc) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0x100) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0x104) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0x110) = 2;
    return self;
}
}   // namespace ns_TESObjectTREE_ctor

// @f4 0x140347140  shared/tesforms/objects/TESObjectTREE.cpp:80
namespace ns_TESObjectTREE_dtor {
extern "C" void TESForm_ClearData(void* self);
extern "C" void BaseTreeData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BGSModelMaterialSwap_dtor(void* self);
extern "C" void TESBoundObject_dtor(void* self);
extern "C" void* TESObjectTREE_vftable_TESBoundObject;
extern "C" void* TESObjectTREE_vftable_BGSModelMaterialSwap;
extern "C" void* TESObjectTREE_vftable_TESFullName;
extern "C" void* TESObjectTREE_vftable_TESProduceForm;
extern "C" void* BaseFormComponent_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

class BaseTreeData;
struct TESObjectTREE {
    uint8_t unk00[0x68];
    uint8_t unk68[0x40];
    uint8_t unk_a8[0x8];
    uint8_t unk_b0[0x8];
    uint8_t unk_b8[0x50];
    BaseTreeData* pBaseData;
};

extern "C" void TESObjectTREE_dtor(TESObjectTREE* self)
{
    *reinterpret_cast<void**>(self) = &TESObjectTREE_vftable_TESBoundObject;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x68) = &TESObjectTREE_vftable_BGSModelMaterialSwap;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xa8) = &TESObjectTREE_vftable_TESFullName;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xb8) = &TESObjectTREE_vftable_TESProduceForm;
    TESForm_ClearData(self);
    void* rdi = self->pBaseData;
    if (rdi != nullptr) {
        BaseTreeData_dtor(rdi);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
    }
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xb8) = &BaseFormComponent_vftable;
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 0xb0);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xa8) = &BaseFormComponent_vftable;
    BGSModelMaterialSwap_dtor(reinterpret_cast<uint8_t*>(self) + 0x68);
    TESBoundObject_dtor(self);
}
}   // namespace ns_TESObjectTREE_dtor

// @f4 0x140347220  shared/tesforms/objects/TESObjectTREE.cpp:110
namespace ns_TESObjectTREE_Load {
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
    CHUNK_MODD = 0x44444F4D,
    CHUNK_MOSD = 0x44534F4D,
    CHUNK_MODS = 0x53444F4D,
    CHUNK_MODC = 0x43444F4D,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_PFIG = 0x47494650,
    CHUNK_PFPC = 0x43504650,
    CHUNK_CNAM = 0x4D414E43,
};

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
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
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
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
    void LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class BGSTextureSet;

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class TESModelTextureSwap : public TESModel
{
public:
    void* m_alternateTextures;      // 30
    float m_colorRemapIndex;        // 38
};

// Seasonal production of a flora or tree (PFPC).  src: modding community (TESProduceForm::production)
struct ProducePercentages
{
    uint8_t m_seasons[4];
};

class TESProduceForm
{
public:
    virtual ~TESProduceForm();

    BGSSoundDescriptorForm* m_harvestSound;     // 08
    TESForm* m_produceItem;                     // 10
    ProducePercentages m_production;            // 18
};


class TESObjectTREE : public TESBoundObject, public TESModelTextureSwap, public TESFullName, public TESProduceForm
{
public:
    bool Load(TESFile* file);

    OBJ_TREE m_data;       // d8
};

// src: RTTI (TESObjectTREE vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESObjectTREE::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0x28)
        return false;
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
        case CHUNK_MODL:
        case CHUNK_MODT:
        case CHUNK_MODD:
        case CHUNK_MOSD:
            static_cast<TESModelTextureSwap*>(this)->LoadModelChunk(apFile);
            break;
        case CHUNK_MODS: {
            uint32_t formID = 0;
            apFile->GetChunkData(&formID, 4);
            static_cast<TESModelTextureSwap*>(this)->m_alternateTextures = (void*)(uintptr_t)formID;
            break;
        }
        case CHUNK_MODC: {
            float fval = 0.0f;
            apFile->GetChunkData(&fval, 4);
            static_cast<TESModelTextureSwap*>(this)->m_colorRemapIndex = fval;
            break;
        }
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->LoadFullNameChunk(apFile);
            break;
        case CHUNK_SNAM: {
            uint32_t formID = 0;
            apFile->GetChunkData(&formID, 4);
            m_harvestSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_PFIG: {
            uint32_t formID = 0;
            apFile->GetChunkData(&formID, 4);
            m_produceItem = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_PFPC: {
            ProducePercentages tempChances;
            apFile->GetChunkData(&tempChances, sizeof(tempChances));
            m_production = tempChances;
            break;
        }
        case CHUNK_CNAM:
            if (apFile->m_chunkSize == sizeof(OBJ_TREE))
                apFile->GetChunkData(&m_data, sizeof(m_data));
            break;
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
}   // namespace ns_TESObjectTREE_Load

// @f4 0x1403475d0  shared/tesforms/objects/TESObjectTREE.cpp:89
namespace ns_TESObjectTREE_InitializeData {
struct TESObjectTREE
{
	char pad00[0xd8];
	unsigned int Data_fTrunkFlexibility;
	unsigned int Data_fBranchFlexibility;
	unsigned int Data_fTrunkAmplitude;
	unsigned int Data_fFrontAmplitude;
	unsigned int Data_fBackAmplitude;
	unsigned int Data_fSideAmplitude;
	unsigned int Data_fFrontFrequency;
	unsigned int Data_fBackFrequency;
	unsigned int Data_fSideFrequency;
	unsigned int Data_fLeafFlexibility;
	unsigned int Data_fLeafAmplitude;
	unsigned int Data_fLeafFrequency;
	char pad108[0x8];
	unsigned int eType;
};


void TESObjectTREE_InitializeData(TESObjectTREE* apThis)
{
	apThis->Data_fTrunkFlexibility = 0x3f800000;
	apThis->Data_fBranchFlexibility = 0x3f800000;
	apThis->Data_fTrunkAmplitude = 0x3cf5c28f;
	apThis->Data_fFrontAmplitude = 0x3f19999a;
	apThis->Data_fBackAmplitude = 0x3e4ccccd;
	apThis->Data_fSideAmplitude = 0x3ecccccd;
	apThis->Data_fFrontFrequency = 0x3d99999a;
	apThis->Data_fBackFrequency = 0x3ccccccd;
	apThis->Data_fSideFrequency = 0x3d0f5c29;
	apThis->Data_fLeafFlexibility = 0x3f800000;
	apThis->Data_fLeafAmplitude = 0x3f800000;
	apThis->Data_fLeafFrequency = 0x3f800000;
	apThis->eType = 2;
}
}   // namespace ns_TESObjectTREE_InitializeData

// @f4 0x140347660  shared/tesforms/objects/TESObjectTREE.cpp:193
namespace ns_TESObjectTREE_Activate {
struct TESObjectTREE;

class TESFullName
{
public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual unsigned int GetFullNameLength();
	char data[0x8];
};

struct Memberb8_Object
{
	char data[0x8];
};

struct TESObjectTREE
{
	char pad00[0xa8];
	TESFullName ka8;
	Memberb8_Object kb8;
};

unsigned char TESProduceForm_HandleActivate(void*, unsigned __int64, unsigned __int64);

unsigned char TESObjectTREE_Activate(TESObjectTREE* apThis, unsigned __int64 apItemActivated, unsigned __int64 apActionRef)
{
	unsigned int r0 = apThis->ka8.GetFullNameLength();
	if ((unsigned int)r0)
	{
	return TESProduceForm_HandleActivate(&apThis->kb8, apItemActivated, apActionRef);

	}
	return 0;
}
}   // namespace ns_TESObjectTREE_Activate

// @f4 0x1403476d0  shared/tesforms/objects/TESObjectTREE.cpp:207
class BSString;
struct Ingredient;

int FormatBSString(BSString* text, const char* format, ...);

// Reference to a placed object; only the form flags are read here.
struct ObjectReference
{
    uint8_t headerData[0x10];
    uint32_t formFlags;  // 0x10

    bool IsHarvested() const { return (formFlags >> 13) & 1; }
};

// Harvestable tree or plant.
struct TreeObject
{
    uint8_t headerData[0xc8];
    Ingredient* produce;  // 0xc8

    bool TESObjectTREE_GetActivateText(ObjectReference* reference, BSString& text);
};

extern const char* sHarvest_uValue_str;
extern const char* sSteal_uValue_str;
extern const char str_s_s_2[];

bool TESObjectREFR_IsCrimeToActivate(ObjectReference* reference);
const char* TESObjectREFR_GetDisplayFullName(ObjectReference* reference);

// Builds the activation prompt for a plant that still has something to harvest.
bool TreeObject::TESObjectTREE_GetActivateText(ObjectReference* reference, BSString& text)
{
    if (produce && !reference->IsHarvested())
    {
        const char* verb = TESObjectREFR_IsCrimeToActivate(reference) ? sSteal_uValue_str : sHarvest_uValue_str;
        FormatBSString(&text, str_s_s_2, TESObjectREFR_GetDisplayFullName(reference), verb);
        return true;
    }
    return false;
}

// @f4 0x140347760  shared/tesforms/objects/TESObjectTREE.cpp:159
namespace ns_TESObjectTREE_ReplaceModel {
struct TESObjectTREE;

struct TESObjectTREE
{
	char pad00[0xd8];
	float Data_fTrunkFlexibility;
	float Data_fBranchFlexibility;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTreeManager;
void BSTreeManager_SetTreeFlexibility(unsigned __int64, TESObjectTREE*, float, unsigned int);
void TESObject_ReplaceModel(TESObjectTREE*);

void TESObjectTREE_ReplaceModel(TESObjectTREE* apThis)
{
	BSTreeManager_SetTreeFlexibility(BSTSingletonSDMBase_pinstanceS_BSTreeManager, apThis, apThis->Data_fTrunkFlexibility, 0);
	BSTreeManager_SetTreeFlexibility(BSTSingletonSDMBase_pinstanceS_BSTreeManager, apThis, apThis->Data_fBranchFlexibility, 1);
	TESObject_ReplaceModel(apThis);
}
}   // namespace ns_TESObjectTREE_ReplaceModel

// @f4 0x1403477c0  shared/tesforms/objects/TESObjectTREE.cpp:167
namespace ns_TESObjectTREE_OnRemove3D {
extern void* BSTSingletonSDMBase_pinstanceS_BSTreeManager;
void BSTreeManager_RemoveTree(void*);

void TESObjectTREE_OnRemove3D()
{
    BSTreeManager_RemoveTree(BSTSingletonSDMBase_pinstanceS_BSTreeManager);
}
}   // namespace ns_TESObjectTREE_OnRemove3D

// @f4 0x1403477e0  shared/tesforms/objects/TESObjectTREE.cpp:174
// Does nothing (an empty override or callback).
void TESObjectTREE_OnCheckModels()
{
}

// @f4 0x1403477f0  shared/tesforms/objects/TESObjectTREE.cpp:179
// Does nothing (an empty override or callback).
void TESObjectTREE_OnCopyReference()
{
}

// @f4 0x140347800  shared/tesforms/objects/TESObjectTREE.cpp:184
namespace ns_TESObjectTREE_OnFinishScale {
class TESObjectTREE;

// src: RTTI and CommonLibF4, TESObjectTREE::OnFinishScale, slot 0x66.
extern "C" void TESObjectTREE_OnFinishScale(TESObjectTREE*)
{
}
}   // namespace ns_TESObjectTREE_OnFinishScale

// @f4 0x140347810  shared/tesforms/objects/TESObjectTREE.cpp:35
namespace ns_GetComponentsTREE {
struct Object
{
    uint8_t unk00[0x68];
    uint8_t field68[0x40];
    uint8_t fieldA8[0x10];
    uint8_t fieldB8[0x08];
};

void* GetComponentsTREE(Object* apForm, uint32_t auiType)
{
    if (auiType == 0x44525043)
        return apForm != 0 ? &apForm->fieldB8 : 0;
    if (auiType == 0x534d4d43)
        return apForm != 0 ? &apForm->field68 : 0;
    if (auiType == 0x4e4c4643)
        return apForm != 0 ? &apForm->fieldA8 : 0;
    return 0;
}
}   // namespace ns_GetComponentsTREE

// @f4 0x140347860  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESObjectTREE_lambda_38d5482e_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140347870  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectTREE_lambda_38d5482e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectTREE_lambda_38d5482e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectTREE_lambda_38d5482e_operator_call

// @f4 0x1403478f0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectTREE_lambda_a2d25797_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140347980  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectTREE_lambda_c47cfe90_operator_call {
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

bool TESObjectTREE_lambda_c47cfe90_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectTREE_lambda_c47cfe90_operator_call

// @f4 0x1403479d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectTREE_lambda_c47cfe90_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectTREE_lambda_c47cfe90_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESObjectTREE_lambda_c47cfe90_helper_func_cdecl

// @f4 0x140347a50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectTREE_lambda_be13b403_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectTREE_lambda_be13b403_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectTREE_lambda_be13b403_operator_call

// @f4 0x140347a70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectTREE_lambda_be13b403_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESObjectTREE_lambda_be13b403_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectTREE_lambda_be13b403_helper_func_cdecl

// @f4 0x140347aa0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESObjectTREE_40_ctor {
class TESObjectTREE;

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
ConcreteFormFactory<TESObjectTREE, 40>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(40, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectTREE_40_ctor

// @f4 0x140347b10  bscore/BSTArray.inl:155
namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_dtor {
struct BoneData;  // BoneData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BoneData, BSTArrayHeapAllocator>
struct BoneDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BoneData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BoneDataArray::BSTArray_BoneData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_dtor

// @f4 0x140347b50  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_dtor {
struct NiMatrix3;  // NiMatrix3
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiMatrix3, BSTArrayHeapAllocator>
struct NiMatrix3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiMatrix3_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiMatrix3Array::BSTArray_NiMatrix3_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_dtor

// @f4 0x140347b90  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESObjectTREE_40_dtor {
class TESObjectTREE;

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
ConcreteFormFactory<TESObjectTREE, 40>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(40);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectTREE_40_dtor

// @f4 0x140347bf0
namespace ns_BaseTreeData_dtor {
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray of plain elements.
struct PlainArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct BaseTreeData
{
    void* unk00;
    PlainArray first;
    PlainArray second;

    void BaseTreeData_dtor();
};

// Frees both arrays, the second one first.
void BaseTreeData::BaseTreeData_dtor()
{
    second.Destroy();
    first.Destroy();
}
}   // namespace ns_BaseTreeData_dtor

// @f4 0x140347c80
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectTREE_40_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectTREE;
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

ConcreteFormFactory<TESObjectTREE, 40>* ConcreteFormFactory_TESObjectTREE_40_scalar_deleting_dtor(ConcreteFormFactory<TESObjectTREE, 40>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectTREE, 40>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectTREE_40_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140347cf0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESObjectTREE_40_10_3_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectTREE;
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

ConcreteFormFactory<TESObjectTREE, 40>* ConcreteObjectFormFactory_TESObjectTREE_40_10_3_scalar_deleting_dtor(ConcreteFormFactory<TESObjectTREE, 40>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectTREE, 40>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectTREE_40_10_3_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140347d60
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BaseTreeData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BaseTreeData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BaseTreeData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x140347dc0
namespace ns_TESObjectTREE_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectTREE_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectTREE_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectTREE_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectTREE_scalar_deleting_dtor

// @f4 0x140347e20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_Clear {
struct BoneData;  // BoneData

// BSTArray<BoneData, BSTArrayHeapAllocator>
struct BoneDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BoneDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_Clear

// @f4 0x140347e50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_Clear {
struct NiMatrix3;  // NiMatrix3

// BSTArray<NiMatrix3, BSTArrayHeapAllocator>
struct NiMatrix3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiMatrix3Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_Clear

// @f4 0x140347e80  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESObjectTREE_40_Create {
class MemoryManager;
class TESObjectTREE;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectTREE* TESObjectTREE_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectTREE, static_cast<ENUM_FORM_ID>(40)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectTREE* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectTREE* ConcreteFormFactory<TESObjectTREE, static_cast<ENUM_FORM_ID>(40)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x118;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESObjectTREE_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectTREE_40_Create

// @f4 0x140347ef0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESObjectTREE_40_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectTREE factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectTREEFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x28);
}
}   // namespace ns_ConcreteFormFactory_TESObjectTREE_40_GetFormID

// @f4 0x140347f00  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESObjectTREE_40_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectTREE_40_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESObjectTREE_40_GetFormName

// @f4 0x140347f10  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectTREE factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectTREEFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}

// @f4 0x140347f20  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESObjectTREE_40_10_3_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectTREE_40_10_3_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectTREE_40_10_3_GetObjectName

// @f4 0x140347f30  shared/formcomponents/TESForm.h:234
class TreeFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_TESObjectTREE_40_10_3_GetObjectType() const;
};

// The factory's registered object type for TESObjectTREE.
unsigned int TreeFormFactory::ConcreteObjectFormFactory_TESObjectTREE_40_10_3_GetObjectType() const
{
    return 10;
}

// @f4 0x140347f40  shared/tesforms/objects/TESObjectTREE.h:49
float TESObjectTREE_QBranchFlexibility(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0xdc);
}

// @f4 0x140347f50  shared/tesforms/objects/TESObjectTREE.h:47
struct Obj {
    char m_pad_0x0[0xd8];
    float m_value;
};

float TESObjectTREE_QTrunkFlexibility(Obj* self) { return self->m_value; }

// @f4 0x1429c6520  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObjectTREE[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectTREE()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectTREE, 0);
}

// @f4 0x1429c6530  shared/tesforms/objects/TESObjectTREE.cpp:49
namespace ns_init_TREEregister {
extern unsigned char TREEregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsTREE();

void init_TREEregister()
{
    RegisterComponentAccessFunction_ctor(TREEregister, 0x28, GetComponentsTREE);
}
}   // namespace ns_init_TREEregister

// @f4 0x1429c6550  shared/tesforms/objects/TESObjectTREE.cpp:28
extern void* sTreeFactory_TESObjectTREE;
extern void* ConcreteObjectFormFactory_TESObjectTREE_40_10_3_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sTreeFactory_TESObjectTREE();
int atexit_atonexit(void (*apFunc)());

void init_sTreeFactory_TESObjectTREE()
{
	IFormFactory_RegisterFormFactory(0x28, &sTreeFactory_TESObjectTREE);
	sTreeFactory_TESObjectTREE = ConcreteObjectFormFactory_TESObjectTREE_40_10_3_vftable;
	atexit_atonexit(atexit_sTreeFactory_TESObjectTREE);
}
