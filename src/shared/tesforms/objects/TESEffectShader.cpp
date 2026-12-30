// Functions of shared/tesforms/objects/TESEffectShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <math.h>
#include <new>
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/ScrapBuffer.h"

// @f4 0x14030fe40  bsmain/BSModelDB.h:365
namespace ns_TESEffectShader_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESEffectShader_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_TESEffectShader_lambda_3763db3e_ctor

// @f4 0x14030fe60  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESEffectShader_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESEffectShader_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14030fea0  bsmain/Setting.h:704
namespace ns_TESEffectShader_lambda_b4f61d57_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESEffectShader_lambda_b4f61d57_ctor(PairB220* self, void* _Bres, void* _This)
{
    self->first = _Bres;
    self->second = _This;
    return self;
}
}   // namespace ns_TESEffectShader_lambda_b4f61d57_ctor

// @f4 0x14030fec0  bsmain/Setting.h:704
struct VisitEntry;
struct EntryPredicate
{
    virtual void Destroy();
    virtual void Begin();
    virtual void End();
    virtual bool Accept(const VisitEntry* entry);
};

struct AccumulatingVisitor
{
    bool* passed;
    EntryPredicate* predicate;

    uint32_t TESEffectShader_lambda_b4f61d57_operator_call(const void* collection, const VisitEntry* entry);
};

uint32_t AccumulatingVisitor::TESEffectShader_lambda_b4f61d57_operator_call(const void*, const VisitEntry* entry)
{
    if (entry)
        *passed &= predicate->Accept(entry);
    return 1;
}

// @f4 0x14030ff20  bsmain/Setting.h:728
// TESEffectShader_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TESEffectShader_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESEffectShader_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x14030ff80  shared/tesforms/objects/TESEffectShader.cpp:759
struct SoundDescriptor;

struct ShaderData {
    uint32_t sourceBlend;
    uint32_t blendOperation;
    uint32_t depthTest;
    uint32_t fillColor1;
    float fillFadeInTime;
    float fillHoldTime;
    float fillFadeOutTime;
    float fillPersistentAlpha;
    float fillPulseAmplitude;
    float fillPulseFrequency;
    float fillScrollU;
    float fillScrollV;
    float edgeFalloff;
    uint32_t edgeColor;
    float edgeFadeInTime;
    float edgeHoldTime;
    float edgeFadeOutTime;
    float edgePersistentAlpha;
    float edgePulseAmplitude;
    float edgePulseFrequency;
    float fillFullAlpha;
    float edgeFullAlpha;
    uint32_t destinationBlend;
    float holeStartTime;
    float holeEndTime;
    float holeStartValue;
    float holeEndValue;
    SoundDescriptor* ambientSound;
    uint32_t fillColor2;
    uint32_t fillColor3;
    float fillColorScales[3];
    float fillColorTimes[3];
    uint32_t flags;
    float textureScaleU;
    float textureScaleV;
    uint8_t extraShaderOption;
};

struct ShaderRecordReader {
    const uint8_t* buffer;
    uint32_t size;
    const uint8_t* cursor;
    uint16_t formVersion;

    template <class T>
    void Read(T& value)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (size_t index = 0; index < sizeof(value); ++index) {
            bytes[index] = *cursor;
            ++cursor;
        }
    }

    void Skip(size_t size)
    {
        cursor += size;
    }
};

void EffectShaderData_LoadFrom(ShaderData* shader, ShaderRecordReader& reader)
{
    uint32_t ambientSoundId = 0;
    if (reader.formVersion >= 106) {
        reader.Read(shader->sourceBlend);
        reader.Read(shader->blendOperation);
        reader.Read(shader->depthTest);
        reader.Read(shader->fillColor1);
        reader.Read(shader->fillFadeInTime);
        reader.Read(shader->fillHoldTime);
        reader.Read(shader->fillFadeOutTime);
        reader.Read(shader->fillPersistentAlpha);
        reader.Read(shader->fillPulseAmplitude);
        reader.Read(shader->fillPulseFrequency);
        reader.Read(shader->fillScrollU);
        reader.Read(shader->fillScrollV);
        reader.Read(shader->edgeFalloff);
        reader.Read(shader->edgeColor);
        reader.Read(shader->edgeFadeInTime);
        reader.Read(shader->edgeHoldTime);
        reader.Read(shader->edgeFadeOutTime);
        reader.Read(shader->edgePersistentAlpha);
        reader.Read(shader->edgePulseAmplitude);
        reader.Read(shader->edgePulseFrequency);
        reader.Read(shader->fillFullAlpha);
        reader.Read(shader->edgeFullAlpha);
        reader.Read(shader->destinationBlend);
        reader.Read(shader->holeStartTime);
        reader.Read(shader->holeEndTime);
        reader.Read(shader->holeStartValue);
        reader.Read(shader->holeEndValue);
        reader.Read(ambientSoundId);
        reader.Read(shader->fillColor2);
        reader.Read(shader->fillColor3);
        reader.Read(shader->extraShaderOption);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorScales[key]);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorTimes[key]);
        reader.Read(shader->flags);
        reader.Read(shader->textureScaleU);
        reader.Read(shader->textureScaleV);
    } else {
        reader.Skip(1);
        reader.Read(shader->sourceBlend);
        reader.Read(shader->blendOperation);
        reader.Read(shader->depthTest);
        reader.Read(shader->fillColor1);
        reader.Read(shader->fillFadeInTime);
        reader.Read(shader->fillHoldTime);
        reader.Read(shader->fillFadeOutTime);
        reader.Read(shader->fillPersistentAlpha);
        reader.Read(shader->fillPulseAmplitude);
        reader.Read(shader->fillPulseFrequency);
        reader.Read(shader->fillScrollU);
        reader.Read(shader->fillScrollV);
        reader.Read(shader->edgeFalloff);
        reader.Read(shader->edgeColor);
        reader.Read(shader->edgeFadeInTime);
        reader.Read(shader->edgeHoldTime);
        reader.Read(shader->edgeFadeOutTime);
        reader.Read(shader->edgePersistentAlpha);
        reader.Read(shader->edgePulseAmplitude);
        reader.Read(shader->edgePulseFrequency);
        reader.Read(shader->fillFullAlpha);
        reader.Read(shader->edgeFullAlpha);
        reader.Read(shader->destinationBlend);
        reader.Skip(152); // Legacy particle and add-on fields.
        reader.Read(shader->holeStartTime);
        reader.Read(shader->holeEndTime);
        reader.Read(shader->holeStartValue);
        reader.Read(shader->holeEndValue);
        reader.Skip(44); // Legacy edge and add-on animation fields.
        reader.Read(ambientSoundId);
        reader.Read(shader->fillColor2);
        reader.Read(shader->fillColor3);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorScales[key]);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorTimes[key]);
        reader.Skip(40); // Legacy particle color and frame settings.
        reader.Read(shader->flags);
        reader.Read(shader->textureScaleU);
        reader.Read(shader->textureScaleV);
        reader.Skip(2); // Legacy emit depth.
    }
    shader->ambientSound = reinterpret_cast<SoundDescriptor*>(static_cast<uintptr_t>(ambientSoundId));
}

