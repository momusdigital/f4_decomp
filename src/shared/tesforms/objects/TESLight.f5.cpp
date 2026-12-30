// Functions of shared/tesforms/objects/TESLight in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "types/BGSKeyword.h"
#include "types/NiExtraDataContainer.h"
#include "types/BSLight.h"
#include "types/BSLensFlareRenderData.h"
#include "types/BGSLensFlare.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/NiRTTI.h"

// @f4 0x140320a60  shared/tesforms/objects/TESLight.cpp:935
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_TESObjectLIGH_GenDynamic {
// src: PC_PDB_2019 0x140320a60 TESObjectLIGH::GenDynamic (TheGame/TESLight.obj, Shared/TESForms/Objects/TESLight.cpp)
// src: FNV_DECOMP fallout_shared/teslight.cpp:817 TESObjectLIGH::GenDynamic (structure of the shared steps)
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class TESObjectCELL;

// src: PC_PDB_2019 (the thread's memory context)
extern __declspec(thread) uint32_t etMemContextS;

// Files this thread's allocations under one memory context for the scope.
struct MemoryContextScope {
    uint32_t uiPrevious;
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

// src: PC_PDB_2019 NiPointer<T> (T* m_pObject)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 class NiColor
struct NiColor {
    NiColor operator-() const {
        NiColor kNeg = { -r, -g, -b };
        return kNeg;
    }

    float r;
    float g;
    float b;
};

// src: PC_PDB_2019 class NiObject (virtual order from NiObject's vftable)
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
    virtual NiNode* IsNode();                // slot 3
    virtual void* IsSwitchNode();            // slot 4
    virtual void* IsFadeNode();              // slot 5
    virtual void* IsMultiBoundNode();        // slot 6 (+0x30)
    virtual void Unk07(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone();
    virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43();
};

class NiTimeController : public NiObject {
public:
    virtual bool IsTransformController();   // slot 44 (+0x160)

    unsigned char pad10[0x40 - 0x10];
    NiPointer<NiTimeController> m_spNext;   // 0x40
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;                         // 0x10
    NiPointer<NiTimeController> m_spControllers;   // 0x18
    NiExtraDataContainer* pExtra;                                  // 0x20
};

class NiAVObject : public NiObjectNET {
public:
    static void* operator new(size_t stSize);
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool abAppCulled);   // slot 45 (+0x168)

    NiNode* m_pkParent;                 // 0x28
    bool GetFlag(unsigned int auiBit) const { return (m_uFlags >> auiBit) & 1; }

    unsigned char pad30[0x108 - 0x30];
    uint64_t m_uFlags;                  // 0x108
    unsigned char pad110[0x120 - 0x110];
};

class NiNode : public NiAVObject {
public:
    virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound(); virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate();
    virtual void PostAttachUpdate(); virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (+0x1d0)
};

// src: PC_PDB_2019 class NiLight (0x170)
class NiLight : public NiAVObject {
public:
    NiColor m_kAmb;    // 0x120
    NiColor m_kDiff;   // 0x12c
    NiColor m_kSpec;   // 0x138
    float m_fDimmer;   // 0x144
    unsigned char pad148[0x170 - 0x148];
};

// src: PC_PDB_2019 class NiPointLight (0x190)
class NiPointLight : public NiLight {
public:
    NiPointLight();

    float m_fAtten0;   // 0x170
    float m_fAtten1;   // 0x174
    float m_fAtten2;   // 0x178
    float fAnimOffset[3];
    unsigned char pad188[0x190 - 0x188];
};


class NiTexture : public NiObject {
public:
    BSFixedString m_kName;   // 0x10
    unsigned int uiFlags;    // 0x18
};

class BGSPrimitive {
public:
    virtual ~BGSPrimitive();

    NiPoint3 GetRadii() const { return Radii; }

    unsigned int eType;   // 0x08
    NiPoint3 Radii;       // 0x0c
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Unk05();
    virtual void Unk06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType();
    virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform();
    virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater(); virtual void Unk50();
    virtual void Unk51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;   // slot 58 (+0x1d0)

    void SetFireOff(bool abOff);
    bool GetFormFlag(unsigned int auiBit) const { return (iFormFlags >> auiBit) & 1; }

    TESFileArray* pSourceFiles;               // 0x08
    unsigned int iFormFlags;          // 0x10
    unsigned int iFormID;             // 0x14
    unsigned short sInGameFormFlags;  // 0x18
    unsigned char cFormType;          // 0x1a
};

class TESObjectCELL : public TESForm {
};

class ExtraDataList;
class TESObjectREFR;

class ExtraDataList {
public:
    BSSimpleList<TESObjectREFR*>* GetLitWaterRefs();
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abCheckForLinkedChains) const;
    BGSPrimitive* GetPrimitive() const;
};

