// Functions of shared/tesforms/gameplay/BGSSoundOutput in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include <string.h>
#include <utility>
#include <stdlib.h>
#include "shared/ArenaPage.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/BlockPool.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/ObjectArena.h"
#include "shared/PoolBlock.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "BSFixedString.h"
#include "shared/IFormFactory.h"
#include "fields/BGSSoundOutput.h"
#include "types/BGSAudioEffectChain.h"
#include "enums/OBJECT_TYPE.h"

// @f4 0x1404bfb90  shared/tesforms/gameplay/BGSSoundOutput.cpp:74
namespace ns_BGSSoundOutput_ctor {
// BGSSoundOutput's constructor: builds the TESForm base, installs both vtables, sets the form type
// (0x87) and clears the output model's attenuation and channel state.
// src: RTTI (??_7BGSSoundOutput@@6B@)

class TESForm;

void TESForm_ctor(TESForm* form);   // TESForm's constructor

class TESFileArray;
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();

    TESFileArray* sourceFiles;    // +0x08
    uint32_t formFlags;   // +0x10
    uint32_t formID;      // +0x14
    uint16_t inGameFlags; // +0x18
    uint8_t formType;     // +0x1a
    uint8_t unk1b;
    uint32_t unk1c;
};


class BGSAudioEffectChain;
class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
public:
    BGSSoundOutput();
    virtual ~BGSSoundOutput();

    void* attenuation;    // +0x28
    void* outputValues;   // +0x30
    BGSAudioEffectChain* staticAttenuation; // +0x38
    void* channels;       // +0x40
    uint16_t flags;       // +0x48
};

BGSSoundOutput::BGSSoundOutput()
    : attenuation(0), outputValues(0), staticAttenuation(0), channels(0), flags(0)
{
    formType = 0x87;
}
}   // namespace ns_BGSSoundOutput_ctor

// @f4 0x1404bfbe0  shared/tesforms/gameplay/BGSSoundOutput.cpp:80
namespace ns_BGSSoundOutput_dtor {
struct BGSSoundOutput
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
};
extern void* BGSSoundOutput_vftable_TESForm[];
extern void* BGSSoundOutput_vftable_BSISoundOutputModel[];
void BGSSoundOutput_ClearData(BGSSoundOutput* apThis);
void BSISoundOutputModel_dtor(void* apThis);
void TESForm_dtor(BGSSoundOutput* apThis);

