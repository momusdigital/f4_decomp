// Functions of shared/tesforms/objects/TESLight in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include <stdint.h>
#include <math.h>
#include "Setting.h"
#include "shared/NiColor.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "shared/NiTFlags.h"
#include "types/NiCamera.h"
#include "types/NiNode.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"
#include "types/NiTimeController.h"
#include "types/OBJ_LIGH.h"
#include "TESObjectREFR.h"

// @f4 0x14031fec0  shared/tesforms/objects/TESLight.cpp:312
namespace ns_TESObjectLIGH_Load {
// src: RTTI (TESObjectLIGH, virtual slot 9). Loads a light record from the
// plugin file: reads every chunk, then fixes old DATA values.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct AutoScrapBuffer
{
    char* pPtr;
};

struct BGSLocalizedString
{
    void* StringData;
};

class TESObjectLIGH
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual bool Load(TESFile* file);
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadBounds(TESFile* file); virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void* GetObjectTemplate();

    uint64_t unk008[12];
    uint8_t  model[0x30];        // +0x068
    uint64_t pSwapForm;             // +0x098
    float    fColorRemappingIndex;             // +0x0a0
    uint32_t unk0a4;
    uint8_t  texture0a8[0x10];   // +0x0a8
    uint8_t  icon[0x38];         // +0x0b8
    uint8_t  destructible[0x20]; // +0x0f0
    uint8_t  properties[0x18];   // +0x110
    uint8_t  keywords[0x20];     // +0x128
    uint8_t  data148[0x10];      // +0x148
    union {
        uint64_t data158;        // +0x158
        struct {
            float data_fFallOffExponent;          // +0x158
            float fov;           // +0x15c
        };
    };
    uint32_t data_fNearDistance;
    float    nearClip;           // +0x164
    uint32_t unk168[2];
    float    data_fAttenConstant;             // +0x170
    float    data_fAttenScalar;             // +0x174
    float    data_fAttenExponent;             // +0x178
    uint32_t data_GodrayNearClipDistance;
    uint32_t fnam;               // +0x180
    uint32_t unk184;
    uint64_t snam;               // +0x188
    uint8_t  texture190[0x20];   // +0x190
    uint64_t lnam;               // +0x1b0
    uint64_t wgdr;               // +0x1b8
};

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(TESObjectLIGH* form, TESFile* file);
void    TESForm_SetInitialized(TESObjectLIGH* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadData(TESObjectLIGH* form, TESFile* file, void* buffer, uint32_t size);
void    TESTexture_LoadTextureChunk(void* texture, TESFile* file);
void    TESForm_LoadVMData(TESObjectLIGH* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    BGSLocalizedString_ctor(BGSLocalizedString* text);
void    BGSLocalizedString_LoadChunk(BGSLocalizedString* text, TESFile* file);
void    TESFullName_SetSparseFullName(TESObjectLIGH* form, BGSLocalizedString* text);
void    BSFixedStringCS_dtor(BGSLocalizedString* text);
void    BGSMessageIcon_LoadMessageIcon(void* icon, TESFile* file);
void    TESForm_LoadSoundTagComponent(TESObjectLIGH* form, TESFile* file);
void    TESModel_LoadModelChunk(void* model, TESFile* file);
void    BGSPropertySheet_Load(void* properties, TESFile* file);
void    BGSKeywordForm_Load(void* keywords, TESFile* file);
void    BGSDestructibleObjectForm_LoadChunk(void* destructible, TESFile* file);

bool TESObjectLIGH::Load(TESFile* apFile)
{
    if (TESFile_GetTESForm(apFile) != 0x22)
        return false;
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, 0);
    data158 = 0;
    data_fAttenExponent = -1.0f;
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        switch (chunk) {
        case 0x43444f4d:
            {
                float fval = 0;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                fColorRemappingIndex = fval;
            }
            break;
        case 0x41544144:
            TESForm_LoadData(this, apFile, data148, 0x38);
            break;
        case 0x304d414e:
            TESTexture_LoadTextureChunk(texture190, apFile);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                AutoScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->chunkSize, 8);
                char* text = buffer.pPtr;
                TESFile_GetChunkData_uint(apFile, text, apFile->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, apFile);
            break;
        case 0x444e424f:
            LoadBounds(apFile);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, apFile);
            }
            break;
        case 0x4c4c5546:
            {
                BGSLocalizedString temp;
                BGSLocalizedString_ctor(&temp);
                BGSLocalizedString_LoadChunk(&temp, apFile);
                TESFullName_SetSparseFullName(this, &temp);
                BSFixedStringCS_dtor(&temp);
            }
            break;
        case 0x4d414e46:
            TESFile_GetChunkData_uint(apFile, &fnam, 4);
            break;
        case 0x4e4f4349:
            TESTexture_LoadTextureChunk(texture0a8, apFile);
            break;
        case 0x4d414e53:
            {
                uint32_t fval = 0;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                snam = fval;
            }
            break;
        case 0x4d414e4c:
            {
                uint32_t fval = 0;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                lnam = fval;
            }
            break;
        case 0x4e525450:
            LoadPattern(apFile);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case 0x4f43494d:
            BGSMessageIcon_LoadMessageIcon(icon, apFile);
            break;
        case 0x52444757:
            {
                uint32_t fval = 0;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                wgdr = fval;
            }
            break;
        case 0x44444f4d:
        case 0x4c444f4d:
        case 0x44534f4d:
        case 0x54444f4d:
            TESModel_LoadModelChunk(model, apFile);
            break;
        case 0x53505250:
            BGSPropertySheet_Load(properties, apFile);
            break;
        case 0x53444f4d:
            {
                uint32_t fval = 0;
                TESFile_GetChunkData_uint(apFile, &fval, 4);
                pSwapForm = fval;
            }
            break;
        case 0x5a49534b:
            BGSKeywordForm_Load(keywords, apFile);
            break;
        case 0x434d4144:
        case 0x44545344:
        case 0x54534544:
            BGSDestructibleObjectForm_LoadChunk(destructible, apFile);
            break;
        }
        if (chunk == 0x41544144) {
            if (fov == 0.0f)
                fov = 90.0f;
            if (data_fFallOffExponent == 0.0f)
                data_fFallOffExponent = 1.0f;
            if (data_fAttenExponent == -1.0f) {
                data_fAttenConstant = 0.0f;
                data_fAttenScalar = 1.0f;
                data_fAttenExponent = 2.0f;
            }
            if (nearClip > 1.0f)
                nearClip = 1.0f;
            else if (nearClip < 0.0f)
                nearClip = 0.0f;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    return true;
}
}   // namespace ns_TESObjectLIGH_Load