// @f4 0x1403110f0  shared/tesforms/objects/TESEffectShader.cpp:116
namespace ns_TESEffectShader_ctor {
uint64_t TESForm_ctor();
uint64_t TESModel_ctor(uint64_t);
uint64_t TESTexture_ctor(uint64_t);

extern unsigned char TESEffectShader_vftable_TESForm[];
extern unsigned char TESEffectShader_vftable_TESModel[];

uint64_t TESEffectShader_ctor(uint64_t self)
{
    TESForm_ctor();
    TESModel_ctor(self + 0x20);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESEffectShader_vftable_TESForm);
    *reinterpret_cast<uint64_t*>(self + 0x20) = reinterpret_cast<uintptr_t>(TESEffectShader_vftable_TESModel);
    TESTexture_ctor(self + 0xf8);
    TESTexture_ctor(self + 0x108);
    TESTexture_ctor(self + 0x118);
    *reinterpret_cast<uint64_t*>(self + 0x128) = 0;
    *reinterpret_cast<uint8_t*>(self + 0x1a) = 0x58;
    return self;
}
}   // namespace ns_TESEffectShader_ctor

// @f4 0x140311170  shared/tesforms/objects/TESEffectShader.cpp:130
namespace ns_TESEffectShader_dtor {
struct TESEffectShader;
struct BSGeometry;

struct TESEffectShader
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0xd0];
    unsigned char mf8; // +0xf8
    uint8_t padf9[0xf];
    unsigned char m108; // +0x108
    uint8_t pad109[0xf];
    unsigned char m118; // +0x118
    uint8_t pad119[0xf];
    BSGeometry* m128; // +0x128
};

struct BSGeometry
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char TESEffectShader_vftable_TESForm[];
extern unsigned char TESEffectShader_vftable_TESModel[];
void TESForm_dtor(void*);
void TESModel_dtor(void*);
void TESTexture_dtor(void*);

void TESEffectShader_dtor(TESEffectShader* apArg1)
{
    apArg1->m0 = TESEffectShader_vftable_TESForm;
    apArg1->m20 = TESEffectShader_vftable_TESModel;
    if (apArg1->m128 != 0)
    {
        BSGeometry* value = apArg1->m128;
        long count0 = _InterlockedDecrement((long*)&apArg1->m128->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    TESTexture_dtor(&apArg1->m118);
    TESTexture_dtor(&apArg1->m108);
    TESTexture_dtor(&apArg1->mf8);
    TESModel_dtor(&apArg1->m20);
    TESForm_dtor(apArg1);
}
}   // namespace ns_TESEffectShader_dtor

// @f4 0x140311200  shared/tesforms/objects/TESEffectShader.cpp:142
// Does nothing (an empty override or callback).
void TESEffectShader_InitializeData()
{
}

// @f4 0x140311210  shared/tesforms/objects/TESEffectShader.cpp:223
namespace ns_TESEffectShader_Load {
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
    CHUNK_ICON = 0x4E4F4349,
    CHUNK_NAM7 = 0x374D414E,
    CHUNK_NAM8 = 0x384D414E,
};

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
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
    void LoadData(TESFile* file, void* data, uint16_t size); // copies the chunk into data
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
    void LoadTextureChunk(TESFile* file);                            // loads a texture path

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

namespace BSStreamer
{
    // src: symbol map (BSStreamer::ScrapAllocator::Allocate / Free)
    struct ScrapAllocator
    {
        void Allocate();                                     // Allocate
        void Free();                                     // Free

        char* m_data;       // 00
        uint32_t m_size;    // 08
    };

    // src: symbol map (BSStreamer::ScrapStreamer): a chunk loaded into scrap memory, read value by value
    class ScrapStreamer : public ScrapAllocator
    {
    public:
        void Start(uint16_t version)
        {
            m_cur = m_data;
            m_version = version;
        }

        char* m_cur;            // 10
        uint16_t m_version;     // 18
    };
}

// src: symbol map (EffectShaderData::LoadFrom)
struct EffectShaderData
{
    void LoadFrom(const BSStreamer::ScrapStreamer& stream);

    uint8_t pad00[0xa8];
};

// src: RTTI (TESEffectShader)
class TESEffectShader : public TESForm, public TESModel
{
public:
    virtual bool Load(TESFile* file);

    EffectShaderData m_data;                // 50 DATA / DNAM
    TESTexture m_fillTexture;               // f8 ICON
    TESTexture m_holesTexture;              // 108 NAM7
    TESTexture m_membranePaletteTexture;    // 118 NAM8
};

// src: symbol map (TESEffectShader::Load)
bool TESEffectShader::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0x58)
        return false;
    ClearData();
    LoadForm(apFile);
    TESForm_SetInitialized(false);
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
            LoadModelChunk(apFile);
            break;
        case CHUNK_ICON:
            m_fillTexture.LoadTextureChunk(apFile);
            break;
        case CHUNK_NAM7:
            m_holesTexture.LoadTextureChunk(apFile);
            break;
        case CHUNK_NAM8:
            m_membranePaletteTexture.LoadTextureChunk(apFile);
            break;
        case CHUNK_DATA:
            if (apFile->m_formVersion < 0x3e)
                LoadData(apFile, &m_data, sizeof(m_data));
            else
                LoadData(apFile, 0, 0);
            break;
        case CHUNK_DNAM: {
            BSStreamer::ScrapStreamer stream;
            stream.m_size = apFile->m_chunkSize;
            stream.Allocate();
            stream.Start(apFile->m_formVersion);
            if (apFile->GetChunkData(stream.m_data, stream.m_size))
                m_data.LoadFrom(stream);
            stream.Free();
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
}   // namespace ns_TESEffectShader_Load

