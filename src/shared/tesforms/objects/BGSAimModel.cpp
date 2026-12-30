// Functions of shared/tesforms/objects/BGSAimModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include "TESForm.h"
#include <type_traits>
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESMagicTargetForm.h"
#include "shared/BGSAimModel.h"
#include "shared/IFormFactory.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/DestructibleObjectData.h"

// @f4 0x1402e4940  shared/tesforms/objects/BGSAimModel.cpp:89
namespace ns_BGSAimModel_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// How a weapon's aim moves and recovers.  src: PC_PDB_2019 (class name, field name)
class BGSAimModel : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAimModel();
    virtual ~BGSAimModel();
    // The aim model's values.  src: PC_PDB_2019 (struct name); field names src: modding community (CommonLibF4)
    struct Data {
        float aimModelMinConeDegrees;
        float aimModelMaxConeDegrees;
        float aimModelConeIncreasePerShot;
        float aimModelConeDecreasePerSec;
        uint32_t aimModelConeDecreaseDelayMs;
        float aimModelConeSneakMultiplier;
        float aimModelRecoilDiminishSpringForce;
        float aimModelRecoilDiminishSightsMult;
        float aimModelRecoilMaxDegPerShot;
        float aimModelRecoilMinDegPerShot;
        float aimModelRecoilHipMult;
        uint32_t aimModelRecoilShotsForRunaway;
        float aimModelRecoilArcDeg;
        float aimModelRecoilArcRotateDeg;
        float aimModelConeIronSightsMultiplier;
        float aimModelBaseStability;
        Data() : aimModelMinConeDegrees(2.0f), aimModelMaxConeDegrees(8.0f), aimModelConeIncreasePerShot(0.3f), aimModelConeDecreasePerSec(2.0f), aimModelConeDecreaseDelayMs(60), aimModelConeSneakMultiplier(0.8f), aimModelRecoilDiminishSpringForce(125.0f), aimModelRecoilDiminishSightsMult(1.0f), aimModelRecoilMaxDegPerShot(2.0f),
                 aimModelRecoilMinDegPerShot(0.25f), aimModelRecoilHipMult(1.0f), aimModelRecoilShotsForRunaway(10), aimModelRecoilArcDeg(60.0f), aimModelRecoilArcRotateDeg(0.0f), aimModelConeIronSightsMultiplier(0.0f), aimModelBaseStability(1.0f) {}
    } AimModelData;
};

BGSAimModel::BGSAimModel()
{
    formType = 0x8d;
}
}   // namespace ns_BGSAimModel_ctor

// @f4 0x1402e49e0  shared/tesforms/objects/BGSAimModel.cpp:94
namespace ns_BGSAimModel_ctor_2 {
// Table of the form's virtual functions.
extern const void* BGSAimModel_vftable[];

// src: PDB 1.10.155
struct TESForm
{
    void* __vftable;          // 0x00
    char pad_08[0x12];        // 0x08
    unsigned char cFormType;  // 0x1a
    char pad_1b[5];           // 0x1b
};

extern "C" void TESForm_ctor(TESForm* apForm);

// src: PDB 1.10.155
struct BGSAimModel : TESForm
{
    struct Data
    {
        float fAimModelMinConeDegrees;               // 0x00
        float fAimModelMaxConeDegrees;               // 0x04
        float fAimModelConeIncreasePerShot;          // 0x08
        float fAimModelConeDecreasePerSec;           // 0x0c
        unsigned int uAimModelConeDecreaseDelayMs;   // 0x10
        float fAimModelConeSneakMultiplier;          // 0x14
        float fAimModelRecoilDiminishSpringForce;    // 0x18
        float fAimModelRecoilDiminishSightsMult;     // 0x1c
        float fAimModelRecoilMaxDegPerShot;          // 0x20
        float fAimModelRecoilMinDegPerShot;          // 0x24
        float fAimModelRecoilHipMult;                // 0x28
        unsigned int uAimModelRecoilShotsForRunaway; // 0x2c
        float fAimModelRecoilArcDeg;                 // 0x30
        float fAimModelRecoilArcRotateDeg;           // 0x34
        float fAimModelConeIronSightsMultiplier;     // 0x38
        float fAimModelBaseStability;                // 0x3c
    };

    Data AimModelData; // 0x20

    BGSAimModel(const BGSAimModel* arCopy);
};

// Copy constructor: takes the base form, own vtable and the aim data of the source.
// src: PDB 1.10.155
BGSAimModel::BGSAimModel(const BGSAimModel* arCopy)
{
    TESForm_ctor(this);
    __vftable = BGSAimModel_vftable;
    AimModelData = arCopy->AimModelData;
    cFormType = 0x92;
}
}   // namespace ns_BGSAimModel_ctor_2

