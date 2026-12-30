// Functions of game/ai/combat/GrenadeProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include <stddef.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <new>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/Point3.h"
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"
#include "shared/CFilter.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpEvent.h"
#include "types/hknpBinaryBodyEvent.h"
#include "types/BGSDecalGroup.h"

// @f4 0x140fb86c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GrenadeProjectile_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool GrenadeProjectile_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_GrenadeProjectile_lambda_3917b636_operator_call

// @f4 0x140fb8710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GrenadeProjectile_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GrenadeProjectile_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_GrenadeProjectile_lambda_4b841932_operator_call

// @f4 0x140fb8cb0  game/ai/combat/GrenadeProjectile.cpp:175
namespace ns_GrenadeProjectile_dtor {
struct GrenadeProjectile;

struct GrenadeProjectile
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	char pad28[0x8];
	void** pVtable30;
	void** pVtable38;
	void** pVtable40;
	void** pVtable48;
	void** pVtable50;
	void** pVtable58;
	char pad60[0x210];
	unsigned __int64 u270;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* GrenadeProjectile_vftable_TESForm[];
extern void* GrenadeProjectile_vftable_BSHandleRefObject[];
extern void* GrenadeProjectile_vftable_BSActiveGraphIfInactiveEvent[];
extern void* GrenadeProjectile_vftable_BSAnimationGraphEvent[];
extern void* GrenadeProjectile_vftable_BGSInventoryListEvent[];
extern void* GrenadeProjectile_vftable_IAnimationGraphManagerHolder[];
extern void* GrenadeProjectile_vftable_IKeywordFormBase[];
extern void* GrenadeProjectile_vftable_ActorValueOwner[];
void BGSDecalGroup_RemoveAllDecals(unsigned __int64);
void BGSDecalGroup_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void Projectile_dtor(GrenadeProjectile*);

void GrenadeProjectile_dtor(GrenadeProjectile* apThis)
{
	apThis->pVtable = GrenadeProjectile_vftable_TESForm;
	apThis->pVtable20 = GrenadeProjectile_vftable_BSHandleRefObject;
	apThis->pVtable30 = GrenadeProjectile_vftable_BSActiveGraphIfInactiveEvent;
	apThis->pVtable38 = GrenadeProjectile_vftable_BSAnimationGraphEvent;
	apThis->pVtable40 = GrenadeProjectile_vftable_BGSInventoryListEvent;
	apThis->pVtable48 = GrenadeProjectile_vftable_IAnimationGraphManagerHolder;
	apThis->pVtable50 = GrenadeProjectile_vftable_IKeywordFormBase;
	apThis->pVtable58 = GrenadeProjectile_vftable_ActorValueOwner;
	unsigned __int64 u2702 = apThis->u270;
	if (u2702)
	{
	BGSDecalGroup_RemoveAllDecals(u2702);
	}
	unsigned __int64 u2703 = apThis->u270;
	if (u2703)
	{
	BGSDecalGroup_dtor(u2703);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u2703, false);
	}
	Projectile_dtor(apThis);
}
}   // namespace ns_GrenadeProjectile_dtor

// @f4 0x140fb8fd0  game/ai/combat/GrenadeProjectile.cpp:182
namespace ns_GrenadeProjectile_IsGrenadeProjectile {
class GrenadeProjectile;

bool GrenadeProjectile_IsGrenadeProjectile(const GrenadeProjectile*)
{
    return true;
}
}   // namespace ns_GrenadeProjectile_IsGrenadeProjectile

// @f4 0x140fb8fe0  game/ai/combat/GrenadeProjectile.cpp:353
// src: RTTI -- GrenadeProjectile, virtual function slot 205.
// Broadcasts the projectile's "third person" state flag to the global event source.
extern "C" {
extern void* TaskQueueInterface_pInstance;   // event source global (loaded by value)
void TaskQueueInterface_QueueSetLightState(void* source, void* target, bool flag);
}

struct GrenadeStateFlags {
    unsigned __int64 low : 9;
    unsigned __int64 inThirdPerson : 1;   // +0x260, bit 9
    unsigned __int64 rest : 54;
};

void GrenadeProjectile_Process3D(void* self)
{
    GrenadeStateFlags* flags = (GrenadeStateFlags*)((char*)self + 0x260);
    bool flag = ~flags->inThirdPerson & 1;
    TaskQueueInterface_QueueSetLightState(TaskQueueInterface_pInstance, self, flag);
}

// @f4 0x140fb9270  game/ai/combat/GrenadeProjectile.cpp:287
namespace ns_GrenadeProjectile_OnKill {
// The grenade is killed: its decal group (when it has one) goes through BGSDecalGroup_RemoveAllDecals, then its 3D is cleared with the
// 3D tasks queued.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.


// src: RTTI (BGSDecalGroup)
class BGSDecalGroup
{
public:
    void BGSDecalGroup_RemoveAllDecals();
};

// src: RTTI (TESObjectREFR); slots 01-87 named by their offset, Set3D (88) after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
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
    virtual void unknown190();
    virtual void unknown198();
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
    virtual void unknown260();
    virtual void unknown268();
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
    virtual void unknown380();
    virtual void unknown388();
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
    virtual void Set3D(NiAVObject* object, bool queue3DTasks);
};

// src: RTTI (Projectile; TESObjectREFR first)
class Projectile : public TESObjectREFR
{
public:
    unsigned char GetFormComponentType[0x268];
};