// @f4 0x140311510  shared/tesforms/objects/TESEffectShader.cpp:148
namespace ns_TESEffectShader_InitItemImpl {
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t BGSAudio_GetSoundDescriptor_uint(uint32_t);

void TESEffectShader_InitItemImpl(uint64_t self, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    if (!((static_cast<uint8_t>((value61 >> 3)) & 1) != 0)) {
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(self + 0xc0);
        outputValue1 = value191;
        if (!(value191 == 0)) {
            outputValue1 = value191;
            const uint64_t callResult401 = TESForm_GetFile(self, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult401);
            const uint32_t value581 = outputValue1;
            const uint64_t callResult621 = BGSAudio_GetSoundDescriptor_uint(value581);
            *reinterpret_cast<uint64_t*>(self + 0xc0) = callResult621;
        }
        TESForm_SetInitialized(self, 1);
    }
}
}   // namespace ns_TESEffectShader_InitItemImpl

// @f4 0x140311af0  shared/tesforms/objects/TESEffectShader.cpp:538
namespace ns_TESEffectShader_StartEffectShader {
struct NiAVObject;
struct BSShaderProperty;
struct ChildObject;


struct BSShaderProperty {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void ForEachTexture();
    virtual void QShader();
    virtual void ClearUnusedMaterialValues();
    virtual void ClarifyShader();
    virtual void GetBaseTexture();
    virtual void GetWaterFogPassList();
    virtual bool AcceptsEffectData();

    uint8_t unk08Pad[0x28];
    uint64_t ulFlags;
};

struct BSEffectShaderData {
    void* unk00;
    bool (*DeleteThis)(void* target);
};

struct ChildObject {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x110];
    NiAVObject** items;
    uint16_t unk130;
    uint16_t count;
};

struct NiAVObject {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual ChildObject* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void* IsGeometry();

    void* unk08Data;
    BSFixedString name;
    uint8_t unk18Pad[0x120];
    BSShaderProperty* unk138;
};

struct TESEffectShader {
    uint8_t unk00[0xe8];
    uint32_t flags;
    uint32_t StartEffectShader(NiAVObject* object, BSEffectShaderData* effectData, bool useAll);
};

extern BSFixedString screenGeomName;
extern uint32_t S19_TESEffectShader;
extern BSFixedString screenDustGeomName_TESEffectShader;
extern uint8_t atexit_TESEffectShader_StartEffectShader_screenGeomName;
extern uint8_t atexit_TESEffectShader_StartEffectShader_screenDustGeomName;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_atonexit(void* table);
void BSShaderProperty_SetEffectShaderData(BSShaderProperty* user, BSEffectShaderData* block);

static inline bool ReadFlag(const bool* flag)
{
    return *flag;
}

uint32_t TESEffectShader::StartEffectShader(NiAVObject* apObject,
                       BSEffectShaderData* apEffectShaderData, bool abBloodGeometry)
{
    BSShaderProperty* target;
    uint32_t result = 0;
    if (apObject == 0)
        goto done;

    if (apObject->IsGeometry() != 0)
    {
        uint32_t flags = S19_TESEffectShader;
        target = apObject->unk138;
        if ((flags & 1) == 0)
        {
            S19_TESEffectShader = flags | 1;
            BSFixedString_ctor_char(&screenGeomName, "Screen:0");
            atexit_atonexit(&atexit_TESEffectShader_StartEffectShader_screenGeomName);
            flags = S19_TESEffectShader;
        }
        if ((flags & 2) == 0)
        {
            S19_TESEffectShader = flags | 2;
            BSFixedString_ctor_char(&screenDustGeomName_TESEffectShader, "ScreenDust:0");
            atexit_atonexit(&atexit_TESEffectShader_StartEffectShader_screenDustGeomName);
        }
        if (target == 0)
            goto done;
        if (!target->AcceptsEffectData())
            goto done;
        if (apObject->name.pData == screenGeomName.pData)
            goto done;
        if (apObject->name.pData == screenDustGeomName_TESEffectShader.pData)
            goto done;

        unsigned char flagByte = static_cast<unsigned char>(this->flags >> 5);
        if ((flagByte & 1) != 0)
        {
            uint64_t value = target->ulFlags;
            if ((value & 0x400) > 0)
                goto checkFlag;
            if ((value & 0x200000) <= 0)
                goto done;
        }

checkFlag:
        if (ReadFlag(&abBloodGeometry))
        {
            if ((target->ulFlags & 0x2000000000000ULL) <= 0)
                goto done;
        }
        result = 1;
        BSShaderProperty_SetEffectShaderData(target, apEffectShaderData);
        goto done;
    }

    {
        ChildObject* children = apObject->unk20();
        if (children == 0)
            goto done;
        if (apEffectShaderData != 0)
        {
            if (apEffectShaderData->DeleteThis != 0)
            {
                if (apEffectShaderData->DeleteThis(&children->unk10))
                    goto done;
            }
        }
        for (uint32_t index = 0; index < children->count; ++index)
        {
            NiAVObject* child = children->items[index];
            result += StartEffectShader(child, apEffectShaderData, ReadFlag(&abBloodGeometry));
        }
    }

done:
    return result;
}
}   // namespace ns_TESEffectShader_StartEffectShader

// @f4 0x140311cc0  shared/tesforms/objects/TESEffectShader.cpp:579
namespace ns_TESEffectShader_StopEffectShader {
// BSEffectShaderData  // src: PDB 1.10.155
struct BSEffectShaderData {
    volatile long uiRefCount;   // 0x0
    char pad0[0x4];
    bool (*pNodeFilterFunction)(const BSFixedString* name);   // 0x8
};

// BSShaderProperty  // src: PDB 1.10.155
struct BSShaderProperty {
    char pad0[0x2c];
    int iLastRenderPassState;   // 0x2c
    char pad1[0x20];
    BSEffectShaderData* pEffectData;   // 0x50
};

// BSEffectShaderData::`scalar deleting destructor'  // src: PDB 1.10.155
void BSEffectShaderData_scalar_deleting_dtor(BSEffectShaderData* pEffectData, int flags);

// BSShaderProperty::ClearRenderPasses  // src: PDB 1.10.155
void BSShaderProperty_ClearRenderPasses(BSShaderProperty* pShaderProperty);

struct NiNode;

// NiAVObject  // src: PDB 1.10.155
struct NiAVObject {
    virtual void* slot0() {}
    virtual void* DeleteThis() {}
    virtual void* GetRTTI() {}
    virtual void* slot3() {}
    virtual NiNode* IsNode_2() { return nullptr; }   // slot 4, vtable +0x20
    virtual void* IsSwitchNode() {}
    virtual void* IsFadeNode() {}
    virtual void* IsMultiBoundNode() {}
    virtual NiAVObject* IsGeometry() { return nullptr; }   // slot 8, vtable +0x40

