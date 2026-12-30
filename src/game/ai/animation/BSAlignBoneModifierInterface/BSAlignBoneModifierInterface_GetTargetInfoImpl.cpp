#define NDEBUG
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "hkbContext.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTSingletonSDM.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include <xmmintrin.h>
#include <DirectXMath.h>
#include "TESForm.h"
#include "shared/TESObjectWEAP.h"
#include "NiExtraData.h"
#include "shared/BGSEquipIndex.h"
#include "types/BSIAlignBoneModifierSingleton.h"
#include "types/NiExtraDataContainer.h"
class NiAVObject;
class NiNode;
class TBO_InstanceData;
class AIProcess;
class BipedAnim;
template<class TPointerTarget, template<class> class TRefManager> class BSTSmartPointer;
template<class TPointerTarget> struct BSTSmartPointerIntrusiveRefCount;
extern BSFixedString WeaponForeGripTargetRootC;   // WeaponForeGripTargetRootC
extern BSFixedString WeaponGripTargetRootC;       // WeaponGripTargetRootC
class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& kRotation) const;
    float m_fW;   // 0x0
    float m_fX;   // 0x4
    float m_fY;   // 0x8
    float m_fZ;   // 0xc
};
namespace BSConnectPoint {
    class Parent
    {
    public:
        static void operator delete(void* pMemory)
        {
            MemoryManager::Instance().Deallocate(pMemory, false);
        }
        long refCount;   // 0x0
        unsigned int unk04;   // 0x4
        BSFixedString unknown008;   // 0x8
        BSFixedString InitializeDataComponent;   // 0x10
        NiQuaternion m_rotation;   // 0x18
        NiPoint3 m_translation;   // 0x28
        float m_scale;   // 0x34
    };
}
template<> class BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    __forceinline ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->refCount) == 0)
            delete pPtr;
    }
    BSTSmartPointer& operator=(BSTSmartPointer&& arRHS)
    {
        BSConnectPoint::Parent* pOld = pPtr;
        BSConnectPoint::Parent* pNew = arRHS.pPtr;
        if (pOld != pNew) {
            pPtr = pNew;
            arRHS.pPtr = pOld;
        }
        return *this;
    }
    BSConnectPoint::Parent* pPtr;   // 0x0
};
namespace BSConnectPoint {
    class Parents
    {
    public:
        BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const BSFixedString& arParentName, const char* apChildName) const;
        uint64_t unk00[5];   // 0x0
        unsigned int uiParentCount;   // 0x28
    };
}
class NiNode;
class NiTimeController;
class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual void* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
    uint64_t unk08;   // 0x8
    BSFixedString m_kName;   // 0x10
    NiTimeController* m_spControllers;   // 0x18
    NiExtraDataContainer* m_ppkExtra;   // 0x20
};
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
};
template<class T> class NiTObjectArrayStandIn
{
public:
    virtual ~NiTObjectArrayStandIn();
    T* m_pBase;   // 0x8
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;   // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;   // 0x16
};
class NiNode : public NiAVObject
{
public:
    uint64_t unkB0;   // 0xb0
    uint64_t unkB8;   // 0xb8
    NiTransform m_kPreviousWorld;   // 0xc0
    uint64_t m_spCollisionObject_m_pObject;   // 0x100
    uint64_t m_uFlags_Flags;   // 0x108
    uint64_t uiUserData;   // 0x110
    uint64_t unk118;   // 0x118
    NiTObjectArrayStandIn<NiAVObject*> m_kChildren;   // 0x120
};
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abNoFade);
};
extern BSFixedString ConnectPointParentsExtraNameC;   // 0x146542bc0
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long refCount8;   // 0x8
    unsigned int unk0c;   // 0xc
};
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* pForm, TBO_InstanceData* pInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->refCount8) == 0)
            delete pData;
    }
    TESForm* pForm;   // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};