// @f4 0x1403216b0  shared/tesforms/objects/TESLight.cpp:1204
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectLIGH_Update_NiPointer {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1403216b0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names and layouts of the stand-in types; gaps named by their offset)

class NiLight;
class bhkNiCollisionObject;

// src: PDB 1.10.155 (namespace, member with its parameters)
namespace BSRandom
{
    float Float(float aMin, float aMax);
}



class NiUpdateData
{
public:
    NiUpdateData(float aTime, unsigned int aFlags)
    {
        fTime = aTime;
        pCamera = 0;
        Flags = aFlags;
        RenderObjects = 0;
        FadeNodeDepth = 0;
    }

    float fTime;
    uint8_t unknown004[0x4];
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
    uint8_t unknown01c[0x4];
};

// src: PDB 1.10.155 (bases; the size, 0x120; gaps named by their offset)
class NiAVObject
{
public:
    void Update(NiUpdateData& arData);

    uint8_t unknown000[0x30];
    NiTransform m_kLocal;
    uint8_t unknown070[0xb0];
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x170)
class NiLight : public NiAVObject
{
public:
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    uint8_t unknown148[0x8];
    NiBound ModelBound;
    void* m_pvRendererData;
    uint8_t unknown168[0x8];
};

// src: PDB 1.10.155 0x140323120 (GetAnimOffsets, with its parameters)
// src: PDB 1.10.155 0x1403233f0 (SetAnimOffsets, with its parameters)
// src: PDB 1.10.155 (base, members at their offsets, the size, 0x190)
class NiPointLight : public NiLight
{
public:
    void GetAnimOffsets(float& afOffset0, float& afOffset1, float& afOffset2)
    {
        afOffset0 = fAnimOffset[0];
        afOffset1 = fAnimOffset[1];
        afOffset2 = fAnimOffset[2];
    }