void BGSSoundOutput_dtor(BGSSoundOutput* apThis)
{
	apThis->pVtable = BGSSoundOutput_vftable_TESForm;
	apThis->pVtable20 = BGSSoundOutput_vftable_BSISoundOutputModel;
	BGSSoundOutput_ClearData(apThis);
	BSISoundOutputModel_dtor(&apThis->pVtable20);
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSSoundOutput_dtor

// @f4 0x1404bfc30  shared/tesforms/gameplay/BGSSoundOutput.cpp:196
namespace ns_BGSSoundOutput_Load {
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
    CHUNK_NAM1 = 0x314D414E,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_VNAM = 0x4D414E56,
    CHUNK_ENAM = 0x4D414E45,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_ATTN = 0x4E545441,
    CHUNK_ONAM = 0x4D414E4F,
    CHUNK_SNAM = 0x4D414E53,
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

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

void* AllocateDefaultAlignedBytes(size_t size);

class BGSAudioEffectChain;

// src: RTTI (BGSSoundOutput)
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
public:
    // src: reasoned name (ATTN chunk layout)
    struct AttenuationData
    {
        void SetupDoubleFade(float minDistance, float maxDistance, uint8_t curve0, uint8_t curve2);   // builds the curve

        void Set(float minDistance, float maxDistance, uint8_t curve0, uint8_t curve1, uint8_t curve2, uint8_t curve3)
        {
            m_fadeInStart = 0.0f;
            m_fadeInEnd = 0.0f;
            m_fadeOutStart = minDistance;
            m_fadeOutEnd = maxDistance;
            m_fadeInCurve[0] = 0;
            m_fadeInCurve[1] = 0;
            m_fadeInCurve[2] = 0;
            m_fadeInCurve[3] = 0;
            m_fadeOutCurve[0] = curve0;
            m_fadeOutCurve[1] = curve1;
            m_fadeOutCurve[2] = curve2;
            m_fadeOutCurve[3] = curve3;
        }

        float m_fadeInStart;        // 00
        float m_fadeInEnd;          // 04
        float m_fadeOutStart;       // 08
        float m_fadeOutEnd;         // 0c
        uint8_t m_fadeInCurve[4];   // 10
        uint8_t m_fadeOutCurve[4];  // 14
    };

    // src: symbol map (BGSSoundOutput::DynamicAttenuationCharacteristics)
    struct DynamicAttenuationCharacteristics
    {
        virtual ~DynamicAttenuationCharacteristics();
        DynamicAttenuationCharacteristics* BGSSoundOutput_DynamicAttenuationCharacteristics_ctor();       // constructor

        AttenuationData m_data; // 08
    };

    // src: symbol map (BGSSoundOutput::SpeakerArrays)
    struct SpeakerArrays
    {
        SpeakerArrays* BGSSoundOutput_SpeakerArrays_ctor();                           // constructor

        uint8_t m_data[0x18];
    };

    // src: reasoned name (old ANAM chunk layout)
    struct OldAttenuationData
    {
        uint32_t m_unknown00;   // 00
        float m_minDistance;    // 04
        float m_maxDistance;    // 08
        uint8_t m_curveSet;     // 0c
        uint8_t m_curve[4];     // 0d
    };

    // src: reasoned name (FNAM/NAM1 data)
    struct Data
    {
        uint32_t m_value;
    };

    virtual bool Load(TESFile* file);

    DynamicAttenuationCharacteristics* m_attenuation;   // 28 ANAM/ATTN
    SpeakerArrays* m_speakerArrays;                     // 30 ONAM
    BGSAudioEffectChain* m_effectChain;                 // 38 ENAM
    Data m_data;                                        // 40 FNAM/NAM1
    uint32_t m_type;                                    // 44 MNAM
    uint16_t m_staticAttenuation;                       // 48 VNAM
};

// src: symbol map (BGSSoundOutput::Load)
bool BGSSoundOutput::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0x87)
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
        case CHUNK_NAM1:
            apFile->GetChunkData(&m_data, sizeof(m_data));
            break;
        case CHUNK_FNAM:
            apFile->GetChunkData(&m_data, sizeof(m_data));
            m_data.m_value &= 0x00ffffff;
            m_data.m_value |= 0x32000000;
            break;
        case CHUNK_MNAM: {
            uint32_t type = 0;
            apFile->GetChunkData(&type, sizeof(type));
            m_type = type;
            break;
        }
        case CHUNK_VNAM:
            apFile->GetChunkData(&m_staticAttenuation, sizeof(m_staticAttenuation));
            break;
        case CHUNK_ENAM: {
            uint32_t formID = 0;
            if (apFile->GetChunkData(&formID, sizeof(formID)))
                m_effectChain = (BGSAudioEffectChain*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ANAM: {
            if (!m_attenuation) {
                void* memory = AllocateDefaultAlignedBytes(sizeof(DynamicAttenuationCharacteristics));
                m_attenuation = memory ? static_cast<DynamicAttenuationCharacteristics*>(memory)->BGSSoundOutput_DynamicAttenuationCharacteristics_ctor() : 0;
            }
            OldAttenuationData oldData;
            apFile->GetChunkData(&oldData, sizeof(oldData));
            DynamicAttenuationCharacteristics* attenuation = m_attenuation;
            if (!oldData.m_curveSet)
                attenuation->m_data.SetupDoubleFade(oldData.m_minDistance, oldData.m_maxDistance, oldData.m_curve[0], oldData.m_curve[2]);
            else
                attenuation->m_data.Set(oldData.m_minDistance, oldData.m_maxDistance, oldData.m_curve[0], oldData.m_curve[1], oldData.m_curve[2],
                                        oldData.m_curve[3]);
            break;
        }
        case CHUNK_ATTN:
            if (!m_attenuation) {
                void* memory = GetMemoryManager().Allocate(sizeof(DynamicAttenuationCharacteristics), 0, false);
                m_attenuation = memory ? static_cast<DynamicAttenuationCharacteristics*>(memory)->BGSSoundOutput_DynamicAttenuationCharacteristics_ctor() : 0;
            }
            apFile->GetChunkData(&m_attenuation->m_data, sizeof(m_attenuation->m_data));
            break;
        case CHUNK_ONAM: {
            void* memory = GetMemoryManager().Allocate(sizeof(SpeakerArrays), 0, false);
            m_speakerArrays = memory ? static_cast<SpeakerArrays*>(memory)->BGSSoundOutput_SpeakerArrays_ctor() : 0;
            apFile->GetChunkData(m_speakerArrays, sizeof(SpeakerArrays));
            break;
        }
        case CHUNK_SNAM: {
            uint32_t formID = 0;    // obsolete chunk, no longer read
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
}   // namespace ns_BGSSoundOutput_Load

// @f4 0x1404c00b0  shared/tesforms/gameplay/BGSSoundOutput.cpp:281
namespace ns_BGSSoundOutput_InitItemImpl {


struct FormLoadContext;

class BGSSoundOutput : public TESForm
{
public:
    uint64_t outputSettings;
    uint64_t attenuationSettings;
    uint64_t reverbSettings;

    union
    {
        uint32_t effectChainId;
        BGSAudioEffectChain* effectChain;
    };

    void InitItemImpl();
};

FormLoadContext* TESForm_GetFile(TESForm* form, int32_t fileIndex);
void TESForm_AddCompileIndex(uint32_t* formId, FormLoadContext* loadContext);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);

void BGSSoundOutput::InitItemImpl()
{
    uint32_t uiID = effectChainId;
    if (uiID)
    {
        TESForm_AddCompileIndex(&uiID, TESForm_GetFile(this, -1));
        effectChain = dynamic_cast<BGSAudioEffectChain*>(TESForm_GetFormByNumericID(uiID));
    }
}
}   // namespace ns_BGSSoundOutput_InitItemImpl

// @f4 0x1404c0120  shared/tesforms/gameplay/BGSSoundOutput.cpp:289
namespace ns_BGSSoundOutput_ClearData {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BGSSoundOutput_ClearData(int64_t self)

{
  uint64_t *pAttenuation2;
  uint64_t pSpeakerOutputArrays2;

  *(uint64_t *)(self + 0x40) = 0;
  ((fields::BGSSoundOutput *)self)->uiStaticAttenuation = 0;
  pAttenuation2 = *(uint64_t * *)&((fields::BGSSoundOutput *)self)->pAttenuation;
  if (pAttenuation2 != (uint64_t *)0x0) {
    (*reinterpret_cast<const StoredCallback1*>(*pAttenuation2))((uint64_t)(pAttenuation2), (uint64_t)(1));
  }
  pSpeakerOutputArrays2 = *(uint64_t *)&((fields::BGSSoundOutput *)self)->pSpeakerOutputArrays;
  *(uint64_t *)&((fields::BGSSoundOutput *)self)->pAttenuation = 0;
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(pSpeakerOutputArrays2),(uint64_t)(0));
  *(uint64_t *)&((fields::BGSSoundOutput *)self)->pSpeakerOutputArrays = 0;
  *(uint64_t *)&((fields::BGSSoundOutput *)self)->pEffectChain = 0;
  return;
}
}   // namespace ns_BGSSoundOutput_ClearData