// src: RTTI (GrenadeProjectile; Projectile first), decalGroup after CommonLibF4 Projectiles.h
class GrenadeProjectile : public Projectile
{
public:
    void OnKill();   // src: CommonLibF4 Projectiles.h (Projectile slot CC; vtable from the f4decomp symbol map)

    BGSDecalGroup* decalGroup;   // 270
};

void GrenadeProjectile::OnKill()
{
    if (decalGroup)
        decalGroup->BGSDecalGroup_RemoveAllDecals();
    Set3D(NULL, true);
}
}   // namespace ns_GrenadeProjectile_OnKill

// @f4 0x140fb92b0  game/ai/combat/GrenadeProjectile.cpp:414
#pragma push_macro("VSLOT")
namespace ns_GrenadeProjectile_ReportCollision_hknpContactImpulseEvent {


typedef hkUint32 hknpShapeKey;

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); }
    NiPoint3A& operator=(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); return *this; }
    NiPoint3A operator-() const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&x)));
        return kResult;
    }
};

struct hknpStreamContactJacobian;

struct hknpStreamContactSolverTypes
{
    struct JacModHdr;
    struct JacModMfoldData
    {
        hknpShapeKey m_shapeKeyA;   // 00
        hknpShapeKey m_shapeKeyB;   // 04
    };
    struct MfoldData
    {
        hkUint8 m_pad00[0x10];
        hknpShapeKey m_shapeKeyA;   // 10
        hknpShapeKey m_shapeKeyB;   // 14
        hkUint8 m_pad18[0x30 - 0x18];
    };
};

struct hknpStreamContactJacobian
{
    hknpStreamContactSolverTypes::MfoldData m_manifolds[1];
};

class hknpStreamContactJacobianUtil
{
public:
    static hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jac);
    static hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(const hknpStreamContactSolverTypes::JacModHdr* hdr);
};



struct hknpContactSolverEvent : public hknpBinaryBodyEvent
{
    __forceinline hknpShapeKey getShapeKeyA() const
    {
        if (m_isSingleManifold == 1)
            return m_contactJacobian->m_manifolds[m_manifoldIndex].m_shapeKeyA;
        return hknpStreamContactJacobianUtil::getJacModMfoldData(hknpStreamContactJacobianUtil::getJacModHdr(m_contactJacobian))->m_shapeKeyA;
    }
    __forceinline hknpShapeKey getShapeKeyB() const
    {
        if (m_isSingleManifold == 1)
            return m_contactJacobian->m_manifolds[m_manifoldIndex].m_shapeKeyB;
        return hknpStreamContactJacobianUtil::getJacModMfoldData(hknpStreamContactJacobianUtil::getJacModHdr(m_contactJacobian))->m_shapeKeyB;
    }

    const hknpStreamContactJacobian* m_contactJacobian;   // 10
    hkUint8 m_manifoldIndex;                              // 18
    hkUint8 m_isSingleManifold;                           // 19
};

struct hknpContactImpulseEvent : public hknpContactSolverEvent
{
    enum Status
    {
        STATUS_NONE = 0,
        STATUS_STARTED = 1
    };
    hkEnum<Status, hkUint8> m_status;   // 20
    float m_frictionFactor;             // 24
    hkUint8 m_pad28[0x30 - 0x28];
    float m_contactImpulses[4];         // 30
};

class hknpBody
{
public:
    hkUint8 m_pad00[0x44];
    hkUint32 m_44;                           // 44
    hkUint8 m_pad48[0x90 - 0x48];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    hkUint8 m_pad000[0x20];
    hkArray<hknpBody> m_bodies;                               // 020
    hkUint8 m_pad030[0x690 - 0x30];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;        // 690
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld : public hknpWorld
{
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class TESObjectREFR;

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
};

#define VSLOT(n) virtual void VirtualSlot##n();

class TESObjectREFR
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189)
    VSLOT(190) VSLOT(191) VSLOT(192) VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199)
    VSLOT(200) VSLOT(201) VSLOT(202) VSLOT(203) VSLOT(204) VSLOT(205) VSLOT(206) VSLOT(207) VSLOT(208) VSLOT(209)
    VSLOT(210) VSLOT(211) VSLOT(212) VSLOT(213) VSLOT(214) VSLOT(215) VSLOT(216) VSLOT(217) VSLOT(218) VSLOT(219)
    VSLOT(220) VSLOT(221) VSLOT(222) VSLOT(223) VSLOT(224) VSLOT(225) VSLOT(226) VSLOT(227)

    hkUint8 pad008[0xb8 - 0x8];
    TESObjectCELL* pParentCell;     // B8
    hkUint8 pad0c0[0x110 - 0xc0];
};

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    struct __declspec(align(16)) ImpactCreation
    {
        NiPoint3A kLocation;            // 00
        NiPoint3A kNormal;              // 10
        TESObjectREFR* pCollidee;       // 20
        hkUint32 uiBodyData;            // 28
        hknpBodyId kBodyId;             // 2C
        hknpShapeKey uiShapeKey;        // 30
        bool bUnk34;                // 34
        bool bUnk35;                // 35
        bool bUnk36;                // 36

        ImpactCreation(const NiPoint3A& arLocation, const NiPoint3A& arNormal, TESObjectREFR* apCollidee, hkUint32 auiBodyData, const hknpBodyId& aBodyId, hknpShapeKey auiShapeKey)
            : kLocation(arLocation), kNormal(arNormal), pCollidee(apCollidee), uiBodyData(auiBodyData), kBodyId(aBodyId), uiShapeKey(auiShapeKey), bUnk34(false), bUnk35(false), bUnk36(false)
        {
        }
    };

    virtual void AddImpact(const ImpactCreation& arData);   // +0x720

    BSTArray<ImpactData*> kImpacts;     // 110
    hkUint8 pad128[0x270 - 0x128];
};