    char pad[0x130];
    BSShaderProperty* m_spControllers;   // 0x138
};

// NiNode  // src: PDB 1.10.155
struct NiNode {
    char pad0[0x10];
    BSFixedString m_kName;   // 0x10
    char pad1[0x110];
    NiAVObject** m_pChildren;   // 0x128
    char pad2[0x2];
    unsigned short m_usSize;   // 0x132
};

// TESEffectShader  // src: PDB 1.10.155
struct TESEffectShader {
    void StopEffectShader(NiAVObject* apObject, BSEffectShaderData* apEffectShaderData);
};

extern "C" long _InterlockedDecrement(volatile long* value);

// TESEffectShader::StopEffectShader  // src: PDB 1.10.155
void TESEffectShader::StopEffectShader(NiAVObject* apObject,
                   BSEffectShaderData* apEffectShaderData)
{
    if (apObject == nullptr)
        return;

    if (apObject->IsGeometry() != nullptr) {
        BSShaderProperty* pShader = apObject->m_spControllers;
        if (pShader == nullptr)
            return;
        BSEffectShaderData* pEffectData = pShader->pEffectData;
        if (pEffectData != apEffectShaderData)
            return;
        pShader->iLastRenderPassState = 0x7FFFFFFF;
        if (pEffectData != nullptr && _InterlockedDecrement(&pEffectData->uiRefCount) == 0) {
            BSEffectShaderData* pToDelete = pShader->pEffectData;
            if (pToDelete != nullptr)
                BSEffectShaderData_scalar_deleting_dtor(pToDelete, 1);
        }
        pShader->pEffectData = nullptr;
        BSShaderProperty_ClearRenderPasses(pShader);
    } else {
        NiNode* pNode = apObject->IsNode_2();
        if (pNode == nullptr)
            return;
        if (apEffectShaderData != nullptr) {
            bool (*pFilter)(const BSFixedString*) = apEffectShaderData->pNodeFilterFunction;
            if (pFilter != nullptr && pFilter(&pNode->m_kName))
                return;
        }
        for (unsigned int i = 0; i < pNode->m_usSize;
             StopEffectShader(pNode->m_pChildren[i++], apEffectShaderData))
        {
        }
    }
}
}   // namespace ns_TESEffectShader_StopEffectShader

// @f4 0x140312270  shared/tesforms/objects/TESEffectShader.cpp:651
// src: PC_PDB_2019 0x140312270
// Forwards fill-alpha envelope fields into AnimateValue with the min fade rate literal.

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESEffectShader {
public:
	float AnimateValue(
		float afCurrentValue,
		float afTimeDelta,
		float afTime,
		bool abFade,
		float afFadeIn,
		float afFadeOut,
		float afFullTime,
		float afFullValue,
		float afPersistentValue,
		float afMinFadeRate);

	float AnimateFillEffectAlpha(
		float afCurrentAlpha,
		float afTimeDelta,
		float afTime,
		bool abFade);

private:
	uint8_t _pad0[0x60];
	float fFillEffectFadeInTime;       // +0x60
	float fFillEffectFullTime;         // +0x64
	float fFillEffectFadeOutTime;      // +0x68
	float fFillEffectPersistentAlpha;  // +0x6c
	uint8_t _pad1[0x30];
	float fFillEffectFullAlpha;        // +0xa0
};

float TESEffectShader::AnimateFillEffectAlpha(
	float afCurrentAlpha,
	float afTimeDelta,
	float afTime,
	bool abFade)
{
	return AnimateValue(
		afCurrentAlpha,
		afTimeDelta,
		afTime,
		abFade,
		fFillEffectFadeInTime,
		fFillEffectFadeOutTime,
		fFillEffectFullTime,
		fFillEffectFullAlpha,
		fFillEffectPersistentAlpha,
		0.05f);
}

// @f4 0x1403122e0  shared/tesforms/objects/TESEffectShader.cpp:659
extern float fEffectShaderFillEdgeMinFadeRate_uValue_str;

struct ObjectState {
    uint8_t unk00[0x88];
    float unk88;
    float unk8c;
    float unk90;
    volatile float unk94;
    uint8_t unk98[0xc];
    float unka4;
    __forceinline ObjectState(const ObjectState& rhs_) { unk88 = rhs_.unk88; unk8c = rhs_.unk8c; unk90 = rhs_.unk90; unk94 = rhs_.unk94; unka4 = rhs_.unka4; memcpy(unk00, rhs_.unk00, sizeof(unk00)); memcpy(unk98, rhs_.unk98, sizeof(unk98)); }
    ObjectState() {}
};

void TESEffectShader_AnimateValue(ObjectState* state, float f1, float f2, float f3,
                   uint8_t flag, float v1, float v2, float v3, float v4,
                   float v5, float v6);

void TESEffectShader_AnimateEdgeEffectAlpha(ObjectState* state, float f1, float f2, float f3, uint8_t flag)
{
    TESEffectShader_AnimateValue(state, f1, f2, f3, flag,
                  state->unk88, state->unk90, state->unk8c, state->unka4,
                  state->unk94, fEffectShaderFillEdgeMinFadeRate_uValue_str);
}

// @f4 0x140312450  shared/tesforms/objects/TESEffectShader.cpp:667
extern float NI_TWO_PI_TESEffectShader;
// src: reasoned — evaluates a sine wave from frequency and amplitude
// parameters.
float EvaluateObjectSineWave(const void *object, float phase) {
  const uint8_t *data = static_cast<const uint8_t *>(object);
  return sinf(NI_TWO_PI_TESEffectShader * phase *
              *reinterpret_cast<const float *>(data + 0x9C)) *
         *reinterpret_cast<const float *>(data + 0x98);
}

// @f4 0x140312490  shared/tesforms/objects/TESEffectShader.cpp:673
namespace ns_TESEffectShader_CalculateFillEffectPulse {
extern float NI_TWO_PI_TESEffectShader;
// src: reasoned — evaluates a sine wave from frequency and amplitude
// parameters.
float EvaluateSecondarySineWave(const void *object, float afTime) {
  const uint8_t *data = static_cast<const uint8_t *>(object);
  return sinf(NI_TWO_PI_TESEffectShader * afTime *
              *reinterpret_cast<const float *>(data + 0x74)) *
         *reinterpret_cast<const float *>(data + 0x70);
}
}   // namespace ns_TESEffectShader_CalculateFillEffectPulse

