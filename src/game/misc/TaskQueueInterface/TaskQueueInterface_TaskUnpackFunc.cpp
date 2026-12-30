#include "BSTArray_inst.h"
#include <new>
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "TESForm.h"
#include "shared/TESObjectWEAP.h"
#include "shared/NiColor.h"
#include "shared/NiColorA.h"
#include "shared/BGSEquipIndex.h"
#include "types/Hazard.h"
#include "types/BGSHeadPart.h"
#include "types/TBO_InstanceData.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"
#include "types/ActionInput.h"
// src: PC_PDB_2019 bsmain/bspointerhandle.h: the handle constructors and the handle smart pointer.
template<class T> class BSPointerHandle<T, BSUntypedPointerHandle<21,5> > : public BSUntypedPointerHandle<21,5>
{
public:
	BSPointerHandle(const BSPointerHandle& arHandle) { iBits = arHandle.iBits; }
	BSPointerHandle(const BSUntypedPointerHandle<21,5>& arHandle) { iBits = arHandle.iBits; }
	BSPointerHandle(unsigned int auiBits) { iBits = auiBits; }
};
#include "Actor.h"
#include "NiPointer.h"

template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
	typedef T ObjectType;
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21,5> > Handle;
	static bool GetSmartPointer(Handle& handle, NiPointer<T>& out);
	static bool GetSmartPointer(const Handle& handle, NiPointer<T>& out);
};
template<class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType>
{
public:
	BSPointerHandleSmartPointer(typename Interface::Handle& arHandle) { Interface::GetSmartPointer(arHandle, *this); }
	BSPointerHandleSmartPointer(const typename Interface::Handle& arHandle) { Interface::GetSmartPointer(arHandle, *this); }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21,5> > HazardHandle;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefPtr;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorPtr;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Hazard, HandleManager> > HazardPtr;
struct RefHandleEntry {
	unsigned int state;
	BSHandleRefObject* object;
};
extern RefHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// src: PC_PDB_2019 bspointerhandle.h @f4-second-body 0x140023740 0x14000ab60 0x140c5f0e0
template<class T, class Manager> bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
	Handle& handle, NiPointer<T>& out)
{
	if (handle.iBits) {
		unsigned int index = handle.iBits & 0x1fffff;
		unsigned int generation = handle.iBits & 0x3e00000;
		RefHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
		out = static_cast<T*>(entry.object);
		if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != generation ||
			(out->m_uiRefCount >> 11) != index) {
			handle.iBits = 0;
			out = 0;
		}
	} else {
		out = 0;
	}
	return out != 0;
}

// src: PC_PDB_2019 bspointerhandle.h @f4-second-body 0x140023870 0x14000ac90
template<class T, class Manager> bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
	const Handle& handle, NiPointer<T>& out)
{
	if (handle.iBits) {
		unsigned int index = handle.iBits & 0x1fffff;
		unsigned int generation = handle.iBits & 0x3e00000;
		RefHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
		out = static_cast<T*>(entry.object);
		if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != generation ||
			(out->m_uiRefCount >> 11) != index) {
			out = 0;
		}
	} else {
		out = 0;
	}
	return out != 0;
}
#include <intrin.h>

// src: PC_PDB_2019 BSPackedTask (slot 0 holds the task type)
typedef void* Obj;
typedef unsigned int U32;
typedef unsigned short U16;
typedef unsigned char U8;
typedef unsigned __int64 U64;
struct BSPackedTask {
	union PackedTaskVariantData {
		bool bData;
		char pcDataA[4];
		short psDataA[2];
		int iData;
		float fData;
		void* pData;
		unsigned int uiData;
	} pTaskDataA[16];
};
class TaskQueueInterface {
public:
	static void TaskUnpackFunc(const BSPackedTask&);
};

// Field and virtual slot access by byte offset, for classes the shared headers do not have.
template<class T> inline T& field(Obj object, unsigned displacement) {
	return *reinterpret_cast<T*>(static_cast<U8*>(object)+displacement);
}
inline Obj part(Obj object, unsigned displacement) {
	return static_cast<U8*>(object)+displacement;
}

template<unsigned Slot, class T> inline T vcall(Obj object) {
	return reinterpret_cast<T(*)(Obj)>(*reinterpret_cast<Obj*>(*reinterpret_cast<U8**>(object) + Slot))(object);
}
template<unsigned Slot, class T, class A> inline T vcall(Obj object, A a) {
	return reinterpret_cast<T(*)(Obj, A)>(*reinterpret_cast<Obj*>(*reinterpret_cast<U8**>(object) + Slot))(object, a);
}
template<unsigned Slot, class T, class A, class B> inline T vcall(Obj object, A a, B b) {
	return reinterpret_cast<T(*)(Obj, A, B)>(*reinterpret_cast<Obj*>(*reinterpret_cast<U8**>(object) + Slot))(object, a, b);
}
template<unsigned Slot, class T, class A, class B, class C> inline T vcall(Obj object, A a, B b, C c) {
	return reinterpret_cast<T(*)(Obj, A, B, C)>(*reinterpret_cast<Obj*>(*reinterpret_cast<U8**>(object) + Slot))(object, a, b, c);
}
template<unsigned Slot, class T, class A, class B, class C, class D> inline T vcall(Obj object, A a, B b, C c, D d) {
	return reinterpret_cast<T(*)(Obj, A, B, C, D)>(*reinterpret_cast<Obj*>(*reinterpret_cast<U8**>(object) + Slot))(object, a, b, c, d);
}

// A virtual function by its byte slot, for a direct call with typed arguments.
template<unsigned Slot, class F> inline F vfunc(Obj object) {
	return reinterpret_cast<F>(*reinterpret_cast<Obj*>(*reinterpret_cast<U8**>(object) + Slot));
}

inline void retainNi(Obj object) {
	if (object) _InterlockedIncrement(&field<long>(object,8));
}
inline void releaseNi(Obj object) {
	if (object) static_cast<NiRefObject*>(object)->DecRefCount();
}
extern __declspec(thread) U32 etMemContextS;
extern __declspec(thread) U8 bhkAutoWorldMark_UseEmptyMarks;

// src: PC_PDB_2019 BGSObjectInstance, constructor 0x1402f7b50. The destructor is the smart pointer's release.
class BGSObjectInstance {
public:
	BGSObjectInstance(TESForm*, TBO_InstanceData*);
	~BGSObjectInstance();
	TESForm* pObject;
	TBO_InstanceData* spInstanceData;
};
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
	BGSObjectInstanceT(Obj apObject, Obj apData)
		: BGSObjectInstance(static_cast<TESForm*>(apObject), static_cast<TBO_InstanceData*>(apData)) {}
};
typedef BGSObjectInstanceT<TESObjectWEAP> WeaponInstance;
struct QueuedBipedFilter {
	Obj const* vtable;
	U32 part;
};
struct QueuedUpdateData {
	float time;
	Obj context;
	U32 flags;
	U32 state;
	U32 index;
};

// src: PC_PDB_2019. The comment behind a FUN_ declaration is the PDB name at that address.
extern Obj BSShaderManager_St[];
extern Obj BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern U32 MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern const Obj FilterBipedPartOnAdd_vftable[];

void BSShaderManager_SetEmittanceRecurse(Obj, const NiColor&);
void ShadowSceneNode_RemoveObject(Obj, Obj, bool, bool);  // RemoveObject@ShadowSceneNode
bool NiObjectGarbage_Add(const NiPointer<NiRefObject>&);  // Add@NiObjectGarbage
bool BSFadeNode_UpdateGeomArray(Obj, U32);  // UpdateGeomArray@BSFadeNode
void Actor_CreateBlood(Obj, float, Obj);  // CreateBlood@Actor
void Actor_CreateBloodOnWeapon(Obj, float, Obj, Obj);  // CreateBloodOnWeapon@Actor
void HitData_dtor(Obj);  // 1HitData
void MemoryManager_UpdateInitState(char*, U32*);  // UpdateInitState@MemoryManager
void MemoryManager_Deallocate(Obj, Obj, bool);  // Deallocate@MemoryManager
void TESObjectREFR_DamageObject(Obj, float, bool);  // DamageObject@TESObjectREFR
void TESObjectREFR_DamageObject_ActorValueInfo(Obj, Obj, float, bool);  // DamageObject@TESObjectREFR
bool Actor_DoDamage(Obj, float, Obj);  // DoDamage@Actor
void AIProcess_SetDeathForce(Obj, float);  // SetDeathForce@AIProcess
void AIProcess_SetDeathForceDirection(Obj, const NiPoint3&);  // SetDeathForceDirection@AIProcess
bool Actor_GetRagdollInstant(Obj);  // GetRagdollInstant@Actor
void Actor_DoMeleeAttack(Obj, BGSEquipIndex, bool);  // DoMeleeAttack@Actor
void AIProcess_DoKnockExplosion(Obj, Obj, const NiPoint3&, float);  // DoKnockExplosion@AIProcess
bool Actor_CanKnockDown(Obj, bool);  // CanKnockDown@Actor
void AIProcess_KnockParalyze(Obj, Obj);  // KnockParalyze@AIProcess
void AIProcess_ClearKnockState(Obj, Obj, bool);  // ClearKnockState@AIProcess
void AIProcess_GetUpFromKnock(Obj, Obj);  // GetUpFromKnock@AIProcess
void Actor_DoHitMe(Obj, Obj);  // DoHitMe@Actor
void ActiveEffect_InstantiateHitEffects(Obj);  // InstantiateHitEffects@ActiveEffect
Obj TESObjectREFR_FindReferenceFor3D(Obj);  // FindReferenceFor3D@TESObjectREFR
Obj TESObjectCELL_GetbhkWorld(Obj);  // GetbhkWorld@TESObjectCELL
bool bhkWorld_AddObjects(Obj, Obj, bool, bool, U32, bool, const QueuedBipedFilter*);  // AddObjects@bhkWorld
bool bhkWorld_RemoveObjects(Obj, bool, bool);  // RemoveObjects@bhkWorld
void NiAVObject_Update(Obj, Obj);  // Update@NiAVObject
void NavMeshObstacleManager_OnDoorOpen(Obj, Obj);  // OnDoorOpen@NavMeshObstacleManager
void NavMeshObstacleManager_OnDoorClose(Obj, Obj);  // OnDoorClose@NavMeshObstacleManager
void Actor_DoReset3D(Obj, bool, U32, U32);  // DoReset3D@Actor
void BGSOpenCloseForm_DoSetOpenState(Obj, bool, bool);  // DoSetOpenState@BGSOpenCloseForm
void Script_SetScaleBase(Obj, float);  // SetScaleBase@Script
void Script_SetPosBase(Obj, char, float);  // SetPosBase@Script
void Script_MoveToFunctionBase(Obj, Obj, float, float, float);  // MoveToFunctionBase@Script
void Script_SetAngleBase(Obj, char, float);  // SetAngleBase@Script
void Script_SetRigidBodyMassBase(Obj, float);  // SetRigidBodyMassBase@Script
void Script_DamageObjectBase(Obj, float);  // DamageObjectBase@Script
Obj ExtraDataList_GetInstanceData(Obj);  // GetInstanceData@ExtraDataList
void TESObjectWEAP_Fire(const WeaponInstance&, Obj, BGSEquipIndex, Obj, Obj);  // Fire@TESObjectWEAP
void Actor_SetHeading_float(Obj, float);  // SetHeading@Actor
void Actor_ForceUpdateCCPitchAndRollUsingNavmesh(Obj);  // ForceUpdateCCPitchAndRollUsingNavmesh@Actor
void Actor_SetRotation(Obj, const NiPoint3&);  // SetRotation@Actor
// src: PC_PDB_2019 0x141d8ce70, 0x141d810a0 and 0x141d70e90.
class bhkNPCollisionObject {
public:
	bool HasInstance() const;
};
enum COL_LAYER : U32;
namespace hknpMotionPropertiesId { enum Preset : U32; }
class bhkWorld {
public:
	static bool SetMotion(NiAVObject*, hknpMotionPropertiesId::Preset, bool, bool, bool);
};
namespace bhkUtilFunctions {
	bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject*);
	// src: PC_PDB_2019 0x141d8da30, 0x141d8da50 and 0x141d8dab0.
	void SetLayer(NiAVObject*, COL_LAYER);
	void SetLayerAndGroup(NiAVObject*, COL_LAYER, U32);
	void ScaleDynamicMass(NiAVObject*, float);
}
Obj bhkNPCollisionObject_GetWorld(Obj);
void hknpBSWorld_markForWrite(Obj);
void hknpBSWorld_unmarkForWrite(Obj);
void hknpBSWorld_unmarkForRead(Obj);