    void SetAnimOffsets(float afOffset0, float afOffset1, float afOffset2)
    {
        fAnimOffset[0] = afOffset0;
        fAnimOffset[1] = afOffset1;
        fAnimOffset[2] = afOffset2;
    }

    float m_fAtten0;
    float m_fAtten1;
    float m_fAtten2;
    float fAnimOffset[3];
    uint8_t unknown188[0x8];
};

// src: PDB 1.10.155 (class template, member, the size, 0x8)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};



// src: PDB 1.10.155 (class, the members at their offsets, the size, 0x1c0; untouched ranges are gaps named by their offset)
class TESObjectLIGH
{
public:
    void Update(const NiPointer<NiLight>& aspLight, TESObjectREFR* apRequester, float afDeltaTime);

    uint8_t unknown000[0x148];
    OBJ_LIGH data;
    float fFade;
    uint8_t unknown184[0x3c];
};


extern const float TWOPI_TESLight;  // NI_TWO_PI (src: PDB 1.10.155)
extern const float NI_TWO_PI_TESLight;  // NI_TWO_PI (src: PDB 1.10.155)

// src: PDB 1.10.155 (the two tables at their offsets from the image base)
struct ImageLayout
{
    uint8_t unknown000[0x5c09030];
    float s_fSinTableA[512];
    float s_fCosTableA[512];
};

extern ImageLayout lambda_1472f570_operator_call_helper;

// src: PC_PDB_2019 0x140323350 (NiSinQ, with its parameter)
inline float NiSinQ(float afRadians)
{
    int32_t iIndex = (int32_t)(512.0f / NI_TWO_PI_TESLight * afRadians) & 0x1ff;
    return lambda_1472f570_operator_call_helper.s_fSinTableA[iIndex];
}

// src: PDB 1.10.155 0x140323310 (NiSinCosQ, with its parameters)
inline void NiSinCosQ(float afRadians, float& arSin, float& arCos)
{
    int32_t iIndex = (int32_t)(512.0f / NI_TWO_PI_TESLight * afRadians) & 0x1ff;
    arSin = lambda_1472f570_operator_call_helper.s_fSinTableA[iIndex];
    arCos = lambda_1472f570_operator_call_helper.s_fCosTableA[iIndex];
}