// @f4 0x1403124c0  shared/tesforms/objects/TESEffectShader.cpp:737
namespace ns_TESEffectShader_GetFullEffectTime {
struct TESEffectShader
{
    char pad00[0x60];
    float Data_fFillAlphaFadeInTime;
    float Data_fFillAlphaFullTime;
    float Data_fFillAlphaFadeOutTime;
    char pad6c[0x1c];
    float Data_fEdgeAlphaFadeInTime;
    float Data_fEdgeAlphaFullTime;
    float Data_fEdgeAlphaFadeOutTime;
    float GetFullEffectTime() const;
};

float TESEffectShader::GetFullEffectTime() const
{
    float maxSum = Data_fEdgeAlphaFullTime + Data_fEdgeAlphaFadeInTime + Data_fEdgeAlphaFadeOutTime;
    float minSum = Data_fFillAlphaFullTime + Data_fFillAlphaFadeInTime + Data_fFillAlphaFadeOutTime;
    if (maxSum > minSum)
        return maxSum;
    return minSum;
}
}   // namespace ns_TESEffectShader_GetFullEffectTime

// @f4 0x140312500  shared/tesforms/objects/TESEffectShader.cpp:747
namespace ns_TESEffectShader_GetFadeInTime {
struct TESEffectShader {
    uint8_t unk00[0x60];
    float Data_fFillAlphaFadeInTime;
    float Data_fFillAlphaFullTime;
    uint8_t unk68[0x20];
    float Data_fEdgeAlphaFadeInTime;
    float Data_fEdgeAlphaFullTime;
    float GetFadeInTime();
};

// The larger of the two sums.
float TESEffectShader::GetFadeInTime()
{
    float second = Data_fEdgeAlphaFullTime + Data_fEdgeAlphaFadeInTime;
    float first = Data_fFillAlphaFullTime + Data_fFillAlphaFadeInTime;
    return second > first ? second : first;
}
}   // namespace ns_TESEffectShader_GetFadeInTime

// @f4 0x140312530  shared/tesforms/objects/TESEffectShader.cpp:109
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    NiColorA() {}

    NiColorA(float afR, float afG, float afB, float afA)
        : r(afR), g(afG), b(afB), a(afA)
    {
    }

    NiColorA& operator*=(float afScalar)
    {
        r *= afScalar;
        g *= afScalar;
        b *= afScalar;
        a *= afScalar;
        return *this;
    }
};

// src: PC_PDB_2019 0x140312530
NiColorA CreateNiColorA(unsigned int auiPackedRGB)
{
    NiColorA color;
    color = NiColorA(
        static_cast<float>(static_cast<unsigned char>(auiPackedRGB)),
        static_cast<float>(static_cast<unsigned char>(static_cast<unsigned short>(auiPackedRGB) >> 8)),
        static_cast<float>(static_cast<unsigned char>(auiPackedRGB >> 16)),
        0.0f);
    color *= (1.0f / 255.0f);
    return color;
}

// @f4 0x1403125c0  shared/tesforms/objects/TESEffectShader.cpp:184
// src: PC_PDB_2019 0x1403125c0
unsigned int LocalFn(int flag) {
    unsigned int res = 1;
    switch (flag) {
    case 1:
        res = 1;
        break;
    case 2:
        res = 2;
        break;
    case 4:
        res = 4;
        break;
    case 8:
        res = 8;
        break;
    case 16:
        res = 16;
        break;
    case 32:
        res = 32;
        break;
    case 64:
        res = 64;
        break;
    case 128:
        res = 128;
        break;
    default:
        break;
    }
    return res;
}

// @f4 0x1403126d0  shared/tesforms/objects/TESEffectShader.cpp:522
struct CheckNodeFilter_Object
{
    uint8_t unk00[0x08];
    void* func;
};

extern "C" uint8_t CheckNodeFilter(CheckNodeFilter_Object* rcx, void* rdx)
{
    if (rcx != nullptr)
    {
        void* func = rcx->func;
        if (func != nullptr)
        {
            typedef uint8_t (*FuncPtr)(void*);
            return ((FuncPtr)func)(rdx);
        }
    }

    return 0;
}

// @f4 0x1403126f0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESEffectShader_lambda_af771232_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140312700  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESEffectShader_lambda_af771232_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140312780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESEffectShader_lambda_e3f69281_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESEffectShader_lambda_e3f69281_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESEffectShader_lambda_e3f69281_operator_call

// @f4 0x140312810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESEffectShader_lambda_da7e51ac_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESEffectShader_lambda_da7e51ac_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESEffectShader_lambda_da7e51ac_operator_call

// @f4 0x140312860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESEffectShader_lambda_da7e51ac_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESEffectShader_lambda_da7e51ac_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESEffectShader_lambda_da7e51ac_helper_func_cdecl

// @f4 0x1403128e0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESEffectShader_lambda_e833d366_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140312900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESEffectShader_lambda_e833d366_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESEffectShader_lambda_e833d366_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESEffectShader_lambda_e833d366_helper_func_cdecl

// @f4 0x140312d90  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESEffectShader_88_ctor {
class TESEffectShader;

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
ConcreteFormFactory<TESEffectShader, 88>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(88, this);
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_ctor

// @f4 0x140312e10  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESEffectShader_88_dtor {
class TESEffectShader;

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
ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(88);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_dtor

// @f4 0x140312ec8
namespace ns_TESEffectShader_vector_deleting_dtor {
struct TESEffectShaderPrimaryBase {
    virtual ~TESEffectShaderPrimaryBase();
    char pad[0x18];
};

struct TESEffectShaderSecondaryBase {
    virtual ~TESEffectShaderSecondaryBase();
};

class TESEffectShader : public TESEffectShaderPrimaryBase, public TESEffectShaderSecondaryBase {
public:
    // src: RTTI 0x140312ec8
    virtual ~TESEffectShader();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESEffectShader>();
}   // namespace ns_TESEffectShader_vector_deleting_dtor

// @f4 0x140312ee0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESEffectShader_88_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESEffectShader;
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

ConcreteFormFactory<TESEffectShader, 88>* ConcreteFormFactory_TESEffectShader_88_scalar_deleting_dtor(ConcreteFormFactory<TESEffectShader, 88>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140312f50
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESEffectShader;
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

ConcreteFormFactory<TESEffectShader, 88>* ConcreteObjectFormFactory_TESEffectShader_88_31_6_scalar_deleting_dtor(ConcreteFormFactory<TESEffectShader, 88>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140312fc0
namespace ns_TESEffectShader_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESEffectShader_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESEffectShader_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESEffectShader_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESEffectShader_scalar_deleting_dtor

// @f4 0x140313020  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESEffectShader_88_Create {
class MemoryManager;
class TESEffectShader;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESEffectShader* TESEffectShader_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESEffectShader, static_cast<ENUM_FORM_ID>(88)> {
public:
    virtual TESEffectShader* Create();
};

// src: RTTI identifies the form factory specialization.
TESEffectShader* ConcreteFormFactory<TESEffectShader, static_cast<ENUM_FORM_ID>(88)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x130;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESEffectShader_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_Create

// @f4 0x140313200  shared/formcomponents/TESForm.h:219
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESEffectShader factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESEffectShaderFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x58);
}

// @f4 0x140313210  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESEffectShader_88_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESEffectShader_88_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_GetFormName

// @f4 0x140313220  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESEffectShader factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESEffectShaderFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectCategory

// @f4 0x140313230  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectName

// @f4 0x140313240  shared/formcomponents/TESForm.h:234
int ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectType()
{
    return 31;
}

// @f4 0x140313250  shared/tesforms/objects/TESEffectShader.h:163
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    unsigned int unka8;
};