inline Obj fadeNode(Obj node)
{
	return static_cast<U8>(field<U64>(node, 0x108) >> 14) & 1 ? vcall<0x30, Obj>(node) : 0;
}

// src: PC_PDB_2019 ExtraDataList& TESObjectREFR::QExtra()
inline ExtraDataList& QExtra(TESObjectREFR* ref) { return *ref->spExtraList.pPtr; }

// src: PC_PDB_2019 Actor::m_uFlags
template<class T, class U> class NiTFlags {
	T Flags;
public:
	bool GetBit(T m) const { return (Flags & m) != 0; }
};

// src: NiObject.h IsExactKindOf; GetRTTI is slot 0x10.
inline bool IsExactKindOf(Obj object, const U8* type) {
	if (!object)
		return false;
	return vcall<0x10, Obj>(object) == type;
}

inline void releaseInstance(Obj instance)
{
	if (instance && _InterlockedDecrement(&field<long>(instance, 8)) == 0)
		vcall<0, void>(instance, 1u);
}
inline BGSObjectInstance::~BGSObjectInstance() { releaseInstance(spInstanceData); }

struct CollisionWriteScope {
	Obj world;
	enum Mode { Read, Write, Bypass } mode;
	CollisionWriteScope(Obj w) : world(w), mode(Write)
	{
		if (!bhkAutoWorldMark_UseEmptyMarks) {
			if (world)
				hknpBSWorld_markForWrite(world);
		} else {
			world = 0;
			mode = Bypass;
		}
	}
	~CollisionWriteScope()
	{
		if (world) {
			if (mode == Read)
				hknpBSWorld_unmarkForRead(world);
			else
				hknpBSWorld_unmarkForWrite(world);
		}
	}
};

