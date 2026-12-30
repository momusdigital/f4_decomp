// Functions of shared/tesforms/gameplay/BGSReverbParameters in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include <stdlib.h>
#include "shared/IFormFactory.h"
#include "shared/ScrapBuffer.h"
#include "types/BSIReverbType.h"

// @f4 0x1404bc6f0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSReverbParameters_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1404bc750  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int BGSReverbParameters_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x1404bc790  shared/tesforms/gameplay/BGSReverbParameters.cpp:100
namespace ns_BGSReverbParameters_ctor {
struct Base { void* vtable; uint64_t id; uint64_t flags; uint16_t extra; uint8_t formType; };
struct BGSReverbParameters : Base { void* data; uint32_t first; uint32_t second; uint32_t third; uint8_t fourth; uint32_t fifth; };
extern void* BGSReverbParameters_vftable_BSIReverbType;
extern void* BGSReverbParameters_vftable_TESForm;
void TESForm_ctor(Base*);
BGSReverbParameters* BGSReverbParameters_ctor(BGSReverbParameters* reverb) {
    TESForm_ctor(reverb);
    reverb->vtable = &BGSReverbParameters_vftable_TESForm;
    reverb->formType = 0x8a;
    reverb->data = &BGSReverbParameters_vftable_BSIReverbType;
    reverb->first = 0x032004e2;
    reverb->second = 0x6464;
    reverb->third = 0x64000064;
    reverb->fourth = 0x64;
    reverb->fifth = 0;
    return reverb;
}
}   // namespace ns_BGSReverbParameters_ctor

// @f4 0x1404bc810  shared/tesforms/gameplay/BGSReverbParameters.cpp:112
namespace ns_BGSReverbParameters_InitializeData {
// Sets a reverb parameters form's data to its defaults.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
struct ReverbParams
{
    uint16_t decayTime;
    uint16_t hfReference;
    int8_t roomFilter;
    int8_t roomHFFilter;
    int8_t reflections;
    int8_t reverb;
    int8_t decayHFRatio;
    int8_t reflectionDelay;
    int8_t reverbDelay;
    int8_t diffusionPct;
    int8_t densityPct;
};

// src: RTTI (BGSReverbParameters)
class BGSReverbParameters
{
public:
    void InitializeData();

    unsigned char unknown000[0x28];
    ReverbParams data;
    unsigned char unknown036[0x2];
    uint32_t reverbClass;
};

void BGSReverbParameters::InitializeData()
{
    data.decayTime = 1250;
    data.hfReference = 800;
    data.roomFilter = 100;
    data.roomHFFilter = 100;
    data.reflections = 0;
    data.reverb = 0;
    data.decayHFRatio = 100;
    data.reflectionDelay = 0;
    data.reverbDelay = 0;
    data.diffusionPct = 100;
    data.densityPct = 100;
    reverbClass = 0;
}
}   // namespace ns_BGSReverbParameters_InitializeData

// @f4 0x1404bc840  shared/tesforms/gameplay/BGSReverbParameters.cpp:132
namespace ns_BGSReverbParameters_Load {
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
    CHUNK_ANAM = 0x4D414E41,
};

class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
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
    virtual void ClearData();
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

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

struct ReverbData
{
    uint16_t m_decayTime;       // 28
    uint16_t m_hfReference;     // 2a
    uint8_t m_values[0xe - 0x4];
};

class BGSReverbParameters : public TESForm
{
public:
    bool Load(TESFile* file);

    uint8_t pad20[0x28 - 0x20];
    ReverbData m_data;          // 28
    uint8_t pad36[0x38 - 0x36];
    uint32_t m_reverbClass;     // 38
};