unsigned int TESEffectShader_GetTextureBlendModeDest(C* self)
{
    return self->unka8;
}

// @f4 0x140313260  shared/tesforms/objects/TESEffectShader.h:160
namespace ns_TESEffectShader_GetTextureBlendModeSource {
// Stand-in for the pointed-to type until include/ defines it.
struct TESEffectShader {
    uint8_t unknown0[80];
    int Data_eTextureBlendModeSource;
    int GetTextureBlendModeSource();
};

// Reads the value through argument 1.
int TESEffectShader::GetTextureBlendModeSource() { return Data_eTextureBlendModeSource; }
}   // namespace ns_TESEffectShader_GetTextureBlendModeSource

// @f4 0x140313270  shared/tesforms/objects/TESEffectShader.h:169
namespace ns_TESEffectShader_GetTextureZTestFunction {
// Stand-in for the pointed-to type until include/ defines it.
struct TESEffectShader {
    uint8_t unknown0[88];
    int Data_eTextureZTestFunction;
    int GetTextureZTestFunction();
};

// Reads the value through argument 1.
int TESEffectShader::GetTextureZTestFunction() { return Data_eTextureZTestFunction; }
}   // namespace ns_TESEffectShader_GetTextureZTestFunction

// @f4 0x140313280  shared/tesforms/objects/TESEffectShader.h:306
namespace ns_TESEffectShader_IsFlagSet {
// TESEffectShader::IsFlagSet  // src: PDB 1.10.155
struct TESEffectShader
{
    char pad_0x00[0xE8];
    unsigned int uiFlags;
};

bool __fastcall TESEffectShader_IsFlagSet(const TESEffectShader* a_this, unsigned int aeFlag)
{
    return (aeFlag & a_this->uiFlags) != 0;
}
}   // namespace ns_TESEffectShader_IsFlagSet

// @f4 0x140313290  gamebryo/corelibs/nimain/win32/NiMath.inl:132
// The larger of two floats (the second when they are equal or unordered).
float NiMax(float a_first, float a_second)
{
	return a_first > a_second ? a_first : a_second;
}

// @f4 0x1403132b0  shared/tesforms/objects/TESEffectShader.h:261
namespace ns_TESEffectShader_QAmbientSound {
class BGSSoundDescriptorForm;
struct TESEffectShader {
    char m_pad_0x0[0xc0];
    BGSSoundDescriptorForm* Data_pAmbientSound;
    BGSSoundDescriptorForm* QAmbientSound();
};

BGSSoundDescriptorForm* TESEffectShader::QAmbientSound() { return Data_pAmbientSound; }
}   // namespace ns_TESEffectShader_QAmbientSound

// @f4 0x1403132c0  bsshader/shaders/BSEffectShaderData.h:145
// Stand-in for the object this getter reads.
struct ValueHolderC0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    float unk50;    // 50
};

float BSEffectShaderData_QBaseFillAlpha(ValueHolderC0* holder)
{
    return holder->unk50;
}

// @f4 0x1403132d0  bsshader/shaders/BSEffectShaderData.h:175
// Stand-in for the object this getter reads.
struct ValueHolder
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    float unk50;    // 50
    float unk54;    // 54
};

float BSEffectShaderData_QBaseRimAlpha(ValueHolder* holder)
{
    return holder->unk54;
}

// @f4 0x1403132e0  bsshader/shaders/BSEffectShaderData.h:340
namespace ns_BSEffectShaderData_QNodeFilterFunction {
struct BSEffectShaderData {
    uint64_t unk00;
    void* pNodeFilterFunction;
    void* QNodeFilterFunction();
};

void* BSEffectShaderData::QNodeFilterFunction() {
    return pNodeFilterFunction;
}
}   // namespace ns_BSEffectShaderData_QNodeFilterFunction

// @f4 0x1403132f0  bsshader/shaders/BSEffectShaderData.h:185
// Stand-in for the object this getter reads.
struct ValueHolderF0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    float unk50;    // 50
    float unk54;    // 54
    float unk58;    // 58
};

float BSEffectShaderData_QUOffset(ValueHolderF0* holder)
{
    return holder->unk58;
}

// @f4 0x140313300  bsshader/shaders/BSEffectShaderData.h:195
// Stand-in for the object this getter reads.
struct ValueHolder00
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    uint64_t unk50; // 50
    float unk58;    // 58
    float unk5c;    // 5C
};

float BSEffectShaderData_QVOffset(ValueHolder00* holder)
{
    return holder->unk5c;
}

// @f4 0x140313310  bsshader/shaders/BSEffectShaderData.h:334
namespace ns_BSEffectShaderData_SetAlpha {
struct BSEffectShaderData {
    char m_pad[0x83];
    unsigned char bAlpha;
    void SetAlpha(bool v);
};

void BSEffectShaderData::SetAlpha(bool abAlpha) { bAlpha = abAlpha; }
}   // namespace ns_BSEffectShaderData_SetAlpha