struct REFR_LIGHT {
    NiPointer<NiLight> spLight;     // 0x00
    NiPointer<BSLight> spBSLight;   // 0x08
    float fWantDimmer;              // 0x10
};

class TESObjectREFR : public TESForm {
public:
    virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID();
    virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent();
    virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void Unk76(); virtual void Unk77(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef();
    virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle();
    virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl();
    virtual void AddWornItem(); virtual void Unk112(); virtual void Unk113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget();
    virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode();
    virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void Unk139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    bool GetLight(REFR_LIGHT& arLight) const;
    float GetRelevantWaterHeight() const;
    float GetRadius() const;
    bool GetNeverFades() const;
    float GetFOV() const;
    float GetLightSpotNearClip() const;
    float GetShadowDepthBias() const;
    float GetFade(float afBaseFade) const;
    void SetLight(NiLight* apLight, BSLight* apBSLight);
    static bool HasAddonNodes(NiNode* apNode);
    static bool RemoveMasterParticleAddonNodes(NiNode* apNode);

    unsigned char pad20[0xb8 - 0x20];
    TESObjectCELL* pParentCell;      // 0xb8
    NiPoint3 Angle;                  // 0xc0 (OBJ_REFR)
    float fAnglePad;
    NiPoint3 Location;               // 0xd0
    float fLocationPad;
    TESForm* pObjectReference;       // 0xe0
    unsigned char pade8[0x100 - 0xe8];
    ExtraDataList* spExtraList;      // 0x100
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);

    unsigned char pad00[0x58];
    TESObjectCELL* pInteriorCell;   // 0x58
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryShortcut, bool abSearchExtra);
};

namespace Workshop {
    bool IsPowered(TESObjectREFR& arRef);
}

class TaskQueueInterface {
public:
    void QueueNodeAttach(NiAVObject* __restrict apChild, NiNode* __restrict apParent, bool abFirstAvail, bool abAlways);
};

class BSShaderManager {
public:
    static void GetTexture(const char* apName, bool abBackground, NiPointer<NiTexture>& arTexture, bool abNormalMap,
                           bool abCubeMap, bool abAllowDegrade);
};



class BGSGodRays : public TESForm {
public:
    unsigned char pad20[0x44 - 0x20];
    float fIntensity;   // 0x44
};

struct TESTexture {
    void* pVtable;
    BSFixedString TextureName;   // 0x08
};

class ShadowSceneNode {
public:
    // src: PC_PDB_2019 struct ShadowSceneNode::LIGHT_CREATE_PARAMS (0xb0)
    struct LIGHT_CREATE_PARAMS {
        LIGHT_CREATE_PARAMS()
            : bDynamic(false), bShadowLight(false), bPortalStrict(false), bAffectLand(true), bAffectWater(true), bLODFade(true),
              fFOV(1.0f), fFalloff(1.0f), fNearPlane(5.0f), fShadowBias(0.05f), fRadius(128.0f), pRestrictedScene(0),
              bSpecular(true), bAttenuationOnly(false), bIgnoreRoughness(false), bIgnoreRim(false), bAmbientOnly(false),
              bVolumetric(false), fVolumetricIntensity(0.0f), bIsGodrayEmitter(false), fGodrayIntensity(1.0f),
              fGodrayNearClipDistance(-1.0f), uiGodrayGridResolution(1), pLensFlare(0), kShape(2), pGoboTexture(0) {}

