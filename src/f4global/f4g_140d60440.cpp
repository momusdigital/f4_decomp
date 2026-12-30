#include "BSTArray_inst.h"
#include <new>
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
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

class HandleManager;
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
// Partial reference base for handle lookup only.
class Hazard : public TESObjectREFR {};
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
extern RefHandleEntry DAT_1438cd030[];
// src: PC_PDB_2019 bspointerhandle.h @f4-second-body 0x140023740 0x14000ab60 0x140c5f0e0
template<class T, class Manager> bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
	Handle& handle, NiPointer<T>& out)
{
	if (handle.iBits) {
		unsigned int index = handle.iBits & 0x1fffff;
		unsigned int generation = handle.iBits & 0x3e00000;
		RefHandleEntry& entry = DAT_1438cd030[index];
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
		RefHandleEntry& entry = DAT_1438cd030[index];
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
extern __declspec(thread) U32 DAT_146a8c9c0;
extern __declspec(thread) U8 DAT_146a8d539;

// src: PC_PDB_2019 BGSObjectInstance, constructor 0x1402f7b50. The destructor is the smart pointer's release.
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance {
public:
	BGSObjectInstance(TESForm*, TBO_InstanceData*);
	~BGSObjectInstance();
	TESForm* pObject;
	TBO_InstanceData* spInstanceData;
};
class TESObjectWEAP;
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
extern Obj DAT_146721b70[];
extern Obj DAT_1458d0af8;
extern U32 DAT_1438cce00;
extern char DAT_1438cc980[];
extern const Obj DAT_142d3e268[];

class NiColor { public: float r, g, b; };
class NiColorA { public: float r, g, b, a; };
void FUN_1427d6130(Obj, const NiColor&);
void FUN_1428108a0(Obj, Obj, bool, bool);  // RemoveObject@ShadowSceneNode
bool FUN_141ba5830(const NiPointer<NiRefObject>&);  // Add@NiObjectGarbage
bool FUN_1427d26b0(Obj, U32);  // UpdateGeomArray@BSFadeNode
void FUN_140da4a00(Obj, float, Obj);  // CreateBlood@Actor
void FUN_140da5e20(Obj, float, Obj, Obj);  // CreateBloodOnWeapon@Actor
void FUN_140fbdef0(Obj);  // 1HitData
void FUN_141b0f450(char*, U32*);  // UpdateInitState@MemoryManager
void FUN_141b0f2e0(Obj, Obj, bool);  // Deallocate@MemoryManager
void FUN_1403ef280(Obj, float, bool);  // DamageObject@TESObjectREFR
void FUN_1403ef2e0(Obj, Obj, float, bool);  // DamageObject@TESObjectREFR
bool FUN_140d79eb0(Obj, float, Obj);  // DoDamage@Actor
void FUN_140e45f40(Obj, float);  // SetDeathForce@AIProcess
void FUN_140e45fb0(Obj, const NiPoint3&);  // SetDeathForceDirection@AIProcess
bool FUN_140d787c0(Obj);  // GetRagdollInstant@Actor
class BGSEquipIndex;
void FUN_140e03700(Obj, BGSEquipIndex, bool);  // DoMeleeAttack@Actor
void FUN_140e83a60(Obj, Obj, const NiPoint3&, float);  // DoKnockExplosion@AIProcess
bool FUN_140d89dd0(Obj, bool);  // CanKnockDown@Actor
void FUN_140e73c10(Obj, Obj);  // KnockParalyze@AIProcess
void FUN_140e743e0(Obj, Obj, bool);  // ClearKnockState@AIProcess
void FUN_140e74710(Obj, Obj);  // GetUpFromKnock@AIProcess
void FUN_140e01630(Obj, Obj);  // DoHitMe@Actor
void FUN_140c4f1b0(Obj);  // InstantiateHitEffects@ActiveEffect
Obj FUN_140408580(Obj);  // FindReferenceFor3D@TESObjectREFR
Obj FUN_1403b49a0(Obj);  // GetbhkWorld@TESObjectCELL
bool FUN_141d70a50(Obj, Obj, bool, bool, U32, bool, const QueuedBipedFilter*);  // AddObjects@bhkWorld
bool FUN_141d70d60(Obj, bool, bool);  // RemoveObjects@bhkWorld
void FUN_141ba3be0(Obj, Obj);  // Update@NiAVObject
void FUN_140757450(Obj, Obj);  // OnDoorOpen@NavMeshObstacleManager
void FUN_1407575b0(Obj, Obj);  // OnDoorClose@NavMeshObstacleManager
void FUN_140db4840(Obj, bool, U32, U32);  // DoReset3D@Actor
void FUN_140143c30(Obj, bool, bool);  // DoSetOpenState@BGSOpenCloseForm
void FUN_1404f3e90(Obj, float);  // SetScaleBase@Script
void FUN_1404f3c30(Obj, char, float);  // SetPosBase@Script
void FUN_1404fdd60(Obj, Obj, float, float, float);  // MoveToFunctionBase@Script
void FUN_1404f3d70(Obj, char, float);  // SetAngleBase@Script
void FUN_1404f3ec0(Obj, float);  // SetRigidBodyMassBase@Script
void FUN_1404f3f10(Obj, float);  // DamageObjectBase@Script
Obj FUN_14008a430(Obj);  // GetInstanceData@ExtraDataList
class BGSEquipIndex { public: U32 value; };
void FUN_14034d490(const WeaponInstance&, Obj, BGSEquipIndex, Obj, Obj);  // Fire@TESObjectWEAP
void FUN_140d720c0(Obj, float);  // SetHeading@Actor
void FUN_140d77fd0(Obj);  // ForceUpdateCCPitchAndRollUsingNavmesh@Actor
void FUN_140da8ba0(Obj, const NiPoint3&);  // SetRotation@Actor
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
Obj FUN_141d7f860(Obj);
void FUN_141d6d890(Obj);
void FUN_141d6d8b0(Obj);
void FUN_141d6d8f0(Obj);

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
		if (!DAT_146a8d539) {
			if (world)
				FUN_141d6d890(world);
		} else {
			world = 0;
			mode = Bypass;
		}
	}
	~CollisionWriteScope()
	{
		if (world) {
			if (mode == Read)
				FUN_141d6d8f0(world);
			else
				FUN_141d6d8b0(world);
		}
	}
};