// src: RTTI (BGSReverbParameters vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSReverbParameters::Load(TESFile* apFile)
{
    bool result = false;
    if (apFile->GetTESForm() == 0x8a) {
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
                apFile->TESFile_GetChunkData_uint(editorID, apFile->m_chunkSize);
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
            case CHUNK_DATA:
                result = apFile->TESFile_GetChunkData_uint(&m_data, sizeof(m_data));
                if (m_data.m_decayTime > 20000)
                    m_data.m_decayTime = 20000;
                else if (m_data.m_decayTime < 100)
                    m_data.m_decayTime = 100;
                if (m_data.m_hfReference > 20000)
                    m_data.m_hfReference = 20000;
                else if (m_data.m_hfReference < 20)
                    m_data.m_hfReference = 20;
                break;
            case CHUNK_ANAM:
                apFile->TESFile_GetChunkData_uint(&m_reverbClass, sizeof(m_reverbClass));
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
    }
    return result;
}
}   // namespace ns_BGSReverbParameters_Load

// @f4 0x1404bcab0  shared/tesforms/gameplay/BGSReverbParameters.cpp:173
namespace ns_BGSReverbParameters_InitItemImpl {
struct BGSReverbParameters {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0x24];
    uint32_t counter;

    // Flag bit 3.
    bool HasFlag3() const { return (flags >> 3) & 1; }
};

extern uint32_t uiReverbClassCount_uValue_str;

void TESForm_SetInitialized(BGSReverbParameters* object, bool value);

// Unless flag bit 3 is set, wraps the counter at the global limit and updates the object.
void BGSReverbParameters_InitItemImpl(BGSReverbParameters* object)
{
    if (object->HasFlag3())
        return;
    if (object->counter >= uiReverbClassCount_uValue_str)
        object->counter = 0;
    TESForm_SetInitialized(object, true);
}
}   // namespace ns_BGSReverbParameters_InitItemImpl

// @f4 0x1404bcae0  shared/tesforms/gameplay/BGSReverbParameters.cpp:84
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
	unsigned short u2;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	unsigned char u7;
	unsigned char u8;
	unsigned char u9;
	char pad0a[0x1];
	unsigned char ub;
	unsigned char uc;
};

struct Object
{
	unsigned short u0;
	unsigned short u2;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	unsigned char u7;
	unsigned char u8;
	unsigned char u9;
	unsigned char ua;
	unsigned char ub;
	unsigned char uc;
};

unsigned char BGSReverbParameters_ReverbParams_operator_eq(Object* apThis, Arg1* apArg1)
{
	if (apThis->u0 == (unsigned short)apArg1->u0)
	{
	if (apThis->u2 == (unsigned short)apArg1->u2)
	{
	if (apThis->u4 == (unsigned char)apArg1->u4)
	{
	if (apThis->u5 == (unsigned char)apArg1->u5)
	{
	if (apThis->u6 == (unsigned char)apArg1->u6)
	{
	unsigned char v0 = apArg1->u7;
	if (apThis->u7 == (unsigned char)v0)
	{
	if (apThis->u8 == (unsigned char)apArg1->u8)
	{
	if (apThis->u9 == (unsigned char)apArg1->u9)
	{
	if (apThis->ua == (signed char)((unsigned char)v0))
	{
	if (apThis->ub == (unsigned char)apArg1->ub)
	{
	unsigned char v1 = apArg1->uc;
	if (apThis->uc == (unsigned char)v1)
	{
	return 1;
	}
	}
	}
	}
	}
	}
	}
	}
	}
	}
	}
	return 0;
}

// @f4 0x1404bcb60  shared/tesforms/gameplay/BGSReverbParameters.cpp:39
// mov eax, dword ptr [rip -> uiReverbClassCount_uValue_str]. // src: reasoned name

extern "C" { extern int uiReverbClassCount_uValue_str; }

int BGSReverbParameters_QReverbClassCount(void)
{
    return uiReverbClassCount_uValue_str;
}

// @f4 0x1404bcb70  shared/tesforms/gameplay/BGSReverbParameters.cpp:187
namespace ns_BGSReverbParameters_DoGetRoomLevel {
struct BGSReverbParameters
{
    unsigned __int64 unk00;
    unsigned int unk08;
    signed char value;
};

int BGSReverbParameters_DoGetRoomLevel(const BGSReverbParameters* record)
{
    return record->value * 100;
}
}   // namespace ns_BGSReverbParameters_DoGetRoomLevel

