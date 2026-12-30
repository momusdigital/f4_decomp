// Functions of shared/tesforms/objects/BGSExplosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <stddef.h>
#include "BSSimpleList.h"
#include "shared/BGSPreloadable.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/ScrapBuffer.h"
#include "fields/BGSExplosion.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSImpactDataSet.h"

// @f4 0x1402eca60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSExplosion_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSExplosion_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSExplosion_lambda_3917b636_operator_call

// @f4 0x1402ecab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSExplosion_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSExplosion_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSExplosion_lambda_4b841932_operator_call

// @f4 0x1402ecbe0  shared/tesforms/objects/BGSExplosion.cpp:402
namespace ns_BGSExplosionData_LoadFrom {
struct ScrapStreamer {
    const unsigned char* BufferA;
    const unsigned char* bufferEnd;
    const unsigned char* pLoc;
    uint16_t usVersion;

    void ReadBytes(void* buffer, uint32_t size) {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *pLoc;
            ++pLoc;
        }
    }
};

struct BGSExplosionData {
    uint64_t forms[6];
    uint32_t extendedAttributes[5];
    uint32_t attributes[10];

    void BGSExplosionData_LoadFrom(ScrapStreamer* reader);
};

void BGSExplosionData::BGSExplosionData_LoadFrom(ScrapStreamer* reader) {
    uint32_t uilight = 0;
    uint32_t formID2 = 0;
    uint32_t uisound2 = 0;
    uint32_t uiimpactDataSet = 0;
    uint32_t uiimpactPlacedObject = 0;
    uint32_t uispawnProjectile = 0;
    reader->ReadBytes(&uilight, 4);
    reader->ReadBytes(&formID2, 4);
    reader->ReadBytes(&uisound2, 4);
    reader->ReadBytes(&uiimpactDataSet, 4);
    reader->ReadBytes(&uiimpactPlacedObject, 4);
    reader->ReadBytes(&uispawnProjectile, 4);
    reader->ReadBytes(&attributes[0], 4);
    reader->ReadBytes(&attributes[1], 4);
    if (reader->usVersion >= 97)
        reader->ReadBytes(&attributes[2], 4);
    reader->ReadBytes(&attributes[3], 4);
    reader->ReadBytes(&attributes[4], 4);
    reader->ReadBytes(&attributes[5], 4);
    reader->ReadBytes(&attributes[6], 4);
    reader->ReadBytes(&attributes[7], 4);
    if (reader->usVersion >= 70)
        reader->ReadBytes(&attributes[8], 4);
    if (reader->usVersion >= 91)
        reader->ReadBytes(&attributes[9], 4);
    if (reader->usVersion >= 112) {
        reader->ReadBytes(&extendedAttributes[0], 4);
        reader->ReadBytes(&extendedAttributes[1], 4);
        reader->ReadBytes(&extendedAttributes[2], 4);
        reader->ReadBytes(&extendedAttributes[3], 4);
        reader->ReadBytes(&extendedAttributes[4], 4);
    }
    forms[0] = uilight;
    forms[1] = formID2;
    forms[2] = uisound2;
    forms[3] = uiimpactDataSet;
    forms[4] = uiimpactPlacedObject;
    forms[5] = uispawnProjectile;
}
}   // namespace ns_BGSExplosionData_LoadFrom