// @f4 0x1404c01b0  shared/tesforms/gameplay/BGSSoundOutput.cpp:57
namespace ns_BGSSoundOutput_DynamicAttenuationCharacteristics_ctor {
// BGSSoundOutput_DynamicAttenuationCharacteristics_ctor: 100 bytes.
// BGSSoundOutput::DynamicAttenuationCharacteristics constructor
// src: PDB 1.10.155

// Vtable for DynamicAttenuationCharacteristics
// extern "C" const void* const BGSSoundOutput_DynamicAttenuationCharacteristics_vftable[];
extern "C" const unsigned char BGSSoundOutput_DynamicAttenuationCharacteristics_vftable[];

// ucDefaultFadeInAS - 4 byte array
extern "C" const unsigned char BGSSoundOutput_DynamicAttenuationCharacteristics_ucDefaultFadeInAS[4];

// ucDefaultFadeOutAS - 4 byte array
extern "C" const unsigned char BGSSoundOutput_DynamicAttenuationCharacteristics_ucDefaultFadeOutAS[4];

// memcpy_s IAT entry
extern "C" void* const imp_memcpy_s;

struct DataType {
    float fFadeInStart;
    float fFadeInEnd;
    float fFadeOutStart;
    float fFadeOutEnd;
    unsigned char ucFadeInCurveA[4];
    unsigned char ucFadeOutCurveA[4];
};

struct DynamicAttenuationCharacteristics {
    void* vftable;
    DataType Data;
};

DynamicAttenuationCharacteristics* BGSSoundOutput_DynamicAttenuationCharacteristics_ctor(DynamicAttenuationCharacteristics* self)
{
    // Set vtable pointer: lea rax, [rip -> BGSSoundOutput_DynamicAttenuationCharacteristics_vftable]; mov [rcx], rax
    self->vftable = (void*)BGSSoundOutput_DynamicAttenuationCharacteristics_vftable;

    // mov r9d, 4; mov rbx, rcx
    // Set fFadeOutStart = 700.0f (0x442f0000)
    self->Data.fFadeOutStart = 700.0f;

    // Set fFadeOutEnd = 4000.0f (0x457a0000)
    self->Data.fFadeOutEnd = 4000.0f;

    // xor eax, eax; mov qword ptr [rcx + 8], rax
    // Zero fFadeInStart and fFadeInEnd (QWORD at &Data.fFadeInStart)
    self->Data.fFadeInStart = 0.0f;
    self->Data.fFadeInEnd = 0.0f;

    // lea r8, [rip -> BGSSoundOutput_DynamicAttenuationCharacteristics_ucDefaultFadeInAS]; add rcx, 0x18; mov edx, r9d; call memcpy_s
    // Copy ucDefaultFadeInAS to ucFadeInCurveA (4 bytes)
    memcpy_s(self->Data.ucFadeInCurveA, 4, BGSSoundOutput_DynamicAttenuationCharacteristics_ucDefaultFadeInAS, 4);

    // mov r9d, 4; lea rcx, [rbx + 0x1c]; lea r8, [rip -> BGSSoundOutput_DynamicAttenuationCharacteristics_ucDefaultFadeOutAS]; mov edx, r9d; call memcpy_s
    // Copy ucDefaultFadeOutAS to ucFadeOutCurveA (4 bytes)
    memcpy_s(self->Data.ucFadeOutCurveA, 4, BGSSoundOutput_DynamicAttenuationCharacteristics_ucDefaultFadeOutAS, 4);

    return self;
}
}   // namespace ns_BGSSoundOutput_DynamicAttenuationCharacteristics_ctor

// @f4 0x1404c0220  shared/tesforms/gameplay/BGSSoundOutput.cpp:306
namespace ns_BGSSoundOutput_DynamicAttenuationCharacteristics_GetMaxDistance {
extern float fAbsoluteMaxDistC;

float BGSSoundOutput_DynamicAttenuationCharacteristics_GetMaxDistance(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x1f);
    if (!(value1 != 0)) {
        const float value2 = *reinterpret_cast<const float*>(self + 0x14);
        return value2;
    }
    const float value2 = fAbsoluteMaxDistC;
    return value2;
}
}   // namespace ns_BGSSoundOutput_DynamicAttenuationCharacteristics_GetMaxDistance

// @f4 0x1404c0830  shared/tesforms/gameplay/BGSSoundOutput.cpp:425
namespace ns_BGSSoundOutput_DoGetUsesHRTF {
// BGSSoundOutput_DoGetUsesHRTF: whether the 32-bit value at +0x24 is zero.
// src: reasoned (name unknown)
struct BGSSoundOutput {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t unk20;  // 20
    uint32_t value;  // 24

    bool BGSSoundOutput_DoGetUsesHRTF();
};

bool BGSSoundOutput::BGSSoundOutput_DoGetUsesHRTF()
{
    return value == 0;
}
}   // namespace ns_BGSSoundOutput_DoGetUsesHRTF

// @f4 0x1404c0840  shared/tesforms/gameplay/BGSSoundOutput.cpp:428
namespace ns_BGSSoundOutput_DoGetHasSpeakerBias {
struct BGSSoundOutput
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int unk20;
    unsigned int value;
};

bool BGSSoundOutput_DoGetHasSpeakerBias(const BGSSoundOutput* record)
{
    return record->value == 1;
}
}   // namespace ns_BGSSoundOutput_DoGetHasSpeakerBias

// @f4 0x1404c0850  shared/tesforms/gameplay/BGSSoundOutput.cpp:431
class BGSSoundOutput;

unsigned int BGSSoundOutput_DoGetSupportedInputChannels(const BGSSoundOutput*)
{
    return 0x2u;
}

// @f4 0x1404c0860  shared/tesforms/gameplay/BGSSoundOutput.cpp:434
namespace ns_BGSSoundOutput_DoGetAttenuatesWithDistance {
struct BGSSoundOutput
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
};
unsigned int BGSSoundOutput_DoGetAttenuatesWithDistance(const BGSSoundOutput* record)
{
    return record->unk20 & 0x1u;
}
}   // namespace ns_BGSSoundOutput_DoGetAttenuatesWithDistance

// @f4 0x1404c0870  shared/tesforms/gameplay/BGSSoundOutput.cpp:437
namespace ns_BGSSoundOutput_DoGetUseDoppler {
struct BGSSoundOutput
{
	char pad00[0x20];
	unsigned int uiFlags;
};

unsigned int BGSSoundOutput_DoGetUseDoppler(const BGSSoundOutput* apThis)
{
	return (apThis->uiFlags >> 2) & 0x1;
}
}   // namespace ns_BGSSoundOutput_DoGetUseDoppler