void TESObjectLIGH::Update(const NiPointer<NiLight>& aspLight, TESObjectREFR* apRequester, float afDeltaTime)
{
    NiPointLight* pPointLight = static_cast<NiPointLight*>(aspLight.m_pObject);
    if (data.flags & 8)
    {
        float fAnimOffset0 = 1.0f;
        float fAnimOffset1 = 0.0f;
        float fAnimOffset2 = 0.0f;
        float fDeltaTime = afDeltaTime * data.fFlickerPeriodRecip;
        if (pPointLight)
            pPointLight->GetAnimOffsets(fAnimOffset0, fAnimOffset1, fAnimOffset2);

        fAnimOffset0 += BSRandom::Float(1.1f, 13.1f) * fDeltaTime;
        fAnimOffset1 += BSRandom::Float(1.2f, 13.2f) * fDeltaTime;
        fAnimOffset2 += BSRandom::Float(1.3f, 19.3f) * fDeltaTime;

        if (fAnimOffset0 > TWOPI_TESLight)
            fAnimOffset0 -= TWOPI_TESLight;
        if (fAnimOffset1 > TWOPI_TESLight)
            fAnimOffset1 -= TWOPI_TESLight;
        if (fAnimOffset2 > TWOPI_TESLight)
            fAnimOffset2 -= TWOPI_TESLight;

        if (pPointLight)
            pPointLight->SetAnimOffsets(fAnimOffset0, fAnimOffset1, fAnimOffset2);

        float fSin0 = NiSinQ(fAnimOffset0 + 1.7f);
        float fSin1 = NiSinQ(fAnimOffset1 + 0.5f);
        float fSin2 = NiSinQ(fAnimOffset2 + 0.3f);

        float fMovementAmplitude = data.fFlickerMovementAmplitude;
        float fMovement = fMovementAmplitude * fSin0 * fSin1 * 0.5f;
        if (!(fMovement + fMovementAmplitude > 0.0f))
            fMovement = 0.0f;

        NiLight* pLight = aspLight.m_pObject;
        NiPoint3 kTranslate(fMovement * fSin0, fMovement * fSin1, fMovement * fSin2); // Q14: holds the flicker movement translation, kept for the bytes (1198 B either way, but without it the translation component stores come out in field order instead of the game's order; the PDB lists no such local)
        pLight->m_kLocal.m_Translate.x = kTranslate.x;
        pLight->m_kLocal.m_Translate.y = kTranslate.y;
        pLight->m_kLocal.m_Translate.z = kTranslate.z;

        NiUpdateData UpdateData(0.0f, 0x200);
        pLight->Update(UpdateData);

        float fIntensity = (NiSinQ((fAnimOffset1 + 0.5f) * 1.3f) + 1.0f) * 0.5f * (NiSinQ((fAnimOffset0 + 1.7f) * 1.1f) + 1.0f) * 0.5f * 0.3333333f +
            NiSinQ((fAnimOffset2 + 0.3f) * 3.0f) * 0.2f;
        if (fIntensity > 1.0f)
            fIntensity = 1.0f;
        float fClampedIntensity = fIntensity < -1.0f ? -1.0f : fIntensity;

        float fAmplitude = data.fFlickerIntensityAmplitude * 0.5f;
        float fFadeValue = fFade;
        if (apRequester)
            fFadeValue = apRequester->GetFade(fFadeValue);

        aspLight->m_fDimmer = (fAmplitude * fClampedIntensity + (1.0f - fAmplitude)) * fFadeValue;
    }
    else if (data.flags & 0x180)
    {
        float fAmplitude = data.fFlickerIntensityAmplitude * 0.5f;
        afDeltaTime *= data.fFlickerPeriodRecip;
        float fAnimOffset0 = 1.0f;
        float fAnimOffset1 = 0.0f;
        float fAnimOffset2 = 0.0f;
        if (pPointLight)
            pPointLight->GetAnimOffsets(fAnimOffset0, fAnimOffset1, fAnimOffset2);

        fAnimOffset0 += afDeltaTime;
        if (fAnimOffset0 > TWOPI_TESLight)
            fAnimOffset0 -= TWOPI_TESLight;

        if (pPointLight)
            pPointLight->SetAnimOffsets(fAnimOffset0, fAnimOffset1, fAnimOffset2);

        float fFadeValue = fFade;
        if (apRequester)
            fFadeValue = apRequester->GetFade(fFadeValue);

        float fSin;
        float fCos;
        NiSinCosQ(fAnimOffset0, fSin, fCos);

        NiLight* pLight = aspLight.m_pObject;
        pLight->m_fDimmer = (fCos * fAmplitude + (1.0f - fAmplitude)) * fFadeValue;

        float fMovementAmplitude = data.fFlickerMovementAmplitude;
        pLight->m_kLocal.m_Translate = NiPoint3(fMovementAmplitude * fCos, fMovementAmplitude * fSin, fSin * fCos * fMovementAmplitude);

        NiUpdateData UpdateData(0.0f, 0);
        pLight->Update(UpdateData);
    }
}
}   // namespace ns_TESObjectLIGH_Update_NiPointer
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140321e10  shared/tesforms/objects/TESLight.cpp:441
namespace ns_TESObjectLIGH_GetLightDistance {
class NiNode;
class BSGeometry;

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual void GetRTTI();
  virtual void V03();
  virtual NiNode *IsNode();
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  char objectData[0xb0 - 8];
  NiPoint3 worldBoundCenter;
  float worldBoundRadius;
};

class NiNode : public NiAVObject {
public:
  char nodeData[0x128 - 0xc0];
  NiAVObject **childrenData;
  unsigned short childrenCapacity;
  unsigned short childrenSize;
};

class BSGeometry : public NiAVObject {};

class TESObjectLIGH {
public:
  static bool GetLightDistance(NiAVObject *pObject, const NiPoint3 &rLightPoint, float &rfRadius);
};