class GrenadeProjectile : public Projectile
{
public:
    void ReportCollision(const hknpContactImpulseEvent& arEvent, const NiPoint3A& arContactPoint, const NiPoint3A& arContactNormal);

    BGSDecalGroup* pDecalGroup;              // 270
    bool bCollisionGroupReset;      // 278
};

// src: PC_PDB_2019 0x140fb92b0
void GrenadeProjectile::ReportCollision(const hknpContactImpulseEvent& arEvent, const NiPoint3A& arContactPoint, const NiPoint3A& arContactNormal)
{
    bhkWorld* pWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
    if (kImpacts.size == 0 && pWorld && arEvent.m_status == hknpContactImpulseEvent::STATUS_STARTED)
    {
        unsigned int uiIndex = 1;
        TESObjectREFR* pRef = TESHavokUtilities::FindBodyIdRef(*pWorld->pWorld, arEvent.m_bodyIds[1]);
        if (pRef == this)
        {
            uiIndex = 0;
            pRef = TESHavokUtilities::FindBodyIdRef(*pWorld->pWorld, arEvent.m_bodyIds[0]);
        }
        const hknpBody& kBody = pWorld->pWorld->getBody(arEvent.m_bodyIds[uiIndex]);
        hknpShapeKey uiShapeKey = uiIndex == 1 ? arEvent.getShapeKeyB() : arEvent.getShapeKeyA();
        ImpactCreation impactCData(arContactPoint, uiIndex == 1 ? arContactNormal : -arContactNormal, pRef, kBody.m_44, arEvent.m_bodyIds[uiIndex], uiShapeKey);
        AddImpact(impactCData);
    }
}
}   // namespace ns_GrenadeProjectile_ReportCollision_hknpContactImpulseEvent
#pragma pop_macro("VSLOT")

// @f4 0x140fb94a0  game/ai/combat/GrenadeProjectile.cpp:439
namespace ns_GrenadeProjectile_ReportCollision_Actor {

// 16-byte aligned point.
class NiPoint3A {
public:
    NiPoint3A(const NiPoint3A& other) : quad(other.quad) {}

    __m128 quad;
};

class bhkCharacterController {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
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
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo();
    virtual void GetKeepDistanceImpl();
    virtual void InitPhysicsSystemImpl();
    virtual void GetPositionImpl();
    virtual void SetPositionImpl();
    virtual void GetPredictedPositionImpl();
    virtual void ClearPreviousStepCachedDataImpl();
    virtual void GetTransformImpl();
    virtual void SetTransformImpl();
    virtual void GetLinearVelocityImpl();
    virtual void SetLinearVelocityImpl();
    virtual void CheckPenetrationImpl();
    virtual void IntegrateStepImpl();
    virtual void FinishMoveImpl();
    virtual void CheckSupportImpl();
    virtual void SetWorldImpl();
    virtual void GetWorldImpl();
    virtual CFilter GetCollisionFilter() const;   // 0x208
};

class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const;
    CFilter GetCollisionFilter() const;
};

class TESFileArray;
class TESBoundObject;
class BGSInventoryList;
class Projectile {
public:
    // What a projectile hit and where.
    struct ImpactCreation {
        NiPoint3A location;          // 0x00
        NiPoint3A normal;            // 0x10
        TESObjectREFR* collidee;     // 0x20
        CFilter collideeFilter;      // 0x28
        CFilter sourceFilter;        // 0x2C
        uint32_t bodyID;             // 0x30
        uint8_t unk34;
        uint8_t unk35;
        uint8_t unk36;

        ImpactCreation(const NiPoint3A& point, const NiPoint3A& direction, TESObjectREFR* ref, CFilter refFilter, CFilter filter)
            : location(point), normal(direction), collidee(ref), collideeFilter(refFilter), sourceFilter(filter), bodyID(0xFFFFFFFF), unk34(0), unk35(0), unk36(0) {}
    };

    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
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
    virtual void v050();
    virtual void v051();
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
    virtual void v076();
    virtual void v077();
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
    virtual void v112();
    virtual void v113();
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
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void v161();
    virtual void v162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void IsMissileProjectile();
    virtual void IsGrenadeProjectile();
    virtual void IsFlameProjectile();
    virtual void IsBeamProjectile();
    virtual void IsFogProjectile();
    virtual void IsBarrierProjectile();
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D();
    virtual void UpdateImpl();
    virtual void ProcessImpacts();
    virtual void Update3D();
    virtual void IsMine();
    virtual void GetPowerSpeedMult();
    virtual void GetWeaponSpeedMult();
    virtual void GetStopMainSoundAfterImpact();
    virtual void ReportHavokDeactivation();
    virtual void TurnOff();
    virtual void IsPermanent();
    virtual void GetGravity();
    virtual void CleanUpPointersOnDisable();
    virtual void RunTargetPick();
    virtual void GetKillOnCollision();
    virtual void ShouldBeLimited();
    virtual void TargetsWholeBody();
    virtual void GetAllowMovement();
    virtual void GetCollisionGroup();
    virtual void GetCollisionShape();
    virtual void InitializeImpl();
    virtual void Relaunch();
protected:
    virtual unsigned int AddImpact(const ImpactCreation& impact);   // 0x720

public:
    TESFileArray* SourceFiles_pArray;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* pSinksA_pBuffer;
    void* unk070;
    void* unk078;
    void* pPendingRegistersA_pBuffer;
    void* unk088;
    void* unk090;
    void* pPendingUnregistersA_pBuffer;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    TESObjectCELL* pParentCell;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    TESBoundObject* data_pObjectReference;
    void* unk0E8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList_pPtr;
    void* unk108;
    void* ImpactsA_pBuffer;
    void* unk118;
    uint32_t ImpactsA_iSize;   // 0x120
};