        bool bDynamic;
        bool bShadowLight;
        bool bPortalStrict;
        bool bAffectLand;
        bool bAffectWater;
        bool bLODFade;
        float fFOV;
        float fFalloff;
        float fNearPlane;
        float fShadowBias;
        float fRadius;
        NiAVObject* pRestrictedScene;
        bool bSpecular;
        bool bAttenuationOnly;
        bool bIgnoreRoughness;
        bool bIgnoreRim;
        bool bAmbientOnly;
        bool bVolumetric;
        float fVolumetricIntensity;
        bool bIsGodrayEmitter;
        float fGodrayIntensity;
        float fGodrayNearClipDistance;
        unsigned int uiGodrayGridResolution;
        BSLensFlareRenderData* pLensFlare;
        int kShape;
        NiTexture* pGoboTexture;
        NiPoint3 kPrimitiveCenter;
        NiPoint3 kPrimitiveHalfExtents;
        NiMatrix3 kPrimitiveRot;
    };

    BSLight* AddLight(NiLight* apLight, const LIGHT_CREATE_PARAMS& arParams);
};

// src: PC_PDB_2019 struct OBJ_LIGH (0x38)
struct OBJ_LIGH {
    int time;
    unsigned int radius;
    unsigned int color;
    unsigned int flags;
    float fFallOffExponent;
    float fFOV;
    float fNearDistance;
    float fFlickerPeriodRecip;
    float fFlickerIntensityAmplitude;
    float fFlickerMovementAmplitude;
    float fAttenConstant;
    float fAttenScalar;
    float fAttenExponent;
    float GodrayNearClipDistance;
};

class TESObjectLIGH : public TESForm {
public:
    NiLight* GenDynamic(TESObjectREFR* apRequester, NiAVObject* apModel, bool abForceDynamic, bool abUseLightRadius,
                        bool abAffectRequesterOnly, NiPointer<BSLight>* apBSLightOut, float afShadowDepthBias,
                        bool abForceShadowsOff);
    static NiNode* GetLightAttachNode(NiAVObject* apModel);
    static void StopParticlesRecursive(NiNode* apNode);
    // src: Skyrim TESV.map (TESObjectLIGH::GetSpotShadow, GetHemiShadow, GetOmniShadow in TESLight.obj)
    bool GetSpotShadow() const { return (data.flags >> 10) & 1; }
    bool GetHemiShadow() const { return (data.flags >> 11) & 1; }
    bool GetOmniShadow() const { return (data.flags >> 12) & 1; }
    bool GetNonShadowSpotlight() const { return (data.flags >> 14) & 1; }

    unsigned char pad20[0x148 - 0x20];
    OBJ_LIGH data;                    // 0x148
    float fFade;                      // 0x180
    BGSSoundDescriptorForm* pSound;                     // 0x188
    TESTexture kGoboTexture;          // 0x190
    NiColor EmittanceColor;           // 0x1a0
    BGSLensFlare* pLensFlare;         // 0x1b0
    BGSGodRays* pGodRays;             // 0x1b8
};

// An empty list head: no next node and no item.
template <class T>
inline bool IsEmpty(const BSSimpleList<T>* apList)
{
    return !apList->m_pkNext && !apList->m_item;
}

NiLight* FindLight(NiNode* apNode);
int FormatTextBuffer(char* apBuffer, size_t aSize, const char* apFormat, ...);
// src: PDB 1.10.155 NiObjectNET::SetName
void NiObjectNET_SetName_2(NiObjectNET* apObject, const BSFixedString& arName);

extern TES* tes_2;                    // TES::Singleton
extern BSFixedString FixedStrings_strTorchFire;
extern TaskQueueInterface* TaskQueueInterface_pInstance;     // TaskQueueInterface singleton
extern NiColor NiColor_BLACK;
extern NiRTTI NiMultiTargetTransformController_ms_RTTI;
extern BGSKeyword* LightBoxLink_DO_pForm;
extern ShadowSceneNode* BSShaderManager_St;        // BSShaderManager::State::Singleton (first shadow scene node)
extern float ShadowSceneNode_HEMISPHERE_FOV_RAD;
extern float ShadowSceneNode_OMNI_FOV_RAD;
extern float DEG_TO_RAD_TESLight;