// @f4 0x1402e4a80  shared/tesforms/objects/BGSAimModel.cpp:99
namespace ns_BGSAimModel_InitializeData {
// The recoil arc angle and its rotation share one eight-byte slot.  // src: PDB 1.10.155
union RecoilArcPair
{
    unsigned __int64 bits;
    struct
    {
        float fAimModelRecoilArcDeg;
        float fAimModelRecoilArcRotateDeg;
    };
};

// Layout of BGSAimModel::Data.  // src: PDB 1.10.155
struct AimModelData
{
    float fAimModelMinConeDegrees;               // 0x00
    float fAimModelMaxConeDegrees;               // 0x04
    float fAimModelConeIncreasePerShot;          // 0x08
    float fAimModelConeDecreasePerSec;           // 0x0c
    unsigned int uAimModelConeDecreaseDelayMs;   // 0x10
    float fAimModelConeSneakMultiplier;          // 0x14
    float fAimModelRecoilDiminishSpringForce;    // 0x18
    float fAimModelRecoilDiminishSightsMult;     // 0x1c
    float fAimModelRecoilMaxDegPerShot;          // 0x20
    float fAimModelRecoilMinDegPerShot;          // 0x24
    float fAimModelRecoilHipMult;                // 0x28
    unsigned int uAimModelRecoilShotsForRunaway; // 0x2c
    RecoilArcPair recoilArc;                     // 0x30
    float fAimModelConeIronSightsMultiplier;     // 0x38
    float fAimModelBaseStability;                // 0x3c
};

// The TESForm base occupies the first 0x20 bytes.  // src: PDB 1.10.155
struct BGSAimModel
{
    char base[0x20];
    AimModelData AimModelData;
};

// BGSAimModel::InitializeData  // src: PDB 1.10.155
void BGSAimModel_InitializeData(BGSAimModel* aimModel)
{
    AimModelData* data = &aimModel->AimModelData;
    if (data != nullptr)
    {
        data->fAimModelMinConeDegrees = 2.0f;
        data->fAimModelMaxConeDegrees = 8.0f;
        data->fAimModelConeIncreasePerShot = 0.3f;
        data->fAimModelConeDecreasePerSec = 2.0f;
        data->uAimModelConeDecreaseDelayMs = 60;
        memset(&data->fAimModelConeIronSightsMultiplier, 0, sizeof(float));
        data->fAimModelConeSneakMultiplier = 0.8f;
        data->fAimModelRecoilDiminishSpringForce = 125.0f;
        data->fAimModelRecoilDiminishSightsMult = 1.0f;
        data->fAimModelRecoilMaxDegPerShot = 2.0f;
        data->fAimModelRecoilMinDegPerShot = 0.25f;
        data->fAimModelRecoilHipMult = 1.0f;
        data->uAimModelRecoilShotsForRunaway = 10;
        data->recoilArc.bits = 0x42700000ull; // 60 degrees, no rotation
        data->fAimModelBaseStability = 1.0f;
    }
}
}   // namespace ns_BGSAimModel_InitializeData

// @f4 0x1402e4b00  shared/tesforms/objects/BGSAimModel.cpp:104
namespace ns_BGSAimModel_ClearData {
// Resets an aim model form's data to the defaults its data constructor sets (cone, recoil and stability values).
// Names from the PDB (src: PDB 1.10.155): BGSAimModel with ClearData and AimModelData, BGSAimModel::Data with its
// members and its own constructor; class names also from RTTI. The types are private stand-ins until include/ has them.


// src: RTTI; members from PDB 1.10.155
class BGSAimModel : public TESForm
{
public:
    struct Data
    {
        Data() :
            fAimModelMinConeDegrees(2.0f),
            fAimModelMaxConeDegrees(8.0f),
            fAimModelConeIncreasePerShot(0.3f),
            fAimModelConeDecreasePerSec(2.0f),
            uAimModelConeDecreaseDelayMs(60),
            fAimModelConeSneakMultiplier(0.8f),
            fAimModelRecoilDiminishSpringForce(125.0f),
            fAimModelRecoilDiminishSightsMult(1.0f),
            fAimModelRecoilMaxDegPerShot(2.0f),
            fAimModelRecoilMinDegPerShot(0.25f),
            fAimModelRecoilHipMult(1.0f),
            uAimModelRecoilShotsForRunaway(10),
            fAimModelRecoilArcDeg(60.0f),
            fAimModelRecoilArcRotateDeg(0.0f),
            fAimModelConeIronSightsMultiplier(0.0f),
            fAimModelBaseStability(1.0f)
        {
        }

