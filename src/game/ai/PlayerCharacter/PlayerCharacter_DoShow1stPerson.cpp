#include "f4_common.h"

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "AIProcess.h"
#include "Actor.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "BSSoundHandle.h"
#include "shared/SubgraphIdentifier.h"
#include "types/PlayerControls.h"
#include "types/CachedValues.h"
#include "enums/ACTOR_SOUND_HANDLE.h"
#include "enums/DEFAULT_OBJECT.h"

class NiNode;
class NiLight;
class TESObjectLIGH;
class PlayerCharacter;
class PipboyManager;
class PlayerCamera;

// Constants the heading rotation is built from.  src: reasoned
extern const __m128 DirectX_g_XMIdentityR2;
extern const __m128 DirectX_g_XMNegateX;

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;      // src: PC_PDB_2019 PlayerCamera::pinstanceS
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;     // src: PC_PDB_2019 PipboyManager::pinstanceS
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;    // src: PC_PDB_2019 PlayerControls::pinstanceS

struct XMMATRIX_Local
{
    __m128 r[4];
};

namespace DirectX { void XMScalarSinCos(float* pSin, float* pCos, float Value); }

static __forceinline XMMATRIX_Local XMMatrixRotationZ_Local(float fAngle)
{
    float fSin;
    float fCos;
    DirectX::XMScalarSinCos(&fSin, &fCos, fAngle);
    XMMATRIX_Local M;
    __m128 V = _mm_unpacklo_ps(_mm_set_ss(fCos), _mm_set_ss(fSin));
    M.r[0] = V;
    M.r[1] = _mm_mul_ps(_mm_shuffle_ps(V, V, 0xe1), DirectX_g_XMNegateX);
    M.r[2] = DirectX_g_XMIdentityR2;
    M.r[3] = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
    return M;
}

static inline void MakeZRotation(NiMatrix3& rot, float fAngle)
{
    XMMATRIX_Local M = XMMatrixRotationZ_Local(-fAngle);
    _mm_store_ps(rot.m_pEntry[0].m_pt, M.r[0]);
    _mm_store_ps(rot.m_pEntry[1].m_pt, M.r[1]);
    _mm_store_ps(rot.m_pEntry[2].m_pt, M.r[2]);
}

static inline void CopyRow(NiPoint4& dst, const NiPoint4& src)
{
    dst.v.x = src.v.x;
    dst.v.y = src.v.y;
    dst.v.z = src.v.z;
    dst.v.w = src.v.w;
}

static inline void CopyRotation(NiMatrix3& dst, const NiMatrix3& src)
{
    for (int i = 0; i < 3; ++i)
        CopyRow(dst.m_pEntry[i], src.m_pEntry[i]);
}

class NiAVObject : public NiRefObject   // src: PC_PDB_2019
{
public:
    unsigned char pad_0010[0x18];   // 0x10
    NiNode* m_pkParent;             // 0x28
    NiTransform m_kLocal;           // 0x30
    unsigned char pad_0070[0x98];   // 0x70
    unsigned char m_uFlags;         // 0x108
};

class NiNode : public NiAVObject   // src: PC_PDB_2019
{
};

class NiLight : public NiAVObject   // src: PC_PDB_2019
{
};

// The NiAVObject virtual slots this function calls.  src: reasoned
struct NiAVObjectVTable
{
    void* pDestructor;                                                     // +0x000
    void (*DeleteThis)(NiAVObject* self) throw();                          // +0x008
    void* pUnused0010[2];                                                  // +0x010
    NiNode* (*GetAsNode)(NiAVObject* self) throw();                                // +0x020
    void* pUnused0028[0x28];                                               // +0x028
    void (*SetAppCulled)(NiAVObject* self, bool abCulled) throw();                 // +0x168
    void* pUnused0170[0xc];                                                // +0x170
    void (*AttachLight)(NiAVObject* self, NiLight* pLight, bool abAttach) throw();  // +0x1d0
    void* pUnused01d8[2];                                                  // +0x1d8
    void (*DetachChild)(NiAVObject* self, NiAVObject* pkChild) throw();            // +0x1e8
};