// @f4 0x1404c0880  shared/tesforms/gameplay/BGSSoundOutput.cpp:440
namespace ns_BGSSoundOutput_DoGetUseSoSDelay {
struct BGSSoundOutput
{
	char pad00[0x20];
	unsigned int uiFlags;
};

unsigned int BGSSoundOutput_DoGetUseSoSDelay(const BGSSoundOutput* apThis)
{
	return (apThis->uiFlags >> 3) & 0x1;
}
}   // namespace ns_BGSSoundOutput_DoGetUseSoSDelay

// @f4 0x1404c0890  shared/tesforms/gameplay/BGSSoundOutput.cpp:444
namespace ns_BGSSoundOutput_DoGetAttenuation {
class TESFileArray;
struct BGSSoundOutput {
    uint64_t unk00;
    TESFileArray* SourceFiles;
};

void* BGSSoundOutput_DoGetAttenuation(const BGSSoundOutput* self) {
    return self->SourceFiles;
}
}   // namespace ns_BGSSoundOutput_DoGetAttenuation

// @f4 0x1404c08a0  shared/tesforms/gameplay/BGSSoundOutput.cpp:496
namespace ns_BGSSoundOutput_DoGetSpeakerBias {
struct AttenuationCharacteristics;

struct SpeakerBias
{
    uint8_t percentages[8];
};

struct BGSSoundOutput
{
    void* vtable;
    AttenuationCharacteristics* SourceFiles;
    const SpeakerBias* speakerBias;

    bool BGSSoundOutput_DoGetSpeakerBias(uint32_t sourceChannels, uint32_t channel, float (&levels)[8]) const;
};

bool BGSSoundOutput::BGSSoundOutput_DoGetSpeakerBias(uint32_t auiSrcChannels, uint32_t auiChannel, float (&arLevelA)[8]) const
{
    const SpeakerBias* bias = speakerBias;
    if (bias && auiSrcChannels <= 2)
    {
        int32_t biasIndex = 0;
        if (auiSrcChannels == 2)
            biasIndex = static_cast<int32_t>(auiChannel + 1);
        const float percentToLevel = 0.01f;
        for (size_t speaker = 0; speaker < 8; ++speaker)
            arLevelA[speaker] = bias[biasIndex].percentages[speaker] * percentToLevel;
        return true;
    }
    const float muted[8] = {};
    memcpy(arLevelA, muted, sizeof(arLevelA));
    return false;
}
}   // namespace ns_BGSSoundOutput_DoGetSpeakerBias

// @f4 0x1404c09a0  shared/tesforms/gameplay/BGSSoundOutput.cpp:451
namespace ns_BGSSoundOutput_DoGetAudibility {
// Whether a sound is audible at a distance: always without distance attenuation or attenuation data, otherwise when the attenuation at that distance is above 0.00001.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: CommonLibF4 FormComponents.h (slots 00-09)
class BSISoundOutputModel
{
public:
    // CommonLibF4 names the type only; its slots by their vtable offset
    struct BSIAttenuationCharacteristics
    {
        virtual ~BSIAttenuationCharacteristics();
        virtual void unknownVirtual008() const;
        virtual void unknown010() const;
        virtual float unknown018(float distance) const;
    };

    virtual ~BSISoundOutputModel();
    virtual bool DoGetUsesHRTF() const = 0;
    virtual bool DoGetHasSpeakerBias() const = 0;
    virtual bool DoGetSpeakerBias(uint32_t srcChannels, uint32_t channel, float (&levels)[8]) const = 0;
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool DoGetUseDoppler() const = 0;
    virtual bool DoGetUseSoSDelay() const = 0;
    virtual bool DoGetAudibility(float distance) const = 0;
    virtual uint32_t DoGetSupportedInputChannels() const = 0;
    virtual const BSIAttenuationCharacteristics* DoGetAttenuation() const = 0;
};

// src: RTTI (BGSSoundOutput; BSISoundOutputModel at +0x20)
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
public:
    bool DoGetAudibility(float distance) const;   // src: CommonLibF4 FormComponents.h (BSISoundOutputModel slot 07; vtable from the f4decomp symbol map)
};

bool BGSSoundOutput::DoGetAudibility(float afDistance) const
{
    if (DoGetAttenuatesWithDistance())
    {
        const BSIAttenuationCharacteristics* attenuation = DoGetAttenuation();
        if (attenuation)
        {
            if (!(attenuation->unknown018(afDistance) > 0.00001f))
                return false;
            return true;
        }
    }
    return true;
}
}   // namespace ns_BGSSoundOutput_DoGetAudibility

// @f4 0x1404c0a00  shared/tesforms/gameplay/BGSSoundOutput.cpp:463
namespace ns_BGSSoundOutput_DoGetReverbSendLevel {
// The reverb send level: the stored percentage as a fraction.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSISoundOutputModel
{
public:
    struct BSIAttenuationCharacteristics;

    virtual ~BSISoundOutputModel();
    virtual bool DoGetUsesHRTF() const = 0;
    virtual bool DoGetHasSpeakerBias() const = 0;
    virtual bool DoGetSpeakerBias(uint32_t srcChannels, uint32_t channel, float (&levels)[8]) const = 0;
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool DoGetUseDoppler() const = 0;
    virtual bool DoGetUseSoSDelay() const = 0;
    virtual bool DoGetAudibility(float distance) const = 0;
    virtual uint32_t DoGetSupportedInputChannels() const = 0;
    virtual const BSIAttenuationCharacteristics* DoGetAttenuation() const = 0;
    virtual float DoGetReverbSendLevel() const = 0;
};

// src: RTTI (BGSSoundOutput; BSISoundOutputModel at +0x20); members after CommonLibF4 TESForms.h, the byte at +0x43
// (inside what CommonLibF4 calls flags) named after the getter that reads it.
class BGSAudioEffectChain;
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
public:
    float DoGetReverbSendLevel() const;   // src: CommonLibF4 FormComponents.h (BSISoundOutputModel slot 0A; vtable from the f4decomp symbol map)

    void* attenuation;            // 028
    void* speakerOutputArrays;    // 030
    BGSAudioEffectChain* effectChain;            // 038
    unsigned char unknown040[0x3];
    uint8_t reverbSendPercent;    // 043
};