// @f4 0x1402ed340  shared/tesforms/objects/BGSExplosion.cpp:168
namespace ns_BGSExplosion_dtor {
extern uint8_t BaseFormComponent_vftable;
extern uint8_t BGSExplosion_vftable_TESBoundObject;
extern uint8_t BGSExplosion_vftable_TESFullName;
extern uint8_t BGSExplosion_vftable_TESModel;
void TESModel_dtor(uint8_t *);
void TESBoundObject_dtor(uint8_t *);
void BSFixedStringCS_dtor(uint8_t *);

void BGSExplosion_dtor(uint8_t *self)
{
    *(uint8_t ***)self = (uint8_t **)(&BGSExplosion_vftable_TESBoundObject);
    *(uint8_t ***)(self + 0x68) = (uint8_t **)(&BGSExplosion_vftable_TESFullName);
    *(uint8_t ***)(self + 0x78) = (uint8_t **)(&BGSExplosion_vftable_TESModel);
    *(uint8_t ***)(self + 200) = (uint8_t **)(&BaseFormComponent_vftable);
    *(uint8_t ***)(self + 0xc0) = (uint8_t **)(&BaseFormComponent_vftable);
    *(uint8_t ***)(self + 0xa8) = (uint8_t **)(&BaseFormComponent_vftable);
    TESModel_dtor((uint8_t *)(self + 0x78));
    BSFixedStringCS_dtor((uint8_t *)(self + 0x70));
    *(uint8_t ***)(self + 0x68) = (uint8_t **)(&BaseFormComponent_vftable);
    TESBoundObject_dtor(self);
    return;
}
}   // namespace ns_BGSExplosion_dtor

// @f4 0x1402ed3c0  shared/tesforms/objects/BGSExplosion.cpp:174
namespace ns_BGSExplosion_GetData {
    struct BGSExplosion { char m_pad[1];
    BGSExplosion* GetData();
};
BGSExplosion* BGSExplosion::GetData() { return (BGSExplosion*)(this + 0xd8); }
}   // namespace ns_BGSExplosion_GetData

// @f4 0x1402ed3d0  shared/tesforms/objects/BGSExplosion.cpp:180
// src: PC_PDB_2019 0x1402ed3d0 (declaration types; members are read and written at byte offsets)

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void BGSExplosion_InitializeData(uint8_t* self)
{
    *(uint32_t *)&((fields::BGSExplosion *)self)->Data_eSoundLevel = 1;
    *(uint64_t *)&((fields::BGSExplosion *)self)->Data_pLight = (uint64_t)0;
    *(uint64_t *)&((fields::BGSExplosion *)self)->Data_pSound1 = (uint64_t)0;
    *(uint64_t *)&((fields::BGSExplosion *)self)->Data_pSound2 = (uint64_t)0;
    *(uint64_t *)&((fields::BGSExplosion *)self)->Data_pImpactDataSet = (uint64_t)0;
    *(uint64_t *)&((fields::BGSExplosion *)self)->Data_pImpactPlacedObject = (uint64_t)0;
    *(uint64_t*)(self + 0x11c) = (uint64_t)0;
    *(uint64_t*)(self + 0x124) = (uint64_t)0;
    *(uint64_t*)(self + 0x12c) = (uint64_t)0;
    ((fields::BGSExplosion *)self)->Data_uiFlags = 0;
    *(uint64_t *)&((fields::BGSExplosion *)self)->Data_pSpawnProjectile = (uint64_t)0;
    ((fields::BGSExplosion *)self)->Data_ProjectileVector_x = NiPoint3_ZERO;
    ((fields::BGSExplosion *)self)->Data_ProjectileVector_y = NiPoint3_ZERO_y;
    ((float*)(self + 0x110))[0] = NiPoint3_ZERO_z;
    *(uint64_t*)(self + 0x114) = (uint64_t)0;
    *(uint64_t*)(self + 0x13c) = (uint64_t)0;
}

// @f4 0x1402ed470  shared/tesforms/objects/BGSExplosion.cpp:228
namespace ns_BGSExplosion_Load {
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
    CHUNK_EITM = 0x4D544945,
    CHUNK_EAMT = 0x544D4145,
    CHUNK_MNAM = 0x4D414E4D,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size);             // reads the current chunk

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

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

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
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class EnchantmentItem;
class TESImageSpaceModifier;

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class TESEnchantableForm
{
public:
    virtual ~TESEnchantableForm();

    EnchantmentItem* m_enchantment;     // 08
    uint16_t m_castingType;             // 10
    uint16_t m_amountOfEnchantment;     // 12
};

class BGSImageSpaceModifiableForm
{
public:
    virtual ~BGSImageSpaceModifiableForm();

    TESImageSpaceModifier* m_imageSpaceModifier;    // 08
};

// DATA of an explosion.  src: modding community (BGSExplosionData)
struct BGSExplosionData
{
    uint8_t pad00[0x10];