// The PlayerCharacter virtual slots this function calls.  src: reasoned
struct PlayerCharacterVTable
{
    void* pUnused0000[0x8b];                                          // +0x000
    NiAVObject* (*Get3D)(PlayerCharacter* self, bool abFirstPerson) throw();  // +0x458
    NiAVObject* (*GetCurrent3D)(PlayerCharacter* self) throw();               // +0x460
    void* pUnused0468[0x3a];                                          // +0x468
    float (*GetHeading)(PlayerCharacter* self) throw();                       // +0x638
    void* pUnused0640[0x62];                                          // +0x640
    void (*UpdateActor3DPosition)(PlayerCharacter* self) throw();             // +0x950
};

// Hangs a light off a node, or takes it off again.
inline void AttachLightTo(NiAVObject* apNode, NiLight* apLight, bool abAttach) throw()
{
    (*reinterpret_cast<NiAVObjectVTable**>(apNode))->AttachLight(apNode, apLight, abAttach);
}

// Gives up one reference to a scene object and deletes it with the last one.
inline void NiRelease(NiAVObject* apObject) throw()
{
    if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->m_uiRefCount)) == 0)
        (*reinterpret_cast<NiAVObjectVTable**>(apObject))->DeleteThis(apObject);
}

// A pointer the engine keeps a reference count for.  src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(T* apObject) throw() : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arOther) throw() : m_pObject(arOther.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() throw() { T* pObject = m_pObject; if (pObject) NiRelease(pObject); }

    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld) NiRelease(pOld);
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther) throw()
    {
        if (m_pObject != arOther.m_pObject)
        {
            if (m_pObject) NiRelease(m_pObject);
            T* pNew = arOther.m_pObject;
            m_pObject = pNew;
            if (pNew) pNew->IncRefCount();
        }
        return *this;
    }

    T* m_pObject;   // 0x0
};





// One behavior root of the graph an actor runs.  src: PC_PDB_2019
struct BGSBehaviorRootData
{
    BSFixedString rootName;               // 0x00
    BSFixedString behaviorName;           // 0x08
    SubgraphIdentifier identifier;        // 0x10
    bool bFirstPerson;                    // 0x18
    unsigned char pad_0019[7];            // 0x19
};

namespace FirstThirdPersonSwitch
{
    enum Perspective
    {
        kFirstPerson = 0,
        kThirdPerson = 1
    };

    struct Event
    {
        Perspective eWas;   // 0x0
        Perspective eIs;    // 0x4
    };

    class EventSource;
}

// The functor AIProcess::ForEachEquippedItem runs for every equipped item.  src: reasoned
struct EquippedItemFunctor
{
    bool* pbFirstPersonItem;   // 0x0
};

// The functor BSVisit::TraverseScenegraphNodes walks the scene graph with.  src: reasoned
struct SceneGraphFunctor
{
    TESObjectLIGH** ppLight;  // 0x0
    NiNode** ppNode;          // 0x8
};