void FUN_1407d6760(float, const NiPoint3&);  // PlaySplashEffects@BGSWaterCollisionManager
void FUN_1407e0480(Obj, const NiPoint3&, float);  // AddRipple@TESWaterSystem
void FUN_140db4cf0(Obj, bool, bool);  // DoTriggerPain@Actor
void FUN_140db49c0(Obj);  // DoApplyCriticalStage@Actor
Obj FUN_140d73a00(Obj);  // GetCharController@Actor
void FUN_141d98640(Obj, Obj);  // SetPosition@bhkCharacterController
void FUN_141d9b6c0(Obj, bool);  // SetNoSim@bhkCharacterController
void FUN_141d98690(Obj);  // ClearPreviousStepCachedData@bhkCharacterController
void FUN_141d98ca0(Obj, Obj);  // SetWorld@bhkCharacterController
void FUN_1401bde30(ObjectRefHandle, Obj, bool);  // RunBiped3DDetach@BipedAnim
void FUN_140409f20(Obj, Obj, BGSEquipIndex);  // AttachAmmo@TESObjectREFR
void FUN_140409cf0(Obj, Obj, BGSEquipIndex);  // AttachTorch@TESObjectREFR
void FUN_140d8fbb0(Obj, bool);  // RemovePickedUpObjectFromWorld@Actor
void FUN_140e146f0(Obj, U32, bool, bool);  // HandleCastingAudioVisuals@Actor
void FUN_141b98df0(Obj);  // DetachAllChildren@NiNode
void FUN_140c812a0(const BSPackedTask&);  // QueuedClear@ShaderReferenceEffect
Obj FUN_140128cb0();  // GetInstance@Sky
void FUN_140651be0(Obj, Obj, bool);  // ForceWeather@Sky
void FUN_140fbc3c0(const BSPackedTask&);  // QueuedClear@Hazard
void FUN_140fbc120(Obj);  // HandleInitializeHazard3D@Hazard
void FUN_140fbbef0(Obj);  // AttachLight@Hazard
void FUN_140fbbf90(Obj, float);  // UpdateLight@Hazard
void FUN_140fbc000(Obj);  // DetachLight@Hazard
void FUN_140db8230(Obj, U32);  // SetFlyState@Actor
void FUN_140182570(Obj, U32, bool);  // DoRemoveDecal@BGSDecalManager
void FUN_140181ca0(Obj, bool);  // RemoveAllDecals@BGSDecalManager
void FUN_140180a10(Obj, Obj);  // AddDecalEmitter@BGSDecalManager
void FUN_1404114c0(Obj, Obj, Obj, Obj);  // AttachEnchantmentVisuals@TESObjectREFR
void FUN_140d64490(Obj, Obj);  // $ForEachAnimationGraph@USetPhysicsWorldFunctor@RagdollSystemUtils
void FUN_140d64360(Obj, Obj);  // $ForEachAnimationGraph@UAddRagdollToWorldFunctor@RagdollSystemUtils
float FUN_140410b80(Obj);  // GetRelevantWaterHeight@TESObjectREFR
void FUN_141d990f0(Obj, bool);  // SetBumperEnabled@bhkCharacterController
void FUN_140ebb0d0(Obj, bool);  // DoShow1stPerson@PlayerCharacter
void FUN_140dacd80(Obj, bool);  // ConfigureFlightActionCollision@Actor
Obj FUN_140405e50(Obj);  // Get3D@TESObjectREFR
void FUN_140f11390(Obj, Obj);  // AddTempEffectNow@ProcessLists
void FUN_140f114a0(Obj, Obj);  // RemoveTempEffectNow@ProcessLists
void FUN_14040e0b0(Obj);  // Disable@TESObjectREFR
bool FUN_140d63790(U32*);  // KillHighProcessActor@?A0x67517ecc
void FUN_14040d170(Obj, Obj, Obj);  // MoveRefToNewSpace
void FUN_140e60860(Obj, Obj, U16);  // DoUpdate3dModel@AIProcess
void FUN_1412b5640(U32);  // OpenTutorialMenu@TutorialMenu
void FUN_140da6850(Obj, Obj, bool);  // DoRemovePerk@Actor
void FUN_140c73a80(Obj);  // SendSwitchRaceComplete@MagicUtilities
void FUN_1407e0630(Obj, ActorHandle, bool);  // UpdateActorInWater@TESWaterSystem
bool FUN_140d8fd20(Actor*, Actor*);  // Disarm@Actor
void FUN_140e073d0(Obj, Obj, bool);  // DoWeaponKillForce@Actor
Obj FUN_140d650b0(Obj, U32);  // _GHitData
void FUN_140e10a60(Obj, Obj);  // RemoveSpell@Actor
void FUN_140c6b4c0(Obj, Obj, ActorHandle, Obj);  // Dispel@MagicTarget
void FUN_140571090(Obj, Obj, U8, U8);  // ApplyPerk@BGSPerk
void FUN_141d710a0(Obj, bool);  // KillHavok@bhkWorld
Obj FUN_14009be30(const ExtraDataList&);  // GetBoneScaleMap@ExtraDataList
void FUN_140d64930(Obj, Obj*);
Obj FUN_1404c36b0(Obj);  // CreateShaderTextureSet@BGSTextureSet
void FUN_140054170(Obj);  // MakeUnique@BSShaderProperty
Obj FUN_140d64fa0(Obj, Obj);  // 4?$NiPointer@VBSTextureSet
void FUN_1427cd200(Obj, U32);  // LoadTextureSet@BSLightingShaderProperty
void FUN_1427ccb70(Obj, Obj);  // MakeValidForRendering@BSLightingShaderProperty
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
void FUN_1401ced80(Obj, const NiColorA&);  // TintScenegraph
void FUN_1401cedc0(Obj);  // UnTintScenegraph
Obj FUN_140152c90(U32);  // GetFormByNumericID@TESForm
Obj FUN_1407fa8e0(Obj, U32, U32, Obj, Obj, Obj, Obj, Obj);  // GetRunningQuestTopicInfo@BGSStoryTeller
bool FUN_140e3a4d0(Obj, Obj, U32, U32, Obj, Obj, bool, bool, bool, bool);  // ProcessGreet@AIProcess
void FUN_140d7e0e0(Obj, Obj, bool);  // StartGreetingPlayer@Actor
bool FUN_140e99520(Obj);  // IsSleepingorResting@PlayerCharacter
void FUN_140e996d0(Obj);  // InterruptSleep@PlayerCharacter
void FUN_140f09940(Obj, Obj);  // RemoveActorFromTempChangeList@ProcessLists
void FUN_140e2a4f0(Obj, bool);  // SetByteBitAtDEMask4
bool FUN_140dfe140(Obj);  // IsInCombatantFaction@Actor
Obj FUN_140d7ed10(Obj);  // GetCrimeTrackingFaction@Actor
void FUN_140d85010(Obj, bool, Obj);  // SetPlayerResistingArrest@Actor
bool FUN_14089df50(Obj, Obj);  // IsActoraCombatTarget@CombatController
void FUN_140e3b430(Obj, Obj, Obj, Obj);  // EnterCombat@AIProcess
void FUN_1408a0000(Obj, bool);  // SetInactive@CombatController
Obj FUN_1400030d0(U64);  // 2@YAPEAX_K@Z
Obj FUN_1410a3db0(Obj, Obj, Obj, U32);  // 0CombatTargetSelectorPreferred
void FUN_14089ea20(Obj, Obj);  // SetDefaultTargetSelector@CombatController
Obj FUN_140e6fb20(Obj);  // GetCurrentPackageSpell@AIProcess
void FUN_140c63050(Obj, Obj, Obj, bool);  // CastSpell@MagicCaster
void FUN_140e99870(Obj, U32, bool);  // PassTime@PlayerCharacter
bool FUN_141b20ce0(Obj, U32);  // UserEventEnabled@BSInputEnableManager
bool FUN_140f42fe0(Obj, U32, U32);  // DoAction@PlayerControls
void FUN_140c1f390(Obj);  // OnPipboyOpenAnim@PipboyManager
void FUN_140c1f420(Obj);  // OnPipboyOpenAnimFailed@PipboyManager
void FUN_140c1fb30(Obj);  // OnPipboyCloseAnim@PipboyManager
void FUN_140c1fed0(Obj);  // OnPipboyCloseAnimFailed@PipboyManager
void FUN_140eb9380(Obj);  // TogglePipboyLight@PlayerCharacter
void FUN_140fe39f0(Obj, float, float);  // SetMagicTimeSlowdown@VATS
void FUN_140b41210();  // ThrowPick@LooksMenu
void FUN_1409cf570(Obj, bool, Obj, bool);  // SyncFurnitureVisualsToInventory@PowerArmor
void FUN_140da6e40(Actor*, Actor*, float);  // AddFollower@Actor
void FUN_140e3b8f0(Obj, Obj, Obj);  // CallforHelpQueued@AIProcess
typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;
void FUN_140c6c1a0(Obj, const ActiveEffectPtr&);  // HandleAddActiveEffect@MagicTarget
void FUN_140c6c230(Obj, const ActiveEffectPtr&);  // HandleRemoveActiveEffect@MagicTarget
class MagicTarget;
void FUN_140c6c290(MagicTarget*, const ActiveEffectPtr&, MagicTarget&);  // HandleTransferEffect@MagicTarget
class MagicItem;
void FUN_140c6cff0(MagicTarget*, MagicItem*, MagicItem*);  // SetDisplacementSpell@MagicTarget
void FUN_140f8d5d0(Obj, Obj, bool);  // Loaded@AnimationObjects
Obj FUN_140045ee0(Obj, U8);  // GetExtraData@TESObjectREFR
bool FUN_1403f4d70(Obj);
void FUN_1400ca860(U32, Obj);  // RequestParticleFX@BreakableFXManager
class BGSHeadPart;
namespace BSFaceGenUtils { void ReplaceHeadPartOnActor(Actor*,BGSHeadPart*,BGSHeadPart*); }  // ReplaceHeadPartOnActor@BSFaceGenUtils
void FUN_14040a860(Obj, bool, Obj);  // RebuildBendableSpline@TESObjectREFR
void FUN_1401ee3e0(U32*, U32*);  // GetLoadedCounts@Workshop
void FUN_141262e90(Obj, const char*, ...);  // PrintLine@ConsoleLog
void FUN_140e05300(Obj, Obj, Obj, Obj);  // AttackedBy@Actor
void FUN_1403f8c40(Obj, Obj, bool);  // SetLightState@TESObjectREFR
void FUN_1403f8eb0(Obj);  // AddLight@TESObjectREFR
void FUN_1403f9030(Obj, bool);  // RemoveLight@TESObjectREFR
void FUN_140fd2f30(Obj, Obj);  // CombatHit@Projectile
void FUN_1400531b0(Obj, Obj, float, float, Obj);  // Apply@BGSModelMaterialSwap
void FUN_140d69ea0(Obj, bool, bool);  // ForceUpgradeTextures@Main
void FUN_140c63980(Obj, Obj);  // ProcessQuickRelease@MagicCaster
namespace Workshop {
	void Repair(TESObjectREFR&);
	void HandleReferenceEvent(TESObjectREFR&, TESObjectREFR&, bool);
}
void FUN_1401f45f0(Obj, Obj, bool, bool);  // HandleReferenceDestructionEvent@Workshop
bool FUN_1401ef270();  // QEnabled@Workshop
void FUN_1401f5900();  // RefillSharedWorkshopContainer@Workshop
Obj FUN_141b41d40(Obj, Obj);  // 0BSFixedString
void FUN_14124bc70(Obj, Obj, bool);  // StartAnimatedMode@PlayerCamera
void FUN_141b41e60(Obj);  // 1BSFixedString
void FUN_140021bd0(Obj);  // _V@YAXPEAX@Z
void FUN_140e0eaa0(Obj, bool, bool, bool);  // StopInteractingQuick@Actor
void FUN_140f0f5b0(Obj, Obj);  // AlertActorsToDoorOpen@ProcessLists
void FUN_140dba020(Obj, Obj, bool, bool);  // ProcessScriptedEquip@Actor
Obj FUN_140163e80(Obj);  // GetActiveChild@NiSwitchNode
struct SceneVisitor {};
U32 FUN_140d64a30(Obj, const SceneVisitor&);
void FUN_140164990(Obj, U32);  // SetIndex@NiSwitchNode
U32 FUN_140d64b00(Obj, const SceneVisitor&);
void FUN_140fd2ff0(Obj);  // Do3DLoaded@Projectile
Obj FUN_14040f290(Obj);  // GetWorldSpace@TESObjectREFR
void FUN_1404967c0(Obj, Obj);  // RemoveFromSky@TESWorldSpace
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
void FUN_1401a8a60(ObjectRefHandle&, InventoryInterface::Handle);