class GrenadeProjectile : public Projectile {
public:
    void ReportCollision(Actor* apActor, const NiPoint3A& arContactPoint, const NiPoint3A& arContactNormal);
};

// src: PC_PDB_2019 0x140fb94a0
// Reports a collision with an actor as an impact unless impacts are suppressed.
void GrenadeProjectile::ReportCollision(Actor* apActor, const NiPoint3A& arContactPoint, const NiPoint3A& arContactNormal)
{
    bhkCharacterController* controller = apActor ? apActor->GetCharController() : 0;
    if (!ImpactsA_iSize && controller) {
        CFilter filter = controller->GetCollisionFilter();
        ImpactCreation impactCData(arContactPoint, arContactNormal, apActor, apActor->GetCollisionFilter(), filter);
        AddImpact(impactCData);
    }
}
}   // namespace ns_GrenadeProjectile_ReportCollision_Actor

// @f4 0x140fb98b0  game/ai/combat/GrenadeProjectile.cpp:361
namespace ns_GrenadeProjectile_TurnOff {
// Turns the grenade off as any projectile, then processes its 3D; returns what the turn-off returned.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class Actor;
class NiAVObject;

namespace CELLJobs
{
    struct AnimatedRefJobData;
}

// src: RTTI (Projectile; bases TESObjectREFR, TESForm); slots C6-D8 after CommonLibF4 Projectiles.h, the earlier
// ones by their vtable offset
class Projectile
{
public:
    virtual ~Projectile();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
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
    virtual void unknown190();
    virtual void unknown198();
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
    virtual void unknown260();
    virtual void unknown268();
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
    virtual void unknown380();
    virtual void unknown388();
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
    virtual void unknown458();
    virtual void unknown460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void unknown508();
    virtual void unknown510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    virtual bool IsFlameProjectile() const;
    virtual bool IsBeamProjectile() const;
    virtual bool IsFogProjectile() const;
    virtual bool IsBarrierProjectile() const;
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D(NiAVObject* obj3D);
    virtual void UpdateImpl(float delta);
    virtual bool ProcessImpacts();
    virtual void Update3D(CELLJobs::AnimatedRefJobData* data);
    virtual bool IsMine() const;
    virtual float GetPowerSpeedMult() const;
    virtual float GetWeaponSpeedMult() const;
    virtual bool GetStopMainSoundAfterImpact() const;
    virtual void ReportHavokDeactivation();
    virtual bool Projectile_TurnOff(Actor* actionActor, bool silent);   // Projectile's TurnOff (slot D7)
    virtual bool Projectile_IsPermanent();                                  // Projectile's IsPermanent (slot D8)
};

// src: RTTI (GrenadeProjectile)
class GrenadeProjectile : public Projectile
{
public:
    bool GrenadeProjectile_TurnOff(Actor* actionActor, bool silent);   // GrenadeProjectile's TurnOff (src: CommonLibF4 Projectiles.h, slot D7)
};

bool GrenadeProjectile::GrenadeProjectile_TurnOff(Actor* apActionActor, bool abSilent)
{
    bool result = Projectile::Projectile_TurnOff(apActionActor, abSilent);
    Process3D();
    return result;
}
}   // namespace ns_GrenadeProjectile_TurnOff

// @f4 0x140fb98f0  game/ai/combat/GrenadeProjectile.cpp:465
// The zero point.
extern const Point3 NiPoint3_ZERO;

struct Body;
void bhkUtilFunctions_AddVelocity_NiPoint3(Body* body, const Point3& value, bool flag);

class Reference {
public:
    virtual void Unknown000();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual Body* GetBody();
    virtual void Unknown141();
    virtual void Unknown142();
    virtual void Unknown143();
    virtual void Unknown144();
    virtual void Unknown145();
    virtual void Unknown146();
    virtual void Unknown147();
    virtual void Unknown148();
    virtual void Unknown149();
    virtual void Unknown150();
    virtual void Unknown151();
    virtual void Unknown152();
    virtual void Unknown153();
    virtual void Unknown154();
    virtual void Unknown155();
    virtual void Unknown156();
    virtual void Unknown157();
    virtual void Unknown158();
    virtual void Unknown159();
    virtual void Unknown160();
    virtual void Unknown161();
    virtual void Unknown162();
    virtual void Unknown163();
    virtual void Unknown164();
    virtual void Unknown165();
    virtual void Unknown166();
    virtual void Unknown167();
    virtual void Unknown168();
    virtual void Unknown169();
    virtual void Unknown170();
    virtual void Unknown171();
    virtual void Unknown172();
    virtual void Unknown173();
    virtual void Unknown174();
    virtual void Unknown175();
    virtual void Unknown176();
    virtual void Unknown177();
    virtual void Unknown178();
    virtual void Unknown179();
    virtual void Unknown180();
    virtual void Unknown181();
    virtual void Unknown182();
    virtual void Unknown183();
    virtual void Unknown184();
    virtual void Unknown185();
    virtual void Unknown186();
    virtual void Unknown187();
    virtual void Unknown188();
    virtual void Unknown189();
    virtual void Unknown190();
    virtual void Unknown191();
    virtual void Unknown192();
    virtual void Unknown193();
    virtual void Unknown194();
    virtual void Unknown195();
    virtual void Unknown196();
    virtual void Unknown197();
    virtual void Unknown198();
    virtual void Unknown199();
    virtual void Unknown200();
    virtual void Unknown201();
    virtual void Unknown202();
    virtual void Unknown203();
    virtual void Unknown204();
    virtual void Unknown205();
    virtual void Unknown206();
    virtual void Unknown207();
    virtual void Unknown208();
    virtual void Unknown209();
    virtual void Unknown210();
    virtual void Unknown211();
    virtual void Unknown212();
    virtual void Unknown213();
    virtual void Unknown214();
    virtual void Unknown215();
    virtual void Unknown216();
    virtual void Unknown217();
    virtual void Unknown218();
    virtual void Unknown219();
    virtual void Unknown220();
    virtual void Unknown221();
    virtual void Unknown222();
    virtual void Unknown223();
    virtual void Unknown224();
    virtual void Unknown225();
    virtual void Unknown226();
    virtual void Unknown227();
    virtual void Unknown228();
    virtual void Unknown229();
    virtual void Unknown230();
    virtual void UpdateBody();