template<class TBoundObject> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* pForm = 0, TBO_InstanceData* pInstanceData = 0) : BGSObjectInstance(pForm, pInstanceData) {}
};
class Actor
{
public:
    virtual ~Actor();
    virtual void* unknownVirtual008(void*);
    virtual void* InitializeDataComponent(void*);
    virtual void* ClearDataComponent(void*);
    virtual void* InitComponent(void*);
    virtual void* unknown028(void*);
    virtual void* unknown030(void*);
    virtual void* InitializeData(void*);
    virtual void* ClearData(void*);
    virtual void* Load(void*);
    virtual void* LoadPartial(void*);
    virtual void* LoadEdit(void*);
    virtual void* CreateDuplicateForm(void*);
    virtual void* AddChange(void*);
    virtual void* RemoveChange(void*);
    virtual void* FindInFileFast(void*);
    virtual void* CheckSaveGame(void*);
    virtual void* SaveGame(void*);
    virtual void* LoadGame(void*);
    virtual void* InitLoadGame(void*);
    virtual void* FinishLoadGame(void*);
    virtual void* Revert(void*);
    virtual void* InitItemImpl(void*);
    virtual void* GetRevertFile(void*);
    virtual void* GetDescriptionOwnerFile(void*);
    virtual void* GetSavedFormType(void*);
    virtual void* GetFormDetailedString(void*);
    virtual void* GetKnown(void*);
    virtual void* GetRandomAnim(void*);
    virtual void* GetPlayable(void*);
    virtual void* IsHeadingMarker(void*);
    virtual void* IsHeadtrackMarker(void*);
    virtual void* GetDangerous(void*);
    virtual void* QHasCurrents(void*);
    virtual void* GetObstacle(void*);
    virtual void* QIsLODLandObject(void*);
    virtual void* GetOnLocalMap(void*);
    virtual void* GetMustUpdate(void*);
    virtual void* SetOnLocalMap(void*);
    virtual void* GetIgnoredBySandbox(void*);
    virtual void* SetDelete(void*);
    virtual void* SetAltered(void*);
    virtual void* SaveObjectBound(void*);
    virtual void* LoadObjectBound(void*);
    virtual void* SavePreviewTransform(void*);
    virtual void* LoadPreviewTransform(void*);
    virtual void* IsBoundObject(void*);
    virtual void* IsObject(void*);
    virtual void* IsMagicItem(void*);
    virtual void* IsWater(void*);
    virtual void* unknown190(void*);
    virtual void* unknown198(void*);
    virtual void* GetRefCount(void*);
    virtual void* GetTextForParsedSubTag(void*);
    virtual void* Copy(void*);
    virtual void* BelongsInGroup(void*);
    virtual void* CreateGroupData(void*);
    virtual void* GetFormEditorIDLength(void*);
    virtual void* GetFormEditorID(void*);
    virtual void* SetFormEditorID(void*);
    virtual void* IsParentForm(void*);
    virtual void* IsParentFormTree(void*);
    virtual void* IsFormTypeChild(void*);
    virtual void* LoopingActivate(void*);
    virtual void* Activate(void*);
    virtual void* SetFormID(void*);
    virtual void* GetObjectTypeName(void*);
    virtual void* QAvailableInGame(void*);
    virtual void* GetObjectTemplate(void*);
    virtual void* GetPreviewTransform(void*);
    virtual void* GetSoundTagComponent(void*);
    virtual void* GetFilledSlots(void*);
    virtual void* GetFilledSlotsImpl(void*);
    virtual void* GetDesirability(void*);
    virtual void* Predestroy(void*);
    virtual void* PreModelLoaderQueueing(void*);
    virtual void* unknown260(void*);
    virtual void* unknown268(void*);
    virtual void* IsTalking(void*);
    virtual void* ForceEditorLocation(void*);
    virtual void* Update3DPosition(void*);
    virtual void* UpdateSoundCallBack(void*);
    virtual void* SetDialoguewithPlayer(void*);
    virtual void* AddDynamicIdleCRC(void*);
    virtual void* GetPreviousDynamicIdleCRCS(void*);
    virtual void* GetFullLODRef(void*);
    virtual void* SetFullLODRef(void*);
    virtual void* GetSequencer(void*);
    virtual void* QCanUpdateSync(void*);
    virtual void* GetAllowPromoteToPersistent(void*);
    virtual void* DoesFloat(void*);
    virtual void* CheckForCurrentAliasPackage(void*);
    virtual void* GetCurrentScene(void*);
    virtual void* SetCurrentScene(void*);
    virtual void* UpdateInDialogue(void*);
    virtual void* GetExclusiveBranch(void*);
    virtual void* SetExclusiveBranch(void*);
    virtual void* StopCurrentDialogue(void*);
    virtual void* FadeCurrentDialogue(void*);
    virtual void* PauseCurrentDialogue(void*);
    virtual void* ResumeCurrentDialogue(void*);
    virtual void* SetActorCause(void*);
    virtual void* GetActorCause(void*);
    virtual void* GetActorWidthOrRefDiameter(void*);
    virtual void* GetActorHeightOrRefBound(void*);
    virtual void* GetStartingAngle(void*);
    virtual void* GetStartingLocation(void*);
    virtual void* SetStartingPosition(void*);
    virtual void* UpdateRefLight(void*);
    virtual void* RemoveItem(void*);
    virtual void* AddWornOutfitImpl(void*);
    virtual void* AddWornItem(void*);
    virtual void* unknown380(void*);
    virtual void* unknown388(void*);
    virtual void* SetEquipStateLocked(void*);
    virtual void* SendContainerChangedEvent(void*);
    virtual void* UnequipArmorFromSlot(void*);
    virtual void* RemoveAllObjectsWorn(void*);
    virtual void* PostRemoveWornObject(void*);
    virtual void* Set3DUpdateFlag(void*);
    virtual void* ClearAll3DUpdateFlags(void*);
    virtual void* AdjustItemWeight(void*);
    virtual void* AddObjecttoContainer(void*);
    virtual void* GetLookingAtLocation(void*);
    virtual void* GetMagicCaster(void*);
    virtual void* GetMagicTarget(void*);
    virtual void* IsChild(void*);
    virtual void* GetTemplateActorBase(void*);
    virtual void* SetTemplateActorBase(void*);
    virtual void* GetFaceNodeSkinned(void*);
    virtual void* GetFaceNode(void*);
    virtual void* ClampToGround(void*);
    virtual void* DetachHavok(void*);
    virtual void* InitHavok(void*);
    virtual void* Load3D(void*);
    virtual void* Release3DRelatedData(void*);
    virtual void* Set3D(void*);
    virtual void* ShouldBackgroundClone(void*);
    virtual void* IsReadyForAttach(void*);
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool bHighDetail) const;
    virtual void* GetFullyLoaded3D(void*);
    virtual void* Is3rdPersonVisible(void*);
    virtual void* PopulateGraphProjectsToLoad(void*);
    virtual void* GetTESModel(void*);
    virtual void* GetVisualsRace(void*);
    virtual void* GetPhysicsTransform(void*);
    virtual void* GetBoundMin(void*);
    virtual void* GetBoundMax(void*);
    virtual void* GetBehaviorRootNameOverrides(void*);
    virtual void* GetBehaviorRootNameReplacement(void*);
    virtual void* GetBehaviorRootData(void*);
    virtual void* OnHeadInitialized(void*);
    virtual void* InitNonNPCAnimation(void*);
    virtual void* CheckAndFixSkinAndBoneOrder(void*);
    virtual void* ModifyAnimationUpdateData(void*);
    virtual void* ShouldSaveAnimationOnUnloading(void*);
    virtual void* ShouldSaveAnimationOnSaving(void*);
    virtual void* ShouldPerformRevert(void*);
    virtual void* UpdateAnimation(void*);
    virtual void* CollectPickNodes(void*);
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool bHighDetail) const;
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& instance = 0) const;
    unsigned char unknown008[0x12];
    unsigned char cFormType;   // 0x1a
    unsigned char unknown01b[0x2e5];
    // Q14: Read the process through its inline accessor.
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
    AIProcess* pCurrentProcess;   // 0x300
};
class AIProcess
{
public:
    NiNode* GetWeaponBone(const Actor& actor, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& spBiped, BGSEquipIndex equipIndex);
};
class BehaviorGraphData
{
public:
    unsigned char unknown000[0x380];
    Actor* unknown380;   // 0x380
};
class hkbBehaviorGraph
{
public:
    unsigned char unknown000[0x30];
    BehaviorGraphData* m_userData;   // 0x30
};
class hkbCharacter
{
public:
    unsigned char unknown000[0x80];
    hkbBehaviorGraph* m_behaviorGraph_m_pntr;   // 0x80
};
namespace {
// Q14: same-unit helper (`anonymous namespace'::GetWeaponGripConnectParent) defined ahead of the caller, as in the original file
void GetWeaponGripConnectParent(NiAVObject* apWeaponBone, const BSFixedString& arRootName, const char* apTargetBoneNameC, NiAVObject*& arpGripObject, BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspConnectParent)
{
    NiAVObject* proot = BSUtilities::GetObjectByName(apWeaponBone, arRootName, true, true);
    NiNode* prootNode = proot ? proot->IsNode() : 0;
    arpGripObject = (prootNode && prootNode->m_kChildren.m_usESize) ? prootNode->m_kChildren.m_pBase[0] : 0;
    if (arpGripObject) {
        const BSConnectPoint::Parents* pparents = reinterpret_cast<const BSConnectPoint::Parents*>(arpGripObject->GetExtraData(ConnectPointParentsExtraNameC));
        if (pparents && pparents->uiParentCount) {
            arspConnectParent = pparents->FindMatch(BSFixedString(apTargetBoneNameC), 0);
        }
    }
}
void MirrorTransform(const hkQsTransformf& rIn, hkQsTransformf& rOut);
}
NiTransform& HK2NINS(NiTransform& rOut, const hkQsTransformf& rIn);
hkQsTransformf& NI2HKNS(hkQsTransformf& rOut, const NiTransform& rIn);
class BSAlignBoneModifier
{
public:
    enum CONTEXT
    {
        CONTEXT_1 = 1
    };
};
#include <stddef.h>
static_assert(offsetof(BSConnectPoint::Parent, refCount) == 0, "BSConnectPoint::Parent refCount");
static_assert(offsetof(BSConnectPoint::Parent, unknown008) == 8, "BSConnectPoint::Parent unknown008");
static_assert(offsetof(BSConnectPoint::Parent, InitializeDataComponent) == 16, "BSConnectPoint::Parent unknown010");
static_assert(offsetof(BSConnectPoint::Parent, m_rotation) == 24, "BSConnectPoint::Parent m_rotation");
static_assert(offsetof(BSConnectPoint::Parent, m_translation) == 40, "BSConnectPoint::Parent m_translation");
static_assert(offsetof(BSConnectPoint::Parent, m_scale) == 52, "BSConnectPoint::Parent m_scale");
static_assert(sizeof(BSConnectPoint::Parent) == 56, "BSConnectPoint::Parent size");
static_assert(offsetof(NiAVObject, m_pkParent) == 40, "NiAVObject m_pkParent");
static_assert(offsetof(NiAVObject, m_kLocal) == 48, "NiAVObject m_kLocal");
static_assert(offsetof(NiAVObject, m_kWorld) == 112, "NiAVObject m_kWorld");
static_assert(offsetof(NiTransform, m_Rotate) == 0, "NiTransform m_Rotate");
static_assert(offsetof(NiTransform, m_Translate) == 48, "NiTransform m_Translate");
static_assert(offsetof(NiTransform, m_fScale) == 60, "NiTransform m_fScale");
static_assert(sizeof(NiTransform) == 64, "NiTransform size");
static_assert(offsetof(Actor, cFormType) == 26, "Actor cFormType");
static_assert(offsetof(Actor, pCurrentProcess) == 768, "Actor pCurrentProcess");
static_assert(offsetof(BehaviorGraphData, unknown380) == 896, "BehaviorGraphData unknown380");
static_assert(offsetof(hkbBehaviorGraph, m_userData) == 48, "hkbBehaviorGraph unknown030");
static_assert(offsetof(hkbCharacter, m_behaviorGraph_m_pntr) == 128, "hkbCharacter unknown080");
static_assert(sizeof(hkQsTransformf) == 48, "hkQsTransformf size");