// @f4 0x140313320  bsshader/shaders/BSEffectShaderData.h:260
namespace ns_BSEffectShaderData_SetAlphaDestBlend {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[116];
    int eDestBlend;
    void SetAlphaDestBlend(unsigned int value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetAlphaDestBlend(unsigned int auiBlend) { eDestBlend = auiBlend; }
}   // namespace ns_BSEffectShaderData_SetAlphaDestBlend

// @f4 0x140313330  bsshader/shaders/BSEffectShaderData.h:250
namespace ns_BSEffectShaderData_SetAlphaSrcBlend {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[112];
    int eSrcBlend;
    void SetAlphaSrcBlend(unsigned int value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetAlphaSrcBlend(unsigned int auiBlend) { eSrcBlend = auiBlend; }
}   // namespace ns_BSEffectShaderData_SetAlphaSrcBlend

// @f4 0x140313340  bsshader/shaders/BSEffectShaderData.h:280
namespace ns_BSEffectShaderData_SetAlphaTestRef {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[124];
    bool ucAlphaTestRef;
    void SetAlphaTestRef(bool value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetAlphaTestRef(bool auiRef) { ucAlphaTestRef = auiRef; }
}   // namespace ns_BSEffectShaderData_SetAlphaTestRef

// @f4 0x140313350  bsshader/shaders/BSEffectShaderData.h:150
namespace ns_BSEffectShaderData_SetBaseFillAlpha {
// BSEffectShaderData_SetBaseFillAlpha: float setter at offset 0x50.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    float fBaseFillAlpha;
    void SetBaseFillAlpha(float v);
};
void BSEffectShaderData::SetBaseFillAlpha(float afAlpha) { fBaseFillAlpha = afAlpha; }
}   // namespace ns_BSEffectShaderData_SetBaseFillAlpha

// @f4 0x140313360  bsshader/shaders/BSEffectShaderData.h:130
namespace ns_BSEffectShaderData_SetBaseFillScale {
// BSEffectShaderData_SetBaseFillScale: float setter at offset 0x4c.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    int RimColor_a;
    float fBaseFillScale;
    void SetBaseFillScale(float v);
};
void BSEffectShaderData::SetBaseFillScale(float afBaseFillScale) { fBaseFillScale = afBaseFillScale; }
}   // namespace ns_BSEffectShaderData_SetBaseFillScale

// @f4 0x140313370  bsshader/shaders/BSEffectShaderData.h:180
namespace ns_BSEffectShaderData_SetBaseRimAlpha {
// BSEffectShaderData_SetBaseRimAlpha: float setter at offset 0x54.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    int fBaseFillAlpha;
    float fBaseRimAlpha;
    void SetBaseRimAlpha(float v);
};
void BSEffectShaderData::SetBaseRimAlpha(float afAlpha) { fBaseRimAlpha = afAlpha; }
}   // namespace ns_BSEffectShaderData_SetBaseRimAlpha

// @f4 0x140313380  bsshader/shaders/BSEffectShaderData.h:315
namespace ns_BSEffectShaderData_SetBaseTextureProjectedUVs {
struct BSEffectShaderData {
    char m_pad[0x80];
    unsigned char bBaseTextureProjectedUVs;
    void SetBaseTextureProjectedUVs(bool v);
};

void BSEffectShaderData::SetBaseTextureProjectedUVs(bool abProjected) { bBaseTextureProjectedUVs = abProjected; }
}   // namespace ns_BSEffectShaderData_SetBaseTextureProjectedUVs

// @f4 0x140313390  bsshader/shaders/BSEffectShaderData.h:99
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};


extern "C" void BSEffectShaderData_SetBlockOutTexture(RefObject* rcx, RefObject* rdx)
{
    RefObject* self = rcx;
    RefObject* other = rdx;

    RefObject* current_ptr = self->unk20;

    if (current_ptr == other)
    {
        return;
    }

    if (other != nullptr)
    {
        _InterlockedIncrement(&other->refCount);
    }

    self->unk20 = other;

    if (current_ptr != nullptr)
    {
        if (_InterlockedDecrement(&current_ptr->refCount) == 0)
        {
            void** vtable_ptr = (void**)current_ptr->vtable;
            void (*destructor)(void*) = (void (*)(void*))vtable_ptr[1];
            destructor(current_ptr);
        }
    }
}

// @f4 0x1403133c0  bsshader/shaders/BSEffectShaderData.h:240
namespace ns_BSEffectShaderData_SetBoundDiameter {
// BSEffectShaderData_SetBoundDiameter: float setter at offset 0x6c.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    int fEdgeExponent;
    float fBoundDiameter;
    void SetBoundDiameter(float v);
};
void BSEffectShaderData::SetBoundDiameter(float afBoundDiameter) { fBoundDiameter = afBoundDiameter; }
}   // namespace ns_BSEffectShaderData_SetBoundDiameter

// @f4 0x1403133d0  bsshader/shaders/BSEffectShaderData.h:230
namespace ns_BSEffectShaderData_SetEdgeExponent {
// BSEffectShaderData_SetEdgeExponent: float setter at offset 0x68.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    float fEdgeExponent;
    void SetEdgeExponent(float v);
};
void BSEffectShaderData::SetEdgeExponent(float afEdgeExponent) { fEdgeExponent = afEdgeExponent; }
}   // namespace ns_BSEffectShaderData_SetEdgeExponent

// @f4 0x1403133e0  bsshader/shaders/BSEffectShaderData.h:140
namespace ns_BSEffectShaderData_SetFillAlpha {
// BSEffectShaderData_SetFillAlpha: float setter at offset 0x38.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    float FillColor_a;
    void SetFillAlpha(float v);
};
void BSEffectShaderData::SetFillAlpha(float afAlpha) { FillColor_a = afAlpha; }
}   // namespace ns_BSEffectShaderData_SetFillAlpha