extern Obj DAT_1459d6fd0;  // pPlayerRefr@TESObjectREFR
extern Obj DAT_1458d0ab0, DAT_1458d4660, DAT_145aa4388, DAT_1458cee98, DAT_1458d0778;
extern U8 DAT_143828470[], DAT_146721908[], DAT_146722d90[];
extern U32 DAT_1438cce04;

struct WorldVisitor {
	Obj world;
	bool processed;
};

extern Obj DAT_1458d0780, DAT_1459da218, DAT_1459d9dd0, DAT_1458e2a30, DAT_1459d75c0, DAT_1458e0ae0, DAT_1458ceb28;
extern const char DAT_142d3e270[], DAT_142d3e290[], DAT_142d3e2b8[], DAT_142d3e2f0[];
extern const float DAT_142c48d68;
extern U8 DAT_145c09000[];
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
	ScopedTaskTls() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x56; }
	~ScopedTaskTls() { DAT_146a8c9c0 = previous; }
};

typedef BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> VatsOccluders;
extern VatsOccluders DAT_1458df510;
// src: PC_PDB_2019
// @f4-second-body 0x140b30580
void VatsEffectControl::AddEffectOccluder(const NiPointer<NiAVObject>& object) {
	VatsOccluders& list = DAT_1458df510;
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
		FUN_1427d6130(arTask.pTaskDataA[1].pData, emittanceColor);
		break;
	}
	case 28: {
		Obj base = arTask.pTaskDataA[1].pData;
		ObjectRefPtr spref(ObjectRefHandle(arTask.pTaskDataA[2].uiData));
		BGSEquipIndex index = {arTask.pTaskDataA[3].uiData};
		Obj ammo = arTask.pTaskDataA[4].pData;
		Obj data = spref && field<Obj>(spref, 0xe0) == base
			? FUN_14008a430(field<Obj>(spref, 0x100)) : 0;
		WeaponInstance tempInstance(base, data);
		FUN_14034d490(tempInstance, spref, index, ammo, 0);
		break;
	}
	case 27: {
		if (Obj ref = arTask.pTaskDataA[2].pData) {
			switch (arTask.pTaskDataA[1].iData) {
			case 0x1007:
				FUN_1404f3c30(ref, arTask.pTaskDataA[3].pcDataA[0], arTask.pTaskDataA[4].fData);
				break;
			case 0x1009:
				FUN_1404f3d70(ref, arTask.pTaskDataA[3].pcDataA[0], arTask.pTaskDataA[4].fData);
				break;
			case 0x109e: {
				Obj other = arTask.pTaskDataA[3].pData;
				FUN_1404fdd60(ref, other, arTask.pTaskDataA[4].fData, arTask.pTaskDataA[5].fData, arTask.pTaskDataA[6].fData);
				if (other) decRef(other);
				break;
			}
			case 0x113c:
				FUN_1404f3e90(ref, arTask.pTaskDataA[3].fData);
				break;
			case 0x1156:
				FUN_1404f3ec0(ref, arTask.pTaskDataA[3].fData);
				break;
			case 0x116c:
				FUN_1404f3f10(ref, arTask.pTaskDataA[3].fData);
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
			FUN_1428108a0(DAT_146721b70[0], fade, true, true);
		FUN_141ba5830(static_cast<NiRefObject*>(child));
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
				FUN_1427d26b0(fade, ~0u);
		}
		decNi(child);
		break;
	}
	case 51: {
		Obj node = arTask.pTaskDataA[1].pData;
		if (node) {
			FUN_141ba5830(static_cast<NiRefObject*>(node));
			if (static_cast<U8>(field<U64>(node, 0x108) >> 14) & 1) {
				Obj object = vcall<0x30, Obj>(node);
				if (object) FUN_1428108a0(DAT_146721b70[0],object,false,true);
			}
			FUN_141b98df0(node);
			decNi(node);
		}
		break;
	}
	case 46: {
		Obj object = arTask.pTaskDataA[2].pData;
		FUN_1401bde30(arTask.pTaskDataA[1].uiData,object,arTask.pTaskDataA[3].bData);
		decNi(object);
		break;
	}
	case 5: {
		Obj child = arTask.pTaskDataA[1].pData;
		Obj scene = DAT_146721b70[arTask.pTaskDataA[2].iData];
		FUN_141ba5830(static_cast<NiRefObject*>(child));
		if (scene) {
			if (Obj fade = fadeNode(child))
				FUN_1428108a0(scene, fade, true, true);
		}
		decNi(child);
		break;
	}
	case 6: {
		Obj target = arTask.pTaskDataA[1].pData;
		Obj hit = arTask.pTaskDataA[2].pData;
		FUN_140da4a00(target, field<float>(hit, 0x90), hit);
		ActorPtr spaggressor(ActorHandle(field<U32>(hit, 0x40)));
		if (spaggressor)
			FUN_140da5e20(spaggressor, field<float>(hit, 0x90), hit, target);
		FUN_140fbdef0(hit);
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(DAT_1438cc980, hit, false);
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
			FUN_140d79eb0(actor, damage, 0);
		else if (value)
			FUN_1403ef2e0(object, value, damage, flag);
		else
			FUN_1403ef280(object, damage, flag);
		decRef(object);
		break;
	}
	case 49: {
		Obj actor = arTask.pTaskDataA[1].pData;
		FUN_140d8fbb0(actor,arTask.pTaskDataA[2].bData);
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
					FUN_140e45f40(process, force);
					FUN_140e45fb0(field<Obj>(spact, 0x300), direction);
				}
			}
			vfunc<0x8b8, void (*)(Actor*, Actor*, float, bool, bool)>(spact)(spact,
				ActorPtr(ActorHandle(field<U32>(spact, 0x384))), amount, arTask.pTaskDataA[8].bData, arTask.pTaskDataA[9].bData || FUN_140d787c0(spact));
		}
		break;
	}
	case 75: {
		Obj lists = DAT_1458cee98;
		bool more = true;
		for (U32 i=0; i<field<U32>(lists,0x50) && more; ++i)
		{
			U32* handles = field<U32*>(lists,0x40);
			more = FUN_140d63790(&handles[i]);
		}
		break;
	}
	case 9: {
		ActorPtr spactor(ActorHandle(arTask.pTaskDataA[1].uiData));
		if (spactor) {
			BGSEquipIndex index = {arTask.pTaskDataA[2].uiData};
			FUN_140e03700(spactor, index, arTask.pTaskDataA[3].bData);
		}
		break;
	}
	case 10: {
		Obj actor = arTask.pTaskDataA[1].pData;
		NiPoint3 sourceLocation = {arTask.pTaskDataA[2].fData, arTask.pTaskDataA[3].fData, arTask.pTaskDataA[4].fData};
		if (actor) {
			if (Obj process = field<Obj>(actor, 0x300))
				FUN_140e83a60(process, actor, sourceLocation, arTask.pTaskDataA[5].fData);
			decRef(actor);
		}
		break;
	}
	case 11: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			if (field<Obj>(actor, 0x300) && FUN_140d89dd0(actor, arTask.pTaskDataA[2].bData))
				FUN_140e73c10(field<Obj>(actor, 0x300), actor);
			decRef(actor);
		}
		break;
	}
	case 12: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			if (Obj process = field<Obj>(actor, 0x300))
				FUN_140e743e0(process, actor, arTask.pTaskDataA[2].bData);
			decRef(actor);
		}
		break;
	}
	case 13: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			if (Obj process = field<Obj>(actor, 0x300))
				FUN_140e74710(process, actor);
			decRef(actor);
		}
		break;
	}
	case 14: {
		ActorPtr spactor(ActorHandle(arTask.pTaskDataA[1].uiData));
		Obj hit = arTask.pTaskDataA[2].pData;
		if (spactor && field<Obj>(spactor, 0xf0))
			FUN_140e01630(spactor, hit);
		if (hit) {
			FUN_140fbdef0(hit);
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(DAT_1438cc980, hit, false);
		}
		break;
	}
	case 15: {
		if (Obj effect = arTask.pTaskDataA[1].pData)
			FUN_140c4f1b0(effect);
		break;
	}
	case 16: {
		Obj object = arTask.pTaskDataA[1].pData;
		if (object) {
			NiRefObject* world = static_cast<NiRefObject*>(arTask.pTaskDataA[2].pData);
			bool supplied = world != 0;
			if (!world) {
				Obj ref = FUN_140408580(object);
				if (ref) _InterlockedIncrement(&field<long>(ref, 0x28));
				TESObjectCELL* cell = ref ? parentCell(*static_cast<TESObjectREFR*>(ref)) : 0;
				world = cell ? static_cast<NiRefObject*>(FUN_1403b49a0(cell)) : 0;
				if (ref) decRef(ref);
			}
			if (world) {
				QueuedBipedFilter filterBipedPart = {DAT_142d3e268, arTask.pTaskDataA[4].uiData};
				FUN_141d70a50(world, object, true, true, arTask.pTaskDataA[3].uiData, false,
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
			FUN_141d70d60(object, true, false);
			releaseNi(object);
		}
		break;
	}
	case 114: {
		Obj object = arTask.pTaskDataA[1].pData;
		FUN_140f8d5d0(DAT_1459d75c0,object,false);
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
			FUN_140409cf0(spact,light,index);
		break;
	}
	case 47: {
		Obj ammo = arTask.pTaskDataA[2].pData;
		BGSEquipIndex index = {arTask.pTaskDataA[3].uiData};
		ActorHandle hact(arTask.pTaskDataA[1].uiData);
		ActorPtr spact(hact);
		if (spact)
			FUN_140409f20(spact,ammo,index);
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
			FUN_141ba3be0(node, &data);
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
				if (IsExactKindOf(child, DAT_145c09000) && arTask.pTaskDataA[2].uiData!=field<U32>(child,0x144)) {
					Obj scene = DAT_146721b70[0];
					Obj before = FUN_140163e80(child);
					if (scene && before) {
						SceneVisitor visitor = {};
						FUN_140d64a30(before,visitor);
					}
					FUN_140164990(child,arTask.pTaskDataA[2].uiData);
					Obj after = FUN_140163e80(child);
					if (scene && after) {
						SceneVisitor visitor = {};
						FUN_140d64b00(after,visitor);
					}
				}
			}
			QueuedUpdateData data = {0,0,0,0,0};
			FUN_141ba3be0(root,&data);
			vcall<0x1a8, void>(root,&data);
		}
		decRef(ref);
		break;
	}
	case 23: {
		Obj door = arTask.pTaskDataA[1].pData;
		FUN_140757450(DAT_1458d0af8, door);
		if (door) decRef(door);
		break;
	}
	case 24: {
		Obj door = arTask.pTaskDataA[1].pData;
		FUN_1407575b0(DAT_1458d0af8, door);
		if (door) decRef(door);
		break;
	}
	case 25: {
		if (Obj actor = arTask.pTaskDataA[1].pData) {
			FUN_140db4840(actor, arTask.pTaskDataA[2].bData, arTask.pTaskDataA[3].uiData, arTask.pTaskDataA[4].uiData);
			if (actor) decRef(actor);
		}
		break;
	}
	case 74: {
		Obj ref = arTask.pTaskDataA[1].pData;
		if (ref) {
			FUN_14040e0b0(ref);
			decRef(ref);
		}
		break;
	}
	case 76: {
		Obj ref = arTask.pTaskDataA[1].pData;
		if (ref) {
			FUN_14040d170(ref,arTask.pTaskDataA[2].pData,arTask.pTaskDataA[3].pData);
			decRef(ref);
		}
		break;
	}
	case 26: {
		if (Obj ref = arTask.pTaskDataA[1].pData) {
			FUN_140143c30(ref, arTask.pTaskDataA[2].bData, arTask.pTaskDataA[3].bData);
			if (ref) decRef(ref);
		}
		break;
	}
	case 29: {
		Obj actor = arTask.pTaskDataA[1].pData;
		NiPoint3 loc = {arTask.pTaskDataA[2].fData, arTask.pTaskDataA[3].fData, arTask.pTaskDataA[4].fData};
		if (actor && arTask.pTaskDataA[8].pData == field<Obj>(actor, 0xb8)) {
			vcall<0x650, void>(actor, &loc, true);
			FUN_140d720c0(actor, arTask.pTaskDataA[5].fData);
			if (arTask.pTaskDataA[6].bData)
				FUN_140d77fd0(actor);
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
			FUN_140da8ba0(actor, rot);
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
				CollisionWriteScope scope(FUN_141d7f860(collision));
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
				CollisionWriteScope scope(FUN_141d7f860(collision));
				bhkUtilFunctions::SetLayer(node, static_cast<COL_LAYER>(arTask.pTaskDataA[2].uiData));
			}
			decNi(node);
		}
		break;
	}
	case 33: {
		if (bhkNPCollisionObject* collision = static_cast<bhkNPCollisionObject*>(arTask.pTaskDataA[1].pData)) {
			if (collision->HasInstance()) {
				CollisionWriteScope scope(FUN_141d7f860(collision));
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
				CollisionWriteScope scope(FUN_141d7f860(collision));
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
			CollisionWriteScope scope(collision ? FUN_141d7f860(collision) : 0);
			bhkUtilFunctions::ScaleDynamicMass(node, massScale);
			decNi(node);
		}
		break;
	}
	case 36: {
		NiPoint3 location = {arTask.pTaskDataA[2].fData,arTask.pTaskDataA[3].fData,arTask.pTaskDataA[4].fData};
		FUN_1407d6760(arTask.pTaskDataA[1].fData,location);
		break;
	}
	case 37: {
		NiPoint3 location = {arTask.pTaskDataA[2].fData,arTask.pTaskDataA[3].fData,arTask.pTaskDataA[4].fData};
		FUN_1407e0480(DAT_1458d0ab0,location,arTask.pTaskDataA[1].fData);
		break;
	}
	case 38: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			FUN_140db4cf0(actor,arTask.pTaskDataA[2].bData,arTask.pTaskDataA[3].bData);
			decRef(actor);
		}
		break;
	}
	case 39: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			FUN_140db49c0(actor);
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
			FUN_1404114c0(ref,0,0,0);
			decRef(ref);
		}
		break;
	}
	case 42: {
		Obj actor = arTask.pTaskDataA[1].pData;
		Obj controller = FUN_140d73a00(actor);
		if (controller) {
			FUN_141d98640(controller,part(actor,0xd0));
			vcall<0x1d0, void>(controller,DAT_143828470);
			field<U32>(controller,0x300) &= ~0x80u;
			field<U32>(controller,0x328) = 0;
			if (arTask.pTaskDataA[2].bData) {
				FUN_141d9b6c0(controller,false);
				FUN_141d98690(controller);
			}
		}
		decRef(actor);
		break;
	}
	case 43: {
		Obj actor = arTask.pTaskDataA[1].pData, world = arTask.pTaskDataA[2].pData;
		Obj controller = FUN_140d73a00(actor);
		if (controller) FUN_141d98ca0(controller,world);
		decRef(actor);
		releaseNi(world);
		break;
	}
	case 68: {
		Obj actor = arTask.pTaskDataA[1].pData, controller = FUN_140d73a00(actor);
		if (controller) {
			float height = FUN_140410b80(actor);
			FUN_141d990f0(controller,arTask.pTaskDataA[2].bData);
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
			FUN_140e10a60(sptargetActor,spell);
		break;
	}
	case 86: {
		Obj spell = arTask.pTaskDataA[2].pData;
		ActorHandle htargetActor(arTask.pTaskDataA[1].uiData);
		ActorPtr sptargetActor(htargetActor);
		if (sptargetActor)
			FUN_140c6b4c0(part(sptargetActor,0x110),spell,DAT_1438cce04,0);
		break;
	}
	case 113: {
		MagicItem* spell = static_cast<MagicItem*>(arTask.pTaskDataA[2].pData);
		ActorHandle htargetActor(arTask.pTaskDataA[1].uiData);
		ActorPtr sptargetActor(htargetActor);
		Obj target = magicTarget(sptargetActor);
		if (target) FUN_140c6cff0(static_cast<MagicTarget*>(target),spell,field<MagicItem*>(spell,0x1b0));
		break;
	}
	case 115: {
		ObjectRefHandle hcasterRef(arTask.pTaskDataA[1].uiData);
		ObjectRefPtr spcasterRef(hcasterRef);
		if (spcasterRef) {
			Obj extra = FUN_140045ee0(spcasterRef,0x31);
			if (extra && FUN_1403f4d70(spcasterRef)) vcall<8, void>(part(extra,0x18),arTask.pTaskDataA[2].fData);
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
				FUN_140c63980(caster,&params);
			}
		}
		break;
	}
	case 118: {
		ObjectRefHandle href(arTask.pTaskDataA[1].uiData);
		ObjectRefPtr spref(href);
		Obj shape = arTask.pTaskDataA[3].pData;
		if (spref) FUN_14040a860(spref,arTask.pTaskDataA[2].bData,shape);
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
		if (spworkshop && spref) FUN_1401f45f0(spworkshop,spref,arTask.pTaskDataA[3].bData,arTask.pTaskDataA[4].bData);
		break;
	}
	case 129: if (FUN_1401ef270()) FUN_1401f5900(); break;
	case 119: {
		U32 first = 0, second = 0;
		FUN_1401ee3e0(&first,&second);
		U32 a = arTask.pTaskDataA[1].uiData, b = arTask.pTaskDataA[2].uiData, c = arTask.pTaskDataA[3].uiData, d = arTask.pTaskDataA[4].uiData;
		FUN_141262e90(DAT_1458e0ae0,DAT_142d3e270);
		FUN_141262e90(DAT_1458e0ae0,DAT_142d3e290,c,d);
		FUN_141262e90(DAT_1458e0ae0,DAT_142d3e2b8,a,first,a-first);
		FUN_141262e90(DAT_1458e0ae0,DAT_142d3e2f0,b,second,b-second);
		break;
	}
	case 50: {
		Obj actor = arTask.pTaskDataA[1].pData;
		FUN_140e146f0(actor,arTask.pTaskDataA[2].uiData,arTask.pTaskDataA[3].bData,arTask.pTaskDataA[4].bData);
		decRef(actor);
		break;
	}
	case 52:
		FUN_140c812a0(arTask);
		releaseNi(arTask.pTaskDataA[4].pData);
		break;
	case 53: {
		Obj sky = FUN_140128cb0();
		FUN_140651be0(sky,arTask.pTaskDataA[1].pData,arTask.pTaskDataA[2].bData);
		break;
	}
	case 54:
		FUN_140fbc3c0(arTask);
		break;
	case 55: {
		HazardHandle hHazard(arTask.pTaskDataA[1].uiData);
		HazardPtr sphazard(hHazard);
		if (sphazard)
			FUN_140fbc120(sphazard);
		break;
	}
	case 56: {
		HazardHandle hHazard(arTask.pTaskDataA[1].uiData);
		HazardPtr sphazard(hHazard);
		if (sphazard)
			FUN_140fbbef0(sphazard);
		break;
	}
	case 57: {
		HazardHandle hHazard(arTask.pTaskDataA[1].uiData);
		HazardPtr sphazard(hHazard);
		if (sphazard)
			FUN_140fbbf90(sphazard,arTask.pTaskDataA[2].fData);
		break;
	}
	case 58: {
		HazardHandle hHazard(arTask.pTaskDataA[1].uiData);
		HazardPtr sphazard(hHazard);
		if (sphazard)
			FUN_140fbc000(sphazard);
		break;
	}
	case 59:
		if (arTask.pTaskDataA[1].pData) vcall<0x90, void>(arTask.pTaskDataA[1].pData);
		break;
	case 60: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			FUN_140db8230(actor,arTask.pTaskDataA[2].uiData);
			decRef(actor);
		}
		break;
	}
	case 61: FUN_140182570(DAT_1458d4660,arTask.pTaskDataA[1].uiData,arTask.pTaskDataA[2].bData); break;
	case 62: FUN_140181ca0(DAT_1458d4660,arTask.pTaskDataA[1].bData); break;
	case 63: FUN_140180a10(DAT_1458d4660,arTask.pTaskDataA[1].pData); break;
	case 66: {
		Obj actor = arTask.pTaskDataA[1].pData, world = arTask.pTaskDataA[2].pData;
		if (actor) {
			if (!world || field<U32>(world,8)>1) {
				WorldVisitor setWorldFunc = {world,false};
				FUN_140d64490(part(actor,0x48),&setWorldFunc);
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
			FUN_140d64360(part(actor,0x48),&addRagdollToWorldFunctor);
			decRef(actor);
		}
		break;
	}
	case 69: FUN_140ebb0d0(DAT_145aa4388,arTask.pTaskDataA[1].bData); break;
	case 70: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) {
			FUN_140dacd80(actor,arTask.pTaskDataA[2].bData);
			decRef(actor);
		}
		break;
	}
	case 71: {
		Obj first = arTask.pTaskDataA[2].pData, second = arTask.pTaskDataA[3].pData;
		Obj left = arTask.pTaskDataA[4].pData, right = arTask.pTaskDataA[5].pData;
		Obj node1 = first ? FUN_140405e50(first) : 0;
		retainNi(node1);
		Obj node2 = second ? FUN_140405e50(second) : 0;
		retainNi(node2);
		TESObjectCELL* cell = first ? parentCell(*static_cast<TESObjectREFR*>(first)) : 0;
		if (cell) FUN_1403b49a0(cell);
		if (first) decRef(first);
		if (second) decRef(second);
		releaseNi(left);
		releaseNi(right);
		releaseNi(node2);
		releaseNi(node1);
		break;
	}
	case 72: {
		Obj effect = arTask.pTaskDataA[1].pData;
		if (effect) FUN_140f11390(DAT_1458cee98,effect);
		releaseNi(effect);
		break;
	}
	case 73: {
		Obj effect = arTask.pTaskDataA[1].pData;
		if (effect) FUN_140f114a0(DAT_1458cee98,effect);
		releaseNi(effect);
		break;
	}
	case 78: {
		Obj effect = arTask.pTaskDataA[1].pData;
		if (effect) {
			FUN_140f114a0(DAT_1458cee98,effect);
			vcall<0x150, void>(effect);
			decNi(effect);
		}
		break;
	}
	case 77: {
		Obj actor = arTask.pTaskDataA[1].pData, process = field<Obj>(actor,0x300);
		if (process) FUN_140e60860(process,actor,arTask.pTaskDataA[2].psDataA[0]);
		if (actor) decRef(actor);
		break;
	}
	case 96: {
		ActorHandle hactor(arTask.pTaskDataA[2].uiData);
		ActorPtr spactor(hactor);
		if (spactor) {
			Obj topic = 0;
			if (arTask.pTaskDataA[1].uiData) {
				topic = FUN_140152c90(arTask.pTaskDataA[1].uiData);
				if (!topic || field<U8>(topic,0x1a)!=0x4f)
					topic = 0;
			}
			if (FUN_1407fa8e0(DAT_1458d0778,7,118,DAT_145aa4388,spactor,0,0,0) &&
					(!topic || field<U16>(field<Obj>(topic,0x20),0x32)==0x58)) {
				Obj process = field<Obj>(DAT_145aa4388,0x300);
				if (!FUN_140e3a4d0(process,DAT_145aa4388,7,118,spactor,0,false,false,false,false))
					FUN_140d7e0e0(spactor,topic,false);
			} else FUN_140d7e0e0(spactor,0,false);
		}
		break;
	}
	case 97: {
		ActorPtr spactor(ActorHandle(arTask.pTaskDataA[1].uiData));
		ActorPtr sptarget(ActorHandle(arTask.pTaskDataA[2].uiData));
		bool preferred = arTask.pTaskDataA[3].bData;
		if (spactor && sptarget) {
			if (sptarget==DAT_1459d6fd0 && FUN_140e99520(DAT_145aa4388)) {
				FUN_140e996d0(DAT_145aa4388);
				FUN_140f09940(DAT_1458cee98,spactor);
			}
			bool change = false;
			if (!field<NiTFlags<U32, Actor> >(spactor,0x2d0).GetBit(1u << 30)) {
				change = true;
				if (field<Obj>(spactor,0x300)) FUN_140e2a4f0(field<Obj>(spactor,0x300),change);
			}
			if (sptarget==DAT_1459d6fd0 && !FUN_140dfe140(spactor) && !change)
				FUN_140d85010(spactor,true,FUN_140d7ed10(spactor));
			Obj& combat = field<Obj>(spactor,0x328);
			Obj& process = field<Obj>(spactor,0x300);
			if ((!combat || !FUN_14089df50(combat,sptarget)) && process) {
				FUN_140e3b430(process,spactor,sptarget,0);
				FUN_140e2a4f0(process,change);
				Obj current = field<Obj>(spactor,0x328);
				if (current) FUN_1408a0000(current,false);
			}
			if (combat) {
				if (preferred) {
					Obj memory = FUN_1400030d0(0x38);
					Obj selector = memory ? FUN_1410a3db0(memory,combat,sptarget,1) : 0;
					FUN_14089ea20(combat,selector);
				}
				if (FUN_140e6fb20(process)) {
					Obj caster = vcall<0x3e0, Obj>(spactor,4);
					if (caster) FUN_140c63050(caster,FUN_140e6fb20(process),spactor,false);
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
	case 79: FUN_1412b5640(arTask.pTaskDataA[1].uiData); break;
	case 80: {
		ActorHandle hact(arTask.pTaskDataA[3].uiData);
		ActorPtr spowner(hact);
		if (spowner)
			FUN_140da6850(spowner,arTask.pTaskDataA[1].pData,arTask.pTaskDataA[2].bData);
		break;
	}
	case 87: {
		ActorHandle hact(arTask.pTaskDataA[1].uiData);
		ActorPtr spowner(hact);
		if (spowner) {
			if (arTask.pTaskDataA[2].pData) FUN_140571090(arTask.pTaskDataA[2].pData,spowner,arTask.pTaskDataA[3].bData,arTask.pTaskDataA[4].bData);
		}
		break;
	}
	case 81: {
		Obj actor = arTask.pTaskDataA[1].pData;
		if (actor) FUN_140c73a80(actor);
		decRef(actor);
		break;
	}
	case 82: {
		FUN_1407e0630(DAT_1458d0ab0,arTask.pTaskDataA[1].uiData,arTask.pTaskDataA[2].bData);
		break;
	}
	case 83: {
		ActorHandle htarget(arTask.pTaskDataA[1].uiData);
		ActorHandle hattacker(arTask.pTaskDataA[2].uiData);
		ActorPtr sptarget(htarget);
		if (sptarget) {
			ActorPtr spattacker(hattacker);
			FUN_140d8fd20(sptarget,spattacker);
		}
		break;
	}
	case 84: {
		Obj hit = arTask.pTaskDataA[1].pData;
		ActorPtr spagressor(ActorHandle(field<U32>(hit,0x40)));
		if (spagressor) FUN_140e073d0(spagressor,hit,arTask.pTaskDataA[2].bData);
		FUN_140d650b0(hit,1);
		break;
	}
	case 90: {
		Obj node = arTask.pTaskDataA[1].pData, set = arTask.pTaskDataA[2].pData, prop = field<Obj>(node,0x138);
		if (prop && (IsExactKindOf(prop,DAT_146721908) || IsExactKindOf(prop,DAT_146722d90))) {
			Obj replacement = FUN_1404c36b0(set);
			FUN_140054170(prop);
			Obj material = field<Obj>(prop,0x58);
			FUN_140d64fa0(part(material,0x78),replacement);
			vcall<0x50, void>(material);
			FUN_1427cd200(prop,0);
			FUN_1427ccb70(prop,node);
		}
		releaseNi(node);
		break;
	}
	case 88: {
		Obj world = arTask.pTaskDataA[1].pData;
		if (world) FUN_141d710a0(world,true);
		releaseNi(world);
		break;
	}
	case 89: {
		Obj tree = arTask.pTaskDataA[1].pData;
		ActorHandle hactor(arTask.pTaskDataA[2].uiData);
		ActorPtr spactor(hactor);
		if (spactor) {
			Obj map = FUN_14009be30(QExtra(spactor));
			if (map) {
				Obj scale = map;
				FUN_140d64930(tree,&scale);
			}
		}
		decNi(tree);
		break;
	}
	case 91:
		if (DAT_145aa4388) {
			Obj model = vcall<0x458, Obj>(DAT_145aa4388,arTask.pTaskDataA[1].bData);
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
			if (color.a>0) FUN_1401ced80(node,color);
			else FUN_1401cedc0(node);
			decNi(node);
		}
		break;
	}
	case 100: FUN_140e99870(DAT_145aa4388,100,arTask.pTaskDataA[1].bData); break;
	case 101:
		if (FUN_141b20ce0(DAT_1458d0780,0x100) && FUN_140f42fe0(DAT_1459da218,arTask.pTaskDataA[1].uiData,2))
			FUN_140c1f390(DAT_1459d9dd0);
		else FUN_140c1f420(DAT_1459d9dd0);
		break;
	case 102:
		if (FUN_140f42fe0(DAT_1459da218,0x7c,2)) FUN_140c1fb30(DAT_1459d9dd0);
		else FUN_140c1fed0(DAT_1459d9dd0);
		break;
	case 103: FUN_140eb9380(DAT_145aa4388); break;
	case 104: FUN_140fe39f0(DAT_1458e2a30,arTask.pTaskDataA[1].fData,arTask.pTaskDataA[2].fData); break;
	case 105: FUN_140b41210(); break;
	case 106: {
		Obj furniture = arTask.pTaskDataA[1].pData;
		if (furniture) {
			FUN_1409cf570(furniture,arTask.pTaskDataA[2].bData,arTask.pTaskDataA[3].pData,arTask.pTaskDataA[4].bData);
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
				FUN_140da6e40(spleader,spfollower,value);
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
			FUN_140e3b8f0(field<Obj>(spactor,0x300),spactor,crime);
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
				if (target) FUN_140c6c1a0(target,speffect);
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
			if (target) FUN_140c6c230(target,speffect);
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
			MagicTarget* first = static_cast<MagicTarget*>(magicTarget(spfromTarget));
			ObjectRefPtr sptoTarget(htoTarget);
			MagicTarget* second = static_cast<MagicTarget*>(magicTarget(sptoTarget));
			if (first && second) FUN_140c6c290(first,speffect,*second);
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
		FUN_1400ca860(arTask.pTaskDataA[1].uiData,fx);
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
		if (spattacked && spattacker) FUN_140e05300(spattacked,spattacker,item,info);
		break;
	}
	case 121: {
		Obj ref = arTask.pTaskDataA[1].pData, object = vcall<0x460, Obj>(ref);
		FUN_1403f8c40(ref,object,arTask.pTaskDataA[2].bData);
		decRef(ref);
		break;
	}
	case 122: {
		ObjectRefHandle href(arTask.pTaskDataA[1].uiData);
		ObjectRefPtr spref(href);
		if (spref) {
			if (arTask.pTaskDataA[2].bData) FUN_1403f8eb0(spref);
			else FUN_1403f9030(spref,arTask.pTaskDataA[3].bData);
		}
		break;
	}
	case 123: {
		Obj projectile = arTask.pTaskDataA[1].pData, target = arTask.pTaskDataA[2].pData;
		if (projectile) {
			FUN_140fd2f30(projectile,target);
			decRef(projectile);
			if (target) decRef(target);
		}
		break;
	}
	case 124: {
		Obj node = arTask.pTaskDataA[1].pData;
		U8 update = arTask.pTaskDataA[4].bData, upgrade = arTask.pTaskDataA[5].bData;
		if (node) {
			FUN_1400531b0(node,arTask.pTaskDataA[2].pData,arTask.pTaskDataA[3].fData,DAT_142c48d68,0);
			if (update) vcall<0x168, void>(node,false);
			if (upgrade) FUN_140d69ea0(node,false,false);
			decNi(node);
		}
		break;
	}
	case 130: {
		Obj name = arTask.pTaskDataA[1].pData, camera = DAT_1458ceb28, fixed;
		bool flag = arTask.pTaskDataA[2].bData;
		FUN_14124bc70(camera,FUN_141b41d40(&fixed,name),flag);
		FUN_141b41e60(&fixed);
		FUN_140021bd0(name);
		break;
	}
	case 131: {
		ActorHandle hactor(arTask.pTaskDataA[1].uiData);
		ActorPtr spactor(hactor);
		if (spactor)
			FUN_140e0eaa0(spactor,arTask.pTaskDataA[2].bData,arTask.pTaskDataA[3].bData,true);
		break;
	}
	case 136: {
		ObjectRefPtr spref(ObjectRefHandle(arTask.pTaskDataA[1].uiData));
		if (spref) {
			if (FUN_14040f290(spref)) FUN_1404967c0(FUN_14040f290(spref),spref);
		}
		break;
	}
	case 132: {
		Obj door = arTask.pTaskDataA[1].pData;
		FUN_140f0f5b0(DAT_1458cee98,door);
		decRef(door);
		break;
	}
	case 133: {
		ActorHandle hactor(arTask.pTaskDataA[1].uiData);
		ActorPtr spactor(hactor);
		if (spactor)
			FUN_140dba020(spactor,arTask.pTaskDataA[2].pData,arTask.pTaskDataA[3].bData,arTask.pTaskDataA[4].bData);
		break;
	}
	case 135: {
		ObjectRefHandle hproj(arTask.pTaskDataA[1].uiData);
		ObjectRefPtr spproj(hproj);
		if (spproj) {
			Obj projectile = vcall<0x5b0, Obj>(spproj);
			if (projectile) FUN_140fd2ff0(projectile);
		}
		break;
	}
	case 137: {
		ObjectRefHandle howner(arTask.pTaskDataA[1].uiData);
		Obj item = arTask.pTaskDataA[2].pData;
		if (item)
			FUN_1401a8a60(howner,InventoryInterface::Handle(howner,static_cast<TESBoundObject*>(item)));
		break;
	}
	}
}