    static void TESFile_GetChunkDataStructStream_BGSExplosionData(TESFile* file, BGSExplosionData* data);   // reads DATA
};

class BGSExplosion : public TESBoundObject, public TESFullName, public TESModel, public TESEnchantableForm,
    public BGSPreloadable, public BGSImageSpaceModifiableForm
{
public:
    bool Load(TESFile* file);

    BGSExplosionData m_data;            // d8
};

// src: RTTI (BGSExplosion vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSExplosion::Load(TESFile* apFile)
{
    if (apFile->TESFile_GetTESForm() != 0x5a)
        return false;
    ClearData();
    TESForm_LoadForm(apFile);
    TESForm_SetInitialized(false);
    ChunkID chunk = apFile->TESFile_GetTESChunk();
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
            apFile->TESFile_GetChunkData_uint(editorID, apFile->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_FULL:
            TESFullName::TESFullName_LoadFullNameChunk(apFile);
            break;
        case CHUNK_MODL:
        case CHUNK_MODT:
            TESModel::TESModel_LoadModelChunk(apFile);
            break;
        case CHUNK_EITM: {
            uint32_t formID = 0;
            apFile->TESFile_GetChunkData_uint(&formID, 4);
            m_enchantment = (EnchantmentItem*)(uintptr_t)formID;
            break;
        }
        case CHUNK_EAMT: {
            uint16_t amount = 0;
            apFile->TESFile_GetChunkData_uint(&amount, 2);
            m_amountOfEnchantment = amount;
            break;
        }
        case CHUNK_MNAM: {
            uint32_t formID = 0;
            apFile->TESFile_GetChunkData_uint(&formID, 4);
            m_imageSpaceModifier = (TESImageSpaceModifier*)(uintptr_t)formID;
            break;
        }
        case CHUNK_DATA:
            BGSExplosionData::TESFile_GetChunkDataStructStream_BGSExplosionData(apFile, &m_data);
            break;
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->TESFile_GetTESChunk();
    }
    return true;
}
}   // namespace ns_BGSExplosion_Load

// @f4 0x1402ed750  shared/tesforms/objects/BGSExplosion.cpp:186
namespace ns_BGSExplosion_InitItemImpl {
class TESFile;
class TESForm;
class TESBoundObject;
class TESObjectLIGH;
class BGSProjectile;

extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);
extern void TESForm_SetInitialized(TESForm* form, bool initialized);
extern BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor_uint(uint32_t formID);

class TESForm {
public:
    virtual void InitItemImpl();

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    bool IsInitialized() const {
        return ((formFlags >> 3) & 1) != 0;
    }

    template <class T>
    void ResolveForm(T*& field) {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(field));
        if (formID != 0) {
            TESForm::AddCompileIndex(formID, GetFile(-1));
            field = dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
        }
    }

    void ResolveSound(BGSSoundDescriptorForm*& field) {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(field));
        if (formID != 0) {
            TESForm::AddCompileIndex(formID, GetFile(-1));
            field = BGSAudio_GetSoundDescriptor_uint(formID);
        }
    }

    uint8_t pad08[0x08];
    uint32_t formFlags;
    uint8_t pad14[0x0C];
};

class TESBoundObject : public TESForm {};
class TESObjectLIGH : public TESForm {};
class BGSProjectile : public TESForm {};

struct BGSExplosionData {
    TESObjectLIGH* light;
    BGSSoundDescriptorForm* sound1;
    BGSSoundDescriptorForm* sound2;
    BGSImpactDataSet* impactDataSet;
    TESBoundObject* impactPlacedObject;
    BGSProjectile* spawnProjectile;
    uint8_t pad30[0x1C];
    float innerRadius;
    float outerRadius;
};

class BGSExplosion : public TESBoundObject {
public:
    virtual void InitItemImpl();

    uint8_t pad20[0xB8];
    BGSExplosionData data;
};

static inline float MaxFloat(float a, float b) {
    return (a > b) ? a : b;
}