extern "C"
{
    bool Actor_ShouldBeRagdolled(Actor* self);                                                                  // Actor::ShouldBeRagdolled
    void SwapPlayerFollowObjects(NiAVObject* apFollowTo, NiAVObject* apFollowFrom);                             // SwapPlayerFollowObjects
    BSSoundHandle* AIProcess_GetSoundHandle(AIProcess* self, int aiIndex);                                       // AIProcess::GetSoundHandle
    bool BSSoundHandle_IsValid(BSSoundHandle* self);                                                          // BSSoundHandle::IsValid
    void ActorSounds_ApplyVoiceEffects(Actor* self, BSSoundHandle* pVoice, bool abFirstPerson);                       // ActorSounds::ApplyVoiceEffects
    void AIProcess_ForEachEquippedItem_lambda_dce27d52(AIProcess* self, unsigned char aeItemType, EquippedItemFunctor* pFunctor);      // AIProcess::ForEachEquippedItem
    void ActorMagicCaster_SwitchCastingNode(ActorMagicCaster* pCaster);                                                    // ActorMagicCaster::SwitchCastingNode
    bool AIProcess_GetSubGraphRootData(AIProcess* self, bool abOnlyActiveRoots, void* pRootArray, bool abAllowReleased);   // AIProcess::GetSubGraphRootData
    void AIProcess_SetupSubgraphData(AIProcess* self, const Actor* pActor, const SubgraphIdentifier* pIdentifier);   // AIProcess::SetupSubgraphData
    void BSFixedString_dtor(BSFixedString* apString);                                                      // BSFixedString::~BSFixedString
    void PlayerCharacter_EnableTorchLight(PlayerCharacter* self);                                                        // PlayerCharacter::EnableTorchLight
    void Actor_InitLightingPropertyPtr(Actor* self, NiAVObject* p3D);                                                 // Actor::InitLightingPropertyPtr
    void TESObjectREFR_RemoveMasterParticleAddonNodes(NiNode* pNode);                                                                // TESObjectREFR::RemoveMasterParticleAddonNodes
    void TESObjectREFR_AddMasterParticleAddonNodes(NiNode* pNode, bool abAdd);                                                    // TESObjectREFR::AddMasterParticleAddonNodes
    FirstThirdPersonSwitch::EventSource* FirstThirdPersonSwitch_QEventSource();                                             // FirstThirdPersonSwitch::QEventSource
    void BSTEventSource_FirstThirdPersonSwitch_Event_Notify(FirstThirdPersonSwitch::EventSource* self, FirstThirdPersonSwitch::Event* pEvent);   // BSTEventSource<FirstThirdPersonSwitch::Event>::Notify
    void PlayerCharacter_SwitchBehaviorGraph(PlayerCharacter* self);                                                        // PlayerCharacter::SwitchBehaviorGraph
    void AIProcess_ClearMuzzleFlashes(AIProcess* self);                                                              // AIProcess::ClearMuzzleFlashes
    void PlayerControls_DoAction(PlayerControls* self, int aeAction, int aeTry);                                // PlayerControls::DoAction
    void BSVisit_TraverseScenegraphNodes_lambda_72a26a41(NiAVObject* pNode, SceneGraphFunctor* pFunctor);                               // BSVisit::TraverseScenegraphNodes
    NiAVObject* TESObjectLIGH_GetLightAttachNode(NiAVObject* self);                                                      // TESObjectLIGH::GetLightAttachNode
    bool PlayerCamera_QCameraEquals(PlayerCamera* self, int aiCameraID);                                           // PlayerCamera::QCameraEquals
    void BSPrecomputedVisibility_EnableCameraBufferZone(bool abEnable);                                                                // BSPrecomputedVisibility::EnableCameraBufferZone
    void BSPrecomputedVisibility_EnableCameraZShift(bool abEnable);                                                                // BSPrecomputedVisibility::EnableCameraZShift
    void TESObjectREFR_RegisterWithPrecomputedVisibility(PlayerCharacter* self);                                                        // TESObjectREFR::RegisterWithPrecomputedVisibility
    void TESObjectREFR_UnregisterFromPrecomputedVisibility(PlayerCharacter* self);                                                        // TESObjectREFR::UnregisterFromPrecomputedVisibility
    bool PowerArmor_QActorInPowerArmor(Actor* self);                                                                  // PowerArmor::QActorInPowerArmor
    void PlayerCharacter_EnablePowerArmorInteriorSounds(PlayerCharacter* self);                                                        // PlayerCharacter::EnablePowerArmorInteriorSounds
    void PlayerCharacter_DisablePowerArmorInteriorSounds(PlayerCharacter* self);                                                        // PlayerCharacter::DisablePowerArmorInteriorSounds
    void PipboyManager_PlayItemAnimOnClose(PipboyManager* self);                                                          // PipboyManager::PlayItemAnimOnClose
}