// @f4 0x1403133f0  bsshader/shaders/BSEffectShaderData.h:295
namespace ns_BSEffectShaderData_SetGrayscaleToAlpha {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[126];
    bool bGrayscaleToAlpha;
    void SetGrayscaleToAlpha(bool value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetGrayscaleToAlpha(bool abGrayscaleToAlpha) { bGrayscaleToAlpha = abGrayscaleToAlpha; }
}   // namespace ns_BSEffectShaderData_SetGrayscaleToAlpha

// @f4 0x140313400  bsshader/shaders/BSEffectShaderData.h:285
namespace ns_BSEffectShaderData_SetGrayscaleToColor {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[125];
    bool bGrayscaleToColor;
    void SetGrayscaleToColor(bool value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetGrayscaleToColor(bool abGrayscaleToColor) { bGrayscaleToColor = abGrayscaleToColor; }
}   // namespace ns_BSEffectShaderData_SetGrayscaleToColor

// @f4 0x140313410  bsshader/shaders/BSEffectShaderData.h:326
namespace ns_BSEffectShaderData_SetIgnoreBaseGeometryTextureAlpha {
struct BSEffectShaderData {
    char m_pad[0x81];
    unsigned char bIgnoreBaseGeomTexAlpha;
    void SetIgnoreBaseGeometryTextureAlpha(bool v);
};

void BSEffectShaderData::SetIgnoreBaseGeometryTextureAlpha(bool abIgnore) { bIgnoreBaseGeomTexAlpha = abIgnore; }
}   // namespace ns_BSEffectShaderData_SetIgnoreBaseGeometryTextureAlpha

// @f4 0x140313420  bsshader/shaders/BSEffectShaderData.h:305
namespace ns_BSEffectShaderData_SetIgnoreTextureAlpha {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[127];
    bool bIgnoreTextureAlpha;
    void SetIgnoreTextureAlpha(bool value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetIgnoreTextureAlpha(bool abIgnore) { bIgnoreTextureAlpha = abIgnore; }
}   // namespace ns_BSEffectShaderData_SetIgnoreTextureAlpha

// @f4 0x140313430  bsshader/shaders/BSEffectShaderData.h:330
namespace ns_BSEffectShaderData_SetLighting {
struct BSEffectShaderData {
    char m_pad[0x82];
    unsigned char bLighting;
    void SetLighting(bool v);
};

void BSEffectShaderData::SetLighting(bool abLit) { bLighting = abLit; }
}   // namespace ns_BSEffectShaderData_SetLighting

// @f4 0x140313440  bsshader/shaders/BSEffectShaderData.h:89
namespace ns_BSEffectShaderData_SetPaletteTexture {
// A reference-counted object that frees itself.  src: reasoned name
struct NiTexture {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct BSEffectShaderData {
    char unknown000[0x18];
    NiTexture* spPaletteTexture;

    void BSEffectShaderData_SetPaletteTexture(NiTexture* other);
};

// Takes a reference to the new object and releases the old one.
void BSEffectShaderData::BSEffectShaderData_SetPaletteTexture(NiTexture* apTex)
{
    NiTexture* old = spPaletteTexture;
    if (old != apTex) {
        if (apTex)
            _InterlockedIncrement(&apTex->refCount);
        spPaletteTexture = apTex;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSEffectShaderData_SetPaletteTexture

// @f4 0x140313470  bsshader/shaders/BSEffectShaderData.h:170
namespace ns_BSEffectShaderData_SetRimAlpha {
// BSEffectShaderData_SetRimAlpha: float setter at offset 0x48.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    float RimColor_a;
    void SetRimAlpha(float v);
};
void BSEffectShaderData::SetRimAlpha(float afAlpha) { RimColor_a = afAlpha; }
}   // namespace ns_BSEffectShaderData_SetRimAlpha

// @f4 0x140313480  bsshader/shaders/BSEffectShaderData.h:160
// src: REASONED copies the observed fields in order.
void CopyDword0To3CAnd4To40And8To44AndCTo48(uint32_t* dest, const uint32_t* src) {
    dest[15] = src[0];
    dest[16] = src[1];
    dest[17] = src[2];
    dest[18] = src[3];
}

// @f4 0x1403134a0  bsshader/shaders/BSEffectShaderData.h:190
namespace ns_BSEffectShaderData_SetUOffset {
// BSEffectShaderData_SetUOffset: float setter at offset 0x58.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    float fUOffset;
    void SetUOffset(float v);
};
void BSEffectShaderData::SetUOffset(float afOffset) { fUOffset = afOffset; }
}   // namespace ns_BSEffectShaderData_SetUOffset

// @f4 0x1403134b0  bsshader/shaders/BSEffectShaderData.h:210
namespace ns_BSEffectShaderData_SetUScale {
// BSEffectShaderData_SetUScale: float setter at offset 0x60.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    float fUScale;
    void SetUScale(float v);
};
void BSEffectShaderData::SetUScale(float afScale) { fUScale = afScale; }
}   // namespace ns_BSEffectShaderData_SetUScale

// @f4 0x1403134c0  bsshader/shaders/BSEffectShaderData.h:200
namespace ns_BSEffectShaderData_SetVOffset {
// BSEffectShaderData_SetVOffset: float setter at offset 0x5c.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    int fUOffset;
    float fVOffset;
    void SetVOffset(float v);
};
void BSEffectShaderData::SetVOffset(float afOffset) { fVOffset = afOffset; }
}   // namespace ns_BSEffectShaderData_SetVOffset

// @f4 0x1403134d0  bsshader/shaders/BSEffectShaderData.h:220
struct ObjectWithFloat64 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  void *unk58;
  uint32_t unk60;
  float value64;
};

void BSEffectShaderData_SetVScale(ObjectWithFloat64 *object, float value) {
  object->value64 = value;
}

// @f4 0x1403134e0  bsshader/shaders/BSEffectShaderData.h:270
namespace ns_BSEffectShaderData_SetZTestFunc {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[120];
    int eZTestFunc;
    void SetZTestFunc(int value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetZTestFunc(int aeTest) { eZTestFunc = aeTest; }
}   // namespace ns_BSEffectShaderData_SetZTestFunc

// @f4 0x1429c3380  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESEffectShader[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESEffectShader()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESEffectShader, 0);
}

// @f4 0x1429c3400  shared/tesforms/objects/TESEffectShader.cpp:66
namespace ns_init_sEffectShaderFactory {
extern void* sEffectShaderFactory;
extern void* ConcreteObjectFormFactory_TESEffectShader_88_31_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sEffectShaderFactory();
int atexit_atonexit(void (*apFunc)());

void init_sEffectShaderFactory()
{
	IFormFactory_RegisterFormFactory(0x58, &sEffectShaderFactory);
	sEffectShaderFactory = ConcreteObjectFormFactory_TESEffectShader_88_31_6_vftable;
	atexit_atonexit(atexit_sEffectShaderFactory);
}
}   // namespace ns_init_sEffectShaderFactory

// @f4 0x142b63cf0
namespace ns_atexit_TESEffectShader_StartEffectShader_screenDustGeomName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char screenDustGeomName_TESEffectShader;
void BSFixedString_dtor(void *object);

void atexit_TESEffectShader_StartEffectShader_screenDustGeomName() { BSFixedString_dtor(&screenDustGeomName_TESEffectShader); }
}   // namespace ns_atexit_TESEffectShader_StartEffectShader_screenDustGeomName

// @f4 0x142b63d00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char screenGeomName;
void BSFixedString_dtor(void *object);

void atexit_TESEffectShader_StartEffectShader_screenGeomName() { BSFixedString_dtor(&screenGeomName); }