// src: RTTI (BGSExplosion, virtual function slot 22; modding community: TESForm::InitItemImpl)
void BGSExplosion::InitItemImpl() {
    if (IsInitialized()) {
        return;
    }

    data.outerRadius = MaxFloat(data.innerRadius, data.outerRadius);

    ResolveForm(data.light);
    ResolveSound(data.sound1);
    ResolveSound(data.sound2);
    ResolveForm(data.impactDataSet);
    ResolveForm(data.impactPlacedObject);
    ResolveForm(data.spawnProjectile);

    TESForm_SetInitialized(this, true);
}
}   // namespace ns_BGSExplosion_InitItemImpl

// @f4 0x1402edae0  shared/tesforms/objects/BGSExplosion.cpp:387
namespace ns_BGSExplosion_UnClone3D {
// Releases the explosion's cloned 3D through TESObject's version, unless bit 5 of the explosion's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
};

// src: RTTI (Explosion), flags after CommonLibF4 TESObjectREFRs.h
class Explosion : public TESObjectREFR
{
public:
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x5F0];
    uint32_t flags;   // 5F8
};

// src: RTTI (TESObject)
class TESObject
{
public:
    virtual ~TESObject();

    void TESObject_UnClone3D(TESObjectREFR* requester);   // TESObject::UnClone3D (src: CommonLibF4 TESForms.h, TESObject slot 4F)
};

// src: RTTI (BGSExplosion; TESObject's line first)
class BGSExplosion : public TESObject
{
public:
    void UnClone3D(TESObjectREFR* requester);   // src: CommonLibF4 TESForms.h (TESObject slot 4F; vtable from the f4decomp symbol map)
};

void BGSExplosion::UnClone3D(TESObjectREFR* apRequester)
{
    if (!static_cast<Explosion*>(apRequester)->IsFlagSet(5))
        TESObject_UnClone3D(apRequester);
}
}   // namespace ns_BGSExplosion_UnClone3D

// @f4 0x1402edb00  shared/tesforms/objects/BGSExplosion.cpp:351
struct Object;

struct Object
{
	char pad00[0x138];
	unsigned int u138;
};

void AiFormulas_GetSoundLevelValue(unsigned int, float);

void BGSExplosion_GetSoundLevelValue(Object* apThis)
{
	AiFormulas_GetSoundLevelValue(apThis->u138, 1.0f);
}

// @f4 0x1402edb20  shared/tesforms/objects/BGSExplosion.cpp:317
// An object with 32-bit flags at +0x134.  src: reasoned name
struct Flags {
    char unknown000[0x134];
    uint32_t bits;

    void BGSExplosion_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::BGSExplosion_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}

// @f4 0x1402edb40  shared/tesforms/objects/BGSExplosion.cpp:329
uint64_t BGSImpactDataSet_GetImpactData_uint(uint64_t);