// The three rotation rows are followed by a packed XYZ translation and scale.
inline __m128 LoadRotationRow(const NiMatrix3& m, unsigned int i) { return _mm_load_ps(m.m_pEntry[i].m_pt); }
inline void StoreRotationRow(NiMatrix3& m, unsigned int i, const __m128& v) { _mm_store_ps(m.m_pEntry[i].m_pt, v); }
inline __m128 LoadTranslationScale(const NiTransform& t) { return _mm_load_ps(&t.m_Translate.x); }
inline void StoreTranslationScale(NiTransform& t, const __m128& v) { _mm_store_ps(&t.m_Translate.x, v); }

// Q14: the engine's inline transform inverse (transpose, reciprocal scale, rotated negated translation)
static inline void Invert(const NiTransform& arSource, NiTransform& arDest)
{
    using namespace DirectX;
    __m128 r0 = LoadRotationRow(arSource.m_Rotate, 0);
    __m128 r1 = LoadRotationRow(arSource.m_Rotate, 1);
    __m128 r2 = LoadRotationRow(arSource.m_Rotate, 2);
    __m128 r3 = g_XMIdentityR3;
    __m128 kT0 = _mm_shuffle_ps(r0, r1, 0x44);
    __m128 kT2 = _mm_shuffle_ps(r0, r1, 0xEE);
    __m128 kT1 = _mm_shuffle_ps(r2, r3, 0x44);
    __m128 kTS = LoadTranslationScale(arSource);
    __m128 kT3 = _mm_shuffle_ps(r2, r3, 0xEE);
    r0 = _mm_shuffle_ps(kT0, kT1, 0x88);
    r1 = _mm_shuffle_ps(kT0, kT1, 0xDD);
    r2 = _mm_shuffle_ps(kT2, kT3, 0x88);
    __m128 kInvScale = XMVectorReciprocal(XMVectorSplatW(kTS));
    __m128 kNeg = XMVectorNegate(kTS);
    __m128 kT = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(kNeg), r0), _mm_mul_ps(XMVectorSplatY(kNeg), r1)), _mm_mul_ps(XMVectorSplatZ(kNeg), r2));
    kT = _mm_mul_ps(kT, kInvScale);
    // Replace the fourth lane with the reciprocal scale.
    kT = _mm_shuffle_ps(kT, kT, 0x27);
    kT = _mm_move_ss(kT, kInvScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27);
    StoreRotationRow(arDest.m_Rotate, 0, r0);
    StoreRotationRow(arDest.m_Rotate, 1, r1);
    StoreRotationRow(arDest.m_Rotate, 2, r2);
    StoreTranslationScale(arDest, kT);
}