    void GrenadeProjectile_HitBackToShooter();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint32_t unk1A8;
};

// When the count at 0x1A8 is non-zero and the reference has a body, sets the body's value to the zero point and
// refreshes the reference.
void Reference::GrenadeProjectile_HitBackToShooter()
{
    if (unk1A8 != 0 && GetBody()) {
        bhkUtilFunctions_AddVelocity_NiPoint3(GetBody(), NiPoint3_ZERO, true);
        UpdateBody();
    }
}

// @f4 0x140fb9990  game/ai/combat/GrenadeProjectile.cpp:531
namespace ns_GrenadeProjectile_IsPermanent {
// Whether the grenade is permanent: when it is a mine, or as any projectile.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class Actor;
class NiAVObject;

namespace CELLJobs
{
    struct AnimatedRefJobData;
}

// src: RTTI (Projectile; bases TESObjectREFR, TESForm); slots C6-D8 after CommonLibF4 Projectiles.h, the earlier
// ones by their vtable offset
class Projectile
{
public:
    virtual ~Projectile();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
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
    virtual void unknown190();
    virtual void unknown198();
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
    virtual void unknown260();
    virtual void unknown268();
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
    virtual void unknown380();
    virtual void unknown388();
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
    virtual void unknown458();
    virtual void unknown460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void unknown508();
    virtual void unknown510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    virtual bool IsFlameProjectile() const;
    virtual bool IsBeamProjectile() const;
    virtual bool IsFogProjectile() const;
    virtual bool IsBarrierProjectile() const;
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D(NiAVObject* obj3D);
    virtual void UpdateImpl(float delta);
    virtual bool ProcessImpacts();
    virtual void Update3D(CELLJobs::AnimatedRefJobData* data);
    virtual bool IsMine() const;
    virtual float GetPowerSpeedMult() const;
    virtual float GetWeaponSpeedMult() const;
    virtual bool GetStopMainSoundAfterImpact() const;
    virtual void ReportHavokDeactivation();
    virtual bool Projectile_TurnOff(Actor* actionActor, bool silent);   // Projectile's TurnOff (slot D7)
    virtual bool Projectile_IsPermanent();                                  // Projectile's IsPermanent (slot D8)
};

// src: RTTI (GrenadeProjectile)
class GrenadeProjectile : public Projectile
{
public:
    bool GrenadeProjectile_IsPermanent();   // GrenadeProjectile's IsPermanent (src: CommonLibF4 Projectiles.h, slot D8)
};

bool GrenadeProjectile::GrenadeProjectile_IsPermanent()
{
    return IsMine() || Projectile::Projectile_IsPermanent();
}
}   // namespace ns_GrenadeProjectile_IsPermanent

// @f4 0x140fb99d0  game/ai/combat/GrenadeProjectile.cpp:480
namespace ns_GrenadeProjectile_SaveGame {
// Saves a grenade projectile for a save game: the projectile's own state, then its decal group.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSSaveFormBuffer;

// src: RTTI (BGSDecalGroup)
class BGSDecalGroup
{
public:
    void BGSDecalGroup_SaveDecalGroup(BGSSaveFormBuffer* buffer);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    void Projectile_SaveGame(BGSSaveFormBuffer* buffer);   // Projectile::SaveGame, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (GrenadeProjectile); decalGroup after CommonLibF4 Projectiles.h.
class GrenadeProjectile : public Projectile
{
public:
    void GrenadeProjectile_SaveGame(BGSSaveFormBuffer* buffer);

    BGSDecalGroup* decalGroup;
};

void GrenadeProjectile::GrenadeProjectile_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    Projectile::Projectile_SaveGame(apSaveGameBuffer);
    decalGroup->BGSDecalGroup_SaveDecalGroup(apSaveGameBuffer);
}
}   // namespace ns_GrenadeProjectile_SaveGame