uint64_t BGSExplosion_GetDecalTextureSet(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xf0);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BGSImpactDataSet_GetImpactData_uint(value1);
        if (!(callResult1 == 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x68);
            return value3;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x1402edb90  shared/tesforms/objects/BGSExplosion.cpp:306
namespace ns_BGSExplosion_TestHavokLayer {
class BGSExplosion;
extern "C" int BSFixedString_QLength(void* self);
extern "C" void BGSDebris_TestHavokLayer_char(void* self);

extern "C" void BGSExplosion_TestHavokLayer(BGSExplosion* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (BSFixedString_QLength(p + 0x80)) {
        void** obj = reinterpret_cast<void**>(p + 0x78);
        void** vtable = reinterpret_cast<void**>(*obj);
        typedef void* (__fastcall *VFunc)(void*);
        void* result = reinterpret_cast<VFunc>(vtable[7])(obj);
        BGSDebris_TestHavokLayer_char(result);
    }
}
}   // namespace ns_BGSExplosion_TestHavokLayer

// @f4 0x1402edbd0  shared/tesforms/objects/BGSExplosion.cpp:294
// addr: 0x1402edbd0
// src: reasoned name, PC_PDB_2019 0x1402edbd0
// BGSExplosion::QueueModelsImpl: the explosion queues its own model, hands the
// request on to the object it is attached to, and queues the model of the
// shared default explosion. The preload interface this virtual belongs to sits
// 0xc0 bytes into the form, after the object and model bases.

// IO_TASK_PRIORITY
enum IO_TASK_PRIORITY_1402edbd0
{
    kPriorityLow_1402edbd0 = 0
};

// ENUM_LOD_MULT
enum ENUM_LOD_MULT_1402edbd0
{
    kLODMultNone_1402edbd0 = 0
};

// BSFixedString
class BSFixedString_1402edbd0
{
public:
    // QLength
    unsigned int BSFixedString_QLength() const;

    const char* pString;
};

// TESObject
class TESObject_1402edbd0
{
public:
    virtual ~TESObject_1402edbd0();
    char pad08[0x70];
};

// TESModel
class TESModel_1402edbd0
{
public:
    virtual ~TESModel_1402edbd0();
    BSFixedString_1402edbd0 Name;   // 0x08
    char pad10[0x38];
};

class QueuedFile_1402edbd0;
class TBO_InstanceData_1402edbd0;

// BSModelDB::DBTraits::ArgsType
struct ArgsType_1402edbd0
{
    ArgsType_1402edbd0(uint32_t auiLODMult) : uiLODMult(auiLODMult), uiUnk04(0)
    {
        bFlag0 = true;
        bFlag1 = false;
        bFlag2 = true;
        bFlag3 = true;
        bFlag4 = true;
        bFlag5 = true;
    }

    uint32_t uiLODMult;   // 0x00
    uint32_t uiUnk04;     // 0x04
    uint8_t bFlag0 : 1;   // 0x08
    uint8_t bFlag1 : 1;
    uint8_t bFlag2 : 1;
    uint8_t bFlag3 : 1;
    uint8_t bFlag4 : 1;
    uint8_t bFlag5 : 1;
};

// TESModelDB::TESQueuedHandles
class TESQueuedHandles_1402edbd0
{
public:
    // AddRequest
    void TESModelDB_TESQueuedHandles_AddRequest(TESModel_1402edbd0* apModel, const ArgsType_1402edbd0& arArgs);
};

// BSTSmartPointer<AnimationSystemUtils::TESModelAndAnimationHandles>
class HandlesPointer_1402edbd0
{
public:
    TESQueuedHandles_1402edbd0* operator->() const
    {
        return pObject;
    }

    TESQueuedHandles_1402edbd0* pObject;
};

// BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>
class QueuedCollection_1402edbd0
{
public:
    // operator->
    const HandlesPointer_1402edbd0& BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils();
};

// The object an explosion is attached to; its queue interface sits at +0x20.
class QueueModelsTarget_1402edbd0
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void QueueModelsImpl(QueuedCollection_1402edbd0& arQueued, IO_TASK_PRIORITY_1402edbd0 aePriority,
                                 QueuedFile_1402edbd0* apParent, const TBO_InstanceData_1402edbd0* apInstance);
};

class QueueModelsHolder_1402edbd0
{
public:
    char pad00[0x20];
    QueueModelsTarget_1402edbd0 Target;   // 0x20
};

// The model preload interface.
class BSResourcePreload_1402edbd0
{
public:
    virtual void Slot00();
    virtual void BGSExplosion_QueueModelsImpl(QueuedCollection_1402edbd0& arQueued, IO_TASK_PRIORITY_1402edbd0 aePriority,
                               QueuedFile_1402edbd0* apParent, const TBO_InstanceData_1402edbd0*) = 0;
    char pad08[0x28];
    QueueModelsHolder_1402edbd0* pHolder;   // 0x30
};

// TES
class TES_1402edbd0
{
public:
    // GetLODMult
    static ENUM_LOD_MULT_1402edbd0 TES_GetLODMult(TESObject_1402edbd0* apObject);
};

// BGSExplosion
class BGSExplosion_1402edbd0 : public TESObject_1402edbd0, public TESModel_1402edbd0, public BSResourcePreload_1402edbd0
{
public:
    virtual void BGSExplosion_QueueModelsImpl(QueuedCollection_1402edbd0& arQueued, IO_TASK_PRIORITY_1402edbd0 aePriority,
                               QueuedFile_1402edbd0* apParent, const TBO_InstanceData_1402edbd0*);
};