// @f4 0x1404bcb80  shared/tesforms/gameplay/BGSReverbParameters.cpp:188
namespace ns_BGSReverbParameters_DoGetRoomHFLevel {
struct BGSReverbParameters
{
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned char unk0c;
    signed char value;
};
int BGSReverbParameters_DoGetRoomHFLevel(const BGSReverbParameters* record)
{
    return record->value * 100;
}
}   // namespace ns_BGSReverbParameters_DoGetRoomHFLevel

// @f4 0x1404bcb90  shared/tesforms/gameplay/BGSReverbParameters.cpp:189
namespace ns_BGSReverbParameters_DoGetDecayTime {
// The decay time in seconds (stored in milliseconds).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).




// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetDecayTime() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 02; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetDecayTime() const
{
    return static_cast<float>(decayTime) * 0.001f;
}
}   // namespace ns_BGSReverbParameters_DoGetDecayTime

// @f4 0x1404bcbb0  shared/tesforms/gameplay/BGSReverbParameters.cpp:190
namespace ns_BGSReverbParameters_DoGetDecayHFRatio {
// The decay high-frequency ratio (stored in hundredths).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).




// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetDecayHFRatio() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 03; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetDecayHFRatio() const
{
    return static_cast<float>(decayHFRatio) * 0.01f;
}
}   // namespace ns_BGSReverbParameters_DoGetDecayHFRatio

// @f4 0x1404bcbd0  shared/tesforms/gameplay/BGSReverbParameters.cpp:191
namespace ns_BGSReverbParameters_DoGetReflectionLevel {
struct BGSReverbParameters
{
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned short unk0c;
    signed char value;
};
int BGSReverbParameters_DoGetReflectionLevel(const BGSReverbParameters* record)
{
    return record->value * 100;
}
}   // namespace ns_BGSReverbParameters_DoGetReflectionLevel

// @f4 0x1404bcbe0  shared/tesforms/gameplay/BGSReverbParameters.cpp:192
namespace ns_BGSReverbParameters_DoGetReflectionDelay {
// The reflection delay in seconds (stored in steps of 1.2 milliseconds).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).




// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetReflectionDelay() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 05; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetReflectionDelay() const
{
    return static_cast<float>(reflectionDelay) * 0.0012f;
}
}   // namespace ns_BGSReverbParameters_DoGetReflectionDelay

// @f4 0x1404bcc00  shared/tesforms/gameplay/BGSReverbParameters.cpp:193
namespace ns_BGSReverbParameters_DoGetReverbLevel {
struct BGSReverbParameters
{
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned short unk0c;
    unsigned char unk0e;
    signed char value;
};
int BGSReverbParameters_DoGetReverbLevel(const BGSReverbParameters* record)
{
    return record->value * 100;
}
}   // namespace ns_BGSReverbParameters_DoGetReverbLevel

// @f4 0x1404bcc10  shared/tesforms/gameplay/BGSReverbParameters.cpp:194
namespace ns_BGSReverbParameters_DoGetReverbDelay {
// The reverb delay in seconds (stored in milliseconds).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).




// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetReverbDelay() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 07; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetReverbDelay() const
{
    return static_cast<float>(reverbDelay) * 0.001f;
}
}   // namespace ns_BGSReverbParameters_DoGetReverbDelay

// @f4 0x1404bcc30  shared/tesforms/gameplay/BGSReverbParameters.cpp:195
namespace ns_BGSReverbParameters_DoGetDiffusion {
// The diffusion, as stored.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).




// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetDiffusion() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 08; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetDiffusion() const
{
    return static_cast<float>(diffusion);
}
}   // namespace ns_BGSReverbParameters_DoGetDiffusion

// @f4 0x1404bcc50  shared/tesforms/gameplay/BGSReverbParameters.cpp:196
namespace ns_BGSReverbParameters_DoGetDensity {
// The density, as stored.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).




// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetDensity() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 09; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetDensity() const
{
    return static_cast<float>(density);
}
}   // namespace ns_BGSReverbParameters_DoGetDensity

// @f4 0x1404bcc70  shared/tesforms/gameplay/BGSReverbParameters.cpp:197
// The high-frequency reference, as stored.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).




// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetHFReference() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 0A; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetHFReference() const
{
    return static_cast<float>(hfReference);
}