float BGSSoundOutput::DoGetReverbSendLevel() const
{
    return static_cast<float>(reverbSendPercent) * 0.01f;
}
}   // namespace ns_BGSSoundOutput_DoGetReverbSendLevel

// @f4 0x1404c0a20  shared/tesforms/gameplay/BGSSoundOutput.cpp:467
namespace ns_BGSSoundOutput_DoGetSupportsMonitor {
// Returns the first sound category id.  src: traced callee
extern "C" uint32_t BGSAudioMonitors_QSmallRumbleMonitor();

// Returns the second sound category id.  src: traced callee
extern "C" uint32_t BGSAudioMonitors_QBigRumbleMonitor();

// The sound output object.  src: RTTI (BGSSoundOutput)
struct BGSSoundOutput {
    uint8_t m_pad00[0x20];
    uint32_t m_uField20;   // +0x20
};

// Reports whether the value is valid for the output.  src: RTTI
// (BGSSoundOutput, virtual function slot 11)
bool BGSSoundOutput_DoGetSupportsMonitor(const BGSSoundOutput* self, uint32_t auiMonitorID)
{
    uint32_t uFlags = self->m_uField20;
    uint8_t ucBit = (uint8_t)(uFlags >> 1) & 1;

    if (!ucBit) {
        if (auiMonitorID == BGSAudioMonitors_QBigRumbleMonitor() || auiMonitorID == BGSAudioMonitors_QSmallRumbleMonitor())
            return false;
    }

    return true;
}
}   // namespace ns_BGSSoundOutput_DoGetSupportsMonitor

// @f4 0x1404c0a60  shared/tesforms/gameplay/BGSSoundOutput.cpp:488
namespace ns_BGSSoundOutput_DoGetStaticAttenuation {
struct BGSSoundOutput {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
};

unsigned int BGSSoundOutput_DoGetStaticAttenuation(const BGSSoundOutput* self) {
    return self->unk28;
}
}   // namespace ns_BGSSoundOutput_DoGetStaticAttenuation

// @f4 0x1404c0a70  shared/tesforms/gameplay/BGSSoundOutput.cpp:535
namespace ns_BGSSoundOutput_DoGetEffectChain {
struct Data
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned char member;
};
struct Record
{
    unsigned __int64 field00, field08, field10;
    Data* data;
};

// src: reasoned - returns an embedded member address when the data object exists.
void* GetOptionalDataMember(const Record* record)
{
    if (record->data)
        return &record->data->member;
    return 0;
}
}   // namespace ns_BGSSoundOutput_DoGetEffectChain

// @f4 0x1404c0a90  shared/tesforms/gameplay/BGSSoundOutput.cpp:521
struct VirtualTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
};

struct VirtualObject {
    VirtualTable* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
};

void BGSSoundOutput_DoGetDebugID(VirtualObject* self)
{
    VirtualObject* base = reinterpret_cast<VirtualObject*>(reinterpret_cast<char*>(self) - 0x20);
    typedef void (*VirtualMethod)(VirtualObject*);
    reinterpret_cast<VirtualMethod>(base->vtable->unk1D0)(base);
}

// @f4 0x1404c0ab0  shared/tesforms/gameplay/BGSSoundOutput.cpp:528
namespace ns_BGSSoundOutput_DoGetTryPlayThroughController {
struct BGSSoundOutput
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char BGSSoundOutput_DoGetTryPlayThroughController(const BGSSoundOutput* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSSoundOutput_DoGetTryPlayThroughController

// @f4 0x1404c0b60  shared/tesforms/gameplay/BGSSoundOutput.cpp:113
namespace ns_SetupFadeOutOnly {
struct Object;

struct Object
{
	unsigned __int64 u0;
	float f8;
	float fc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

void SetupFadeOutOnly(Object* arNewData, float afMin, float afMax, unsigned char aucFadeOut1, unsigned char aucFadeOut2, unsigned char aucFadeOut3, unsigned char aucFadeOut4)
{
	arNewData->f8 = afMin;
	arNewData->fc = afMax;
	arNewData->u0 = 0;
	arNewData->u10 = 0;
	arNewData->u15 = (unsigned char)((unsigned char)aucFadeOut2);
	arNewData->u14 = (unsigned char)aucFadeOut1;
	arNewData->u16 = (unsigned char)((unsigned char)aucFadeOut3);
	arNewData->u17 = (unsigned char)((unsigned char)aucFadeOut4);
}
}   // namespace ns_SetupFadeOutOnly

// @f4 0x1404c0b90  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_BSISoundOutputModel {
struct Point2
{
    float x;
    float y;
};

struct PointArray
{
    Point2* points;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct PointList
{
    uint8_t listHeader[0x28];
    PointArray vertices;
};

Point2* BSTObjectArena_Reserve_BSISoundOutputModel(PointList* list);

uint32_t BSTObjectArena_Add_BSISoundOutputModel(PointList* list, float aP0, float aP1)
{
    Point2* point = BSTObjectArena_Reserve_BSISoundOutputModel(list);
    if (point)
    {
        point->x = aP0;
        point->y = aP1;
    }
    return list->vertices.count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSISoundOutputModel

// @f4 0x1404c0c00  shared/fileio/TESFile.h:600
uint64_t TESFile_GetChunkData_uint(uint64_t, uint64_t, uint32_t);

uint64_t TESFile_GetChunkFormID_BGSAudioEffectChain(uint64_t self, uint64_t arpFormPtr)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = TESFile_GetChunkData_uint(self, reinterpret_cast<uintptr_t>(&outputValue1), 4);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint32_t value3 = outputValue1;
        *reinterpret_cast<uint64_t*>(arpFormPtr) = static_cast<uint64_t>(value3);
        return callResult1;
    }
    return callResult1;
}

// @f4 0x1404c0c70  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSAudioEffectChain_DEFINED")
namespace ns_TESForm_InitItemTT_BGSAudioEffectChain {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSAudioEffectChain_DEFINED
#define F4_FORM_REFERENCE_BGSAudioEffectChain_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSAudioEffectChain(FormReference<BGSAudioEffectChain>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSAudioEffectChain*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSAudioEffectChain
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSAudioEffectChain_DEFINED")

// @f4 0x1404c0cf0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSISoundOutputModel {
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

void* BSTObjectArena_ctor_BSISoundOutputModel(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_BSISoundOutputModel

// @f4 0x1404c0d30  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSSoundOutput_135_ctor {
class BGSSoundOutput;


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
ConcreteFormFactory<BGSSoundOutput, 135>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(135, this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundOutput_135_ctor

// @f4 0x1404c0e20  shared/tesforms/gameplay/BGSSoundOutput.h:89
extern unsigned char BGSSoundOutput_SpeakerArrays_defaultA[];

uint64_t BGSSoundOutput_SpeakerArrays_ctor(uint64_t self)
{
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(self), static_cast<size_t>(0x18), reinterpret_cast<const void*>(reinterpret_cast<uintptr_t>(BGSSoundOutput_SpeakerArrays_defaultA)), static_cast<size_t>(0x18)));
    return self;
}

// @f4 0x1404c0e50  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSISoundOutputModel {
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
void BSTObjectArena_dtor_BSISoundOutputModel(ObjectArena* arena)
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
}   // namespace ns_BSTObjectArena_dtor_BSISoundOutputModel

// @f4 0x1404c0f70  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSSoundOutput_135_dtor {
class BGSSoundOutput;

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
ConcreteFormFactory<BGSSoundOutput, 135>::~ConcreteFormFactory()
{
    UnregisterFormFactory(135);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundOutput_135_dtor

// @f4 0x1404c1040  shared/formcomponents/TESForm.h:1147
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSAudioEffectChain_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t TESForm_DefaultFormIDResolver_BGSAudioEffectChain_operator_call(uint64_t self, uint64_t auiID)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(auiID);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value1);
    const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSAudioEffectChain_RTTI_Type_Descriptor), 0);
    return callResult2;
}