// @f4 0x140fb9a10  game/ai/combat/GrenadeProjectile.cpp:491
extern "C" {
    void Projectile_LoadGame(void* param);
    void BGSDecalGroup_LoadDecalGroup(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_000[0x270];
    void* field_270;
};

void GrenadeProjectile_LoadGame(void* self, void* apLoadGameBuffer) {
    void* param_rbx = apLoadGameBuffer;
    TargetObject* obj = static_cast<TargetObject*>(self);

    Projectile_LoadGame(obj);

    void* arg_rcx = obj->field_270;
    void* arg_rdx = param_rbx;

    BGSDecalGroup_LoadDecalGroup(arg_rcx, arg_rdx);
}

// @f4 0x140fb9a50  game/ai/combat/GrenadeProjectile.cpp:502
void Projectile_InitLoadGame();

void GrenadeProjectile_InitLoadGame(void)
{
    Projectile_InitLoadGame();
    return;
}

// @f4 0x140fb9a60  game/ai/combat/GrenadeProjectile.cpp:509
namespace ns_GrenadeProjectile_FinishLoadGame {
// Finishes loading the projectile as any projectile, then runs the step at 0x140fb9db0 when bit 8 of its flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadGameBuffer)
class BGSLoadGameBuffer;

// src: RTTI (Projectile); flags after CommonLibF4 Projectiles.h, with a bit test of our own
class Projectile
{
public:
    virtual ~Projectile();
    void Projectile_FinishLoadGame(BGSLoadGameBuffer* buffer);   // the projectile's own finish

    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (GrenadeProjectile)
class GrenadeProjectile : public Projectile
{
public:
    void GrenadeProjectile_FinishLoadGame(BGSLoadGameBuffer* buffer);
    void GrenadeProjectile_Track();
};

void GrenadeProjectile::GrenadeProjectile_FinishLoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Projectile::Projectile_FinishLoadGame(apLoadGameBuffer);
    if (IsFlagSet(8))
        GrenadeProjectile_Track();
}
}   // namespace ns_GrenadeProjectile_FinishLoadGame

// @f4 0x140fb9aa0  game/ai/combat/GrenadeProjectile.cpp:523
namespace ns_GrenadeProjectile_Revert {
// Reverts a grenade projectile: the projectile's own revert, then its collision group is no longer marked reset.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class BGSLoadFormBuffer;
class BGSDecalGroup;

// Private stand-ins until include/ has the types.
// src: RTTI (Projectile)
class Projectile
{
public:
    void Projectile_Revert(BGSLoadFormBuffer* buffer);   // Projectile::Revert, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (GrenadeProjectile); fields after CommonLibF4 Projectiles.h.
class GrenadeProjectile : public Projectile
{
public:
    void GrenadeProjectile_Revert(BGSLoadFormBuffer* buffer);

    BGSDecalGroup* decalGroup;
    bool collisionGroupReset;
};

void GrenadeProjectile::GrenadeProjectile_Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Projectile::Projectile_Revert(apLoadGameBuffer);
    collisionGroupReset = false;
}
}   // namespace ns_GrenadeProjectile_Revert

// @f4 0x140fb9ad0  game/ai/combat/GrenadeProjectile.cpp:545
namespace ns_GrenadeProjectile_GetCollisionGroup {
class bhkCollisionFilter {
public:
    enum { kFirstDynamicGroup = 10 };

    char unknown00[0x1C];
    unsigned int collisionGroup;

    unsigned int AllocateCollisionGroup() {
        collisionGroup = (collisionGroup + 1) & 0xFFFF;
        if (collisionGroup == 0) {
            collisionGroup = kFirstDynamicGroup;
        }
        return collisionGroup;
    }
};

extern "C" bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

class Projectile {
public:
    virtual unsigned int GetCollisionGroup() const;
};

class GrenadeProjectile : public Projectile {
public:
    unsigned int GetCollisionGroup() const override;
};

// src: PC_PDB_2019 0x140fb9ad0
unsigned int GrenadeProjectile::GetCollisionGroup() const {
    return BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->AllocateCollisionGroup();
}
}   // namespace ns_GrenadeProjectile_GetCollisionGroup

// @f4 0x140fb9b00  game/ai/combat/GrenadeProjectile.cpp:642
void TESObjectREFR_GetLinearVelocity();

void GrenadeProjectile_GetLinearVelocity(void)
{
    TESObjectREFR_GetLinearVelocity();
    return;
}

// @f4 0x140fb9d50  game/ai/combat/GrenadeProjectile.cpp:185
namespace ns_GrenadeProjectile_TargetsWholeBody {
class GrenadeProjectile;

bool GrenadeProjectile_TargetsWholeBody(const GrenadeProjectile*)
{
    return true;
}
}   // namespace ns_GrenadeProjectile_TargetsWholeBody

// @f4 0x140fb9d60  game/ai/combat/GrenadeProjectile.cpp:551
// GrenadeProjectile_GetDecalGroup: qword field getter at far offset 0x270.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long GrenadeProjectile_GetDecalGroup(void* self) { return *(long long*)((char*)self + 0x270); }

// @f4 0x140fb9d70  game/ai/combat/GrenadeProjectile.cpp:297
namespace ns_GrenadeProjectile_KillDecalGroup {
struct GrenadeProjectile {
    char pad00[0x270];
    void* pTarget;
    void KillDecalGroup();
};

void BGSDecalGroup_RemoveAllDecals(GrenadeProjectile* object);

void GrenadeProjectile::KillDecalGroup()
{
    GrenadeProjectile* target = (GrenadeProjectile*)pTarget;
    if (target != 0)
        BGSDecalGroup_RemoveAllDecals(target);
}
}   // namespace ns_GrenadeProjectile_KillDecalGroup

// @f4 0x140fb9d90  game/ai/combat/GrenadeProjectile.cpp:558
// Marks the grenade as having entered a trigger: sets bit 0x40000000 of the projectile's flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (Projectile), flags after CommonLibF4 Projectiles.h
class Projectile
{
public:
    virtual ~Projectile();

    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (GrenadeProjectile; Projectile first)
class GrenadeProjectile : public Projectile
{
public:
    void OnEnterTrigger();   // src: CommonLibF4 Projectiles.h (Projectile slot E6; vtable from the f4decomp symbol map)
};

void GrenadeProjectile::OnEnterTrigger()
{
    flags |= 0x40000000;
}

// @f4 0x140fba520  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool GrenadeProjectile_lambda_95ae4263_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140fba5a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GrenadeProjectile_lambda_e486b28e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool GrenadeProjectile_lambda_e486b28e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_GrenadeProjectile_lambda_e486b28e_operator_call

// @f4 0x140fba630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GrenadeProjectile_lambda_e536666a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GrenadeProjectile_lambda_e536666a_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_GrenadeProjectile_lambda_e536666a_operator_call

// @f4 0x140fba680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GrenadeProjectile_lambda_e536666a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GrenadeProjectile_lambda_e536666a_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_GrenadeProjectile_lambda_e536666a_helper_func_cdecl

// @f4 0x140fba700  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool GrenadeProjectile_lambda_d1590af9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140fba720  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GrenadeProjectile_lambda_d1590af9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool GrenadeProjectile_lambda_d1590af9_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_GrenadeProjectile_lambda_d1590af9_helper_func_cdecl

// @f4 0x140fba7dc
namespace ns_GrenadeProjectile_vector_deleting_dtor {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x18];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba7dc
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor

// @f4 0x140fba7e8
namespace ns_GrenadeProjectile_vector_deleting_dtor_2 {
// src: reasoned from the two subobjects preceding the active graph sink in TESObjectREFR
class ProjectileReferencePrefix : public TESForm
{
    BSHandleRefObject handle;
};

// src: RTTI GrenadeProjectile, active graph event sink slot zero
// src: PC_PDB_2019 0x140fba7e8 (the suggested getter conflicts with the deleting destructor)
// Only the prefix and the event sink participate in this destructor adjustment.
class GrenadeProjectile : public ProjectileReferencePrefix, public BSTEventSink<BSActiveGraphIfInactiveEvent>
{
public:
    GrenadeProjectile();
    virtual ~GrenadeProjectile();
};

// Q14: The constructor emits the secondary vtable and its destructor thunk.
GrenadeProjectile::GrenadeProjectile()
{
}
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_2

// @f4 0x140fba7f4
namespace ns_GrenadeProjectile_vector_deleting_dtor_3 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x30];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba7f4
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_3

// @f4 0x140fba800
namespace ns_GrenadeProjectile_vector_deleting_dtor_4 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x38];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba800
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_4

// @f4 0x140fba80c
namespace ns_GrenadeProjectile_vector_deleting_dtor_5 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x40];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba80c
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_5