// @f4 0x1404bcc80  shared/fileio/TESFile.h:628
namespace ns_TESFile_GetChunkDataStruct_BGSReverbParameters_ReverbParams {
void TESFile_GetChunkData_uint(void*, void*, int);

void TESFile_GetChunkDataStruct_BGSReverbParameters_ReverbParams(void* apArg1, void* aStruct)
{
    TESFile_GetChunkData_uint(apArg1, aStruct, 0xe);
}
}   // namespace ns_TESFile_GetChunkDataStruct_BGSReverbParameters_ReverbParams

// @f4 0x1404bcc90  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSReverbParameters_138_ctor {
class BGSReverbParameters;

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
ConcreteFormFactory<BGSReverbParameters, 138>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(138, this);
}
}   // namespace ns_ConcreteFormFactory_BGSReverbParameters_138_ctor

// @f4 0x1404bcd10  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSReverbParameters_138_dtor {
class BGSReverbParameters;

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
ConcreteFormFactory<BGSReverbParameters, 138>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(138);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSReverbParameters_138_dtor

// @f4 0x1404bcd70
namespace ns_ConcreteFormFactory_BGSReverbParameters_138_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSReverbParameters (form type 0x8a).
struct BGSReverbParametersFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSReverbParameters_138_vftable; // ConcreteFormFactory<BGSReverbParameters, 138> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSReverbParametersFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSReverbParameters,138> (scalar deleting destructor)
BGSReverbParametersFormFactory* BGSReverbParametersFormFactory_DeletingDestructor(BGSReverbParametersFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSReverbParameters_138_vftable;
    IFormFactory_UnregisterFormFactory(0x8a);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSReverbParameters_138_scalar_deleting_dtor

// @f4 0x1404bcde0
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSReverbParameters {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSReverbParameters_138_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSReverbParameters; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSReverbParameters(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSReverbParameters_138_vftable;
    IFormFactory_UnregisterFormFactory(138);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSReverbParameters

// @f4 0x1404bce50
namespace ns_BGSReverbParameters_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BGSReverbParameters (src: RTTI)
struct BGSReverbParameters {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableBSIReverbType;
};

// src: RTTI vtable ??_7BGSReverbParameters@@6B@
extern const void* const BGSReverbParameters_vftable_TESForm[];
// src: RTTI vtable ??_7BGSReverbParameters@@6BBSIReverbType@@@
extern const void* const BGSReverbParameters_vftable_BSIReverbType[];
void TESForm_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BGSReverbParameters vtable)
BGSReverbParameters* BGSReverbParameters_ScalarDeletingDestructor(BGSReverbParameters* object, uint32_t flags)
{
    object->vtable = BGSReverbParameters_vftable_TESForm;
    object->vtableBSIReverbType = BGSReverbParameters_vftable_BSIReverbType;
    TESForm_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSReverbParameters_scalar_deleting_dtor

// @f4 0x1404bcec0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSReverbParameters_138_Create {
// MemoryManager globals (src: PDB 1.10.155)
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Vtables (src: PDB 1.10.155)
extern char BGSReverbParameters_vftable_TESForm;
extern char BGSReverbParameters_vftable_BSIReverbType;

// Callees (src: PDB 1.10.155)
extern void MemoryManager_UpdateInitState(void* apBuffer, int* apInitFence);
extern void* MemoryManager_Allocate(void* apBuffer, unsigned int auiSize, unsigned int auiAlignment, bool abZeroed);
extern void TESForm_ctor(void* apForm);

// src: PDB 1.10.155 - BGSReverbParameters layout (0x40 bytes total)
class TESFileArray;
struct BGSReverbParameters
{
    void* __vftable;              // 0x00
    TESFileArray* pad_08;                 // 0x08
    unsigned int pad_10;          // 0x10
    unsigned int pad_14;          // 0x14
    unsigned short pad_18;        // 0x18
    unsigned char pad_1a;         // 0x1a (cFormType)
    unsigned char pad_1b;         // 0x1b
    char pad_1c;                  // 0x1c
    char pad_1d;                  // 0x1d
    char pad_1e;                  // 0x1e
    char pad_1f;                  // 0x1f
    void* vftable_20;             // 0x20 (BSIReverbType vtable)
    unsigned int Data_28;         // 0x28
    unsigned int Data_2c;         // 0x2c
    unsigned int Data_30;         // 0x30
    unsigned char Data_34;        // 0x34
    char pad_35;                  // 0x35
    char pad_36;                  // 0x36
    char pad_37;                  // 0x37
    unsigned int uiReverbClass;   // 0x38
    char pad_3c[8];               // 0x3c
};

// src: PDB 1.10.155 - ConcreteFormFactory<BGSReverbParameters,138>::Create
BGSReverbParameters* ConcreteFormFactory_BGSReverbParameters_138_Create(void* apFactory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    BGSReverbParameters* pForm = (BGSReverbParameters*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (pForm)
    {
        TESForm_ctor(pForm);
        pForm->pad_1a = 0x8a;
        pForm->__vftable = &BGSReverbParameters_vftable_TESForm;
        pForm->Data_28 = 0x32004e2;
        pForm->vftable_20 = &BGSReverbParameters_vftable_BSIReverbType;
        pForm->Data_2c = 0x6464;
        pForm->Data_30 = 0x64000064;
        pForm->Data_34 = 0x64;
        pForm->uiReverbClass = 0;
        return pForm;
    }
    return pForm;
}
}   // namespace ns_ConcreteFormFactory_BGSReverbParameters_138_Create

// @f4 0x1404bcf50  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSReverbParameters_138_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSReverbParameters factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSReverbParametersFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8a);
}
}   // namespace ns_ConcreteFormFactory_BGSReverbParameters_138_GetFormID

// @f4 0x1404bcf60  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSReverbParameters_138_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSReverbParameters_138_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSReverbParameters_138_GetFormName

// @f4 0x1404bcf70  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSReverbParameters {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSReverbParameters factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSReverbParametersFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSReverbParameters

// @f4 0x1404bcf80  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_GetObjectName

// @f4 0x1404bcf90  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSReverbParameters factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSReverbParametersFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x66);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_GetObjectType

// @f4 0x1429d0690  shared/tesforms/gameplay/BGSReverbParameters.cpp:28
namespace ns_init_sReverbClassNames {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sReverbClassNames[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sReverbClassNames();
int atexit_atonexit(void (*callback)());

// src: string sReverbClassNames; registers the game setting and its exit handler.
int RegisterSReverbClassNames() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sReverbClassNames);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sReverbClassNames);
}
}   // namespace ns_init_sReverbClassNames