        float    fAimModelMinConeDegrees;
        float    fAimModelMaxConeDegrees;
        float    fAimModelConeIncreasePerShot;
        float    fAimModelConeDecreasePerSec;
        uint32_t uAimModelConeDecreaseDelayMs;
        float    fAimModelConeSneakMultiplier;
        float    fAimModelRecoilDiminishSpringForce;
        float    fAimModelRecoilDiminishSightsMult;
        float    fAimModelRecoilMaxDegPerShot;
        float    fAimModelRecoilMinDegPerShot;
        float    fAimModelRecoilHipMult;
        uint32_t uAimModelRecoilShotsForRunaway;
        float    fAimModelRecoilArcDeg;
        float    fAimModelRecoilArcRotateDeg;
        float    fAimModelConeIronSightsMultiplier;
        float    fAimModelBaseStability;
    };

    virtual void ClearData();

    Data AimModelData;   // 20
};

void BGSAimModel::ClearData()
{
    new (&AimModelData) Data();
}
}   // namespace ns_BGSAimModel_ClearData

// @f4 0x1402e4b80  shared/tesforms/objects/BGSAimModel.cpp:109
namespace ns_BGSAimModel_Load {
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
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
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

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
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

// src: PC_PDB_2019
class BGSAimModel : public TESForm
{
public:
    // src: PC_PDB_2019 (size only)
    struct Data
    {
        uint8_t pad[0x40];
    };

    virtual bool Load(TESFile* file);

    Data AimModelData;                      // 20 DNAM
};

// src: PC_PDB_2019 (BGSAimModel::Load)
bool BGSAimModel::Load(TESFile* apFile)
{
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
        case CHUNK_DNAM:
            apFile->TESFile_GetChunkData_uint(&AimModelData, sizeof(AimModelData));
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
}   // namespace ns_BGSAimModel_Load

// @f4 0x1402e4d50  shared/tesforms/objects/BGSAimModel.cpp:134
namespace ns_BGSAimModel_Copy {
// Virtual slot 54: copies the aim model data from another aim model form, then hands the form to TESForm_CopyAllComponents.

class BGSAimModel : public TESForm  // src: RTTI
{
public:
	struct Data
	{
		float coneOfFireMinAngle;         // 00
		float coneOfFireMaxAngle;         // 04
		float coneOfFireIncreasePerShot;  // 08
		float coneOfFireDecreasePerSec;   // 0C
		uint32_t coneOfFireDecreaseDelay; // 10
		float coneOfFireSneakMult;        // 14
		float recoilDiminishSpringForce;  // 18
		float recoilDiminishSightsMult;   // 1C
		float recoilMaxPerShot;           // 20
		float recoilMinPerShot;           // 24
		float recoilHipMult;              // 28
		uint32_t runawayRecoilShots;      // 2C
		float recoilArc;                  // 30
		float recoilArcRotate;            // 34
		float coneOfFireIronSightsMult;   // 38
		float baseStability;              // 3C
	};

	void TESForm_CopyAllComponents(TESForm* a_source);
	void BGSAimModel_Copy(TESForm* a_source);

	Data data;  // 20
};

void BGSAimModel::BGSAimModel_Copy(TESForm* apCopy)
{
	BGSAimModel* source = static_cast<BGSAimModel*>(apCopy);
	if (source) {
		data = source->data;
		TESForm_CopyAllComponents(source);
	}
}
}   // namespace ns_BGSAimModel_Copy

// @f4 0x1402e4dd0  shared/tesforms/objects/BGSAimModel.cpp:37
struct TuningParameters_1402e4dd0 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    int unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    int unk2c;
    float unk30;
    float unk34;
    uint32_t unk38;
    float unk3c;
};

TuningParameters_1402e4dd0* BGSAimModel_Data_ctor(TuningParameters_1402e4dd0* params)
{
    params->unk00 = 2.0f;
    params->unk04 = 8.0f;
    params->unk08 = 0.3f;
    params->unk0c = 2.0f;
    params->unk10 = 60;
    params->unk14 = 0.8f;
    params->unk18 = 125.0f;
    params->unk1c = 1.0f;
    params->unk20 = 2.0f;
    params->unk24 = 0.25f;
    params->unk28 = 1.0f;
    params->unk2c = 10;
    params->unk30 = 60.0f;
    params->unk34 = 0.0f;
    params->unk38 = 0;
    params->unk3c = 1.0f;
    return params;
}

// @f4 0x1402e4e50  shared/tesforms/objects/BGSAimModel.cpp:40
struct Copy64
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
};

Copy64* BGSAimModel_Data_ctor_2(Copy64* dst, const Copy64* src)
{
    *dst = *src;
    return dst;
}

// @f4 0x1402e4ec0  shared/tesforms/objects/BGSAimModel.cpp:45
// A 4x4 block of floats copied member by member.
struct Matrix4 {
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;

    Matrix4* BGSAimModel_Data_operator_assign(const Matrix4& other);
};