// @f4 0x1404c1080
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSSoundOutput_135_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundOutput;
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

ConcreteFormFactory<BGSSoundOutput, 135>* ConcreteFormFactory_BGSSoundOutput_135_scalar_deleting_dtor(ConcreteFormFactory<BGSSoundOutput, 135>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundOutput, 135>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundOutput_135_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404c10f0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSSoundOutput_135_98_8_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundOutput;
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

ConcreteFormFactory<BGSSoundOutput, 135>* ConcreteObjectFormFactory_BGSSoundOutput_135_98_8_scalar_deleting_dtor(ConcreteFormFactory<BGSSoundOutput, 135>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundOutput, 135>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundOutput_135_98_8_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404c1160
namespace ns_BGSSoundOutput_scalar_deleting_dtor {
struct MemoryManager;
struct SoundModel;
struct BGSSoundOutput;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const BGSSoundOutput_vftable_TESForm[];
extern const void* const BGSSoundOutput_vftable_BSISoundOutputModel[];

void BGSSoundOutput_ClearData(BGSSoundOutput*);
void BSISoundOutputModel_dtor(SoundModel*);
void TESForm_dtor(BGSSoundOutput*);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
void MemoryManager_Deallocate(MemoryManager*, void* memory, bool aligned);

struct SoundModel {
    const void* const* dispatch;
};

struct BGSSoundOutput {
    const void* const* formDispatch;
    uint64_t formState[3];
    SoundModel model;

    BGSSoundOutput* BGSSoundOutput_scalar_deleting_dtor(uint32_t flags);
};

BGSSoundOutput* BGSSoundOutput::BGSSoundOutput_scalar_deleting_dtor(uint32_t flags)
{
    formDispatch = BGSSoundOutput_vftable_TESForm;
    model.dispatch = BGSSoundOutput_vftable_BSISoundOutputModel;
    BGSSoundOutput_ClearData(this);
    BSISoundOutputModel_dtor(&model);
    TESForm_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSSoundOutput_scalar_deleting_dtor

// @f4 0x1404c11f0
namespace ns_BSISoundOutputModel_BSIAttenuationCharacteristics_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSISoundOutputModel_BSIAttenuationCharacteristics_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSISoundOutputModel_BSIAttenuationCharacteristics_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSISoundOutputModel_BSIAttenuationCharacteristics_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSISoundOutputModel_BSIAttenuationCharacteristics_scalar_deleting_dtor

// @f4 0x1404c1250
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSISoundOutputModel_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSISoundOutputModel_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSISoundOutputModel_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1404c12b0
namespace ns_BGSSoundOutput_DynamicAttenuationCharacteristics_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSISoundOutputModel_BSIAttenuationCharacteristics_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSSoundOutput_DynamicAttenuationCharacteristics_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSISoundOutputModel_BSIAttenuationCharacteristics_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSSoundOutput_DynamicAttenuationCharacteristics_scalar_deleting_dtor

// @f4 0x1404c1310  bscore/BSTObjectArena.h:554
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
Cursor* BSTObjectArena_Begin_BSISoundOutputModel(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x1404c1380  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSISoundOutputModel {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear_BSISoundOutputModel(BlockList* list, bool abFreeMemory)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, abFreeMemory);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, abFreeMemory);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (abFreeMemory) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSISoundOutputModel

// @f4 0x1404c14d0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSISoundOutputModel {
struct QueueBlock
{
    uint8_t payload[0x100];
    QueueBlock* next;
};

struct BlockQueue;
struct QueueBlockPool;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    uint8_t* writePosition;
    uint8_t* readPosition;
    uint32_t count;

    void BSTObjectArena_ClearFront_BSISoundOutputModel(bool releaseBlock);
};

void BlockQueue::BSTObjectArena_ClearFront_BSISoundOutputModel(bool abFreeMemory)
{
    readPosition += 8;
    QueueBlock*& front = head;
    QueueBlock* block = front;
    if (readPosition >= block->payload + sizeof(block->payload))
    {
        QueueBlock* next = block->next;
        if (block == tail)
        {
            tailLink = &front;
            writePosition = 0;
            readPosition = 0;
            tail = 0;
        }
        else
        {
            readPosition = reinterpret_cast<uint8_t*>(next);
        }

        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, block);
        }
        else
        {
            block->next = recycled;
            recycled = front;
        }
        front = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSISoundOutputModel

// @f4 0x1404c1560  shared/tesforms/gameplay/BGSSoundOutput.cpp:149
namespace ns_OLD_ATTN_DATA_ConvertToNewData {

struct DataType {
    float fFadeInStart;
    float fFadeInEnd;
    float fFadeOutStart;
    float fFadeOutEnd;
    uint8_t ucFadeInCurveA[4];
    uint8_t ucFadeOutCurveA[4];
};
struct DynamicAttenuationCharacteristics {
    uint8_t pad_0[8];
    DataType Data;
    uint8_t pad_20[8];
};
struct OLD_ATTN_DATA {
    uint8_t pad_0[4];
    float fMin;
    float fMax;
    uint8_t bNew;
    uint8_t a;
    uint8_t b;
    uint8_t c;
    uint8_t d;
    void ConvertToNewData(DynamicAttenuationCharacteristics& arNewData);
};
extern void SetupDoubleFade(DataType*, float, float, uint8_t, uint8_t);

// src: PC_PDB_2019 0x1404c1560
void OLD_ATTN_DATA::ConvertToNewData(DynamicAttenuationCharacteristics& arNewData)
{
    if (bNew == 0) {
        SetupDoubleFade(&arNewData.Data, fMin, fMax, a, c);
        return;
    }

    uint8_t value10 = d;
    uint8_t value0f = c;
    uint8_t value0e = b;
    uint8_t value0d = a;
    float fMax2 = fMax;
    float fMin2 = fMin;

    arNewData.Data.fFadeInStart = 0;
    arNewData.Data.fFadeInEnd = 0;
    arNewData.Data.fFadeOutStart = fMin2;
    arNewData.Data.fFadeOutEnd = fMax2;
    arNewData.Data.ucFadeInCurveA[0] = 0;
    arNewData.Data.ucFadeInCurveA[1] = 0;
    arNewData.Data.ucFadeInCurveA[2] = 0;
    arNewData.Data.ucFadeInCurveA[3] = 0;
    arNewData.Data.ucFadeOutCurveA[0] = value0d;
    arNewData.Data.ucFadeOutCurveA[1] = value0e;
    arNewData.Data.ucFadeOutCurveA[2] = value0f;
    arNewData.Data.ucFadeOutCurveA[3] = value10;
}
}   // namespace ns_OLD_ATTN_DATA_ConvertToNewData

// @f4 0x1404c15f0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSSoundOutput_135_Create {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7BGSSoundOutput@@6B@
extern const void* const BGSSoundOutput_vftable_TESForm[];
// src: RTTI vtable ??_7BGSSoundOutput@@6BBSISoundOutputModel@@@
extern const void* const BGSSoundOutput_vftable_BSISoundOutputModel[];

// BGSSoundOutput (src: RTTI), 0x50 bytes
struct BGSSoundOutput {
    const void* const* vtable;
    char unknown08[0x12];
    uint8_t cFormType;
    char unknown1b[0x05];
    const void* const* vtableBSISoundOutputModel;
    uint64_t pAttenuation;
    uint64_t pSpeakerOutputArrays;
    uint64_t pEffectChain;
    uint64_t field40;
    uint16_t uiStaticAttenuation;
    char unknown4a[0x06];
};

// base class constructor
void TESForm_ctor(BGSSoundOutput* object);

// src: RTTI (allocates and constructs a BGSSoundOutput)
BGSSoundOutput* CreateBGSSoundOutput()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BGSSoundOutput* object = static_cast<BGSSoundOutput*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(BGSSoundOutput), 0, false));
    if (object) {
        TESForm_ctor(object);
        object->cFormType = 0x87;
        object->vtable = BGSSoundOutput_vftable_TESForm;
        object->vtableBSISoundOutputModel = BGSSoundOutput_vftable_BSISoundOutputModel;
        object->pAttenuation = 0;
        object->pSpeakerOutputArrays = 0;
        object->pEffectChain = 0;
        object->field40 = 0;
        object->uiStaticAttenuation = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundOutput_135_Create

// @f4 0x1404c16c0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSSoundOutput_135_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundOutput factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundOutputFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x87);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundOutput_135_GetFormID

// @f4 0x1404c16d0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSSoundOutput_135_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSSoundOutput_135_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundOutput_135_GetFormName

// @f4 0x1404c16e0  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundOutput factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundOutputFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}

// @f4 0x1404c16f0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSSoundOutput_135_98_8_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSSoundOutput_135_98_8_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundOutput_135_98_8_GetObjectName

// @f4 0x1404c1700  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSSoundOutput_135_98_8_GetObjectType {
class BGSSoundOutput;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSSoundOutput, 135, 98, 8> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSSoundOutput, 135, 98, 8>::GetObjectType() const
{
    return OBJECT_SOUND_MODEL;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundOutput_135_98_8_GetObjectType

// @f4 0x1404c1710  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_BSISoundOutputModel(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x1404c1720  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_BSISoundOutputModel(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x1404c1730  shared/tesforms/gameplay/BGSSoundOutput.h:128
uint64_t* BGSSoundOutput_SpeakerArrays_QArrayForChannel(uint64_t* base, uint32_t type, int index)
{
    int slot = 0;
    if (type == 2)
        slot = index + 1;
    return base + slot;
}

// @f4 0x1404c1750  shared/tesforms/gameplay/BGSSoundOutput.h:112
// src: reasoned - returns the incremented value for selector two, otherwise zero.
unsigned int IncrementForSelectorTwo(const void*, unsigned int selector, unsigned int value)
{
    if (selector == 2)
        return value + 1;
    return 0;
}

// @f4 0x1404c1760  shared/tesforms/gameplay/BGSSoundOutput.h:211
namespace ns_BGSSoundOutput_QCanRumble {
struct BGSSoundOutput
{
	char pad00[0x40];
	unsigned int uiFlags;
    unsigned int QCanRumble() const;
};

unsigned int BGSSoundOutput::QCanRumble() const
{
	return (uiFlags >> 1) & 0x1;
}
}   // namespace ns_BGSSoundOutput_QCanRumble

// @f4 0x1404c1770  bscore/BSTObjectArena.h:157
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_BSISoundOutputModel();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_BSISoundOutputModel()
{
    return flags == 0;
}

// @f4 0x1404c1780  shared/tesforms/gameplay/BGSSoundOutput.h:209
namespace ns_BGSSoundOutput_QHasSpeakerBias {
struct BGSSoundOutput
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 pAttenuation;
    unsigned __int64 pSpeakerOutputArrays;
    unsigned __int64 pEffectChain;
    unsigned int uiFlags;
    unsigned int eMode;
    bool QHasSpeakerBias() const;
};
bool BGSSoundOutput::QHasSpeakerBias() const
{
    return eMode == 0x1u;
}
}   // namespace ns_BGSSoundOutput_QHasSpeakerBias

// @f4 0x1404c1790  shared/tesforms/gameplay/BGSSoundOutput.h:215
namespace ns_BGSSoundOutput_QPlayThroughController {
struct BGSSoundOutput
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 pAttenuation;
    unsigned __int64 pSpeakerOutputArrays;
    unsigned __int64 pEffectChain;
    unsigned int uiFlags;
    unsigned char QPlayThroughController() const;
};
unsigned char BGSSoundOutput::QPlayThroughController() const
{
    unsigned char bits = static_cast<unsigned char>(uiFlags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSSoundOutput_QPlayThroughController

// @f4 0x1404c17a0  shared/tesforms/gameplay/BGSSoundOutput.h:218
namespace ns_BGSSoundOutput_QReverbSendLevel {
struct BGSSoundOutput {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pAttenuation;
    uint64_t pSpeakerOutputArrays;
    uint64_t pEffectChain;
    uint16_t unk40;
    uint8_t unk42;
    uint8_t unk43;
    unsigned int QReverbSendLevel();
};

unsigned int BGSSoundOutput::QReverbSendLevel() {
    return unk43;
}
}   // namespace ns_BGSSoundOutput_QReverbSendLevel

// @f4 0x1404c17b0  bscore/BSTObjectArena.h:154
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize_BSISoundOutputModel(Owner* p) { return p->value; }

// @f4 0x1404c17c0  shared/tesforms/gameplay/BGSSoundOutput.h:212
namespace ns_BGSSoundOutput_QUseDoppler {
struct BGSSoundOutput
{
	char pad00[0x40];
	unsigned int uiFlags;
    unsigned int QUseDoppler() const;
};

unsigned int BGSSoundOutput::QUseDoppler() const
{
	return (uiFlags >> 2) & 0x1;
}
}   // namespace ns_BGSSoundOutput_QUseDoppler

// @f4 0x1404c17d0  shared/tesforms/gameplay/BGSSoundOutput.h:213
namespace ns_BGSSoundOutput_QUseSoSDelay {
struct BGSSoundOutput
{
	char pad00[0x40];
	unsigned int uiFlags;
    unsigned int QUseSoSDelay() const;
};

unsigned int BGSSoundOutput::QUseSoSDelay() const
{
	return (uiFlags >> 3) & 0x1;
}
}   // namespace ns_BGSSoundOutput_QUseSoSDelay

// @f4 0x1404c17f0  shared/tesforms/gameplay/BGSSoundOutput.h:208
namespace ns_BGSSoundOutput_QUsesHRTF {
// BGSSoundOutput_QUsesHRTF: whether the 32-bit value at +0x44 is zero.
// src: reasoned (name unknown)
struct BGSSoundOutput {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t pAttenuation;  // 28
    uint64_t pSpeakerOutputArrays;  // 30
    uint64_t pEffectChain;  // 38
    uint32_t uiFlags;  // 40
    uint32_t eMode;  // 44

    bool BGSSoundOutput_QUsesHRTF();
};

bool BGSSoundOutput::BGSSoundOutput_QUsesHRTF()
{
    return eMode == 0;
}
}   // namespace ns_BGSSoundOutput_QUsesHRTF

// @f4 0x1404c1800  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSISoundOutputModel {
struct QueueBlock
{
    unsigned char payload[0x100];
    QueueBlock* next;
};
struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);

struct BlockQueue
{
    void* allocator;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* last;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;

    void BSTObjectArena_RemoveHeadPage_BSISoundOutputModel(bool release);
};

void BlockQueue::BSTObjectArena_RemoveHeadPage_BSISoundOutputModel(bool abFreeMemory)
{
    QueueBlock* front = head;
    QueueBlock* next = front->next;
    if (front == last)
    {
        tailLink = &head;
        writeBlock = 0;
        readBlock = 0;
        last = 0;
    }
    else
        readBlock = next;

    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, front);
        head = next;
    }
    else
    {
        front->next = recycled;
        std::swap(head, next);
        recycled = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSISoundOutputModel

// @f4 0x1404c1880  bscore/BSTObjectArena.h:72
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_Reserve_BSISoundOutputModel(BlockPool* pool)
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

// @f4 0x1429d0880  shared/tesforms/gameplay/BGSSoundOutput.cpp:41
namespace ns_init_fAbsoluteMaxDistC {
extern float CELL_WIDTH_FLOAT;
extern float real_41200000;
extern float fAbsoluteMaxDistC;

void init_fAbsoluteMaxDistC()
{
	fAbsoluteMaxDistC = real_41200000 * CELL_WIDTH_FLOAT;
}
}   // namespace ns_init_fAbsoluteMaxDistC

// @f4 0x1429d08a0  shared/tesforms/gameplay/BGSSoundOutput.cpp:37
extern void* sSoundOutputFactory;
extern void* ConcreteObjectFormFactory_BGSSoundOutput_135_98_8_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sSoundOutputFactory();
int atexit_atonexit(void (*apFunc)());

void init_sSoundOutputFactory()
{
	IFormFactory_RegisterFormFactory(0x87, &sSoundOutputFactory);
	sSoundOutputFactory = ConcreteObjectFormFactory_BGSSoundOutput_135_98_8_vftable;
	atexit_atonexit(atexit_sSoundOutputFactory);
}