// @f4 0x1429d06f0  shared/tesforms/gameplay/BGSReverbParameters.cpp:25
namespace ns_init_sReverbFactory {
extern void* sReverbFactory;
extern void* ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sReverbFactory();
int atexit_atonexit(void (*apFunc)());

void init_sReverbFactory()
{
	IFormFactory_RegisterFormFactory(0x8a, &sReverbFactory);
	sReverbFactory = ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_vftable;
	atexit_atonexit(atexit_sReverbFactory);
}
}   // namespace ns_init_sReverbFactory

// @f4 0x1429d0720  shared/tesforms/gameplay/BGSReverbParameters.cpp:27
namespace ns_init_uiReverbClassCount {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uiReverbClassCount[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uiReverbClassCount();
int atexit_atonexit(void (*callback)());

// src: string uiReverbClassCount; registers the game setting and its exit handler.
int RegisteruiReverbClassCount() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uiReverbClassCount);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uiReverbClassCount);
}
}   // namespace ns_init_uiReverbClassCount

// @f4 0x142b6be80
namespace ns_atexit_sReverbClassNames {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting sReverbClassNames;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_sReverbClassNames()
{
    sReverbClassNames.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sReverbClassNames);
    Setting_dtor(&sReverbClassNames);
}
}   // namespace ns_atexit_sReverbClassNames

// @f4 0x142b6bef0
namespace ns_atexit_uiReverbClassCount {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uiReverbClassCount" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uiReverbClassCount;

void SettingDestructor_uiReverbClassCount()
{
    uiReverbClassCount = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uiReverbClassCount);

    Setting_dtor(&uiReverbClassCount);
}
}   // namespace ns_atexit_uiReverbClassCount