void BGSWaterCollisionManager_PlaySplashEffects(float, const NiPoint3&);  // PlaySplashEffects@BGSWaterCollisionManager
void TESWaterSystem_AddRipple(Obj, const NiPoint3&, float);  // AddRipple@TESWaterSystem
void Actor_DoTriggerPain(Obj, bool, bool);  // DoTriggerPain@Actor
void Actor_DoApplyCriticalStage(Obj);  // DoApplyCriticalStage@Actor
Obj Actor_GetCharController(Obj);  // GetCharController@Actor
void bhkCharacterController_SetPosition_NiPoint3A(Obj, Obj);  // SetPosition@bhkCharacterController
void bhkCharacterController_SetNoSim(Obj, bool);  // SetNoSim@bhkCharacterController
void bhkCharacterController_ClearPreviousStepCachedData(Obj);  // ClearPreviousStepCachedData@bhkCharacterController
void bhkCharacterController_SetWorld(Obj, Obj);  // SetWorld@bhkCharacterController
void BipedAnim_RunBiped3DDetach(ObjectRefHandle, Obj, bool);  // RunBiped3DDetach@BipedAnim
void TESObjectREFR_AttachAmmo(Obj, Obj, BGSEquipIndex);  // AttachAmmo@TESObjectREFR
void TESObjectREFR_AttachTorch(Obj, Obj, BGSEquipIndex);  // AttachTorch@TESObjectREFR
void Actor_RemovePickedUpObjectFromWorld(Obj, bool);  // RemovePickedUpObjectFromWorld@Actor
void Actor_HandleCastingAudioVisuals(Obj, U32, bool, bool);  // HandleCastingAudioVisuals@Actor
void NiNode_DetachAllChildren(Obj);  // DetachAllChildren@NiNode
void ShaderReferenceEffect_QueuedClear(const BSPackedTask&);  // QueuedClear@ShaderReferenceEffect
Obj Sky_GetInstance();  // GetInstance@Sky
void Sky_ForceWeather(Obj, Obj, bool);  // ForceWeather@Sky
void Hazard_QueuedClear(const BSPackedTask&);  // QueuedClear@Hazard
void Hazard_HandleInitializeHazard3D(Obj);  // HandleInitializeHazard3D@Hazard
void Hazard_AttachLight(Obj);  // AttachLight@Hazard
void Hazard_UpdateLight(Obj, float);  // UpdateLight@Hazard
void Hazard_DetachLight(Obj);  // DetachLight@Hazard
void Actor_SetFlyState(Obj, U32);  // SetFlyState@Actor
void BGSDecalManager_DoRemoveDecal(Obj, U32, bool);  // DoRemoveDecal@BGSDecalManager
void BGSDecalManager_RemoveAllDecals_bool(Obj, bool);  // RemoveAllDecals@BGSDecalManager
void BGSDecalManager_AddDecalEmitter(Obj, Obj);  // AddDecalEmitter@BGSDecalManager
void TESObjectREFR_AttachEnchantmentVisuals(Obj, Obj, Obj, Obj);  // AttachEnchantmentVisuals@TESObjectREFR
void IAnimationGraphManagerHolder_ForEachAnimationGraph_SetPhysicsWorldFunctor(Obj, Obj);  // $ForEachAnimationGraph@USetPhysicsWorldFunctor@RagdollSystemUtils
void IAnimationGraphManagerHolder_ForEachAnimationGraph_AddRagdollToWorldFunctor(Obj, Obj);  // $ForEachAnimationGraph@UAddRagdollToWorldFunctor@RagdollSystemUtils
float TESObjectREFR_GetRelevantWaterHeight(Obj);  // GetRelevantWaterHeight@TESObjectREFR
void bhkCharacterController_SetBumperEnabled(Obj, bool);  // SetBumperEnabled@bhkCharacterController
void PlayerCharacter_DoShow1stPerson(Obj, bool);  // DoShow1stPerson@PlayerCharacter
void Actor_ConfigureFlightActionCollision(Obj, bool);  // ConfigureFlightActionCollision@Actor
Obj TESObjectREFR_Get3D(Obj);  // Get3D@TESObjectREFR
void ProcessLists_AddTempEffectNow(Obj, Obj);  // AddTempEffectNow@ProcessLists
void ProcessLists_RemoveTempEffectNow(Obj, Obj);  // RemoveTempEffectNow@ProcessLists
void TESObjectREFR_Disable(Obj);  // Disable@TESObjectREFR
bool KillHighProcessActor(U32*);  // KillHighProcessActor@?A0x67517ecc
void TESObjectREFR_MoveRefToNewSpace(Obj, Obj, Obj);  // MoveRefToNewSpace
void AIProcess_DoUpdate3dModel(Obj, Obj, U16);  // DoUpdate3dModel@AIProcess
void TutorialMenu_OpenTutorialMenu(U32);  // OpenTutorialMenu@TutorialMenu
void Actor_DoRemovePerk(Obj, Obj, bool);  // DoRemovePerk@Actor
void MagicUtilities_SendSwitchRaceComplete(Obj);  // SendSwitchRaceComplete@MagicUtilities
void TESWaterSystem_UpdateActorInWater(Obj, ActorHandle, bool);  // UpdateActorInWater@TESWaterSystem
bool Actor_Disarm(Actor*, Actor*);  // Disarm@Actor
void Actor_DoWeaponKillForce_Actor_Combat(Obj, Obj, bool);  // DoWeaponKillForce@Actor
Obj HitData_scalar_deleting_dtor(Obj, U32);  // _GHitData
void Actor_RemoveSpell(Obj, Obj);  // RemoveSpell@Actor
void MagicTarget_Dispel_BSPointerHandle(Obj, Obj, ActorHandle, Obj);  // Dispel@MagicTarget
void BGSPerk_ApplyPerk(Obj, Obj, U8, U8);  // ApplyPerk@BGSPerk
void bhkWorld_KillHavok(Obj, bool);  // KillHavok@bhkWorld
Obj ExtraDataList_GetBoneScaleMap(const ExtraDataList&);  // GetBoneScaleMap@ExtraDataList
void BSVisit_TraverseScenegraphAVObjects_lambda_046e47ec(Obj, Obj*);
Obj BGSTextureSet_CreateShaderTextureSet(Obj);  // CreateShaderTextureSet@BGSTextureSet
void BSShaderProperty_MakeUnique(Obj);  // MakeUnique@BSShaderProperty
Obj NiPointer_BSTextureSet_operator_assign_TaskQueueInterface(Obj, Obj);  // 4?$NiPointer@VBSTextureSet
void BSLightingShaderProperty_LoadTextureSet(Obj, U32);  // LoadTextureSet@BSLightingShaderProperty
void BSLightingShaderProperty_MakeValidForRendering(Obj, Obj);  // MakeValidForRendering@BSLightingShaderProperty
// src: PC_PDB_2019 VatsEffectControl members, destructor at 0x1401ec4d0.
// Only the target owner, not the target, is one pointer.
class VatsEffectTarget;
template<> class BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> {
public:
	VatsEffectTarget* pPtr;
	~BSTSmartPointer();
};
typedef BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> VatsTargetPtr;
class VatsEffectControl {
public:
	static void Enable(bool,bool);
	static void Disable(bool);
	static void AddTarget(const VatsTargetPtr&);
	static void AddOcclusionQuery(const VatsTargetPtr&);
	static void AddEffectOccluder(const NiPointer<NiAVObject>&);
};
void TintScenegraph(Obj, const NiColorA&);  // TintScenegraph
void UnTintScenegraph(Obj);  // UnTintScenegraph
Obj TESForm_GetFormByNumericID(U32);  // GetFormByNumericID@TESForm
Obj BGSStoryTeller_GetRunningQuestTopicInfo(Obj, U32, U32, Obj, Obj, Obj, Obj, Obj);  // GetRunningQuestTopicInfo@BGSStoryTeller
bool AIProcess_ProcessGreet_DIALOGUE_TYPE(Obj, Obj, U32, U32, Obj, Obj, bool, bool, bool, bool);  // ProcessGreet@AIProcess
void Actor_StartGreetingPlayer(Obj, Obj, bool);  // StartGreetingPlayer@Actor
bool PlayerCharacter_IsSleepingorResting(Obj);  // IsSleepingorResting@PlayerCharacter
void PlayerCharacter_InterruptSleep(Obj);  // InterruptSleep@PlayerCharacter
void ProcessLists_RemoveActorFromTempChangeList(Obj, Obj);  // RemoveActorFromTempChangeList@ProcessLists
void AIProcess_SetIsAggressor(Obj, bool);  // SetByteBitAtDEMask4
bool Actor_IsInCombatantFaction(Obj);  // IsInCombatantFaction@Actor
Obj Actor_GetCrimeTrackingFaction(Obj);  // GetCrimeTrackingFaction@Actor
void Actor_SetPlayerResistingArrest(Obj, bool, Obj);  // SetPlayerResistingArrest@Actor
bool CombatController_IsActoraCombatTarget(Obj, Obj);  // IsActoraCombatTarget@CombatController
void AIProcess_EnterCombat(Obj, Obj, Obj, Obj);  // EnterCombat@AIProcess
void CombatController_SetInactive(Obj, bool);  // SetInactive@CombatController
Obj operator_new(U64);  // 2@YAPEAX_K@Z
Obj CombatTargetSelectorPreferred_ctor(Obj, Obj, Obj, U32);  // 0CombatTargetSelectorPreferred
void CombatController_SetDefaultTargetSelector(Obj, Obj);  // SetDefaultTargetSelector@CombatController
Obj AIProcess_GetCurrentPackageSpell(Obj);  // GetCurrentPackageSpell@AIProcess
void MagicCaster_CastSpell(Obj, Obj, Obj, bool);  // CastSpell@MagicCaster
void PlayerCharacter_PassTime(Obj, U32, bool);  // PassTime@PlayerCharacter
bool BSInputEnableManager_UserEventEnabled(Obj, U32);  // UserEventEnabled@BSInputEnableManager
bool PlayerControls_DoAction(Obj, U32, U32);  // DoAction@PlayerControls
void PipboyManager_OnPipboyOpenAnim(Obj);  // OnPipboyOpenAnim@PipboyManager
void PipboyManager_OnPipboyOpenAnimFailed(Obj);  // OnPipboyOpenAnimFailed@PipboyManager
void PipboyManager_OnPipboyCloseAnim(Obj);  // OnPipboyCloseAnim@PipboyManager
void PipboyManager_OnPipboyCloseAnimFailed(Obj);  // OnPipboyCloseAnimFailed@PipboyManager
void PlayerCharacter_TogglePipboyLight(Obj);  // TogglePipboyLight@PlayerCharacter
void VATS_SetMagicTimeSlowdown(Obj, float, float);  // SetMagicTimeSlowdown@VATS
void LooksMenu_ThrowPick();  // ThrowPick@LooksMenu
void PowerArmor_SyncFurnitureVisualsToInventory(Obj, bool, Obj, bool);  // SyncFurnitureVisualsToInventory@PowerArmor
void Actor_AddFollower(Actor*, Actor*, float);  // AddFollower@Actor
void AIProcess_CallforHelpQueued(Obj, Obj, Obj);  // CallforHelpQueued@AIProcess
typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;
void MagicTarget_HandleAddActiveEffect(Obj, const ActiveEffectPtr&);  // HandleAddActiveEffect@MagicTarget
void MagicTarget_HandleRemoveActiveEffect(Obj, const ActiveEffectPtr&);  // HandleRemoveActiveEffect@MagicTarget
class MagicTarget;
void MagicTarget_HandleTransferEffect(MagicTarget*, const ActiveEffectPtr&, MagicTarget&);  // HandleTransferEffect@MagicTarget
class MagicItem;
void MagicTarget_SetDisplacementSpell(MagicTarget*, MagicItem*, MagicItem*);  // SetDisplacementSpell@MagicTarget
void AnimationObjects_Loaded(Obj, Obj, bool);  // Loaded@AnimationObjects
Obj TESObjectREFR_GetExtraData(Obj, U8);  // GetExtraData@TESObjectREFR
bool TESObjectREFR_IsCellAttached(Obj);
void BreakableFXManager_RequestParticleFX(U32, Obj);  // RequestParticleFX@BreakableFXManager
namespace BSFaceGenUtils { void ReplaceHeadPartOnActor(Actor*,BGSHeadPart*,BGSHeadPart*); }  // ReplaceHeadPartOnActor@BSFaceGenUtils
void TESObjectREFR_RebuildBendableSpline(Obj, bool, Obj);  // RebuildBendableSpline@TESObjectREFR
void Workshop_GetLoadedCounts(U32*, U32*);  // GetLoadedCounts@Workshop
void ConsoleLog_PrintLine(Obj, const char*, ...);  // PrintLine@ConsoleLog
void Actor_AttackedBy(Obj, Obj, Obj, Obj);  // AttackedBy@Actor
void TESObjectREFR_SetLightState(Obj, Obj, bool);  // SetLightState@TESObjectREFR
void TESObjectREFR_AddLight(Obj);  // AddLight@TESObjectREFR
void TESObjectREFR_RemoveLight(Obj, bool);  // RemoveLight@TESObjectREFR
void Projectile_CombatHit(Obj, Obj);  // CombatHit@Projectile
void BGSModelMaterialSwap_Apply(Obj, Obj, float, float, Obj);  // Apply@BGSModelMaterialSwap
void Main_ForceUpgradeTextures(Obj, bool, bool);  // ForceUpgradeTextures@Main
void MagicCaster_ProcessQuickRelease(Obj, Obj);  // ProcessQuickRelease@MagicCaster
namespace Workshop {
	void Repair(TESObjectREFR&);
	void HandleReferenceEvent(TESObjectREFR&, TESObjectREFR&, bool);
}
void Workshop_HandleReferenceDestructionEvent(Obj, Obj, bool, bool);  // HandleReferenceDestructionEvent@Workshop
bool Workshop_QEnabled();  // QEnabled@Workshop
void Workshop_RefillSharedWorkshopContainer();  // RefillSharedWorkshopContainer@Workshop
Obj BSFixedString_ctor_char(Obj, Obj);  // 0BSFixedString
void PlayerCamera_StartAnimatedMode(Obj, Obj, bool);  // StartAnimatedMode@PlayerCamera
void BSFixedString_dtor(Obj);  // 1BSFixedString
void operator_delete_array(Obj);  // _V@YAXPEAX@Z
void Actor_StopInteractingQuick(Obj, bool, bool, bool);  // StopInteractingQuick@Actor
void ProcessLists_AlertActorsToDoorOpen(Obj, Obj);  // AlertActorsToDoorOpen@ProcessLists
void Actor_ProcessScriptedEquip(Obj, Obj, bool, bool);  // ProcessScriptedEquip@Actor
Obj NiSwitchNode_GetActiveChild(Obj);  // GetActiveChild@NiSwitchNode
struct SceneVisitor {};
U32 BSVisit_TraverseScenegraphAVObjects_lambda_49578dbc(Obj, const SceneVisitor&);
void NiSwitchNode_SetIndex(Obj, U32);  // SetIndex@NiSwitchNode
U32 BSVisit_TraverseScenegraphAVObjects_lambda_93b8699e(Obj, const SceneVisitor&);
void Projectile_Do3DLoaded(Obj);  // Do3DLoaded@Projectile
Obj TESObjectREFR_GetWorldSpace(Obj);  // GetWorldSpace@TESObjectREFR
void TESWorldSpace_RemoveFromSky(Obj, Obj);  // RemoveFromSky@TESWorldSpace
// src: PC_PDB_2019 InventoryInterface::Handle, constructor 0x1401a33e0.
class TESBoundObject;
namespace InventoryInterface {
	class Handle {
	public:
		Handle(ObjectRefHandle, TESBoundObject*);
		Handle(const Handle& arHandle) : iID(arHandle.iID) {}
		U32 iID;
	};
}
void BGSInventoryItemEvent_NotifyOfItemStackUpdated(ObjectRefHandle&, InventoryInterface::Handle);

extern Obj TESObjectREFR_pPlayerRefr;  // pPlayerRefr@TESObjectREFR
extern Obj BSTSingletonSDMBase_pinstanceS_TESWaterSystem, BSTSingletonSDMBase_pinstanceS_BGSDecalManager, pPlayer_2, BSTSingletonSDMBase_pinstanceS_ProcessLists, BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern U8 g_vectorfConstants_2_m128_f32_0[], BSLightingShaderProperty_ms_RTTI[], BSGrassShaderProperty_ms_RTTI[];
extern U32 BSUntypedPointerHandle_21_5_hNull;

struct WorldVisitor {
	Obj world;
	bool processed;
};

extern Obj BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, BSTSingletonSDMBase_pinstanceS_PlayerControls, BSTSingletonSDMBase_pinstanceS_PipboyManager, BSTSingletonSDMBase_pinstanceS_VATS, BSTSingletonSDMBase_pinstanceS_AnimationObjects, BSTSingletonSDMBase_pinstanceS_ConsoleLog, BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern const char str_Workshop_Budget_Details[], str_References_Scrapped_u_Stored_u[], str_Draws_Before_u_After_u_From_Scrap_Store[], str_Triangles_Before_u_After_u_From_Scrap_St[];
extern const float real_7f7fffff;
extern U8 NiSwitchNode_ms_RTTI[];
inline Obj magicTarget(Obj ref) {
	return ref ? vcall<0x3e8, Obj>(ref) : 0;
}
inline void dropActive(Obj effect) {
	if (effect && !_InterlockedDecrement(&field<long>(effect,8))) vcall<0, void>(effect,1u);
}
struct QuickReleaseArgs {
	Obj item;
	Obj target;
	Obj data;
	Obj source;
	U32 value;
	U8 flag;
};

inline void decRef(Obj o) {
	static_cast<TESObjectREFR*>(o)->DecRefCount();
}
inline void decNi(Obj o) {
	static_cast<NiRefObject*>(o)->DecRefCount();
}
inline void incNi(Obj o) {
	_InterlockedIncrement(&field<long>(o, 8));
}

struct ScopedTaskTls {
	U32 previous;
	ScopedTaskTls() : previous(etMemContextS) { etMemContextS = 0x56; }
	~ScopedTaskTls() { etMemContextS = previous; }
};