// The behavior roots of the graph the actor runs, on the scrap heap. Its destructor frees the
// interned names of every element before the block goes back to the scrap heap.  src: PC_PDB_2019
struct BehaviorRootArray : BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
{
    BehaviorRootArray() throw() {}
    ~BehaviorRootArray() throw()
    {
        if (QBuffer() != nullptr)
        {
            unsigned int n = size;
            if (n != 0)
            {
                BGSBehaviorRootData* pRoot = static_cast<BGSBehaviorRootData*>(QBuffer());
                for (unsigned __int64 i = n; i != 0; --i, ++pRoot)
                {
                    BSFixedString_dtor(&pRoot->behaviorName);
                    BSFixedString_dtor(&pRoot->rootName);
                }
            }
            Deallocate();
            size = 0;
        }
    }
};

struct AddonLightResult
{
    NiNode* pParent;
    TESObjectLIGH* pLight;
};

// Finds the node of a model that an add-on light hangs off, and the light form it belongs to.
inline void GetAddonLightHelper(NiAVObject* ap3D, NiPointer<NiNode>& arspNode, TESObjectLIGH** appLight) throw()
{
    AddonLightResult kFound;
    kFound.pLight = nullptr;
    NiPointer<NiNode> spNode;
    SceneGraphFunctor kFunctor;
    kFunctor.ppLight = &kFound.pLight;
    kFunctor.ppNode = &spNode.m_pObject;
    BSVisit_TraverseScenegraphNodes_lambda_72a26a41(ap3D, &kFunctor);
    if (appLight != nullptr && kFound.pLight != nullptr && spNode.m_pObject != nullptr)
        *appLight = kFound.pLight;
    arspNode = spNode;
}

struct ItemFlag { bool bFound; };
struct ItemResult { ItemFlag kFlag; ItemResult() : kFlag() {} };
class PlayerCharacter : public Actor   // src: PC_PDB_2019
{
public:
    unsigned char pad_0490[0x7b0];        // 0x490
    NiPointer<NiLight> spNiPipboyLight;   // 0xc40
    unsigned char pad_0c48[0x1b6];        // 0xc48
    unsigned char bAiControlledFromPos : 1;              // 0xdfe
    unsigned char bAiControlledPackage : 1;
    unsigned char bReturnToLastKnownGoodPosition : 1;
    unsigned char bBeingChased : 1;
    unsigned char bIs3rdPersonModelShown : 1;
    unsigned char bHideFirstPersonGeometry : 1;
    unsigned char bInsufficientChargeMessageShownL : 1;
    unsigned char bInsufficientChargeMessageShownR : 1;
    unsigned char pad_0dff[3];            // 0xdff
    unsigned char bIdleChatter : 1;       // 0xe02
    unsigned char bSwitchingPerspectives : 1;
    unsigned char bOnElevator : 1;
    unsigned char bSayCommandResponse : 1;
    unsigned char bInLooksMenu : 1;
    unsigned char bPlayingTimeFrozen : 1;
    unsigned char bEverModded : 1;

protected:
    void DoShow1stPerson(bool abFirstPerson);
};