// @f4 0x140fba818
namespace ns_GrenadeProjectile_vector_deleting_dtor_6 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x48];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba818
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_6

// @f4 0x140fba824
namespace ns_GrenadeProjectile_vector_deleting_dtor_7 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x50];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba824
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_7

// @f4 0x140fba830
namespace ns_GrenadeProjectile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class GrenadeProjectile;

void GrenadeProjectile_dtor(GrenadeProjectile* object);  // GrenadeProjectile's destructor

// src: RTTI (slot 0 of GrenadeProjectile's vtable, .?AVGrenadeProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GrenadeProjectile* object, unsigned int flags)
{
    GrenadeProjectile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_GrenadeProjectile_scalar_deleting_dtor

// @f4 0x140fba890  bshavok/bhkCharacterController.h:546
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
};

unsigned __int64 bhkCharacterController_GetBodyId(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V65();
	return auiArg1;
}

// @f4 0x140fba8f0  game/ai/combat/Projectile.h:521
namespace ns_Projectile_IsRune {
class Projectile;

class Projectile
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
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
	virtual void V50();
	virtual void V51();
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
	virtual void V76();
	virtual void V77();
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
	virtual void V112();
	virtual void V113();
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
	virtual void V139();
	virtual void V140();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual void GetVisualsRace();
	virtual void GetPhysicsTransform();
	virtual void GetBoundMin();
	virtual void GetBoundMax();
	virtual void GetBehaviorRootNameOverrides();
	virtual void GetBehaviorRootNameReplacement();
	virtual void GetBehaviorRootData();
	virtual void OnHeadInitialized();
	virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder();
	virtual void ModifyAnimationUpdateData();
	virtual void ShouldSaveAnimationOnUnloading();
	virtual void ShouldSaveAnimationOnSaving();
	virtual void ShouldPerformRevert();
	virtual void UpdateAnimation();
	virtual void CollectPickNodes();
	virtual void V161();
	virtual void V162();
	virtual void GetCurrentBiped();
	virtual void SetBiped();
	virtual void AttachWeapon();
	virtual void RemoveWeapon();
	virtual void CreateInventoryList();
	virtual void DestroyInventoryList();
	virtual void SetRunsInLow();
	virtual void SetObjectReference();
	virtual void MoveHavok();
	virtual void GetLinearVelocity();
	virtual void ApplyMovementDelta();
	virtual void SetActionComplete();
	virtual void SetMovementComplete();
	virtual void Disable();
	virtual void ResetInventory();
	virtual void GetCurrent3D();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void OnAddCellPerformQueueReference();
	virtual void DoMoveToHigh();
	virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel();
	virtual void SetDisplayGeometry();
	virtual void TryUpdateActorLastSeenTime();
	virtual void SaveGameTest();
	virtual void GetSaveParentCell();
	virtual void SetParentCell();
	virtual void IsDead();
	virtual void ProcessInWater();
	virtual void ApplyCurrent();
	virtual void GetDecalGroup();
	virtual void InitDefaultWornImpl();
	virtual void HasKeywordHelper();
	virtual void IsMissileProjectile();
	virtual void IsGrenadeProjectile();
	virtual void IsFlameProjectile();
	virtual void IsBeamProjectile();
	virtual void IsFogProjectile();
	virtual void IsBarrierProjectile();
	virtual void OnKill();
	virtual void Process3D();
	virtual void PostLoad3D();
	virtual void UpdateImpl();
	virtual void ProcessImpacts();
	virtual void Update3D();
	virtual unsigned char IsMine();
	char pad08[0x1c0];
	unsigned __int64 pSpell;
public:
    unsigned char IsRune();
};