// Copies every element from other and returns this.
Matrix4* Matrix4::BGSAimModel_Data_operator_assign(const Matrix4& other)
{
    m00 = other.m00;
    m01 = other.m01;
    m02 = other.m02;
    m03 = other.m03;
    m10 = other.m10;
    m11 = other.m11;
    m12 = other.m12;
    m13 = other.m13;
    m20 = other.m20;
    m21 = other.m21;
    m22 = other.m22;
    m23 = other.m23;
    m30 = other.m30;
    m31 = other.m31;
    m32 = other.m32;
    m33 = other.m33;
    return this;
}

// @f4 0x1402e4f30  shared/fileio/TESFile.h:628
namespace ns_TESFile_GetChunkDataStruct_BGSAimModel_Data {
void TESFile_GetChunkData_uint(void*, void*, int);

void TESFile_GetChunkDataStruct_BGSAimModel_Data(void* apArg1, void* aStruct)
{
    TESFile_GetChunkData_uint(apArg1, aStruct, 0x40);
}
}   // namespace ns_TESFile_GetChunkDataStruct_BGSAimModel_Data

// @f4 0x1402e4f40  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSAimModel_141_ctor {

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
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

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
ConcreteFormFactory<BGSAimModel, 141>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(141, this);
}
}   // namespace ns_ConcreteFormFactory_BGSAimModel_141_ctor

// @f4 0x1402e4fb0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSAimModel_141_dtor {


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
ConcreteFormFactory<BGSAimModel, 141>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(141);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSAimModel_141_dtor

// @f4 0x1402e5020
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSAimModel_141_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAimModel;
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

ConcreteFormFactory<BGSAimModel, 141>* ConcreteFormFactory_BGSAimModel_141_scalar_deleting_dtor(ConcreteFormFactory<BGSAimModel, 141>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAimModel, 141>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSAimModel_141_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e5090
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSAimModel_141_108_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAimModel;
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

ConcreteFormFactory<BGSAimModel, 141>* ConcreteObjectFormFactory_BGSAimModel_141_108_4_scalar_deleting_dtor(ConcreteFormFactory<BGSAimModel, 141>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAimModel, 141>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAimModel_141_108_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e5100
namespace ns_BGSAimModel_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAimModel_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESForm_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSAimModel_scalar_deleting_dtor

// @f4 0x1402e5160  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSAimModel_141_Create {
class MemoryManager;
class BGSAimModel;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAimModel* BGSAimModel_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSAimModel, static_cast<ENUM_FORM_ID>(141)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSAimModel* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSAimModel* ConcreteFormFactory<BGSAimModel, static_cast<ENUM_FORM_ID>(141)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x60;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSAimModel_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSAimModel_141_Create

// @f4 0x1402e51b0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSAimModel_141_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAimModel factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAimModelFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8d);
}
}   // namespace ns_ConcreteFormFactory_BGSAimModel_141_GetFormID

// @f4 0x1402e51c0  shared/formcomponents/TESForm.h:215
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSAimModel_141_GetFormName(UnkObject* self) {
    return self->unk08;
}

// @f4 0x1402e51d0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSAimModel_141_108_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAimModel factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAimModelFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAimModel_141_108_4_GetObjectCategory

// @f4 0x1402e51e0  shared/formcomponents/TESForm.h:233
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteObjectFormFactory_BGSAimModel_141_108_4_GetObjectName(const Object* object)
{
    return object->value;
}

// @f4 0x1402e51f0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSAimModel_141_108_4_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSAimModel factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSAimModelFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x6c);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAimModel_141_108_4_GetObjectType

// @f4 0x1429c0ef0  shared/tesforms/objects/BGSAimModel.cpp:17
namespace ns_init_sAimModelFactory {
extern void* sAimModelFactory;
extern void* ConcreteObjectFormFactory_BGSAimModel_141_108_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sAimModelFactory();
int atexit_atonexit(void (*apFunc)());

void init_sAimModelFactory()
{
	IFormFactory_RegisterFormFactory(0x8d, &sAimModelFactory);
	sAimModelFactory = ConcreteObjectFormFactory_BGSAimModel_141_108_4_vftable;
	atexit_atonexit(atexit_sAimModelFactory);
}
}   // namespace ns_init_sAimModelFactory

// @f4 0x142b627b0
// Global singleton storage and its vftable.  src: RTTI / vtable in the executable
extern "C" {
    extern unsigned char ConcreteFormFactory_BGSAimModel_141_vftable[];
    extern void* sAimModelFactory;
    void IFormFactory_UnregisterFormFactory(unsigned char);
    void IFormFactory_dtor(void**);
}

void atexit_sAimModelFactory()
{
    sAimModelFactory = ConcreteFormFactory_BGSAimModel_141_vftable;
    IFormFactory_UnregisterFormFactory(0x8d);
    IFormFactory_dtor(&sAimModelFactory);
}