// Swaps the first-person model and the third-person model around and brings the effects
// that hang off both of them in line with the new perspective.
// src: PC_PDB_2019 0x140ebb0d0
void PlayerCharacter::DoShow1stPerson(bool abFirstPerson)
{
    NiAVObject* pFirstPerson3D = (*reinterpret_cast<PlayerCharacterVTable**>(this))->Get3D(this, true);
    NiAVObject* pThirdPerson3D = (*reinterpret_cast<PlayerCharacterVTable**>(this))->Get3D(this, false);

    if (pFirstPerson3D == nullptr || pThirdPerson3D == nullptr)
        return;

    if (abFirstPerson && Actor_ShouldBeRagdolled(this))
        return;

    bool bSwitching = bIs3rdPersonModelShown == abFirstPerson;
    bIs3rdPersonModelShown = !abFirstPerson;

    bool bFirstPersonCulled = (pFirstPerson3D->m_uFlags & 1) != 0;
    bool bThirdPersonCulled = (pThirdPerson3D->m_uFlags & 1) != 0;
    if (bThirdPersonCulled != bFirstPersonCulled)
    {
        if (!abFirstPerson)
        {
            if (!bThirdPersonCulled)
                return;
        }
        else if (!bFirstPersonCulled)
        {
            return;
        }
    }

    bSwitchingPerspectives = true;
    (*reinterpret_cast<NiAVObjectVTable**>(pThirdPerson3D))->SetAppCulled(pThirdPerson3D, abFirstPerson);
    (*reinterpret_cast<NiAVObjectVTable**>(pFirstPerson3D))->SetAppCulled(pFirstPerson3D, !abFirstPerson);

    NiMatrix3 rot;
    MakeZRotation(rot, (*reinterpret_cast<PlayerCharacterVTable**>(this))->GetHeading(this));

    CopyRotation(pFirstPerson3D->m_kLocal.m_Rotate, rot);
    pThirdPerson3D->m_kLocal.m_Translate = data.Location;
    CopyRotation(pThirdPerson3D->m_kLocal.m_Rotate, rot);

    NiAVObject* pFollowTo = abFirstPerson ? pThirdPerson3D : pFirstPerson3D;
    NiAVObject* pFollowFrom = abFirstPerson ? pFirstPerson3D : pThirdPerson3D;
    SwapPlayerFollowObjects(pFollowTo, pFollowFrom);

    // src: reasoned. The voice and both directional events belong to one switch.
    struct PerspectiveChange
    {
        BSSoundHandle voice;
        FirstThirdPersonSwitch::Event toFirst;
        FirstThirdPersonSwitch::Event toThird;
    } hplayerVoice;
    hplayerVoice.voice = *AIProcess_GetSoundHandle(pCurrentProcess, ACTOR_SOUND_HANDLE_VOICE);
    if (BSSoundHandle_IsValid(&hplayerVoice.voice))
        ActorSounds_ApplyVoiceEffects(this, &hplayerVoice.voice, abFirstPerson);

    ItemResult kResult;
    EquippedItemFunctor kItemFunctor;
    kItemFunctor.pbFirstPersonItem = &kResult.kFlag.bFound;
    AIProcess_ForEachEquippedItem_lambda_dce27d52(pCurrentProcess, 0x2b, &kItemFunctor);

    CachedValues* pCachedValues = pCurrentProcess->pCachedValues;
    if (pCachedValues != nullptr)
        pCachedValues->iFlags &= ~0x200u;

    for (unsigned int i = 0; i < 4; ++i)
    {
        if (pMagicCastersA[i] != nullptr)
            ActorMagicCaster_SwitchCastingNode(pMagicCastersA[i]);
    }

    NiAVObject* pCurrent3D = (*reinterpret_cast<PlayerCharacterVTable**>(this))->GetCurrent3D(this);
    NiNode* pAddonNode;
    if (abFirstPerson)
    {
        TESObjectREFR_RemoveMasterParticleAddonNodes((*reinterpret_cast<NiAVObjectVTable**>(pThirdPerson3D))->GetAsNode(pThirdPerson3D));
        pAddonNode = (*reinterpret_cast<NiAVObjectVTable**>(pFirstPerson3D))->GetAsNode(pFirstPerson3D);
    }
    else
    {
        TESObjectREFR_RemoveMasterParticleAddonNodes((*reinterpret_cast<NiAVObjectVTable**>(pFirstPerson3D))->GetAsNode(pFirstPerson3D));
        pAddonNode = (*reinterpret_cast<NiAVObjectVTable**>(pThirdPerson3D))->GetAsNode(pThirdPerson3D);
    }
    TESObjectREFR_AddMasterParticleAddonNodes(pAddonNode, false);

    PlayerCharacter_EnableTorchLight(this);
    Actor_InitLightingPropertyPtr(this, pCurrent3D);

    if (bSwitching)
    {
        if (abFirstPerson)
        {
            hplayerVoice.toFirst.eWas = FirstThirdPersonSwitch::kThirdPerson;
            hplayerVoice.toFirst.eIs = FirstThirdPersonSwitch::kFirstPerson;
            BSTEventSource_FirstThirdPersonSwitch_Event_Notify(FirstThirdPersonSwitch_QEventSource(), &hplayerVoice.toFirst);
        }
        else
        {
            hplayerVoice.toThird.eWas = FirstThirdPersonSwitch::kFirstPerson;
            hplayerVoice.toThird.eIs = FirstThirdPersonSwitch::kThirdPerson;
            BSTEventSource_FirstThirdPersonSwitch_Event_Notify(FirstThirdPersonSwitch_QEventSource(), &hplayerVoice.toThird);
        }

        bool bReloading = nGunState == 4;   // src: reasoned (nGunState 4 = reloading)
        (*reinterpret_cast<PlayerCharacterVTable**>(this))->UpdateActor3DPosition(this);
        PlayerCharacter_SwitchBehaviorGraph(this);
        AIProcess_ClearMuzzleFlashes(pCurrentProcess);
        if (bReloading)
            PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_RELOAD, 2);

        BehaviorRootArray subgraphArray;
        if (AIProcess_GetSubGraphRootData(pCurrentProcess, true, &subgraphArray, false) && subgraphArray.size == 2)
        {
            BGSBehaviorRootData* pRoot = static_cast<BGSBehaviorRootData*>(subgraphArray.QBuffer());
            unsigned int iFound = 0xFFFFFFFF;
            for (unsigned int i = 0; i < 2 && iFound == 0xFFFFFFFF; ++i, ++pRoot)
            {
                if (pRoot->bFirstPerson == abFirstPerson)
                    iFound = i;
            }

            unsigned int iSubgraph = 1;
            if (iFound < 1)
                iSubgraph = iFound;
            BGSBehaviorRootData* pRoots = static_cast<BGSBehaviorRootData*>(subgraphArray.QBuffer());
            AIProcess_SetupSubgraphData(pCurrentProcess, this, &pRoots[iSubgraph].identifier);
        }
    }

    if (spNiPipboyLight.m_pObject != nullptr)
    {
        if (abFirstPerson)
        {
            NiNode* pParent = spNiPipboyLight.m_pObject->m_pkParent;
            if (pParent != nullptr)
                (*reinterpret_cast<NiAVObjectVTable**>(pParent))->DetachChild(pParent, spNiPipboyLight.m_pObject);
        }
        else
        {
            TESObjectLIGH* pLightForm;
            NiPointer<NiNode> spAttachNode;
            GetAddonLightHelper(pThirdPerson3D, spAttachNode, &pLightForm);
            if (spAttachNode.m_pObject == nullptr)
                spAttachNode = static_cast<NiNode*>(TESObjectLIGH_GetLightAttachNode(pThirdPerson3D));
            if (spAttachNode.m_pObject != nullptr)
                AttachLightTo(spAttachNode.m_pObject, spNiPipboyLight.m_pObject, true);
        }
    }

    BSPrecomputedVisibility_EnableCameraBufferZone(!abFirstPerson && !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12));

    if (abFirstPerson)
        TESObjectREFR_UnregisterFromPrecomputedVisibility(this);
    else
        TESObjectREFR_RegisterWithPrecomputedVisibility(this);

    if (PowerArmor_QActorInPowerArmor(this))
    {
        if (abFirstPerson)
        {
            BSPrecomputedVisibility_EnableCameraZShift(true);
            PlayerCharacter_EnablePowerArmorInteriorSounds(this);
        }
        else
        {
            BSPrecomputedVisibility_EnableCameraZShift(false);
            PlayerCharacter_DisablePowerArmorInteriorSounds(this);
        }
    }

    bSwitchingPerspectives = false;
    if (bSwitching && !abFirstPerson)
        PipboyManager_PlayItemAnimOnClose(BSTSingletonSDMBase_pinstanceS_PipboyManager);
}