// The shared default explosion.
extern BGSExplosion_1402edbd0* pWaterExplosion;

void BGSExplosion_1402edbd0::BGSExplosion_QueueModelsImpl(QueuedCollection_1402edbd0& arQueued, IO_TASK_PRIORITY_1402edbd0 aePriority,
                                           QueuedFile_1402edbd0* apParent, const TBO_InstanceData_1402edbd0*)
{
    if (Name.BSFixedString_QLength() != 0)
        arQueued.BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils()->TESModelDB_TESQueuedHandles_AddRequest(this, ArgsType_1402edbd0(TES_1402edbd0::TES_GetLODMult(this)));

    if (pHolder)
        pHolder->Target.QueueModelsImpl(arQueued, aePriority, apParent, 0);

    BGSExplosion_1402edbd0* pShared = pWaterExplosion;
    if (pShared)
        arQueued.BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils()->TESModelDB_TESQueuedHandles_AddRequest(pShared, ArgsType_1402edbd0(TES_1402edbd0::TES_GetLODMult(this)));
}

// @f4 0x1402edcf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSExplosion_lambda_cb6eb174_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSExplosion_lambda_cb6eb174_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSExplosion_lambda_cb6eb174_operator_call

// @f4 0x1402edd70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSExplosion_lambda_73f8acca_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSExplosion_lambda_73f8acca_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSExplosion_lambda_73f8acca_operator_call

// @f4 0x1402ede00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSExplosion_lambda_8b923e74_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSExplosion_lambda_8b923e74_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSExplosion_lambda_8b923e74_operator_call

// @f4 0x1402ede50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSExplosion_lambda_8b923e74_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSExplosion_lambda_8b923e74_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSExplosion_lambda_8b923e74_helper_func_cdecl

// @f4 0x1402eded0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSExplosion_lambda_e038d2d8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSExplosion_lambda_e038d2d8_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSExplosion_lambda_e038d2d8_operator_call

// @f4 0x1402edef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSExplosion_lambda_e038d2d8_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSExplosion_lambda_e038d2d8_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSExplosion_lambda_e038d2d8_helper_func_cdecl

// @f4 0x1402edfc0  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_BGSExplosionData {
struct TESFile;
struct RecordDestination;

struct ChunkView
{
    void* data;
    uint16_t type;
};

struct ScratchBuffer
{
    void* data;
    uint32_t length;
    ChunkView view;
};

struct TESFile
{
    uint8_t readerState[0x2b0];
    uint16_t m_currentform_sFormVersion;
    uint8_t chunkState[6];
    uint32_t m_actualChunkSize;

    bool TESFile_GetChunkDataStructStream_BGSExplosionData(RecordDestination* destination);
};

void BSStreamer_ScrapAllocator_Allocate(ScratchBuffer* buffer);
void BSStreamer_ScrapAllocator_Free(ScratchBuffer* buffer);
bool TESFile_GetChunkData_uint(TESFile* reader, void* destination, uint32_t bytes);
void BGSExplosionData_LoadFrom(RecordDestination* destination, ScratchBuffer* buffer);

inline bool ReadChunk(TESFile* reader, const ChunkView& view, uint32_t bytes)
{
    return TESFile_GetChunkData_uint(reader, view.data, bytes);
}

bool TESFile::TESFile_GetChunkDataStructStream_BGSExplosionData(RecordDestination* aStruct)
{
    ScratchBuffer buffer;
    buffer.length = m_actualChunkSize;
    BSStreamer_ScrapAllocator_Allocate(&buffer);

    buffer.view.data = buffer.data;
    buffer.view.type = m_currentform_sFormVersion;
    const bool loaded = ReadChunk(this, buffer.view, buffer.length);
    if (loaded)
    {
        BGSExplosionData_LoadFrom(aStruct, &buffer);
    }
    BSStreamer_ScrapAllocator_Free(&buffer);
    return loaded;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_BGSExplosionData

// @f4 0x1402ee060  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSExplosion_90_ctor {
class BGSExplosion;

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
ConcreteFormFactory<BGSExplosion, 90>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(90, this);
}
}   // namespace ns_ConcreteFormFactory_BGSExplosion_90_ctor