typedef BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> VatsOccluders;
extern VatsOccluders VatsEffectControl_EffectOccluders;
// src: PC_PDB_2019
// @f4-second-body 0x140b30580
void VatsEffectControl::AddEffectOccluder(const NiPointer<NiAVObject>& object) {
	VatsOccluders& list = VatsEffectControl_EffectOccluders;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list);
	U32 index = list.AddUninitialized(allocator, list.capacity, sizeof(object));
	if (index != ~0u) {
		NiPointer<NiAVObject>* slot = static_cast<NiPointer<NiAVObject>*>(list.data) + index;
		if (slot) new (slot) NiPointer<NiAVObject>(object);
	}
}

// src: TESObjectREFR.h, pParentCell. Both lookups test the ref before invoking this field accessor.
inline TESObjectCELL* parentCell(const TESObjectREFR& target) {
	return target.pParentCell;
}

// src: PC_PDB_2019 0x140d60440
void TaskQueueInterface::TaskUnpackFunc(const BSPackedTask& arTask)
{
	ScopedTaskTls tlsGuard;
	switch (arTask.pTaskDataA[0].iData) {
	case 0:
	case 1:
		return;
	case 65:
		break;
	case 2: {
		NiColor emittanceColor = {arTask.pTaskDataA[2].fData, arTask.pTaskDataA[3].fData, arTask.pTaskDataA[4].fData};
		BSShaderManager_SetEmittanceRecurse(arTask.pTaskDataA[1].pData, emittanceColor);
		break;
	}
	case 28: {
		Obj base = arTask.pTaskDataA[1].pData;
		ObjectRefPtr spref(ObjectRefHandle(arTask.pTaskDataA[2].uiData));
		BGSEquipIndex index = {arTask.pTaskDataA[3].uiData};
		Obj ammo = arTask.pTaskDataA[4].pData;
		Obj data = spref && field<Obj>(spref, 0xe0) == base
			? ExtraDataList_GetInstanceData(field<Obj>(spref, 0x100)) : 0;
		WeaponInstance tempInstance(base, data);
		TESObjectWEAP_Fire(tempInstance, spref, index, ammo, 0);
		break;
	}
	case 27: {
		if (Obj ref = arTask.pTaskDataA[2].pData) {
			switch (arTask.pTaskDataA[1].iData) {
			case 0x1007:
				Script_SetPosBase(ref, arTask.pTaskDataA[3].pcDataA[0], arTask.pTaskDataA[4].fData);
				break;
			case 0x1009:
				Script_SetAngleBase(ref, arTask.pTaskDataA[3].pcDataA[0], arTask.pTaskDataA[4].fData);
				break;
			case 0x109e: {
				Obj other = arTask.pTaskDataA[3].pData;
				Script_MoveToFunctionBase(ref, other, arTask.pTaskDataA[4].fData, arTask.pTaskDataA[5].fData, arTask.pTaskDataA[6].fData);
				if (other) decRef(other);
				break;
			}
			case 0x113c:
				Script_SetScaleBase(ref, arTask.pTaskDataA[3].fData);
				break;
			case 0x1156:
				Script_SetRigidBodyMassBase(ref, arTask.pTaskDataA[3].fData);
				break;
			case 0x116c:
				Script_DamageObjectBase(ref, arTask.pTaskDataA[3].fData);
				break;
			}
			if (ref) decRef(ref);
		}
		break;
	}
	case 3: {
		Obj child = arTask.pTaskDataA[1].pData;
		Obj parentNode = arTask.pTaskDataA[2].pData;
		vcall<0x1d0, void>(parentNode, child, arTask.pTaskDataA[3].bData);
		vcall<0x1c0, void>(child);
		decNi(child);
		decNi(parentNode);
		break;
	}
	case 4: {
		Obj child = arTask.pTaskDataA[1].pData;
		if (Obj fade = fadeNode(child))
			ShadowSceneNode_RemoveObject(BSShaderManager_St[0], fade, true, true);
		NiObjectGarbage_Add(static_cast<NiRefObject*>(child));
		Obj parentNode = field<Obj>(child, 0x28);
		if (parentNode) {
			vcall<0x1e8, void>(parentNode, child);
			Obj fade = fadeNode(parentNode);
			while (parentNode && !fade) {
				parentNode = field<Obj>(parentNode, 0x28);
				if (parentNode)
					fade = fadeNode(parentNode);
			}
			if (parentNode)
				BSFadeNode_UpdateGeomArray(fade, ~0u);
		}
		decNi(child);
		break;
	}
	case 51: {
		Obj node = arTask.pTaskDataA[1].pData;
		if (node) {
			NiObjectGarbage_Add(static_cast<NiRefObject*>(node));
			if (static_cast<U8>(field<U64>(node, 0x108) >> 14) & 1) {
				Obj object = vcall<0x30, Obj>(node);
				if (object) ShadowSceneNode_RemoveObject(BSShaderManager_St[0],object,false,true);
			}
			NiNode_DetachAllChildren(node);
			decNi(node);
		}
		break;
	}
	case 46: {
		Obj object = arTask.pTaskDataA[2].pData;
		BipedAnim_RunBiped3DDetach(arTask.pTaskDataA[1].uiData,object,arTask.pTaskDataA[3].bData);
		decNi(object);
		break;
	}
	case 5: {
		Obj child = arTask.pTaskDataA[1].pData;
		Obj scene = BSShaderManager_St[arTask.pTaskDataA[2].iData];
		NiObjectGarbage_Add(static_cast<NiRefObject*>(child));
		if (scene) {
			if (Obj fade = fadeNode(child))
				ShadowSceneNode_RemoveObject(scene, fade, true, true);
		}
		decNi(child);
		break;
	}
	case 6: {
		Obj target = arTask.pTaskDataA[1].pData;
		Obj hit = arTask.pTaskDataA[2].pData;
		Actor_CreateBlood(target, field<float>(hit, 0x90), hit);
		ActorPtr spaggressor(ActorHandle(field<U32>(hit, 0x40)));
		if (spaggressor)
			Actor_CreateBloodOnWeapon(spaggressor, field<float>(hit, 0x90), hit, target);
		HitData_dtor(hit);
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, hit, false);
		decRef(target);
		break;
	}
	case 7: {
		Obj object = arTask.pTaskDataA[1].pData;
		float damage = arTask.pTaskDataA[2].fData;
		Obj value = arTask.pTaskDataA[3].pData;
		bool flag = arTask.pTaskDataA[4].bData;
		Obj actor = (field<U8>(object, 0x1a) == 0x41) ? object : 0;
		if (actor)
			Actor_DoDamage(actor, damage, 0);
		else if (value)
			TESObjectREFR_DamageObject_ActorValueInfo(object, value, damage, flag);
		else
			TESObjectREFR_DamageObject(object, damage, flag);
		decRef(object);
		break;
	}
	case 49: {
		Obj actor = arTask.pTaskDataA[1].pData;
		Actor_RemovePickedUpObjectFromWorld(actor,arTask.pTaskDataA[2].bData);
		if (actor) decRef(actor);
		break;
	}
	case 8: {
		ActorHandle hact(arTask.pTaskDataA[1].uiData);
		ActorPtr spact(hact);
		if (spact) {
			float amount = arTask.pTaskDataA[2].fData;
			float force = arTask.pTaskDataA[4].fData;
			if (force != 1.0f) {
				NiPoint3 direction = {arTask.pTaskDataA[5].fData, arTask.pTaskDataA[6].fData, arTask.pTaskDataA[7].fData};
				if (Obj process = field<Obj>(spact, 0x300)) {
					AIProcess_SetDeathForce(process, force);
					AIProcess_SetDeathForceDirection(field<Obj>(spact, 0x300), direction);
				}
			}
			vfunc<0x8b8, void (*)(Actor*, Actor*, float, bool, bool)>(spact)(spact,
				ActorPtr(ActorHandle(field<U32>(spact, 0x384))), amount, arTask.pTaskDataA[8].bData, arTask.pTaskDataA[9].bData || Actor_GetRagdollInstant(spact));
		}
		break;
	}
	case 75: {
		Obj lists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
		bool more = true;
		for (U32 i=0; i<field<U32>(lists,0x50) && more; ++i)
		{
			U32* handles = field<U32*>(lists,0x40);
			more = KillHighProcessActor(&handles[i]);
		}
		break;
	}
	case 9: {
		ActorPtr spactor(ActorHandle(arTask.pTaskDataA[1].uiData));
		if (spactor) {
			BGSEquipIndex index = {arTask.pTaskDataA[2].uiData};
			Actor_DoMeleeAttack(spactor, index, arTask.pTaskDataA[3].bData);
		}
		break;
	}
	case 10: {
		Obj actor = arTask.pTaskDataA[1].pData;
		NiPoint3 sourceLocation = {arTask.pTaskDataA[2].fData, arTask.pTaskDataA[3].fData, arTask.pTaskDataA[4].fData};
		if (actor) {
			if (Obj process = field<Obj>(actor, 0x300))
				AIProcess_DoKnockExplosion(process, actor, sourceLocation, arTask.pTaskDataA[5].fData);
			decRef(actor);
		}
		break;
	}
	case 11: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			if (field<Obj>(actor, 0x300) && Actor_CanKnockDown(actor, arTask.pTaskDataA[2].bData))
				AIProcess_KnockParalyze(field<Obj>(actor, 0x300), actor);
			decRef(actor);
		}
		break;
	}
	case 12: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			if (Obj process = field<Obj>(actor, 0x300))
				AIProcess_ClearKnockState(process, actor, arTask.pTaskDataA[2].bData);
			decRef(actor);
		}
		break;
	}
	case 13: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			if (Obj process = field<Obj>(actor, 0x300))
				AIProcess_GetUpFromKnock(process, actor);
			decRef(actor);
		}
		break;
	}
	case 14: {
		ActorPtr spactor(ActorHandle(arTask.pTaskDataA[1].uiData));
		Obj hit = arTask.pTaskDataA[2].pData;
		if (spactor && field<Obj>(spactor, 0xf0))
			Actor_DoHitMe(spactor, hit);
		if (hit) {
			HitData_dtor(hit);
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, hit, false);
		}
		break;
	}
	case 15: {
		if (Obj effect = arTask.pTaskDataA[1].pData)
			ActiveEffect_InstantiateHitEffects(effect);
		break;
	}
	case 16: {
		Obj object = arTask.pTaskDataA[1].pData;
		if (object) {
			NiRefObject* world = static_cast<NiRefObject*>(arTask.pTaskDataA[2].pData);
			bool supplied = world != 0;
			if (!world) {
				Obj ref = TESObjectREFR_FindReferenceFor3D(object);
				if (ref) _InterlockedIncrement(&field<long>(ref, 0x28));
				TESObjectCELL* cell = ref ? parentCell(*static_cast<TESObjectREFR*>(ref)) : 0;
				world = cell ? static_cast<NiRefObject*>(TESObjectCELL_GetbhkWorld(cell)) : 0;
				if (ref) decRef(ref);
			}
			if (world) {
				QueuedBipedFilter filterBipedPart = {FilterBipedPartOnAdd_vftable, arTask.pTaskDataA[4].uiData};
				bhkWorld_AddObjects(world, object, true, true, arTask.pTaskDataA[3].uiData, false,
							  filterBipedPart.part == 0x20 ? 0 : &filterBipedPart);
			}
			decNi(object);
			if (supplied)
				world->DecRefCount();
		}
		break;
	}
	case 17: {
		if (Obj object = arTask.pTaskDataA[1].pData) {
			bhkWorld_RemoveObjects(object, true, false);
			releaseNi(object);
		}
		break;
	}
	case 114: {
		Obj object = arTask.pTaskDataA[1].pData;
		AnimationObjects_Loaded(BSTSingletonSDMBase_pinstanceS_AnimationObjects,object,false);
		if (!_InterlockedDecrement(&field<long>(object,0x30)) && object) vcall<0, void>(object,1u);
		break;
	}
	case 18: {
		Obj actor = arTask.pTaskDataA[1].pData;
		WeaponInstance weapon(arTask.pTaskDataA[2].pData, arTask.pTaskDataA[3].pData);
		vcall<0x528, void>(actor, &weapon, arTask.pTaskDataA[4].uiData);
		decRef(actor);
		if (weapon.spInstanceData) _InterlockedDecrement(&field<long>(weapon.spInstanceData, 8));
		break;
	}
	case 19: {
		Obj actor = arTask.pTaskDataA[1].pData;
		vfunc<0x530, void (*)(Obj, const WeaponInstance&, U32, bool)>(actor)(actor, WeaponInstance(arTask.pTaskDataA[2].pData, 0), arTask.pTaskDataA[3].uiData, false);
		decRef(actor);
		break;
	}
	case 20: {
		Obj actor = arTask.pTaskDataA[1].pData;
		vcall<0x8c0, void>(actor, arTask.pTaskDataA[2].pData, arTask.pTaskDataA[3].uiData, arTask.pTaskDataA[4].bData);
		decRef(actor);
		break;
	}
	case 48: {
		Obj light = arTask.pTaskDataA[2].pData;
		BGSEquipIndex index = {arTask.pTaskDataA[3].uiData};
		ActorHandle hact(arTask.pTaskDataA[1].uiData);
		ActorPtr spact(hact);
		if (spact)
			TESObjectREFR_AttachTorch(spact,light,index);
		break;
	}
	case 47: {
		Obj ammo = arTask.pTaskDataA[2].pData;
		BGSEquipIndex index = {arTask.pTaskDataA[3].uiData};
		ActorHandle hact(arTask.pTaskDataA[1].uiData);
		ActorPtr spact(hact);
		if (spact)
			TESObjectREFR_AttachAmmo(spact,ammo,index);
		break;
	}
	case 21: {
		Obj ref = arTask.pTaskDataA[1].pData;
		vcall<0x440, void>(ref, static_cast<Obj>(0), false);
		decRef(ref);
		break;
	}
	case 22: {
		Obj ref = arTask.pTaskDataA[1].pData;
		if (Obj node = vcall<0x460, Obj>(ref)) {
			QueuedUpdateData data = {0.0f, 0, arTask.pTaskDataA[2].uiData, 0, 0};
			NiAVObject_Update(node, &data);
		}
		decRef(ref);
		break;
	}
	case 134: {
		Obj ref = arTask.pTaskDataA[1].pData, root = vcall<0x460, Obj>(ref);
		if (root) {
			Obj node = vcall<0x20, Obj>(root);
			if (node && field<U16>(node,0x132)>0u) {
				Obj child = *field<Obj*>(node,0x128);
				if (IsExactKindOf(child, NiSwitchNode_ms_RTTI) && arTask.pTaskDataA[2].uiData!=field<U32>(child,0x144)) {
					Obj scene = BSShaderManager_St[0];
					Obj before = NiSwitchNode_GetActiveChild(child);
					if (scene && before) {
						SceneVisitor visitor = {};
						BSVisit_TraverseScenegraphAVObjects_lambda_49578dbc(before,visitor);
					}
					NiSwitchNode_SetIndex(child,arTask.pTaskDataA[2].uiData);
					Obj after = NiSwitchNode_GetActiveChild(child);
					if (scene && after) {
						SceneVisitor visitor = {};
						BSVisit_TraverseScenegraphAVObjects_lambda_93b8699e(after,visitor);
					}
				}
			}
			QueuedUpdateData data = {0,0,0,0,0};
			NiAVObject_Update(root,&data);
			vcall<0x1a8, void>(root,&data);
		}
		decRef(ref);
		break;
	}
	case 23: {
		Obj door = arTask.pTaskDataA[1].pData;
		NavMeshObstacleManager_OnDoorOpen(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, door);
		if (door) decRef(door);
		break;
	}
	case 24: {
		Obj door = arTask.pTaskDataA[1].pData;
		NavMeshObstacleManager_OnDoorClose(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, door);
		if (door) decRef(door);
		break;
	}
	case 25: {
		if (Obj actor = arTask.pTaskDataA[1].pData) {
			Actor_DoReset3D(actor, arTask.pTaskDataA[2].bData, arTask.pTaskDataA[3].uiData, arTask.pTaskDataA[4].uiData);
			if (actor) decRef(actor);
		}
		break;
	}
	case 74: {
		Obj ref = arTask.pTaskDataA[1].pData;
		if (ref) {
			TESObjectREFR_Disable(ref);
			decRef(ref);
		}
		break;
	}
	case 76: {
		Obj ref = arTask.pTaskDataA[1].pData;
		if (ref) {
			TESObjectREFR_MoveRefToNewSpace(ref,arTask.pTaskDataA[2].pData,arTask.pTaskDataA[3].pData);
			decRef(ref);
		}
		break;
	}
	case 26: {
		if (Obj ref = arTask.pTaskDataA[1].pData) {
			BGSOpenCloseForm_DoSetOpenState(ref, arTask.pTaskDataA[2].bData, arTask.pTaskDataA[3].bData);
			if (ref) decRef(ref);
		}
		break;
	}
	case 29: {
		Obj actor = arTask.pTaskDataA[1].pData;
		NiPoint3 loc = {arTask.pTaskDataA[2].fData, arTask.pTaskDataA[3].fData, arTask.pTaskDataA[4].fData};
		if (actor && arTask.pTaskDataA[8].pData == field<Obj>(actor, 0xb8)) {
			vcall<0x650, void>(actor, &loc, true);
			Actor_SetHeading_float(actor, arTask.pTaskDataA[5].fData);
			if (arTask.pTaskDataA[6].bData)
				Actor_ForceUpdateCCPitchAndRollUsingNavmesh(actor);
			if (arTask.pTaskDataA[7].bData)
				vcall<0x280, void>(actor, true);
			if (actor) decRef(actor);
		}
		break;
	}
	case 30: {
		Obj actor = arTask.pTaskDataA[1].pData;
		NiPoint3 rot = {arTask.pTaskDataA[2].fData, arTask.pTaskDataA[3].fData, arTask.pTaskDataA[4].fData};
		if (actor) {
			Actor_SetRotation(actor, rot);
			decRef(actor);
		}
		break;
	}
	case 31: {
		NiAVObject* node = static_cast<NiAVObject*>(arTask.pTaskDataA[1].pData);
		U32 preset = arTask.pTaskDataA[2].uiData;
		if (node) {
			bhkNPCollisionObject* collision = bhkUtilFunctions::FindFirstCollisionObject(node);
			if (collision && collision->HasInstance()) {
				CollisionWriteScope scope(bhkNPCollisionObject_GetWorld(collision));
				bhkWorld::SetMotion(node, static_cast<hknpMotionPropertiesId::Preset>(preset), true, arTask.pTaskDataA[3].bData, true);
			}
			decNi(node);
		}
		break;
	}
	case 32: {
		if (NiAVObject* node = static_cast<NiAVObject*>(arTask.pTaskDataA[1].pData)) {
			bhkNPCollisionObject* collision = bhkUtilFunctions::FindFirstCollisionObject(node);
			if (collision && collision->HasInstance()) {
				CollisionWriteScope scope(bhkNPCollisionObject_GetWorld(collision));
				bhkUtilFunctions::SetLayer(node, static_cast<COL_LAYER>(arTask.pTaskDataA[2].uiData));
			}
			decNi(node);
		}
		break;
	}
	case 33: {
		if (bhkNPCollisionObject* collision = static_cast<bhkNPCollisionObject*>(arTask.pTaskDataA[1].pData)) {
			if (collision->HasInstance()) {
				CollisionWriteScope scope(bhkNPCollisionObject_GetWorld(collision));
				vcall<0x180, void>(collision, arTask.pTaskDataA[2].uiData);
			}
			decNi(collision);
		}
		break;
	}
	case 34: {
		if (NiAVObject* node = static_cast<NiAVObject*>(arTask.pTaskDataA[1].pData)) {
			bhkNPCollisionObject* collision = bhkUtilFunctions::FindFirstCollisionObject(node);
			if (collision && collision->HasInstance()) {
				CollisionWriteScope scope(bhkNPCollisionObject_GetWorld(collision));
				bhkUtilFunctions::SetLayerAndGroup(node, static_cast<COL_LAYER>(arTask.pTaskDataA[2].uiData), arTask.pTaskDataA[3].uiData);
			}
			decNi(node);
		}
		break;
	}
	case 35: {
		NiAVObject* node = static_cast<NiAVObject*>(arTask.pTaskDataA[1].pData);
		float massScale = arTask.pTaskDataA[2].fData;
		if (node) {
			bhkNPCollisionObject* collision = bhkUtilFunctions::FindFirstCollisionObject(node);
			CollisionWriteScope scope(collision ? bhkNPCollisionObject_GetWorld(collision) : 0);
			bhkUtilFunctions::ScaleDynamicMass(node, massScale);
			decNi(node);
		}
		break;
	}
	case 36: {
		NiPoint3 location = {arTask.pTaskDataA[2].fData,arTask.pTaskDataA[3].fData,arTask.pTaskDataA[4].fData};
		BGSWaterCollisionManager_PlaySplashEffects(arTask.pTaskDataA[1].fData,location);
		break;
	}
	case 37: {
		NiPoint3 location = {arTask.pTaskDataA[2].fData,arTask.pTaskDataA[3].fData,arTask.pTaskDataA[4].fData};
		TESWaterSystem_AddRipple(BSTSingletonSDMBase_pinstanceS_TESWaterSystem,location,arTask.pTaskDataA[1].fData);
		break;
	}
	case 38: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			Actor_DoTriggerPain(actor,arTask.pTaskDataA[2].bData,arTask.pTaskDataA[3].bData);
			decRef(actor);
		}
		break;
	}
	case 39: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			Actor_DoApplyCriticalStage(actor);
			decRef(actor);
		}
		break;
	}
	case 40: {
		Obj actor = arTask.pTaskDataA[1].pData;
		vcall<0x558, void>(actor,false);
		decRef(actor);
		break;
	}
	case 44: {
		Obj actor = arTask.pTaskDataA[1].pData;
		vcall<0x428, void>(actor);
		decRef(actor);
		break;
	}
	case 41: {
		Obj ref = arTask.pTaskDataA[1].pData, object = arTask.pTaskDataA[2].pData;
		vcall<0x420, void>(ref,object);
		releaseNi(object);
		decRef(ref);
		break;
	}
	case 64: {
		Obj ref = arTask.pTaskDataA[1].pData;
		if (ref) {
			TESObjectREFR_AttachEnchantmentVisuals(ref,0,0,0);
			decRef(ref);
		}
		break;
	}
	case 42: {
		Obj actor = arTask.pTaskDataA[1].pData;
		Obj controller = Actor_GetCharController(actor);
		if (controller) {
			bhkCharacterController_SetPosition_NiPoint3A(controller,part(actor,0xd0));
			vcall<0x1d0, void>(controller,g_vectorfConstants_2_m128_f32_0);
			field<U32>(controller,0x300) &= ~0x80u;
			field<U32>(controller,0x328) = 0;
			if (arTask.pTaskDataA[2].bData) {
				bhkCharacterController_SetNoSim(controller,false);
				bhkCharacterController_ClearPreviousStepCachedData(controller);
			}
		}
		decRef(actor);
		break;
	}
	case 43: {
		Obj actor = arTask.pTaskDataA[1].pData, world = arTask.pTaskDataA[2].pData;
		Obj controller = Actor_GetCharController(actor);
		if (controller) bhkCharacterController_SetWorld(controller,world);
		decRef(actor);
		releaseNi(world);
		break;
	}
	case 68: {
		Obj actor = arTask.pTaskDataA[1].pData, controller = Actor_GetCharController(actor);
		if (controller) {
			float height = TESObjectREFR_GetRelevantWaterHeight(actor);
			bhkCharacterController_SetBumperEnabled(controller,arTask.pTaskDataA[2].bData);
			Obj state = field<Obj>(actor,0xf0);
			if (state && height>field<float>(state,0x18)) field<float>(state,0x18) = height;
		}
		decRef(actor);
		break;
	}
	case 85: {
		Obj spell = arTask.pTaskDataA[2].pData;
		ActorHandle htargetActor(arTask.pTaskDataA[1].uiData);
		ActorPtr sptargetActor(htargetActor);
		if (sptargetActor)
			Actor_RemoveSpell(sptargetActor,spell);
		break;
	}
	case 86: {
		Obj spell = arTask.pTaskDataA[2].pData;
		ActorHandle htargetActor(arTask.pTaskDataA[1].uiData);
		ActorPtr sptargetActor(htargetActor);
		if (sptargetActor)
			MagicTarget_Dispel_BSPointerHandle(part(sptargetActor,0x110),spell,BSUntypedPointerHandle_21_5_hNull,0);
		break;
	}
	case 113: {
		MagicItem* spell = static_cast<MagicItem*>(arTask.pTaskDataA[2].pData);
		ActorHandle htargetActor(arTask.pTaskDataA[1].uiData);
		ActorPtr sptargetActor(htargetActor);
		Obj target = magicTarget(sptargetActor);
		if (target) MagicTarget_SetDisplacementSpell(static_cast<MagicTarget*>(target),spell,field<MagicItem*>(spell,0x1b0));
		break;
	}
	case 115: {
		ObjectRefHandle hcasterRef(arTask.pTaskDataA[1].uiData);
		ObjectRefPtr spcasterRef(hcasterRef);
		if (spcasterRef) {
			Obj extra = TESObjectREFR_GetExtraData(spcasterRef,0x31);
			if (extra && TESObjectREFR_IsCellAttached(spcasterRef)) vcall<8, void>(part(extra,0x18),arTask.pTaskDataA[2].fData);
		}
		break;
	}
	case 126: {
		ObjectRefHandle hcasterRef(arTask.pTaskDataA[1].uiData);
		ObjectRefPtr spcasterRef(hcasterRef);
		if (spcasterRef) {
			Obj caster = vcall<0x3e0, Obj>(spcasterRef,3);
			if (caster) {
				ObjectRefHandle htargetRef(arTask.pTaskDataA[3].uiData);
				ObjectRefPtr sptargetRef(htargetRef);
				QuickReleaseArgs params;
				params.item = arTask.pTaskDataA[2].pData;
				params.target = sptargetRef;
				params.data = arTask.pTaskDataA[4].pData;
				params.flag = arTask.pTaskDataA[5].bData;
				params.source = arTask.pTaskDataA[6].pData;
				params.value = arTask.pTaskDataA[7].uiData;
				MagicCaster_ProcessQuickRelease(caster,&params);
			}
		}
		break;
	}
	case 118: {
		ObjectRefHandle href(arTask.pTaskDataA[1].uiData);
		ObjectRefPtr spref(href);
		Obj shape = arTask.pTaskDataA[3].pData;
		if (spref) TESObjectREFR_RebuildBendableSpline(spref,arTask.pTaskDataA[2].bData,shape);
		releaseNi(shape);
		break;
	}
	case 125: {
		ObjectRefHandle href(arTask.pTaskDataA[1].uiData);
		ObjectRefPtr spref(href);
		if (spref)
			Workshop::Repair(*spref);
		break;
	}
	case 127: {
		ObjectRefHandle hworkshop(arTask.pTaskDataA[1].uiData);
		ObjectRefPtr spworkshop(hworkshop);
		ObjectRefHandle href(arTask.pTaskDataA[2].uiData);
		ObjectRefPtr spref(href);
		if (spworkshop && spref) Workshop::HandleReferenceEvent(*spworkshop,*spref,arTask.pTaskDataA[3].bData);
		break;
	}
	case 128: {
		ObjectRefHandle hworkshop(arTask.pTaskDataA[1].uiData);
		ObjectRefPtr spworkshop(hworkshop);
		ObjectRefHandle href(arTask.pTaskDataA[2].uiData);
		ObjectRefPtr spref(href);
		if (spworkshop && spref) Workshop_HandleReferenceDestructionEvent(spworkshop,spref,arTask.pTaskDataA[3].bData,arTask.pTaskDataA[4].bData);
		break;
	}
	case 129: if (Workshop_QEnabled()) Workshop_RefillSharedWorkshopContainer(); break;
	case 119: {
		U32 drawsAfter = 0, trianglesAfter = 0;
		Workshop_GetLoadedCounts(&drawsAfter,&trianglesAfter);
		U32 a = arTask.pTaskDataA[1].uiData, b = arTask.pTaskDataA[2].uiData, c = arTask.pTaskDataA[3].uiData, d = arTask.pTaskDataA[4].uiData;
		ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,str_Workshop_Budget_Details);
		ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,str_References_Scrapped_u_Stored_u,c,d);
		ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,str_Draws_Before_u_After_u_From_Scrap_Store,a,drawsAfter,a-drawsAfter);
		ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,str_Triangles_Before_u_After_u_From_Scrap_St,b,trianglesAfter,b-trianglesAfter);
		break;
	}
	case 50: {
		Obj actor = arTask.pTaskDataA[1].pData;
		Actor_HandleCastingAudioVisuals(actor,arTask.pTaskDataA[2].uiData,arTask.pTaskDataA[3].bData,arTask.pTaskDataA[4].bData);
		decRef(actor);
		break;
	}
	case 52:
		ShaderReferenceEffect_QueuedClear(arTask);
		releaseNi(arTask.pTaskDataA[4].pData);
		break;
	case 53: {
		Obj sky = Sky_GetInstance();
		Sky_ForceWeather(sky,arTask.pTaskDataA[1].pData,arTask.pTaskDataA[2].bData);
		break;
	}
	case 54:
		Hazard_QueuedClear(arTask);
		break;
	case 55: {
		HazardHandle hHazard(arTask.pTaskDataA[1].uiData);
		HazardPtr sphazard(hHazard);
		if (sphazard)
			Hazard_HandleInitializeHazard3D(sphazard);
		break;
	}
	case 56: {
		HazardHandle hHazard(arTask.pTaskDataA[1].uiData);
		HazardPtr sphazard(hHazard);
		if (sphazard)
			Hazard_AttachLight(sphazard);
		break;
	}
	case 57: {
		HazardHandle hHazard(arTask.pTaskDataA[1].uiData);
		HazardPtr sphazard(hHazard);
		if (sphazard)
			Hazard_UpdateLight(sphazard,arTask.pTaskDataA[2].fData);
		break;
	}
	case 58: {
		HazardHandle hHazard(arTask.pTaskDataA[1].uiData);
		HazardPtr sphazard(hHazard);
		if (sphazard)
			Hazard_DetachLight(sphazard);
		break;
	}
	case 59:
		if (arTask.pTaskDataA[1].pData) vcall<0x90, void>(arTask.pTaskDataA[1].pData);
		break;
	case 60: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			Actor_SetFlyState(actor,arTask.pTaskDataA[2].uiData);
			decRef(actor);
		}
		break;
	}
	case 61: BGSDecalManager_DoRemoveDecal(BSTSingletonSDMBase_pinstanceS_BGSDecalManager,arTask.pTaskDataA[1].uiData,arTask.pTaskDataA[2].bData); break;
	case 62: BGSDecalManager_RemoveAllDecals_bool(BSTSingletonSDMBase_pinstanceS_BGSDecalManager,arTask.pTaskDataA[1].bData); break;
	case 63: BGSDecalManager_AddDecalEmitter(BSTSingletonSDMBase_pinstanceS_BGSDecalManager,arTask.pTaskDataA[1].pData); break;
	case 66: {
		Obj actor = arTask.pTaskDataA[1].pData, world = arTask.pTaskDataA[2].pData;
		if (actor) {
			if (!world || field<U32>(world,8)>1) {
				WorldVisitor setWorldFunc = {world,false};
				IAnimationGraphManagerHolder_ForEachAnimationGraph_SetPhysicsWorldFunctor(part(actor,0x48),&setWorldFunc);
			}
			decRef(actor);
		}
		releaseNi(world);
		break;
	}
	case 67: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			bool addRagdollToWorldFunctor = false;
			IAnimationGraphManagerHolder_ForEachAnimationGraph_AddRagdollToWorldFunctor(part(actor,0x48),&addRagdollToWorldFunctor);
			decRef(actor);
		}
		break;
	}
	case 69: PlayerCharacter_DoShow1stPerson(pPlayer_2,arTask.pTaskDataA[1].bData); break;
	case 70: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			Actor_ConfigureFlightActionCollision(actor,arTask.pTaskDataA[2].bData);
			decRef(actor);
		}
		break;
	}
	case 71: {
		Obj drawsAfter = arTask.pTaskDataA[2].pData, trianglesAfter = arTask.pTaskDataA[3].pData;
		Obj left = arTask.pTaskDataA[4].pData, right = arTask.pTaskDataA[5].pData;
		Obj node1 = drawsAfter ? TESObjectREFR_Get3D(drawsAfter) : 0;
		retainNi(node1);
		Obj node2 = trianglesAfter ? TESObjectREFR_Get3D(trianglesAfter) : 0;
		retainNi(node2);
		TESObjectCELL* cell = drawsAfter ? parentCell(*static_cast<TESObjectREFR*>(drawsAfter)) : 0;
		if (cell) TESObjectCELL_GetbhkWorld(cell);
		if (drawsAfter) decRef(drawsAfter);
		if (trianglesAfter) decRef(trianglesAfter);
		releaseNi(left);
		releaseNi(right);
		releaseNi(node2);
		releaseNi(node1);
		break;
	}
	case 72: {
		Obj effect = arTask.pTaskDataA[1].pData;
		if (effect) ProcessLists_AddTempEffectNow(BSTSingletonSDMBase_pinstanceS_ProcessLists,effect);
		releaseNi(effect);
		break;
	}
	case 73: {
		Obj effect = arTask.pTaskDataA[1].pData;
		if (effect) ProcessLists_RemoveTempEffectNow(BSTSingletonSDMBase_pinstanceS_ProcessLists,effect);
		releaseNi(effect);
		break;
	}
	case 78: {
		Obj effect = arTask.pTaskDataA[1].pData;
		if (effect) {
			ProcessLists_RemoveTempEffectNow(BSTSingletonSDMBase_pinstanceS_ProcessLists,effect);
			vcall<0x150, void>(effect);
			decNi(effect);
		}
		break;
	}
	case 77: {
		Obj actor = arTask.pTaskDataA[1].pData, process = field<Obj>(actor,0x300);
		if (process) AIProcess_DoUpdate3dModel(process,actor,arTask.pTaskDataA[2].psDataA[0]);
		if (actor) decRef(actor);
		break;
	}
	case 96: {
		ActorHandle hactor(arTask.pTaskDataA[2].uiData);
		ActorPtr spactor(hactor);
		if (spactor) {
			Obj topic = 0;
			if (arTask.pTaskDataA[1].uiData) {
				topic = TESForm_GetFormByNumericID(arTask.pTaskDataA[1].uiData);
				if (!topic || field<U8>(topic,0x1a)!=0x4f)
					topic = 0;
			}
			if (BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller,DT_MISCELLANEOUS,DST_MISC_GREETING,pPlayer_2,spactor,0,0,0) &&
					(!topic || field<U16>(field<Obj>(topic,0x20),0x32)==0x58)) {
				Obj process = field<Obj>(pPlayer_2,0x300);
				if (!AIProcess_ProcessGreet_DIALOGUE_TYPE(process,pPlayer_2,DT_MISCELLANEOUS,DST_MISC_GREETING,spactor,0,false,false,false,false))
					Actor_StartGreetingPlayer(spactor,topic,false);
			} else Actor_StartGreetingPlayer(spactor,0,false);
		}
		break;
	}
	case 97: {
		ActorPtr spactor(ActorHandle(arTask.pTaskDataA[1].uiData));
		ActorPtr sptarget(ActorHandle(arTask.pTaskDataA[2].uiData));
		bool preferred = arTask.pTaskDataA[3].bData;
		if (spactor && sptarget) {
			if (sptarget==TESObjectREFR_pPlayerRefr && PlayerCharacter_IsSleepingorResting(pPlayer_2)) {
				PlayerCharacter_InterruptSleep(pPlayer_2);
				ProcessLists_RemoveActorFromTempChangeList(BSTSingletonSDMBase_pinstanceS_ProcessLists,spactor);
			}
			bool change = false;
			if (!field<NiTFlags<U32, Actor> >(spactor,0x2d0).GetBit(1u << 30)) {
				change = true;
				if (field<Obj>(spactor,0x300)) AIProcess_SetIsAggressor(field<Obj>(spactor,0x300),change);
			}
			if (sptarget==TESObjectREFR_pPlayerRefr && !Actor_IsInCombatantFaction(spactor) && !change)
				Actor_SetPlayerResistingArrest(spactor,true,Actor_GetCrimeTrackingFaction(spactor));
			Obj& combat = field<Obj>(spactor,0x328);
			Obj& process = field<Obj>(spactor,0x300);
			if ((!combat || !CombatController_IsActoraCombatTarget(combat,sptarget)) && process) {
				AIProcess_EnterCombat(process,spactor,sptarget,0);
				AIProcess_SetIsAggressor(process,change);
				Obj current = field<Obj>(spactor,0x328);
				if (current) CombatController_SetInactive(current,false);
			}
			if (combat) {
				if (preferred) {
					Obj memory = operator_new(0x38);
					Obj selector = memory ? CombatTargetSelectorPreferred_ctor(memory,combat,sptarget,1) : 0;
					CombatController_SetDefaultTargetSelector(combat,selector);
				}
				if (AIProcess_GetCurrentPackageSpell(process)) {
					Obj caster = vcall<0x3e0, Obj>(spactor,4);
					if (caster) MagicCaster_CastSpell(caster,AIProcess_GetCurrentPackageSpell(process),spactor,false);
				}
			}
		}
		break;
	}
	case 98: {
		ActorPtr spactor(ActorHandle(arTask.pTaskDataA[1].uiData));
		if (spactor)
			vcall<0x800, void>(spactor);
		break;
	}
	case 99: {
		ActorPtr spactor(ActorHandle(arTask.pTaskDataA[1].uiData));
		Obj action = arTask.pTaskDataA[2].pData;
		if (spactor && field<Obj>(spactor,0x328) && action)
			vcall<8, void>(action,field<Obj>(spactor,0x328));
		if (action) vcall<0, void>(action,1u);
		break;
	}
	case 79: TutorialMenu_OpenTutorialMenu(arTask.pTaskDataA[1].uiData); break;
	case 80: {
		ActorHandle hact(arTask.pTaskDataA[3].uiData);
		ActorPtr spowner(hact);
		if (spowner)
			Actor_DoRemovePerk(spowner,arTask.pTaskDataA[1].pData,arTask.pTaskDataA[2].bData);
		break;
	}
	case 87: {
		ActorHandle hact(arTask.pTaskDataA[1].uiData);
		ActorPtr spowner(hact);
		if (spowner) {
			if (arTask.pTaskDataA[2].pData) BGSPerk_ApplyPerk(arTask.pTaskDataA[2].pData,spowner,arTask.pTaskDataA[3].bData,arTask.pTaskDataA[4].bData);
		}
		break;
	}
	case 81: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) MagicUtilities_SendSwitchRaceComplete(actor);
		decRef(actor);
		break;
	}
	case 82: {
		TESWaterSystem_UpdateActorInWater(BSTSingletonSDMBase_pinstanceS_TESWaterSystem,arTask.pTaskDataA[1].uiData,arTask.pTaskDataA[2].bData);
		break;
	}
	case 83: {
		ActorHandle htarget(arTask.pTaskDataA[1].uiData);
		ActorHandle hattacker(arTask.pTaskDataA[2].uiData);
		ActorPtr sptarget(htarget);
		if (sptarget) {
			ActorPtr spattacker(hattacker);
			Actor_Disarm(sptarget,spattacker);
		}
		break;
	}
	case 84: {
		Obj hit = arTask.pTaskDataA[1].pData;
		ActorPtr spagressor(ActorHandle(field<U32>(hit,0x40)));
		if (spagressor) Actor_DoWeaponKillForce_Actor_Combat(spagressor,hit,arTask.pTaskDataA[2].bData);
		HitData_scalar_deleting_dtor(hit,1);
		break;
	}
	case 90: {
		Obj node = arTask.pTaskDataA[1].pData, set = arTask.pTaskDataA[2].pData, prop = field<Obj>(node,0x138);
		if (prop && (IsExactKindOf(prop,BSLightingShaderProperty_ms_RTTI) || IsExactKindOf(prop,BSGrassShaderProperty_ms_RTTI))) {
			Obj replacement = BGSTextureSet_CreateShaderTextureSet(set);
			BSShaderProperty_MakeUnique(prop);
			Obj material = field<Obj>(prop,0x58);
			NiPointer_BSTextureSet_operator_assign_TaskQueueInterface(part(material,0x78),replacement);
			vcall<0x50, void>(material);
			BSLightingShaderProperty_LoadTextureSet(prop,0);
			BSLightingShaderProperty_MakeValidForRendering(prop,node);
		}
		releaseNi(node);
		break;
	}
	case 88: {
		Obj world = arTask.pTaskDataA[1].pData;
		if (world) bhkWorld_KillHavok(world,true);
		releaseNi(world);
		break;
	}
	case 89: {
		Obj tree = arTask.pTaskDataA[1].pData;
		ActorHandle hactor(arTask.pTaskDataA[2].uiData);
		ActorPtr spactor(hactor);
		if (spactor) {
			Obj map = ExtraDataList_GetBoneScaleMap(QExtra(spactor));
			if (map) {
				Obj scale = map;
				BSVisit_TraverseScenegraphAVObjects_lambda_046e47ec(tree,&scale);
			}
		}
		decNi(tree);
		break;
	}
	case 91:
		if (pPlayer_2) {
			Obj model = vcall<0x458, Obj>(pPlayer_2,arTask.pTaskDataA[1].bData);
			if (model) vcall<0x168, void>(model,arTask.pTaskDataA[2].bData);
		}
		break;
	case 92: {
		VatsTargetPtr sptaskTarget = {static_cast<VatsEffectTarget*>(arTask.pTaskDataA[1].pData)};
		if (sptaskTarget.pPtr) _InterlockedIncrement(&field<long>(sptaskTarget.pPtr,0));
		if (sptaskTarget.pPtr) {
			VatsEffectControl::AddTarget(sptaskTarget);
			_InterlockedDecrement(&field<long>(sptaskTarget.pPtr,0));
		}
		NiAVObject* occluder = static_cast<NiAVObject*>(arTask.pTaskDataA[2].pData);
		if (occluder) {
			VatsEffectControl::AddEffectOccluder(occluder);
			occluder->DecRefCount();
		}
		VatsEffectControl::Enable(false,false);
		break;
	}
	case 93: {
		VatsTargetPtr sptaskTarget = {static_cast<VatsEffectTarget*>(arTask.pTaskDataA[1].pData)};
		if (sptaskTarget.pPtr) _InterlockedIncrement(&field<long>(sptaskTarget.pPtr,0));
		if (sptaskTarget.pPtr) {
			VatsEffectControl::AddOcclusionQuery(sptaskTarget);
			_InterlockedDecrement(&field<long>(sptaskTarget.pPtr,0));
		}
		break;
	}
	case 94: VatsEffectControl::Disable(true); break;
	case 95: {
		Obj node = arTask.pTaskDataA[1].pData;
		if (node) {
			NiColorA color = {arTask.pTaskDataA[2].fData,arTask.pTaskDataA[3].fData,arTask.pTaskDataA[4].fData,arTask.pTaskDataA[5].fData};
			if (color.a>0) TintScenegraph(node,color);
			else UnTintScenegraph(node);
			decNi(node);
		}
		break;
	}
	case 100: PlayerCharacter_PassTime(pPlayer_2,100,arTask.pTaskDataA[1].bData); break;
	case 101:
		if (BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager,0x100) && PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls,arTask.pTaskDataA[1].uiData,ActionInput::AP_TRY))
			PipboyManager_OnPipboyOpenAnim(BSTSingletonSDMBase_pinstanceS_PipboyManager);
		else PipboyManager_OnPipboyOpenAnimFailed(BSTSingletonSDMBase_pinstanceS_PipboyManager);
		break;
	case 102:
		if (PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls,DO_ACTION_PIPBOY_CLOSE,ActionInput::AP_TRY)) PipboyManager_OnPipboyCloseAnim(BSTSingletonSDMBase_pinstanceS_PipboyManager);
		else PipboyManager_OnPipboyCloseAnimFailed(BSTSingletonSDMBase_pinstanceS_PipboyManager);
		break;
	case 103: PlayerCharacter_TogglePipboyLight(pPlayer_2); break;
	case 104: VATS_SetMagicTimeSlowdown(BSTSingletonSDMBase_pinstanceS_VATS,arTask.pTaskDataA[1].fData,arTask.pTaskDataA[2].fData); break;
	case 105: LooksMenu_ThrowPick(); break;
	case 106: {
		Obj furniture = arTask.pTaskDataA[1].pData;
		if (furniture) {
			PowerArmor_SyncFurnitureVisualsToInventory(furniture,arTask.pTaskDataA[2].bData,arTask.pTaskDataA[3].pData,arTask.pTaskDataA[4].bData);
			if (arTask.pTaskDataA[5].bData && vcall<0x460, Obj>(furniture))
				vcall<0x168, void>(vcall<0x460, Obj>(furniture),false);
			decRef(furniture);
		}
		break;
	}
	case 107: {
		ActorHandle hleader(arTask.pTaskDataA[1].uiData);
		ActorHandle hfollower(arTask.pTaskDataA[2].uiData);
		float value = arTask.pTaskDataA[3].fData;
		ActorPtr spleader(hleader);
		if (spleader) {
			ActorPtr spfollower(hfollower);
			if (spfollower)
				Actor_AddFollower(spleader,spfollower,value);
		}
		break;
	}
	case 108: {
		Obj job = arTask.pTaskDataA[1].pData;
		vcall<0x30, void>(job);
		if (!_InterlockedDecrement(&field<long>(job,0x30))) vcall<0, void>(job,1u);
		break;
	}
	case 109: {
		Obj crime = arTask.pTaskDataA[2].pData;
		ActorHandle hactor(arTask.pTaskDataA[1].uiData);
		ActorPtr spactor(hactor);
		if (spactor && field<Obj>(spactor,0x300) && crime)
			AIProcess_CallforHelpQueued(field<Obj>(spactor,0x300),spactor,crime);
		break;
	}
	case 110: {
		ObjectRefHandle htarget(arTask.pTaskDataA[1].uiData);
		ActiveEffectPtr speffect = {static_cast<ActiveEffect*>(arTask.pTaskDataA[2].pData)};
		retainNi(speffect.pPtr);
		if (speffect.pPtr) {
			_InterlockedDecrement(&field<long>(speffect.pPtr, 8));
			{
				ObjectRefPtr sptarget(htarget);
				Obj target = magicTarget(sptarget);
				if (target) MagicTarget_HandleAddActiveEffect(target,speffect);
				else field<Obj>(speffect.pPtr,0x58) = 0;
			}
		}
		dropActive(speffect.pPtr);
		break;
	}
	case 111: {
		ObjectRefHandle htarget(arTask.pTaskDataA[1].uiData);
		ActiveEffectPtr speffect = {static_cast<ActiveEffect*>(arTask.pTaskDataA[2].pData)};
		retainNi(speffect.pPtr);
		if (speffect.pPtr) _InterlockedDecrement(&field<long>(speffect.pPtr, 8));
		{
			ObjectRefPtr sptarget(htarget);
			Obj target = magicTarget(sptarget);
			if (target) MagicTarget_HandleRemoveActiveEffect(target,speffect);
		}
		dropActive(speffect.pPtr);
		break;
	}
	case 112: {
		ObjectRefHandle hfromTarget(arTask.pTaskDataA[1].uiData);
		ObjectRefHandle htoTarget(arTask.pTaskDataA[2].uiData);
		ActiveEffectPtr speffect = {static_cast<ActiveEffect*>(arTask.pTaskDataA[3].pData)};
		retainNi(speffect.pPtr);
		if (speffect.pPtr) _InterlockedDecrement(&field<long>(speffect.pPtr, 8));
		{
			ObjectRefPtr spfromTarget(hfromTarget);
			MagicTarget* drawsAfter = static_cast<MagicTarget*>(magicTarget(spfromTarget));
			ObjectRefPtr sptoTarget(htoTarget);
			MagicTarget* trianglesAfter = static_cast<MagicTarget*>(magicTarget(sptoTarget));
			if (drawsAfter && trianglesAfter) MagicTarget_HandleTransferEffect(drawsAfter,speffect,*trianglesAfter);
		}
		dropActive(speffect.pPtr);
		break;
	}
	case 45: {
		Obj object = arTask.pTaskDataA[1].pData;
		if (object) {
			retainNi(object);
			_InterlockedDecrement(&field<long>(object,8));
			if (!_InterlockedDecrement(&field<long>(object,8))) vcall<0, void>(object,1u);
		}
		break;
	}
	case 116: {
		Obj fx = arTask.pTaskDataA[2].pData;
		BreakableFXManager_RequestParticleFX(arTask.pTaskDataA[1].uiData,fx);
		decNi(fx);
		break;
	}
	case 117: {
		ActorHandle hactor(arTask.pTaskDataA[1].uiData);
		ActorPtr spactor(hactor);
		if (spactor)
			BSFaceGenUtils::ReplaceHeadPartOnActor(spactor,static_cast<BGSHeadPart*>(arTask.pTaskDataA[2].pData),static_cast<BGSHeadPart*>(arTask.pTaskDataA[3].pData));
		break;
	}
	case 120: {
		ActorPtr spattacked(ActorHandle(arTask.pTaskDataA[1].uiData));
		ActorPtr spattacker(ActorHandle(arTask.pTaskDataA[2].uiData));
		Obj item = arTask.pTaskDataA[3].pData, info = arTask.pTaskDataA[4].pData;
		WeaponInstance noneWeapon(0,0);
		if (!item) item = &noneWeapon;
		else _InterlockedDecrement(&field<long>(field<Obj>(item,8),8));
		if (spattacked && spattacker) Actor_AttackedBy(spattacked,spattacker,item,info);
		break;
	}
	case 121: {
		Obj ref = arTask.pTaskDataA[1].pData, object = vcall<0x460, Obj>(ref);
		TESObjectREFR_SetLightState(ref,object,arTask.pTaskDataA[2].bData);
		decRef(ref);
		break;
	}
	case 122: {
		ObjectRefHandle href(arTask.pTaskDataA[1].uiData);
		ObjectRefPtr spref(href);
		if (spref) {
			if (arTask.pTaskDataA[2].bData) TESObjectREFR_AddLight(spref);
			else TESObjectREFR_RemoveLight(spref,arTask.pTaskDataA[3].bData);
		}
		break;
	}
	case 123: {
		Obj projectile = arTask.pTaskDataA[1].pData, target = arTask.pTaskDataA[2].pData;
		if (projectile) {
			Projectile_CombatHit(projectile,target);
			decRef(projectile);
			if (target) decRef(target);
		}
		break;
	}
	case 124: {
		Obj node = arTask.pTaskDataA[1].pData;
		U8 update = arTask.pTaskDataA[4].bData, upgrade = arTask.pTaskDataA[5].bData;
		if (node) {
			BGSModelMaterialSwap_Apply(node,arTask.pTaskDataA[2].pData,arTask.pTaskDataA[3].fData,real_7f7fffff,0);
			if (update) vcall<0x168, void>(node,false);
			if (upgrade) Main_ForceUpgradeTextures(node,false,false);
			decNi(node);
		}
		break;
	}
	case 130: {
		Obj name = arTask.pTaskDataA[1].pData, camera = BSTSingletonSDMBase_pinstanceS_PlayerCamera, fixed;
		bool flag = arTask.pTaskDataA[2].bData;
		PlayerCamera_StartAnimatedMode(camera,BSFixedString_ctor_char(&fixed,name),flag);
		BSFixedString_dtor(&fixed);
		operator_delete_array(name);
		break;
	}
	case 131: {
		ActorHandle hactor(arTask.pTaskDataA[1].uiData);
		ActorPtr spactor(hactor);
		if (spactor)
			Actor_StopInteractingQuick(spactor,arTask.pTaskDataA[2].bData,arTask.pTaskDataA[3].bData,true);
		break;
	}
	case 136: {
		ObjectRefPtr spref(ObjectRefHandle(arTask.pTaskDataA[1].uiData));
		if (spref) {
			if (TESObjectREFR_GetWorldSpace(spref)) TESWorldSpace_RemoveFromSky(TESObjectREFR_GetWorldSpace(spref),spref);
		}
		break;
	}
	case 132: {
		Obj door = arTask.pTaskDataA[1].pData;
		ProcessLists_AlertActorsToDoorOpen(BSTSingletonSDMBase_pinstanceS_ProcessLists,door);
		decRef(door);
		break;
	}
	case 133: {
		ActorHandle hactor(arTask.pTaskDataA[1].uiData);
		ActorPtr spactor(hactor);
		if (spactor)
			Actor_ProcessScriptedEquip(spactor,arTask.pTaskDataA[2].pData,arTask.pTaskDataA[3].bData,arTask.pTaskDataA[4].bData);
		break;
	}
	case 135: {
		ObjectRefHandle hproj(arTask.pTaskDataA[1].uiData);
		ObjectRefPtr spproj(hproj);
		if (spproj) {
			Obj projectile = vcall<0x5b0, Obj>(spproj);
			if (projectile) Projectile_Do3DLoaded(projectile);
		}
		break;
	}
	case 137: {
		ObjectRefHandle howner(arTask.pTaskDataA[1].uiData);
		Obj item = arTask.pTaskDataA[2].pData;
		if (item)
			BGSInventoryItemEvent_NotifyOfItemStackUpdated(howner,InventoryInterface::Handle(howner,static_cast<TESBoundObject*>(item)));
		break;
	}
	}
}