// src: PC_PDB_2019 0x140321e10
bool TESObjectLIGH::GetLightDistance(NiAVObject *pObject, const NiPoint3 &rLightPoint, float &rfRadius) {
  bool bFound = false;
  if (!pObject)
    return false;
  NiNode *pNode = pObject->IsNode();
  if (pNode) {
    float dx = rLightPoint.x - pNode->worldBoundCenter.x;
    float dy = rLightPoint.y - pNode->worldBoundCenter.y;
    float dz = rLightPoint.z - pNode->worldBoundCenter.z;
    float fDistance = sqrtf(dx * dx + dy * dy + dz * dz) - pNode->worldBoundRadius;
    if (!(fDistance > rfRadius)) {
      unsigned i = pNode->childrenSize;
      while (i) {
        --i;
        NiAVObject *pChild = pNode->childrenData[i];
        bFound |= GetLightDistance(pChild, rLightPoint, rfRadius);
      }
    }
  } else {
    BSGeometry *pGeometry = pObject->IsGeometry();
    if (pGeometry) {
      float dx = rLightPoint.x - pGeometry->worldBoundCenter.x;
      float dy = rLightPoint.y - pGeometry->worldBoundCenter.y;
      float dz = rLightPoint.z - pGeometry->worldBoundCenter.z;
      float fDistance = sqrtf(dx * dx + dy * dy + dz * dz) - pGeometry->worldBoundRadius;
      if (fDistance < rfRadius) {
        rfRadius = fDistance;
        bFound = true;
      }
    }
  }
  return bFound;
}
}   // namespace ns_TESObjectLIGH_GetLightDistance

// @f4 0x140321fa0  shared/tesforms/objects/TESLight.cpp:156
namespace ns_GetAttenuationSettings {
// Validates a group of settings: combines three switches into a mode mask (4 when none is on), resets two counters
// that are 3 or more to their defaults and two scales that are zero to 1.0, notifying each changed setting.

class Setting  // src: RTTI
{
public:
	virtual void Unk00();

	void SettingHandlerMap_SettingUpdated();  // the value changed

	union
	{
		bool b;
		uint32_t u;
		float f;
	} value;            // 08
	const char* name;   // 10
};

extern Setting ATTENUATION_SETTINGS_eLinearMethod;
extern Setting ATTENUATION_SETTINGS_eQuadraticMethod;
extern Setting ATTENUATION_SETTINGS_fLinearRadiusMult;
extern Setting ATTENUATION_SETTINGS_fQuadraticRadiusMult;
extern Setting bUseConstant;
extern Setting bUseLinear;
extern Setting bUseQuadratic;

extern uint8_t ATTENUATION_SETTINGS_cUsageFlags;  // mode mask

bool GetAttenuationSettings()
{
	uint8_t mask = 0;
	if (bUseConstant.value.b == true)
		mask = 1;
	if (bUseLinear.value.b == true)
		mask |= 2;
	if (bUseQuadratic.value.b == true)
		mask |= 4;
	if (!mask)
		mask = 4;
	ATTENUATION_SETTINGS_cUsageFlags = mask;

	if (ATTENUATION_SETTINGS_eLinearMethod.value.u >= 3) {
		ATTENUATION_SETTINGS_eLinearMethod.value.u = 1;
		ATTENUATION_SETTINGS_eLinearMethod.SettingHandlerMap_SettingUpdated();
	}
	if (ATTENUATION_SETTINGS_eQuadraticMethod.value.u >= 3) {
		ATTENUATION_SETTINGS_eQuadraticMethod.value.u = 2;
		ATTENUATION_SETTINGS_eQuadraticMethod.SettingHandlerMap_SettingUpdated();
	}
	if (ATTENUATION_SETTINGS_fLinearRadiusMult.value.f == 0.0f) {
		ATTENUATION_SETTINGS_fLinearRadiusMult.value.f = 1.0f;
		ATTENUATION_SETTINGS_fLinearRadiusMult.SettingHandlerMap_SettingUpdated();
	}
	if (ATTENUATION_SETTINGS_fQuadraticRadiusMult.value.f == 0.0f) {
		ATTENUATION_SETTINGS_fQuadraticRadiusMult.value.f = 1.0f;
		ATTENUATION_SETTINGS_fQuadraticRadiusMult.SettingHandlerMap_SettingUpdated();
	}
	return true;
}
}   // namespace ns_GetAttenuationSettings