NiLight* TESObjectLIGH::GenDynamic(TESObjectREFR* apRequester, NiAVObject* apModel, bool abForceDynamic, bool abUseLightRadius,
                                   bool abAffectRequesterOnly, NiPointer<BSLight>* apBSLightOut, float afShadowDepthBias,
                                   bool abForceShadowsOff)
{
    MemoryContextScope context(100);
    if (!apModel)
        return 0;

    if (apRequester) {
        if (!tes_2->IsCellLoaded(apRequester->pParentCell, true))
            return 0;
        if (apRequester->pParentCell && apRequester->pParentCell->GetFormFlag(13) && tes_2->pInteriorCell)
            return 0;

        REFR_LIGHT lightData;
        if (apRequester->GetLight(lightData))
            return lightData.spLight;

        TESForm* pBase = apRequester->pObjectReference;
        if (apRequester->GetFormFlag(7) || (data.flags & 0x20) ||
            (apRequester->pParentCell && apRequester->GetRelevantWaterHeight() > apRequester->Location.z)) {
            if (pBase->cFormType == 0x22 && TESObjectREFR::HasAddonNodes(static_cast<NiNode*>(apModel)))
                apRequester->SetFireOff(true);
            if (apRequester->GetFormFlag(7)) {
                NiAVObject* pObject = BSUtilities::GetObjectByName(apModel, FixedStrings_strTorchFire, true, true);
                if (pObject)
                    pObject->SetAppCulled(true);
                StopParticlesRecursive(static_cast<NiNode*>(apModel));
                TESObjectREFR::RemoveMasterParticleAddonNodes(static_cast<NiNode*>(apModel));
            }
            TESObjectREFR* pActor = apRequester->cFormType == 0x41 ? apRequester : 0;
            if (!pActor && ((data.flags & 0x20) || apRequester->GetFormFlag(7)) && !Workshop::IsPowered(*apRequester))
                return 0;
        }
    }

    NiPointLight* pLight = 0;
    NiColor tint;
    tint.r = (unsigned char)(data.color & 0xff) / 255.0f;
    tint.g = (unsigned char)((data.color >> 8) & 0xff) / 255.0f;
    tint.b = (unsigned char)((data.color >> 16) & 0xff) / 255.0f;
    if (data.flags & 4)
        tint = -tint;

    NiNode* pAttachNode = GetLightAttachNode(apModel);
    if (pAttachNode) {
        pLight = static_cast<NiPointLight*>(FindLight(pAttachNode));
        if (!pLight) {
            char name[260];
            FormatTextBuffer(name, sizeof(name), "%s PtLight", GetFormEditorID());
            pLight = new NiPointLight;
            NiObjectNET_SetName_2(pLight, BSFixedString(name));
            NiAVObject* pRoot = pAttachNode;
            while (pRoot->m_pkParent) {
                if (pRoot->GetFlag(14) && pRoot->IsMultiBoundNode())
                    break;
                pRoot = pRoot->m_pkParent;
            }
            if (pRoot->m_pkParent)
                TaskQueueInterface_pInstance->QueueNodeAttach(pLight, pAttachNode, true, false);
            else
                pAttachNode->AttachChild(pLight, true);
        }

        pLight->m_kAmb = NiColor_BLACK;
        pLight->m_kSpec = NiColor_BLACK;
        float radius = (float)data.radius;
        if (apRequester && !abUseLightRadius)
            radius = apRequester->GetRadius();
        if (radius <= 0.0f)
            radius = 0.1f;
        NiColor temp = { radius, radius, radius };
        pLight->m_kSpec = temp;
        pLight->m_kDiff = tint;

        for (NiTimeController* pController = apModel->m_spControllers; pController; pController = pController->m_spNext) {
            if (pController->IsTransformController() || pController->GetRTTI() == &NiMultiTargetTransformController_ms_RTTI) {
                data.flags |= 1;
                break;
            }
        }

        BSLight* pBSLight = 0;
        if (!(apRequester && apRequester->spExtraList->GetLitWaterRefs()) ||
            (apRequester && apRequester->spExtraList->GetLitWaterRefs() &&
             IsEmpty(apRequester->spExtraList->GetLitWaterRefs()))) {
            ShadowSceneNode::LIGHT_CREATE_PARAMS params;
            params.bDynamic = abForceDynamic || (data.flags & 1);
            params.bPortalStrict = (data.flags >> 13) & 1;
            params.bAffectLand = !(apRequester && apRequester->GetFormFlag(17));
            params.bAffectWater = !(apRequester && apRequester->GetFormFlag(8));
            params.bLODFade = !(apRequester && apRequester->GetNeverFades());
            params.fRadius = radius;
            params.bVolumetric = false;
            params.fVolumetricIntensity = 0.0f;
            params.bSpecular = !((data.flags >> 15) & 1);
            params.bAttenuationOnly = (data.flags >> 16) & 1;
            params.bIgnoreRoughness = (data.flags >> 18) & 1;
            params.bIgnoreRim = (data.flags >> 19) & 1;
            params.bAmbientOnly = (data.flags >> 20) & 1;
            params.bIsGodrayEmitter = pGodRays != 0;
            float fGodrayIntensity = 0.0f;
            if (pGodRays)
                fGodrayIntensity = pGodRays->fIntensity;
            params.fGodrayIntensity = fGodrayIntensity;
            params.fGodrayNearClipDistance = data.GodrayNearClipDistance;
            params.uiGodrayGridResolution = 16;
            params.pLensFlare = pLensFlare;
            if (abAffectRequesterOnly)
                params.pRestrictedScene = apRequester ? apRequester->Get3D() : 0;

            bool bSpotShadow = GetSpotShadow() && !abForceShadowsOff;
            bool bHemiShadow = GetHemiShadow() && !abForceShadowsOff;
            bool bOmniShadow = GetOmniShadow() && !abForceShadowsOff;
            bool bSpotlight = GetNonShadowSpotlight() || (GetSpotShadow() && abForceShadowsOff);
            if (bSpotShadow || bHemiShadow || bOmniShadow) {
                params.bShadowLight = true;
                params.fFalloff = data.fFallOffExponent;
                if (bSpotShadow)
                    params.fFOV = (apRequester ? apRequester->GetFOV() : data.fFOV) * DEG_TO_RAD_TESLight;
                else if (bHemiShadow)
                    params.fFOV = ShadowSceneNode_HEMISPHERE_FOV_RAD;
                else
                    params.fFOV = ShadowSceneNode_OMNI_FOV_RAD;
                params.fNearPlane = apRequester ? apRequester->GetLightSpotNearClip() : data.fNearDistance;
                params.bDynamic = true;
                params.pRestrictedScene = 0;
                params.fShadowBias = apRequester ? apRequester->GetShadowDepthBias() : afShadowDepthBias;
            } else if (bSpotlight) {
                params.fFOV = (apRequester ? apRequester->GetFOV() : data.fFOV) * DEG_TO_RAD_TESLight;
                params.fFalloff = data.fFallOffExponent;
            }

            NiPointer<NiTexture> spgobotex;
            if (kGoboTexture.TextureName.QLength())
                BSShaderManager::GetTexture(kGoboTexture.TextureName.QString(), false, spgobotex, false, false, false);
            if (spgobotex)
                spgobotex->uiFlags &= ~0x40;
            params.pGoboTexture = spgobotex;

            if (bHemiShadow) {
                params.kShape = BSLight::BSL_SHAPE_HEMISPHERE;
            } else if (bSpotShadow || bSpotlight) {
                params.kShape = BSLight::BSL_SHAPE_CONE;
            } else if (apRequester) {
                TESObjectREFR* pLinked = apRequester->spExtraList->GetLinkedRef(LightBoxLink_DO_pForm, true);
                if (pLinked) {
                    BGSPrimitive* pPrimitive = pLinked->spExtraList->GetPrimitive();
                    if (pPrimitive) {
                        params.kShape = BSLight::BSL_SHAPE_BOX;
                        params.kPrimitiveHalfExtents = pPrimitive->GetRadii();
                        params.kPrimitiveCenter = pLinked->Location;
                        params.kPrimitiveRot.FromEulerAnglesZXY(pLinked->Angle.z, pLinked->Angle.x, pLinked->Angle.y);
                    }
                }
            }

            pBSLight = BSShaderManager_St->AddLight(pLight, params);
            if (apBSLightOut)
                *apBSLightOut = pBSLight;
        }

        pLight->m_fAtten0 = data.fAttenConstant;
        pLight->m_fAtten1 = data.fAttenScalar;
        pLight->m_fAtten2 = data.fAttenExponent;
        pLight->m_fDimmer = apRequester ? apRequester->GetFade(fFade) : fFade;
        if (apRequester && !abAffectRequesterOnly)
            apRequester->SetLight(pLight, pBSLight);
    }
    return pLight;
}
}   // namespace ns_TESObjectLIGH_GenDynamic
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