class BSAlignBoneModifierInterface : public BSIAlignBoneModifierSingleton, public BSTSingletonSDM<BSAlignBoneModifierInterface, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSAlignBoneModifierInterface();
private:
    virtual void GetTargetInfoImpl(const hkbContext& arContext, BSAlignBoneModifier::CONTEXT aModifierContext, const char* apTargetBoneNameC, hkBool abMirrored, const hkQsTransformf& arWeapParentMSC, hkQsTransformf& arWeapMS, const hkQsTransformf& arWeapMirrorMSC, hkBool& arHasTarget, hkQsTransformf& arTargetMS);
};
static __forceinline void SetMulEqAligned(hkQsTransformf& a, const hkQsTransformf& b)
{
    // Q14: Rotate the offset by the current orientation before accumulating the translation.
    const hkQuaternionf& quat = a.m_rotation;
    const hkVector4f& direction = b.m_translation;
    hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
    hkSimdFloat32 q2minus1 = qreal * qreal - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f rotated;
    rotated.setMul(direction, q2minus1);
    hkSimdFloat32 imagDotDir = direction.dot<3>(quat.getImag());
    rotated.addMul(quat.getImag(), imagDotDir);
    hkVector4f imagCrossDir;
    imagCrossDir.setCross(quat.getImag(), direction);
    rotated.addMul(imagCrossDir, qreal);
    rotated.add(rotated);
    a.m_translation.add(rotated);
    a.m_rotation.mul(b.m_rotation);
    a.m_scale.mul(b.m_scale);
}
// src: PC_PDB_2019 0x1408333b0
void BSAlignBoneModifierInterface::GetTargetInfoImpl(const hkbContext& arContext, BSAlignBoneModifier::CONTEXT aModifierContext, const char* apTargetBoneNameC, hkBool abMirrored, const hkQsTransformf& arWeapParentMSC, hkQsTransformf& arWeapMS, const hkQsTransformf& arWeapMirrorMSC, hkBool& arHasTarget, hkQsTransformf& arTargetMS)
{
    arHasTarget = false;
    hkbBehaviorGraph* pBehavior = arContext.m_rootBehavior;
    if (!pBehavior)
        pBehavior = arContext.m_character->m_behaviorGraph_m_pntr;
    if (!pBehavior)
        return;
    BehaviorGraphData* pData = pBehavior->m_userData;
    if (!pData)
        return;
    Actor* pActor = pData->unknown380;
    if (!pActor || pActor->cFormType != 0x41)
        return;
    // Q14: Switch on the context. Only the weapon-grip context supplies a connect point.
    switch (aModifierContext) {
    case BSAlignBoneModifier::CONTEXT_1:
        break;
    default:
        return;
    }
    if (!apTargetBoneNameC)
        return;
    NiNode* pWeaponBone = (pActor->Get3D(false) && pActor->GetCurrentProcess())
        ? pActor->GetCurrentProcess()->GetWeaponBone(*pActor, pActor->GetBiped(false), pActor->GetWeaponEquipIndex())
        : 0;
    if (!pWeaponBone)
        return;
    NiAVObject* pgripObject = 0;
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spconnectParentC;
    GetWeaponGripConnectParent(pWeaponBone, WeaponForeGripTargetRootC, apTargetBoneNameC, pgripObject, spconnectParentC);
    if (!spconnectParentC.pPtr)
        GetWeaponGripConnectParent(pWeaponBone, WeaponGripTargetRootC, apTargetBoneNameC, pgripObject, spconnectParentC);
    if (spconnectParentC.pPtr) {
        NiTransform weaponWSInv;
        NiTransform poseWeapMS;
        poseWeapMS.m_fScale = 1.0f;
        HK2NINS(poseWeapMS, arWeapMS);
        NiTransform connectLS;
        connectLS.m_fScale = 1.0f;
        spconnectParentC.pPtr->m_rotation.ToRotation(connectLS.m_Rotate);
        // Q14: The connect point is independent of the local transforms.
        const BSConnectPoint::Parent* __restrict parent = spconnectParentC.pPtr;
        connectLS.m_Translate = parent->m_translation;
        connectLS.m_fScale = parent->m_scale;
        weaponWSInv.m_fScale = 1.0f;
        Invert(pWeaponBone->m_kWorld, weaponWSInv);
        NiTransform gripObjectWeapSpace = weaponWSInv * pgripObject->m_kWorld;
        if (abMirrored) {
            NiTransform connectMirrorLS;
            connectMirrorLS.m_fScale = 1.0f;
            _mm_store_ps(connectMirrorLS.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(connectLS.m_Rotate.m_pEntry[0].m_pt));
            _mm_store_ps(connectMirrorLS.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(connectLS.m_Rotate.m_pEntry[1].m_pt));
            _mm_store_ps(connectMirrorLS.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(connectLS.m_Rotate.m_pEntry[2].m_pt));
            _mm_store_ps(&connectMirrorLS.m_Translate.x, _mm_load_ps(&connectLS.m_Translate.x));
            connectMirrorLS.m_Translate.x = -connectLS.m_Translate.x;
            NiTransform mirroredLocal = gripObjectWeapSpace * connectMirrorLS;
            NiTransform connectMS = poseWeapMS * mirroredLocal;
            hkVector4f connectPosMS;
            connectPosMS(0) = connectMS.m_Translate.x;
            connectPosMS(1) = connectMS.m_Translate.y;
            connectPosMS(2) = connectMS.m_Translate.z;
            connectPosMS(3) = 0.0f;
            hkQsTransformf mirroredOffset;
            mirroredOffset.setIdentity();
            mirroredOffset.m_translation.setSub(arWeapParentMSC.m_translation, connectPosMS);
            SetMulEqAligned(arWeapMS, mirroredOffset);
        }
        NiTransform connectWeapSpace = gripObjectWeapSpace * connectLS;
        NiTransform connectMS;
        connectMS.m_fScale = 1.0f;
        if (abMirrored) {
            hkQsTransformf hkconnectWeapSpace;
            NI2HKNS(hkconnectWeapSpace, connectWeapSpace);
            hkQsTransformf connectWeapSpaceMirror;
            MirrorTransform(hkconnectWeapSpace, connectWeapSpaceMirror);
            // Q14: Compute the projection and cross product before accumulating the rotated translation.
            const hkQuaternionf& quat = arWeapMirrorMSC.m_rotation;
            const hkVector4f& direction = connectWeapSpaceMirror.m_translation;
            hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
            hkSimdFloat32 factor = qreal * qreal - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkSimdFloat32 projection = direction.dot<3>(quat.getImag());
            hkVector4f perpendicular;
            perpendicular.setCross(quat.getImag(), direction);
            hkVector4f rotated;
            rotated.setMul(direction, factor);
            rotated.addMul(quat.getImag(), projection);
            rotated.addMul(perpendicular, qreal);
            rotated.setAdd(rotated, rotated);
            arTargetMS.m_translation.setAdd(arWeapMirrorMSC.m_translation, rotated);
            arTargetMS.m_rotation.setMul(arWeapMirrorMSC.m_rotation, connectWeapSpaceMirror.m_rotation);
            arTargetMS.m_scale.setMul(arWeapMirrorMSC.m_scale, connectWeapSpaceMirror.m_scale);
        } else {
            connectMS = poseWeapMS * connectWeapSpace;
            NI2HKNS(arTargetMS, connectMS);
        }
        arHasTarget = true;
    }
}