unsigned char Projectile::IsRune()
{
	unsigned char r0 = IsMine();
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	if (pSpell)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Projectile_IsRune

// @f4 0x142ab51c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile

// @f4 0x142ab51f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GrenadeProjectile()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab5200  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile

// @f4 0x142ab5210  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile

// @f4 0x142ab5220  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile

// @f4 0x142ab5230  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile);
}

// @f4 0x142ab5240  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile

// @f4 0x142ab5250  bscore/bscoremath.h:47
namespace ns_init_DEG_15_GrenadeProjectile {
extern float DEG_1_GrenadeProjectile;
extern float DEG_15_GrenadeProjectile;

// Derives one global setting from another at startup.
void init_DEG_15_GrenadeProjectile()
{
    DEG_15_GrenadeProjectile = DEG_1_GrenadeProjectile * 15.0f;
}
}   // namespace ns_init_DEG_15_GrenadeProjectile

// @f4 0x142ab5270  bscore/bscoremath.h:44
namespace ns_init_DEG_1_GrenadeProjectile {
extern float DEG_TO_RAD_GrenadeProjectile;
extern float DEG_1_GrenadeProjectile;

void init_DEG_1_GrenadeProjectile()
{
    DEG_1_GrenadeProjectile = DEG_TO_RAD_GrenadeProjectile;
}
}   // namespace ns_init_DEG_1_GrenadeProjectile

// @f4 0x142ab5290  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_GrenadeProjectile[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_GrenadeProjectile()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_GrenadeProjectile, 0);
}

// @f4 0x142ab52a0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_GrenadeProjectile {
extern float fHk2BSScaleSC_GrenadeProjectile;
extern float fBS2HkScaleSC_GrenadeProjectile;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_GrenadeProjectile()
{
    fBS2HkScaleSC_GrenadeProjectile = 1.0f / fHk2BSScaleSC_GrenadeProjectile;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_GrenadeProjectile

// @f4 0x142ab52c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GrenadeProjectile {
extern float DEG_15_GrenadeProjectile;
extern float fMaxAngleToConsiderForwardC_GrenadeProjectile;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_GrenadeProjectile()
{
    fMaxAngleToConsiderForwardC_GrenadeProjectile = DEG_15_GrenadeProjectile;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GrenadeProjectile

// @f4 0x142ab52e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_GrenadeProjectile {
extern float DEG_1_GrenadeProjectile;
extern float fSmallAngleS_GrenadeProjectile;

void init_Movement_Constants_fSmallAngleS_GrenadeProjectile()
{
    fSmallAngleS_GrenadeProjectile = DEG_1_GrenadeProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_GrenadeProjectile

// @f4 0x142ab5300  bspathfinding/MovementDefines.h:208
extern float DEG_1_GrenadeProjectile;
extern float fSmallAngleSpeedS_GrenadeProjectile;

void init_Movement_Constants_fSmallAngleSpeedS_GrenadeProjectile()
{
    fSmallAngleSpeedS_GrenadeProjectile = DEG_1_GrenadeProjectile;
}

// @f4 0x142ab5320  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_GrenadeProjectile {
extern float fBS2HkScaleSC_GrenadeProjectile;
extern float vBS2HkScaleSC_GrenadeProjectile;
extern float vBS2HkScaleSC_m128_f32_1_GrenadeProjectile;
extern float vBS2HkScaleSC_m128_f32_2_GrenadeProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_GrenadeProjectile()
{
    vBS2HkScaleSC_GrenadeProjectile = fBS2HkScaleSC_GrenadeProjectile;
    vBS2HkScaleSC_m128_f32_1_GrenadeProjectile = fBS2HkScaleSC_GrenadeProjectile;
    vBS2HkScaleSC_m128_f32_2_GrenadeProjectile = fBS2HkScaleSC_GrenadeProjectile;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_GrenadeProjectile

// @f4 0x142ab5350  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_GrenadeProjectile {
extern float fHk2BSScaleSC_GrenadeProjectile;
extern float vHk2BSScaleSC_GrenadeProjectile;
extern float vHk2BSScaleSC_m128_f32_1_GrenadeProjectile;
extern float vHk2BSScaleSC_m128_f32_2_GrenadeProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_GrenadeProjectile()
{
    vHk2BSScaleSC_GrenadeProjectile = fHk2BSScaleSC_GrenadeProjectile;
    vHk2BSScaleSC_m128_f32_1_GrenadeProjectile = fHk2BSScaleSC_GrenadeProjectile;
    vHk2BSScaleSC_m128_f32_2_GrenadeProjectile = fHk2BSScaleSC_GrenadeProjectile;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_GrenadeProjectile

// @f4 0x142be87e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile

// @f4 0x142be8840
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile()
{
}

// @f4 0x142be8850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile

// @f4 0x142be8860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile

// @f4 0x142be8870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile

// @f4 0x142be8880
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile()
{
}
