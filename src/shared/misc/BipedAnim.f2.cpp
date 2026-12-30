// Functions of shared/misc/BipedAnim in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiExtraData.h"
#include "NiPointer.h"
#include "types/BSLight.h"
#include "types/NiCollisionObject.h"
#include "types/NiNode.h"
#include "types/NiTimeController.h"

// @f4 0x1401c4b90  shared/misc/BipedAnim.cpp:942
namespace ns_BipedAnim_lambda_b5488091_operator_call {
class TESObjectREFR;

// src: RTTI and the scene graph runtime type hierarchy.
struct NiRTTI {
    const char* name;
    const NiRTTI* base;
};

extern const NiRTTI NiPointLight_ms_RTTI;


class NiLight;

// src: RTTI. The virtual cast and type query follow the scene object interface.
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void Unk03();
    virtual void Unk04();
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
    virtual NiLight* AsLight();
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
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();

    bool IsKindOf(const NiRTTI* type) const {
        for (const NiRTTI* current = GetRTTI(); current; current = current->base) {
            if (current == type)
                return true;
        }
        return false;
    }
};

// src: RTTI and the named scene object accessors.
class NiObjectNET : public NiObject {
    const char* name;
    NiTimeController* controllers;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t extraDataCapacity;
};

struct NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};


// src: RTTI and the scene graph culling and transform accessors.
class NiAVObject : public NiObjectNET {
public:
    virtual void SetAppCulled(bool culled);

    bool GetAppCulled() const {
        return (flags & 1) != 0;
    }

private:
    NiNode* parent;
    NiTransform localTransform;
    NiTransform worldTransform;
    NiTransform previousWorldTransform;
    NiBound worldBound;
    uint32_t flags;
    NiCollisionObject* collisionObject;
    void* userData;
};

// src: RTTI and the light initialization performed when attaching a biped part.
class NiLight : public NiAVObject {
    uintptr_t unk120;
    uintptr_t unk128;
    uintptr_t unk130;
    uintptr_t unk138;
    uintptr_t unk140;
    uintptr_t unk148;
    uintptr_t unk150;
    uintptr_t unk158;
    uintptr_t unk160;
    uintptr_t unk168;
    uintptr_t unk170;
};

// src: reasoned name for the light subtype with a default fade value.
class NiPointLight : public NiLight {
public:
    float m_fAtten2;
};


// src: PC_PDB_2019 0x142811700 and 0x14280f280
class ShadowSceneNode {
public:
    BSLight* GetLight(NiLight* light);
    BSLight* AddLight(NiLight* light, bool dynamic);
};

// src: RTTI and PC_PDB_2019 0x14042ad90
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk70();
    virtual void Unk71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual NiAVObject* Get3D(bool firstPerson) const;
};

// src: RTTI and the player's reference interface.
class PlayerCharacter : public TESObjectREFR {
};

// src: PC_PDB_2019 0x1401bfe50
class BipedAnim {
public:
    static bool FadeNodeOrParentCulled(NiAVObject* object);
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140ebabb0, PlayerCharacter::AddPlayerLight.
extern "C" void PlayerCharacter_AddPlayerLight(PlayerCharacter* player, const NiPointer<NiLight>& light, bool firstPerson);

namespace BSVisit {
    // src: PC_PDB_2019 scene graph visitor return type.
    enum BSVisitControl {
        kContinue
    };
}

// src: PC_PDB_2019 0x1401c4b90
class lambda_b548809170cc7245b61d6187626d0412 {
public:
    BSVisit::BSVisitControl operator()(NiAVObject* apObj) const;

private:
    ShadowSceneNode*& shadowScene;
    TESObjectREFR*& reference;
    bool& firstPerson;
};

// src: PC_PDB_2019 0x1401c4b90
BSVisit::BSVisitControl lambda_b548809170cc7245b61d6187626d0412::operator()(NiAVObject* apObj) const {
    if (apObj) {
        NiLight* light = apObj->AsLight();
        if (!light || shadowScene->GetLight(light))
            return BSVisit::kContinue;

        if (light->IsKindOf(&NiPointLight_ms_RTTI)) {
            NiPointLight* pointLight = static_cast<NiPointLight*>(light);
            if (0.0f == pointLight->m_fAtten2)
                pointLight->m_fAtten2 = 2.0f;
        }

        shadowScene->AddLight(light, true);
        if (reference == TESObjectREFR_pPlayerRefr) {
            PlayerCharacter_AddPlayerLight(pPlayer_2, light, firstPerson);

            const bool appCulled = pPlayer_2->Get3D(false)->GetAppCulled();
            light->SetAppCulled(appCulled != firstPerson || BipedAnim::FadeNodeOrParentCulled(light));
        }
        return BSVisit::kContinue;
    }
    return BSVisit::kContinue;
}
}   // namespace ns_BipedAnim_lambda_b5488091_operator_call