// @f4 0x1402ee0d0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSExplosion_90_dtor {
class BGSExplosion;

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
ConcreteFormFactory<BGSExplosion, 90>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(90);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSExplosion_90_dtor

// @f4 0x1402ee170
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSExplosion_90_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSExplosion;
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

ConcreteFormFactory<BGSExplosion, 90>* ConcreteFormFactory_BGSExplosion_90_scalar_deleting_dtor(ConcreteFormFactory<BGSExplosion, 90>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSExplosion, 90>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSExplosion_90_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ee1e0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSExplosion_90_34_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSExplosion;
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

ConcreteFormFactory<BGSExplosion, 90>* ConcreteObjectFormFactory_BGSExplosion_90_34_6_scalar_deleting_dtor(ConcreteFormFactory<BGSExplosion, 90>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSExplosion, 90>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSExplosion_90_34_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ee250
namespace ns_BGSExplosion_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSExplosion_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSExplosion_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSExplosion_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSExplosion_scalar_deleting_dtor

// @f4 0x1402ee2b0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSExplosion_90_Create {
class MemoryManager;
class BGSExplosion;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSExplosion* BGSExplosion_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSExplosion, static_cast<ENUM_FORM_ID>(90)> {
public:
    virtual BGSExplosion* Create();
};

// src: RTTI identifies the form factory specialization.
BGSExplosion* ConcreteFormFactory<BGSExplosion, static_cast<ENUM_FORM_ID>(90)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x148;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSExplosion_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSExplosion_90_Create

// @f4 0x1402ee300  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSExplosion_90_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSExplosion factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSExplosionFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5a);
}
}   // namespace ns_ConcreteFormFactory_BGSExplosion_90_GetFormID

// @f4 0x1402ee310  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSExplosion_90_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSExplosion_90_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSExplosion_90_GetFormName

// @f4 0x1402ee320  shared/tesforms/objects/BGSExplosion.h:165
namespace ns_BGSExplosion_GetImpactDataSet {
class BGSImpactDataSet;
struct BGSExplosion {
    char m_pad_0x0[0xf0];
    BGSImpactDataSet* Data_pImpactDataSet;
    BGSImpactDataSet* GetImpactDataSet();
};

BGSImpactDataSet* BGSExplosion::GetImpactDataSet() { return Data_pImpactDataSet; }
}   // namespace ns_BGSExplosion_GetImpactDataSet

// @f4 0x1402ee330  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSExplosion_90_34_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSExplosion factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSExplosionFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSExplosion_90_34_6_GetObjectCategory

// @f4 0x1402ee340  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSExplosion_90_34_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSExplosion_90_34_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSExplosion_90_34_6_GetObjectName

// @f4 0x1402ee350  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSExplosion factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_BGSExplosion_90_34_6_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(34);
}

// @f4 0x1402ee360  game/ai/combat/Explosion.h:366
bool Explosion_IsFlagSet(const void *object, uint32_t mask) {
  const char *bytes = static_cast<const char *>(object);
  return (*reinterpret_cast<const uint32_t *>(bytes + 0x5f8) & mask) != 0;
}

// @f4 0x1429c1620  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSExplosion[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSExplosion()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSExplosion, 0);
}

// @f4 0x1429c1630  shared/tesforms/objects/BGSExplosion.cpp:58
extern void* sExplosionFactory;
extern void* ConcreteObjectFormFactory_BGSExplosion_90_34_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sExplosionFactory();
int atexit_atonexit(void (*apFunc)());

void init_sExplosionFactory()
{
	IFormFactory_RegisterFormFactory(0x5a, &sExplosionFactory);
	sExplosionFactory = ConcreteObjectFormFactory_BGSExplosion_90_34_6_vftable;
	atexit_atonexit(atexit_sExplosionFactory);
}