// @f4 0x140322080  shared/tesforms/objects/TESLight.cpp:203
namespace ns_SetLightAttenuation {
struct NiRTTI {
  const char *pcName;
  const NiRTTI *pkBaseRTTI;
};

class NiLight {
public:
  virtual ~NiLight();
  virtual void *GetFlattenedSceneGraph();
  virtual const NiRTTI *GetRTTI() const;
  bool IsKindOf(const NiRTTI *pkRTTI) const {
    for (const NiRTTI *pkType = GetRTTI(); pkType; pkType = pkType->pkBaseRTTI)
      if (pkType == pkRTTI)
        return true;
    return false;
  }
};

extern NiRTTI NiPointLight_ms_RTTI;

class NiPointLight : public NiLight {
public:
  char pad[0x170 - 8];
  float m_fAtten0;
  float m_fAtten1;
  float m_fAtten2;
};

struct LightingState {
  char pad[0x58];
  void *pShadowCaster;
};
extern LightingState *tes_2;
extern unsigned int ATTENUATION_SETTINGS_cUsageFlags;

extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fConstantValue; // fConstantValue
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_bOutQuadInLin; // bOutQuadInLin
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_eLinearMethod; // eLinearMethod
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fLinearRadiusMult; // fLinearRadiusMult
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fLinearValue; // fLinearValue
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_eQuadraticMethod; // eQuadraticMethod
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fQuadraticRadiusMult; // fQuadraticRadiusMult
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fQuadraticValue; // fQuadraticValue

// src: PC_PDB_2019 0x140322080
void SetLightAttenuation(NiLight *apLight, unsigned int aiRadius) {
  NiPointLight *pPointLight =
      apLight ? (apLight->IsKindOf(&NiPointLight_ms_RTTI) ? (NiPointLight *)apLight : 0)
              : 0;
  if (!pPointLight)
    return;

  pPointLight->m_fAtten0 = (ATTENUATION_SETTINGS_cUsageFlags & 1) ? ATTENUATION_SETTINGS_fConstantValue.uValue.f : 0.0f;
  pPointLight->m_fAtten1 = 0.0f;
  pPointLight->m_fAtten2 = 0.0f;

  if ((ATTENUATION_SETTINGS_cUsageFlags & 2) ||
      (tes_2->pShadowCaster && ATTENUATION_SETTINGS_bOutQuadInLin.uValue.b == true)) {
    float fRadius = (float)aiRadius * ATTENUATION_SETTINGS_fLinearRadiusMult.uValue.f;
    switch (ATTENUATION_SETTINGS_eLinearMethod.uValue.u) {
    case 0:
      pPointLight->m_fAtten1 = ATTENUATION_SETTINGS_fLinearValue.uValue.f;
      break;
    case 1:
    default:
      pPointLight->m_fAtten1 =
          fRadius != 0.0f ? ATTENUATION_SETTINGS_fLinearValue.uValue.f * (1.0f / fRadius) : 0.01f;
      break;
    case 2:
      pPointLight->m_fAtten1 = fRadius != 0.0f
                                   ? ATTENUATION_SETTINGS_fLinearValue.uValue.f / (fRadius * fRadius)
                                   : 0.01f;
      break;
    }
  }

  if ((ATTENUATION_SETTINGS_cUsageFlags & 4) ||
      (!tes_2->pShadowCaster && ATTENUATION_SETTINGS_bOutQuadInLin.uValue.b == true)) {
    float fRadius = (float)aiRadius * ATTENUATION_SETTINGS_fQuadraticRadiusMult.uValue.f;
    switch (ATTENUATION_SETTINGS_eQuadraticMethod.uValue.u) {
    case 0:
      pPointLight->m_fAtten2 = ATTENUATION_SETTINGS_fQuadraticValue.uValue.f;
      break;
    case 1:
      pPointLight->m_fAtten2 =
          fRadius != 0.0f ? ATTENUATION_SETTINGS_fQuadraticValue.uValue.f * (1.0f / (float)aiRadius)
                          : 0.01f;
      break;
    default:
      pPointLight->m_fAtten2 = fRadius != 0.0f
                                   ? ATTENUATION_SETTINGS_fQuadraticValue.uValue.f / (fRadius * fRadius)
                                   : 0.01f;
      break;
    }
  }
}
}   // namespace ns_SetLightAttenuation
