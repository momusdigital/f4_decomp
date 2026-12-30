// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSSoundHandle.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "OBJ_REFR.h"
#include <math.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <float.h>
#include <immintrin.h>
#include "Actor.h"
#include "NiMatrix3.h"
#include "shared/BGSEquipIndex.h"
#include "shared/NiTFlags.h"
#include "AIProcess.h"
#include "shared/HandleManager.h"
#include "shared/TESCamera.h"
#include "shared/BGSObjectInstance.h"
#include "BSFixedString.h"
#include "ActorState.h"
#include "shared/BGSObjectInstanceT.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiBound.h"
#include "NiAVObject.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "TESFileContainer.h"
#include "types/CombatController.h"
#include "types/TBO_InstanceData.h"
#include "types/ActorCause.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSLocation.h"
#include "types/BGSScene.h"
#include "types/BSFaceGenNiNode.h"
#include "types/BGSOutfit.h"
#include "types/DialogueResponse.h"
#include "types/ExtraDataList.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/EffectItem.h"
#include "types/TaskQueueInterface.h"
#include "types/BGSStoryEventManager.h"
#include "types/MagicCaster.h"
#include "types/TESObjectCELL.h"
#include "types/NiNode.h"
#include "types/bhkNPCollisionObject.h"
#include "enums/ACTOR_LOS_LOCATION.h"
#include "enums/MagicSystem.h"

// @f4 0x140fcada0  game/ai/combat/Projectile.cpp:5581
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Projectile_SetOriginAndDirection {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// Kit gap: NiPoint3A.h lacks __declspec(align(16)); PointA is our aligned stand-in.
class __declspec(align(16)) PointA : public NiPoint3 {
public:
  PointA() {}
  PointA(const NiPoint3 &p) : NiPoint3(p) {}
  PointA(const PointA &p) { _mm_store_ps(&x, p.vector()); }
  PointA operator-(const PointA &p) const {
    return PointA(_mm_sub_ps(vector(), p.vector()));
  }
  PointA operator*(float n) const {
    return PointA(_mm_mul_ps(_mm_set1_ps(n), vector()));
  }
  PointA(__m128 v) { _mm_store_ps(&x, v); }
  __m128 vector() const { return _mm_load_ps(&x); }
};
class NiMatrix3 {
public:
  PointA right, forward, up;
};
class NiAVObject : public NiRefObject {
public:
  char nodeData[0x60];
  NiMatrix3 rotate;
  PointA translate;
};
class NiNode : public NiAVObject {};
class BGSEquipIndex {
public:
  unsigned index;
};
class TESObjectREFR;
struct ActorMethods {
  void *formVirtuals[139];
  NiAVObject *(*get3D)(TESObjectREFR *, bool);
  NiAVObject *(*getCurrent3D)(TESObjectREFR *);
  void *sceneMethod;
  bool (*isThirdPerson)(TESObjectREFR *);
  void *referenceVirtuals[18];
  void *(*getBiped)(TESObjectREFR *, bool);
  void *bipedMethod;
  void *(*getCurrentBiped)(TESObjectREFR *);
  void *actorVirtuals[35];
  float (*getHeading)(TESObjectREFR *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  // TESForm.h declares the virtual table only up to slot 73; the later
  // reference and actor slots this function calls are read from ActorMethods.
  ActorMethods *Virtuals() const {
    return *reinterpret_cast<ActorMethods *const *>(this);
  }
  char refState[0x90];
  PointA angle, location;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut);
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool
  GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                  NiPointer<T> &spSmartPointerOut) {
    return BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, spSmartPointerOut);
  }
};

// The lookup stays out of line; its body is visible so the caller keeps the
// looked-up pointer in a register, as the game does (library L0582).
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class Actor : public TESObjectREFR {
public:
  char actorState[0x220];
  AIProcess *currentProcess;
  char combatState[0x20];
  CombatController *combatController;
};
class PlayerCharacter : public Actor {
public:
  char playerState[0x3f0];
  NiPoint3 bulletAutoAim;
  char controlState[0x6d2];
  unsigned char playerFlags;
};
class TESObjectWEAP {
public:
  char formState[0x14];
  unsigned formID;
  char instanceData[0x290];
  unsigned flags;
  char weaponData[0x23];
  unsigned char type;
};
class BGSProjectile {
public:
  char formState[0xc0];
  unsigned flags;
  float gravity, speed;
};
class TESAmmo;
class ProjectileLaunchData {
public:
  NiPoint3 origin, contactNormal;
  BGSProjectile *projectileBase;
  TESObjectREFR *shooter;
  CombatController *shooterCombatController;
  TESObjectWEAP *fromWeapon;
  TBO_InstanceData* instanceData;
  TESAmmo* fromAmmo;
  BGSEquipIndex equipIndex;
  float zAngle, xAngle;
};
class VATS {
public:
  char selectionData[0x40];
  unsigned mode;
};
class PlayerCamera;
extern Actor *TESObjectREFR_pPlayerRefr;
extern NiPointer<PlayerCharacter> pPlayer;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern const NiPoint3 NiTransform_PlayerAdjust;
// Q14: 3-float ctor loads z,y,x right-to-left and operator-= subtracts x,y,z left-to-right (our helper name)
static __forceinline NiPoint3 SubPoint(const NiPoint3 &a, const NiPoint3 &b) {
  NiPoint3 r(a.x, a.y, a.z);
  r -= b;
  return r;
}
class Projectile {
public:
  static bool SetOriginAndDirection(ProjectileLaunchData &);
};
extern class NiAVObject *Actor_GetFireNode(Actor const *self,
                                       class BGSEquipIndex aEquipIndex);
extern class NiNode *AIProcess_GetWeaponBone(AIProcess *self, class Actor const &arActor,
                                   void *aspBiped,
                                   class BGSEquipIndex aEquipIndex);
extern class NiAVObject *TESObjectWEAP_GetFireNode(TESObjectWEAP const *self,
                                       class NiAVObject *apObject,
                                       class NiAVObject *apWeaponBone,
                                       bool abActorShooter);
extern bool PlayerCamera_GetCameraPosition(PlayerCamera *self, class NiPoint3 &arPosition,
                          bool abAddPlayerPos);
extern void VATS_SetProjectileLaunchData(VATS *self, class ProjectileLaunchData &arLaunchData,
                          class NiAVObject *apFireObject);
extern bool Actor_GetCurrentFireLocation(Actor const *self, class BGSEquipIndex aEquipIndex,
                          class NiPoint3 &arFireLocation);
extern float Actor_GetLooking(Actor const *self);
extern bool PlayerCamera_QFreeRotationMode(PlayerCamera const *self);
extern bool TESCamera_GetCameraRoot(TESCamera *self, void *aspRoot);
extern void CombatUtilities_GetAimAnglesFromVector(class NiPoint3 const &arVector,
                          float &arfHorizontalAngle,
                          float &arfVerticalAngle);
extern bool Actor_IsInActiveCombat(Actor const *self);
extern bool Actor_IsFleeing(Actor *self);
extern bool CombatController_GetAimLocation(CombatController const *self, unsigned int auiOwnerID,
                          class NiPoint3 &arAimLocation);
extern bool NiMatrix3_ToEulerAnglesZXY(NiMatrix3 const *self, float &rfZAngle,
                          float &rfXAngle, float &rfYAngle);
extern class NiPoint3 CombatUtilities_GetProjectedPointForTarget_TESObjectREFR(class NiPoint3 aStartLocation,
                                    class TESObjectREFR *apTarget,
                                    float afProjectileSpeed,
                                    float afProjectileGravity,
                                    int aeLOSLocation, bool abHighArc);
extern class NiPoint3 CombatUtilities_GetTargetAttackLocation(class TESObjectREFR *apTarget,
                                    int aeLOSLocation);
extern float NiPoint3_GetUnclampedZAngleFromVector(NiPoint3 const *self);
extern float NiASin(float fValue);
extern float Actor_GetAimHeading(Actor const *self);
extern float Actor_GetAimLooking(Actor const *self);
// src: PC_PDB_2019 (BSPointerHandleSmartPointer): a smart pointer that looks
// its object up from a handle when it is built.
template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) {
    Interface::GetSmartPointer(aHandle, *this);
  }
};
// Q14: The PDB has AIProcess::GetIdleTarget() returning the handle by value through a
// hidden result pointer (this in rcx, result in rdx, the result's address back in
// rax). AIProcess.h declares no methods and the kit's handle has no user copy
// constructor, so the call is spelled with that pointer made explicit.
extern ObjectRefHandle *AIProcess_GetTarget(AIProcess *self,
                                      ObjectRefHandle *apResult);
// src: PC_PDB_2019 0x140fcada0
bool Projectile::SetOriginAndDirection(ProjectileLaunchData &arLaunchData) {
  bool result = false;
  if (arLaunchData.shooter) {
    BGSProjectile *base = arLaunchData.projectileBase;
    Actor *actor = arLaunchData.shooter->cFormType == 65
                       ? static_cast<Actor *>(arLaunchData.shooter)
                       : 0;
    result = true;
    if (actor) {
      if (actor == TESObjectREFR_pPlayerRefr) {
        // Q14: Separate fireObj = 0 in player and non-player branches keeps 0 in r14 and base in r15
        NiAVObject *fireObj = 0;
        bool usedWeaponBone = false;
        if (arLaunchData.fromWeapon) {
          fireObj = Actor_GetFireNode(pPlayer, arLaunchData.equipIndex);
          if (!fireObj && !(pPlayer->playerFlags & 16)) {
            PlayerCharacter *player = pPlayer;
            AIProcess *process = player->currentProcess;
            if (process) {
              NiNode *bone = AIProcess_GetWeaponBone(
                  process, *player, player->Virtuals()->getBiped(player, false),
                  arLaunchData.equipIndex);
              if (bone) {
                TESObjectWEAP *weapon = arLaunchData.fromWeapon;
                fireObj = TESObjectWEAP_GetFireNode(
                    weapon, pPlayer->Virtuals()->get3D(pPlayer, false),
                    bone, true);
              } else
                fireObj = 0;
              if (fireObj)
                usedWeaponBone = true;
            }
          }
        } else {
          PlayerCharacter *player = pPlayer;
          AIProcess *process = player->currentProcess;
          if (process)
            fireObj = AIProcess_GetWeaponBone(process, *player,
                                    player->Virtuals()->getCurrentBiped(player),
                                    arLaunchData.equipIndex);
        }
        if (!fireObj) {
          PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, arLaunchData.origin, true);
        } else {
          arLaunchData.origin = fireObj->translate;
          if (!pPlayer->Virtuals()->isThirdPerson(pPlayer) &&
              !usedWeaponBone) {
            arLaunchData.origin.x += NiTransform_PlayerAdjust.x;
            arLaunchData.origin.y += NiTransform_PlayerAdjust.y;
            arLaunchData.origin.z += NiTransform_PlayerAdjust.z;
          }
        }
        if (BSTSingletonSDMBase_pinstanceS_VATS->mode == 1) {
          VATS_SetProjectileLaunchData(BSTSingletonSDMBase_pinstanceS_VATS, arLaunchData, fireObj);
        } else if (arLaunchData.fromWeapon &&
                   arLaunchData.fromWeapon->type == 10) {
          Actor_GetCurrentFireLocation(pPlayer, arLaunchData.equipIndex,
                        arLaunchData.origin);
          arLaunchData.zAngle =
              pPlayer->Virtuals()->getHeading(pPlayer);
          arLaunchData.xAngle = Actor_GetLooking(pPlayer);
        } else {
          NiPointer<NiNode> spcamRoot;
          if (arLaunchData.fromWeapon && fireObj &&
              ((static_cast<unsigned char>(arLaunchData.fromWeapon->flags >>
                                           19) &
                1) ||
               PlayerCamera_QFreeRotationMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera))) {
            PointA projForward(fireObj->rotate.forward);
            CombatUtilities_GetAimAnglesFromVector(projForward, arLaunchData.zAngle,
                          arLaunchData.xAngle);
          } else if (TESCamera_GetCameraRoot(reinterpret_cast<TESCamera *>(BSTSingletonSDMBase_pinstanceS_PlayerCamera),
                                   &spcamRoot)) {
            PointA camForward(spcamRoot->rotate.forward);
            if (fireObj) {
              PointA fireObjToAimPos(pPlayer->bulletAutoAim -
                                     arLaunchData.origin);
              if (base && (base->flags & 0x7f0000) == 0x40000) {
                PointA projForward(fireObj->rotate.forward);
                PointA fireObjToPlayer(pPlayer->location -
                                       PointA(arLaunchData.origin));
                // Q14: fireObjToPlayer-first XY dot matches operand order
                PointA offset(projForward *
                              (fireObjToPlayer.x * projForward.x +
                               fireObjToPlayer.y * projForward.y));
                arLaunchData.origin.x += offset.x;
                arLaunchData.origin.y += offset.y;
                arLaunchData.origin.z += offset.z;
              }
              // Q14: Reassigned prod/yz statements match horizontal dot schedule
              __m128 prod =
                  _mm_mul_ps(fireObjToAimPos.vector(), camForward.vector());
              __m128 yz = _mm_shuffle_ps(prod, prod, 0x99);
              prod = _mm_add_ss(prod, yz);
              yz = _mm_shuffle_ps(yz, yz, 0x55);
              prod = _mm_add_ss(prod, yz);
              if (_mm_cvtss_f32(prod) > 0.f) {
                // Q14: Named NiPoint3 local gives 8-byte stack alignment matching original 0x170 frame
                NiPoint3 aimVec(pPlayer->bulletAutoAim - arLaunchData.origin);
                CombatUtilities_GetAimAnglesFromVector(aimVec, arLaunchData.zAngle, arLaunchData.xAngle);
              } else
                CombatUtilities_GetAimAnglesFromVector(camForward, arLaunchData.zAngle,
                              arLaunchData.xAngle);
            } else
              CombatUtilities_GetAimAnglesFromVector(camForward, arLaunchData.zAngle,
                            arLaunchData.xAngle);
          }
        }
      } else {
        NiAVObject *fireObj = 0;
        AIProcess *process = actor->currentProcess;
        if (arLaunchData.fromWeapon)
          fireObj = Actor_GetFireNode(actor, arLaunchData.equipIndex);
        else if (process)
          fireObj = AIProcess_GetWeaponBone(process, *actor,
                                  actor->Virtuals()->getCurrentBiped(actor),
                                  arLaunchData.equipIndex);
        if (fireObj)
          arLaunchData.origin = fireObj->translate;
        else if (!Actor_GetCurrentFireLocation(actor, arLaunchData.equipIndex,
                                arLaunchData.origin))
          arLaunchData.origin = actor->location;
        if (Actor_IsInActiveCombat(actor)) {
          if (!Actor_IsFleeing(actor)) {
            NiPoint3 targetedPoint;
            // Q14: Declaring id before eq sorts eq | id and loads equipIndex into edx before weapon test
            unsigned id = 0;
            unsigned eq = arLaunchData.equipIndex.index;
            if (arLaunchData.fromWeapon)
              id = arLaunchData.fromWeapon->formID << 8;
            if (!CombatController_GetAimLocation(actor->combatController, eq | id, targetedPoint))
              result = false;
            else if (base &&
                     (static_cast<unsigned char>(base->flags >> 10) & 1)) {
              if (fireObj) {
                float funused = 0;
                NiMatrix3_ToEulerAnglesZXY(&fireObj->rotate, arLaunchData.zAngle,
                              arLaunchData.xAngle, funused);
              }
            } else {
              // Q14: Named NiPoint3 local gives 8-byte stack alignment matching [rbp-0x70] and 0x170 frame
              NiPoint3 aimVec(targetedPoint - arLaunchData.origin);
              CombatUtilities_GetAimAnglesFromVector(aimVec, arLaunchData.zAngle, arLaunchData.xAngle);
            }
          } else if (fireObj) {
            float funused = 0;
            NiMatrix3_ToEulerAnglesZXY(&fireObj->rotate, arLaunchData.zAngle,
                          arLaunchData.xAngle, funused);
          }
        } else if (process) {
          ObjectRefHandle hTarget;
          BSPointerHandleSmartPointer<
              BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
              spattackTarget(*AIProcess_GetTarget(process, &hTarget));
          if (spattackTarget) {
            NiPoint3 targetVector = SubPoint(
                base
                    ? CombatUtilities_GetProjectedPointForTarget_TESObjectREFR(
                          arLaunchData.origin, spattackTarget, base->speed,
                          (static_cast<unsigned char>(base->flags >> 17) & 1)
                              ? 1.f
                              : base->gravity,
                          3, false)
                    : CombatUtilities_GetTargetAttackLocation(spattackTarget, ACTOR_LOS_LOCATION_TORSO),
                arLaunchData.origin);
            arLaunchData.zAngle = NiPoint3_GetUnclampedZAngleFromVector(&targetVector);
            arLaunchData.xAngle =
                -NiASin(targetVector.z / targetVector.Length());
          } else {
            arLaunchData.zAngle = Actor_GetAimHeading(actor);
            arLaunchData.xAngle = Actor_GetAimLooking(actor);
          }
        }
      }
    } else {
      TESObjectWEAP *weapon = arLaunchData.fromWeapon;
      NiAVObject *node =
          weapon ? TESObjectWEAP_GetFireNode(weapon,
                                 arLaunchData.shooter->Virtuals()->getCurrent3D(
                                     arLaunchData.shooter),
                                 0, false)
                 : 0;
      if (node) {
        float unused;
        NiMatrix3_ToEulerAnglesZXY(&node->rotate, arLaunchData.zAngle, arLaunchData.xAngle,
                      unused);
        arLaunchData.origin = node->translate;
      } else {
        arLaunchData.xAngle = arLaunchData.shooter->angle.x;
        arLaunchData.zAngle = arLaunchData.shooter->angle.z;
        arLaunchData.origin = arLaunchData.shooter->location;
      }
    }
  }
  return result;
}
}   // namespace ns_Projectile_SetOriginAndDirection
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140fcb850  game/ai/combat/Projectile.cpp:1599
namespace ns_Projectile_Init3D {

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140fcb850 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names of the stand-in types,
// and the layouts of the stand-in types whose members are named; untouched ranges are gaps named by their offset)
class BSAnimationGraphManager;
class NiAVObject;
class NiNode;
class NiRTTI;
class TESActorBase;
class TESPackage;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource {};
}
enum BIPED_OBJECT {};
enum IO_TASK_PRIORITY {};
enum RESET_3D_FLAGS {};
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0
};
class BGSExplosion;
class TESBoundObject;

class BGSInventoryItem
{
public:
    class Stack;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructors, the destructor, the assignment and the member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (class, members, the union and SetXMVector)
class NiPoint4
{
public:
    void SetXMVector(const __m128& arVector) { _mm_store_ps(m_pt, arVector); }

    NiPoint4& operator=(const NiPoint4& arOther)
    {
        m_pt[0] = arOther.m_pt[0];
        m_pt[1] = arOther.m_pt[1];
        m_pt[2] = arOther.m_pt[2];
        m_pt[3] = arOther.m_pt[3];
        return *this;
    }

    union
    {
        float m_pt[4];
        uint8_t unknown000[0x10];
    };
};

// src: PDB 1.10.155 (member, SetXMCol and its parameters, the assignment, FromEulerAnglesZXY)
class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        m_pEntry[0] = arOther.m_pEntry[0];
        m_pEntry[1] = arOther.m_pEntry[1];
        m_pEntry[2] = arOther.m_pEntry[2];
        return *this;
    }

    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { m_pEntry[auiIndex].SetXMVector(arRow); }
    void FromEulerAnglesZXY(float, float, float);

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, the size, 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (class, the new virtual functions up to IsNode in the PDB's order, overloads in descending slot order)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// src: PDB 1.10.155 (class, the base, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (class, the base, SetSelectiveUpdate with its parameter, members at their offsets, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    static const unsigned __int64 SELECTIVE_UPDATE_MASK = 2;

    virtual ~NiAVObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    void SetSelectiveUpdate(bool bUpdate)
    {
        unsigned __int64& uFlags = m_uFlags; // Q14: the flags word, kept for the bytes (the PDB lists no such local)
        if (bUpdate)
            uFlags |= SELECTIVE_UPDATE_MASK;
        else
            uFlags &= ~SELECTIVE_UPDATE_MASK;
    }

    uint8_t unknown028[0x8];
    NiTransform m_kLocal;
    uint8_t unknown070[0x98];
    unsigned __int64 m_uFlags;
    uint8_t unknown110[0x10];
};

// src: PDB 1.10.155 (class, the bases, the size, 0xe0)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    uint8_t unknown010[0xe0 - 0x10];
};

// src: PDB 1.10.155 (class, virtual slots 0 to 4, GetAnimationGraphManager with its parameter); a private stand-in
// for the kit header, whose slot 4 is unresolved there
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const = 0;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspAnimGraphMgr) const
    {
        return GetAnimationGraphManagerImpl(aspAnimGraphMgr);
    }
};

// src: PDB 1.10.155 (class, the bases, the new virtual functions from Predestroy in the PDB's order, overload groups in
// descending slot order, the size, 0x110); a private stand-in for the flag-only kit header, which does not declare
// these virtual functions or the holder's slot 4
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool,
        BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int, unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;

    static bool HasAddonFlags(NiNode*);
    static bool AddMasterParticleAddonNodes(NiNode*, bool);

    uint8_t unknown060[0x60];
    OBJ_REFR data;
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (class, Apply)
class BSMagicShaderParticles
{
public:
    void Apply(TESObjectREFR*, unsigned int);
};

// src: PDB 1.10.155 (class, StartAnimations)
class NiTimeController
{
public:
    static void StartAnimations(NiObjectNET*);
};

namespace BSPrecomputedVisibility
{
    // src: PDB 1.10.155 (class, RegisterDynamicObject)
    class MultiCellVisibilityData
    {
    public:
        void RegisterDynamicObject(NiAVObject*);
    };
}

// The singleton manager's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised static pinstanceS of the singleton base's QInstancePtr for the multi-cell
// visibility data (src: PDB 1.10.155).
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

// src: PDB 1.10.155 (class, the base, members at their offsets, the size, 0x270)
class Projectile : public TESObjectREFR
{
public:
    void Init3D();

private:
    uint8_t unknown110[0xe8];
    BSMagicShaderParticles* pParticles;
    uint8_t unknown200[0x5c];
    float fScale;
    uint8_t unknown260[0x10];
};

// src: PC_PDB_2019 0x140fcb850
void Projectile::Init3D()
{
    NiAVObject* p3D = Get3D();
    if (p3D)
    {
        p3D->m_kLocal.m_fScale = fabsf(fScale);

        NiAVObject* p3D2 = Get3D();
        if (p3D2)
        {
            p3D2->m_kLocal.m_Translate = data.Location;
            NiMatrix3 rotate;
            rotate.FromEulerAnglesZXY(data.Angle.z, data.Angle.x, data.Angle.y);
            p3D2->m_kLocal.m_Rotate = rotate;
            // Q14: a never-run loop keeps the game's aligned join label.
            for (int i = 0; i < 0; ++i) {}
        }

        p3D->SetSelectiveUpdate(false);
        if (p3D->IsNode() && HasAddonFlags(p3D->IsNode()))
            AddMasterParticleAddonNodes(p3D->IsNode(), false);

        if (pParticles)
            pParticles->Apply(this, 1);

        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        if (!GetAnimationGraphManager(spmanager))
            NiTimeController::StartAnimations(p3D);

        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->RegisterDynamicObject(p3D);
    }
}
}   // namespace ns_Projectile_Init3D

// @f4 0x140fcd350  game/ai/combat/Projectile.cpp:1977
namespace ns_Projectile_UpdateInInventory {
class HandleManager;
class TESFileArray;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class NiNode;
class NiAVObject;
class bhkNPCollisionObject;
class NiLight;
class QueuedFile;
class BGSExplosion;
class MagicItem;
class EffectSetting;
class BSMagicShaderParticles;
class TESAmmo;
class TESObjectWEAP;
class TBO_InstanceData;
class TESIdleForm;
namespace MagicSystem { enum CastingSource : int; }
namespace BGSBodyPartDefs { enum LIMB_ENUM : int; }
enum DIALOGUE_TYPE : int;
enum DIALOGUE_SUBTYPE : int;
enum DEFAULT_OBJECT : int;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long uiRefCount;  // +08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class __declspec(align(16)) NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};



template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class Actor;

class AIProcess
{
public:
    void SetPlantedExplosive(bool abPlanted);
    bool ProcessGreet(Actor* apTarget, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apRefr,
                      BGSDialogueBranch* apBranch, bool abForce, bool abA, bool abB, bool abC);
    bool SetupSpecialIdle(Actor& arActor, DEFAULT_OBJECT aeIdle, TESIdleForm* apIdle, bool abTestConditions,
                          TESObjectREFR* apTarget);
};



class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};




class Projectile;

class CombatThreatMap
{
public:
    void AddThreat(Projectile* apProjectile);
};

extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;   // the CombatThreatMap singleton (name reasoned)

extern SettingT<GameSettingCollection> fProjectileInventoryGrenadeFreakoutTime;

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    void UpdateInInventory();

    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
    BSSoundHandle hSndHandle;                          // +1B0
    BSSoundHandle hSndCountdown;                       // +1B8
    BGSExplosion* pExplosion;                          // +1C0
    MagicItem* pSpell;                                 // +1C8
    MagicSystem::CastingSource eCastingSource;         // +1D0
    EffectSetting* pAVEffect;                          // +1D8
    NiPointer<QueuedFile> spProjectileDBFiles;         // +1E0
    uint64_t hMuzzleFlashDBHandle;                     // +1E8 BSResource::RHandleType, not used here
    NiPointer<NiNode> spMuzzleFlashArt;                // +1F0
    BSMagicShaderParticles* pParticles;                // +1F8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;            // +200
    NiPointer<NiAVObject> spTargetLimbObj;             // +208
    NiAVObject* pClonePoolKey;                         // +210
    float fPower;                                      // +218
    float fSpeedMult;                                  // +21C
    float fRange;                                      // +220
    float fAge;                                        // +224
    float fDamage;                                     // +228
    float fAlpha;                                      // +22C
    float fExplosionTimer;                             // +230
    float fBlinkTimer;                                 // +234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;    // +238
    TESAmmo* pAmmoSource;                              // +248
    BGSEquipIndex EquipIndex;                          // +250
    float fDistanceMoved;                              // +254
    float fMovementDelta;                              // +258
    float fScale;                                      // +25C
    uint64_t uiFlags;                                  // +260
    bool bArtRequested;                                // +268
    bool bAnimationsLoaded;                            // +269
};

// src: PC_PDB_2019 0x140fcd350
void Projectile::UpdateInInventory()
{
    // Flag bit 10: a live grenade held in an inventory; bit 11: its target was already alerted (meanings are guesses).
    if ((bool)((uiFlags >> 10) & 1) && fAge > fProjectileInventoryGrenadeFreakoutTime.uValue.f && !(bool)((uiFlags >> 11) & 1))
    {
        uiFlags |= 1ui64 << 11;
        BSTSingletonSDMBase_pinstanceS_CombatThreatMap->AddThreat(this);

        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(hDesiredTarget), sptarget);
        if (sptarget)
        {
            // 0x41 is the form type of an actor reference.
            Actor* pActor = sptarget->cFormType == 0x41 ? static_cast<Actor*>(sptarget.m_pObject) : 0;
            if (pActor)
            {
                AIProcess* pProcess = pActor->pCurrentProcess;
                if (pProcess)
                {
                    pProcess->SetPlantedExplosive(true);
                    pProcess->ProcessGreet(pActor, (DIALOGUE_TYPE)3, (DIALOGUE_SUBTYPE)0x1F, pActor, 0, false, false, false, false);
                    pProcess->SetupSpecialIdle(*pActor, (DEFAULT_OBJECT)0x2B, 0, true, 0);
                }
            }
        }
    }
}
}   // namespace ns_Projectile_UpdateInInventory

// @f4 0x140fce320  game/ai/combat/Projectile.cpp:5506
namespace ns_Projectile_GetDistanceDamageMult {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

template <class T>
class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};


template <class H>
class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern const __m128 DirectX_g_XMInfinity;
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
  float Length() const {
    __m128 v = _mm_load_ps(&x);
    __m128 squares = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x66);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    __m128 sum = _mm_add_ss(squares, yz);
    __m128 result = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
    __m128 finite = _mm_cmp_ps(DirectX_g_XMInfinity, result, _CMP_NEQ_UQ);
    return _mm_cvtss_f32(_mm_and_ps(finite, result));
  }
};

struct OBJ_REFR {
  NiPoint3A Angle;
  NiPoint3A Location;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  char refState[0xc0 - 0x30];

public:
  OBJ_REFR data;
  char refTail[0x110 - 0xe0];
};
class Actor : public TESObjectREFR {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectWEAP;

class BGSEntryPoint {
public:
  enum ENTRY_POINT { kEntryPoint_ProjectileDistanceDamage = 0x93 };
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...);
};
class CombatFormulas {
public:
  static float CalcWeaponRangeDamageMult(Actor *apShooter, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, float afDistance);
};

class TESAmmo;
class Projectile : public TESObjectREFR {
public:
  class ImpactData {
  public:
    NiPoint3 kLocation;
    NiPoint3 kNormal;
    unsigned long long hImpactDecalQuery;
    ObjectRefHandle hCollidee;
    char collisionState[0x3c];
  };
  struct ImpactArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    ImpactData *begin() const { return empty() ? 0 : static_cast<ImpactData *>(data); }
    ImpactData *end() const { return empty() ? 0 : static_cast<ImpactData *>(data) + size; }
  };
  ImpactArray ImpactsA;
  char movementState[0x80];
  ObjectRefHandle hShooter;
  char effectState[0x8c];
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo* pAmmoSource;
  unsigned int EquipIndex;
  float fDistanceMoved;
  float fMovementDelta;
  float fScale;
  unsigned long long uiFlags;
  bool GetCheckImpactDistance() const { return ((uiFlags >> 38) & 1) != 0; }
  float GetDistanceDamageMult(TESObjectREFR *apTarget) const;
};

// src: PC_PDB_2019 0x140fce320
float Projectile::GetDistanceDamageMult(TESObjectREFR *apTarget) const {
  float result = 1.0f;
  if (WeaponSource.pObject) {
    NiPointer<TESObjectREFR> spshooter;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hShooter, spshooter);
    Actor *shooter = 0;
    if (spshooter && spshooter->cFormType == 0x41)
      shooter = static_cast<Actor *>(spshooter.m_pObject);
    float distance = fDistanceMoved;
    if (apTarget && GetCheckImpactDistance()) {
      float ffullDamage = 0;
      if (shooter)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kEntryPoint_ProjectileDistanceDamage, shooter, &WeaponSource, &ffullDamage);
      if (!shooter || ffullDamage != 1.0f) {
        float targetDistance = FLT_MAX, nearest = FLT_MAX;
        for (const ImpactData &impact : ImpactsA) {
          NiPointer<TESObjectREFR> spimpactRef;
          BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(impact.hCollidee, spimpactRef);
          NiPoint3A delta;
          delta.x = impact.kLocation.x - data.Location.x;
          delta.y = impact.kLocation.y - data.Location.y;
          delta.z = impact.kLocation.z - data.Location.z;
          float length = delta.Length();
          if (spimpactRef == apTarget && length < targetDistance)
            targetDistance = length;
          if (length < nearest)
            nearest = length;
        }
        if (targetDistance < FLT_MAX && nearest < targetDistance)
          distance = FLT_MAX;
      }
    }
    result = CombatFormulas::CalcWeaponRangeDamageMult(shooter, WeaponSource, distance);
  }
  return result;
}
}   // namespace ns_Projectile_GetDistanceDamageMult

// @f4 0x140fce690  game/ai/combat/Projectile.cpp:4602
namespace ns_Projectile_GetDesiredTargetWorldLoc {
class TESFileArray;
class NiLight;


template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};








template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};






class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }


enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};



class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    // MSVC places the later-declared overload first: Get3D(bool) at 0x458, Get3D() at 0x460.
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abBackground) const;
    virtual void UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488(), UnknownVirtual490();
    virtual void UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0(), UnknownVirtual4B8(), UnknownVirtual4C0();
    virtual void UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0(), UnknownVirtual4E8(), UnknownVirtual4F0();
    virtual void UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510(), UnknownVirtual518(), UnknownVirtual520();
    virtual void UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540(), UnknownVirtual548(), UnknownVirtual550();
    virtual void UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570(), UnknownVirtual578(), UnknownVirtual580();
    virtual void UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0(), UnknownVirtual5A8(), UnknownVirtual5B0();
    virtual void UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8(), UnknownVirtual5E0();
    virtual void UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8(), UnknownVirtual600(), UnknownVirtual608(), UnknownVirtual610();
    virtual void UnknownVirtual618(), UnknownVirtual620(), UnknownVirtual628();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    uint64_t pLoadedData;             // +F0 LOADED_REF_DATA*, not used here
    uint64_t pInventoryList;          // +F8 BGSInventoryList*, not used here
    uint64_t spExtraList;             // +100 BSTSmartPointer<ExtraDataList>, not used here
    unsigned short usRefScale;        // +108
    unsigned char eModelState;        // +10A
    bool bPredestroyed;               // +10B
};

enum ACTOR_LOS_LOCATION : int;
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_HIGH = 3   // name is a guess
};

class Actor : public TESObjectREFR
{
public:
    // Placeholders for Actor virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual630(), UnknownVirtual638(), UnknownVirtual640(), UnknownVirtual648(), UnknownVirtual650(), UnknownVirtual658();
    virtual void UnknownVirtual660(), UnknownVirtual668(), UnknownVirtual670(), UnknownVirtual678(), UnknownVirtual680(), UnknownVirtual688();
    virtual void UnknownVirtual690(), UnknownVirtual698(), UnknownVirtual6A0(), UnknownVirtual6A8(), UnknownVirtual6B0(), UnknownVirtual6B8();
    virtual void UnknownVirtual6C0(), UnknownVirtual6C8(), UnknownVirtual6D0(), UnknownVirtual6D8(), UnknownVirtual6E0(), UnknownVirtual6E8();
    virtual void UnknownVirtual6F0(), UnknownVirtual6F8(), UnknownVirtual700(), UnknownVirtual708(), UnknownVirtual710(), UnknownVirtual718();
    virtual void UnknownVirtual720(), UnknownVirtual728(), UnknownVirtual730(), UnknownVirtual738(), UnknownVirtual740(), UnknownVirtual748();
    virtual void UnknownVirtual750(), UnknownVirtual758(), UnknownVirtual760(), UnknownVirtual768(), UnknownVirtual770(), UnknownVirtual778();
    virtual void UnknownVirtual780(), UnknownVirtual788(), UnknownVirtual790(), UnknownVirtual798(), UnknownVirtual7A0(), UnknownVirtual7A8();
    virtual void UnknownVirtual7B0(), UnknownVirtual7B8(), UnknownVirtual7C0(), UnknownVirtual7C8(), UnknownVirtual7D0(), UnknownVirtual7D8();
    virtual void UnknownVirtual7E0(), UnknownVirtual7E8(), UnknownVirtual7F0(), UnknownVirtual7F8(), UnknownVirtual800(), UnknownVirtual808();
    virtual void UnknownVirtual810(), UnknownVirtual818(), UnknownVirtual820(), UnknownVirtual828(), UnknownVirtual830(), UnknownVirtual838();
    virtual void UnknownVirtual840(), UnknownVirtual848(), UnknownVirtual850(), UnknownVirtual858(), UnknownVirtual860(), UnknownVirtual868();
    virtual void UnknownVirtual870(), UnknownVirtual878(), UnknownVirtual880(), UnknownVirtual888(), UnknownVirtual890();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;

    ACTOR_LOS_LOCATION RequestLOSLocation(Actor* apTarget, DETECTION_PRIORITY aePriority);
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    void GetDesiredTargetWorldLoc(Actor* apCaster, NiPoint3& arLocation);

    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
};

// src: PC_PDB_2019 0x140fce690
void Projectile::GetDesiredTargetWorldLoc(Actor* apCaster, NiPoint3& arLocation)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(hDesiredTarget), spref);
    arLocation = NiPoint3_ZERO;
    if (spref && apCaster)
    {
        Actor* pTarget = spref->cFormType == ACHR_ID ? static_cast<Actor*>(spref.m_pObject) : 0;
        if (pTarget)
        {
            ACTOR_LOS_LOCATION eLocation = apCaster->RequestLOSLocation(pTarget, DETECTION_PRIORITY_HIGH);
            arLocation = pTarget->CalculateLOSLocation(eLocation);
        }
    }
    if (arLocation == NiPoint3_ZERO && spref)
    {
        NiAVObject* p3D = spref->Get3D();
        arLocation = p3D ? p3D->m_kWorldBound.m_kCenter : spref->data.Location;
    }
}
}   // namespace ns_Projectile_GetDesiredTargetWorldLoc

// @f4 0x140fd64d0  game/ai/combat/Projectile.cpp:3823
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("VF1")
namespace ns_Projectile_CheckExplosion {
class Projectile;
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class BGSExplosion;
class EffectSetting;
class MagicItem;
class Explosion;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

static inline void SetRow(NiPoint4& dst, float x, float y, float z, float w) {
    dst.v.x = x;
    dst.v.y = y;
    dst.v.z = z;
    dst.v.w = w;
}

static inline void CopyRow(NiPoint4& dst, const NiPoint4& src) {
    SetRow(dst, src.v.x, src.v.y, src.v.z, src.v.w);
}

class NiAVObject {
public:
    char pad00[0x70];
    NiMatrix3 rotate;
    char padA0[0x108 - 0xa0];
    unsigned char flagsByte;
};

class BGSProjectile {
public:
    char pad00[0xc0];
    unsigned flags;
    char padC4[0xe0 - 0xc4];
    float proximity;
    bool Flag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

// Each resolver writes one pointer. The later lookups retain that value across calls until release.
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectHandle&, TESObjectREFR*&);
template <class T>
struct NiPointer {
    T *p;
    NiPointer() : p(0) {}
    explicit NiPointer(T *ap) : p(ap) {}
    ~NiPointer() { if (p) p->DecRefCount(); }
};

// The mutable handle also resolves to the single pointer owned by the caller.
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectHandle &aHandle, TESObjectREFR *&spOut);
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spOut);

class BGSExplosion {
public:
    char pad00[0x100];
    BGSProjectile* Data_pSpawnProjectile;
    char pad108[0x120 - 0x108];
    float Data_fDamage;
};

class EffectSetting {
public:
    char pad00[0x128];
    float explosionScale;
};

struct SpawnExplosionData {
    BGSExplosion *pExplosion;
    TESObjectCELL *pCell;
    Actor *pOwner;
    TESObjectREFR *pTarget;
    TESObjectREFR *pSource;
    MagicItem *pSpell;
    EffectItem *pEffect;
    MagicCaster* pUnk;
    NiPoint3 location;
    float padLoc;
    NiMatrix3 rotation;
    float scale;
    char padTail[12];
};


class Explosion {
public:
    char pad00[0x5b0];
    BGSObjectInstance weaponSource;
    char pad5c0[0x5e0 - 0x5c0];
    NiPoint3A hitNormal;
};

struct BGSTriggerMineExplosionEvent {
    char pad[8];
    BGSTriggerMineExplosionEvent(TESObjectREFR *apTarget, TESObjectREFR *apMine);
};

struct Event {
    Actor *pTarget;
    Actor *pPlacer;
    TESObjectREFR *pProjectile;
};

struct ImpactData {
    NiPoint3 location;
    NiPoint3 normal;
    char pad18[8];
    ObjectHandle collidee;
};

struct ImpactArray {
    ImpactData *data;
    unsigned capacity;
    unsigned padC;
    unsigned size;
};

struct GlobalState {
    char pad[0x40];
    int mode;
};

extern bool Projectile_CheckExplosionProximity(class Projectile *self);
extern bool BSSoundHandle_Stop(BSSoundHandle *self);
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *apScene, const BSFixedString &aName, bool bTest, bool abDefer);
extern void TaskQueueInterface_QueueSetLightState(TaskQueueInterface *self, TESObjectREFR &arRef, bool abValue);
extern void Projectile_StartCountdownSound(class Projectile *self);
extern bool Projectile_FindBlastNodes(class Projectile *self, NiAVObject *apRoot, NiPoint3 &arBlastPosition);
extern bool EffectSetting_IsExplosionScaleOverridden(const EffectSetting *self);
// The delivery enum is passed as the integer constant 5.
extern EffectItem *MagicItem_GetCostliestEffect(const MagicItem *self, int aeDelivery, bool abAreaOnly);
extern Explosion *Explosion_SpawnExplosion(SpawnExplosionData &arData);
extern BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern unsigned BGSStoryEventManager_AddEvent(BGSStoryEventManager *self, unsigned auiIndex, const void *apEvent);
extern BGSObjectInstance &BGSObjectInstance_operator_assign(BGSObjectInstance *self, const BGSObjectInstance &arCopy);
extern void Projectile_Kill(class Projectile *self);
// The event source address passes directly to Notify as its object pointer.
extern void *InventoryKill_QEventSource();
extern void BSTEventSource_InventoryKill_Event_Notify(void *self, const Event &arEvent);
extern void Actor_Kill(Actor *self, Actor *apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
extern void AIProcess_SetActorsDetectionEvent(AIProcess *self, Actor *apActor, const NiPoint3 &arLocation, int aiSoundLevel, TESObjectREFR *apRef);

extern int BGSExplosion_GetSoundLevelValue(const BGSExplosion *self);
extern const float real_7f7fffff;
extern const float real_3f800000;
extern SettingT<GameSettingCollection> fMinesBlinkMax;
extern SettingT<GameSettingCollection> fMinesBlinkSlow;
extern SettingT<GameSettingCollection> fMinesBlinkFast;
extern unsigned BGSTriggerMineExplosionEvent_uiIndex;
extern BSFixedString FixedStrings_strLightOn;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern GlobalState *BSTSingletonSDMBase_pinstanceS_VATS;
extern NiMatrix3 NiMatrix3_IDENTITY;

static inline Actor *AsActor(TESObjectREFR *p) {
    return p ? (p->cFormType == 0x41 ? static_cast<Actor *>(p) : 0) : 0;
}

struct ActorCause { ActorHandle actor; };

class Projectile : public TESObjectREFR {
public:
    // The reference base ends at slot 73 in the shared declaration.
#define VF1(n) virtual void vf##n();
    VF1(74) VF1(75) VF1(76) VF1(77) VF1(78) VF1(79) VF1(80) VF1(81) VF1(82) VF1(83)
    VF1(84) VF1(85) VF1(86) VF1(87) VF1(88) VF1(89) VF1(90) VF1(91) VF1(92) VF1(93)
    VF1(94) VF1(95) VF1(96) VF1(97) VF1(98) VF1(99) VF1(100) VF1(101) VF1(102) VF1(103)
    VF1(104) VF1(105) VF1(106) VF1(107) VF1(108) VF1(109) VF1(110) VF1(111) VF1(112) VF1(113)
    VF1(114) VF1(115) VF1(116) VF1(117) VF1(118) VF1(119) VF1(120) VF1(121) VF1(122) VF1(123)
    VF1(124) VF1(125) VF1(126) VF1(127) VF1(128) VF1(129) VF1(130) VF1(131) VF1(132) VF1(133)
    VF1(134) VF1(135) VF1(136) VF1(137) VF1(138) VF1(139) virtual NiAVObject *Get3D(); VF1(141) VF1(142) VF1(143)
    VF1(144) VF1(145) VF1(146) VF1(147) VF1(148) VF1(149) VF1(150) VF1(151) VF1(152) VF1(153)
    VF1(154) VF1(155) VF1(156) VF1(157) VF1(158) VF1(159) VF1(160) VF1(161) VF1(162) VF1(163)
    VF1(164) VF1(165) VF1(166) VF1(167) VF1(168) VF1(169) VF1(170) VF1(171) VF1(172) VF1(173)
    VF1(174) VF1(175) VF1(176) VF1(177) VF1(178) VF1(179) VF1(180) VF1(181) VF1(182) VF1(183)
    VF1(184) VF1(185) VF1(186) VF1(187) VF1(188) VF1(189) VF1(190) VF1(191) VF1(192) VF1(193)
    VF1(194) VF1(195) VF1(196) VF1(197) virtual bool vf198(); VF1(199) VF1(200) VF1(201) VF1(202) VF1(203)
    VF1(204) VF1(205) VF1(206) VF1(207) virtual void vf208(); VF1(209) virtual bool vf210();
#undef VF1
    ImpactArray ImpactsA;
    char pad128[0x1a0 - 0x128];
    ActorCause *spActorCause;
    ObjectHandle hShooter;
    ObjectHandle hDesiredTarget;
    BSSoundHandle hSndHandle;
    BSSoundHandle hSndCountdown;
    BGSExplosion *pExplosion;
    MagicItem *pSpell;
    int eCastingSource;
    int padCS;
    EffectSetting *pAVEffect;
    char pad1e0[0x230 - 0x1e0];
    float fExplosionTimer;
    float fBlinkTimer;
    BGSObjectInstance WeaponSource;
    char pad248[0x25c - 0x248];
    float fScale;
    unsigned __int64 uiFlags;
    bool Flag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
protected:
    Explosion *CheckExplosion(float afDelta);
};

// src: PC_PDB_2019 0x140fd64d0
Explosion *Projectile::CheckExplosion(float afDelta) {
    Explosion *pResult = 0;
    TESObjectCELL *pCell = pParentCell;
    if (pCell && pExplosion && !Flag(9)) {
        bool bExplode = true;
        if (!Flag(30)) {
            BGSProjectile *base = reinterpret_cast<BGSProjectile*>(data.pObjectReference);
            if (base->Flag(2) || Flag(10)) {
                if (fExplosionTimer == real_7f7fffff && base->proximity != 0.0f && !Projectile_CheckExplosionProximity(this)) {
                    BSSoundHandle_Stop(&hSndCountdown);
                    bExplode = false;
                } else {
                    fExplosionTimer -= afDelta;
                    if (fExplosionTimer > 0.0f) {
                        fBlinkTimer -= afDelta;
                        if (!(fBlinkTimer > 0.0f)) {
                            NiAVObject *node = BSUtilities_GetObjectByName(Get3D(), FixedStrings_strLightOn, true, true);
                            if (node)
                                TaskQueueInterface_QueueSetLightState(TaskQueueInterface_pInstance, *this, (node->flagsByte & 1) != 0);
                            const float time = fExplosionTimer;
                            const float limit = fMinesBlinkMax.Float();
                            if (time > limit)
                                fBlinkTimer = fMinesBlinkSlow.Float();
                            else
                                fBlinkTimer = (fMinesBlinkSlow.Float() - fMinesBlinkFast.Float()) * (time / limit) + fMinesBlinkFast.Float();
                            Projectile_StartCountdownSound(this);
                        }
                        if (!vf198() || !pExplosion->Data_pSpawnProjectile || !ImpactsA.size)
                            bExplode = false;
                    }
                }
            } else if (!ImpactsA.size) {
                bExplode = false;
            }
        }
        if (bExplode) {
            NiPoint3 location = this->data.Location;
            NiMatrix3 &rot = Get3D() ? Get3D()->rotate : NiMatrix3_IDENTITY;
            Projectile_FindBlastNodes(this, Get3D(), location);
            NiPointer<TESObjectREFR> spshooter;
            ObjectHandle shooter = hShooter;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(shooter, spshooter.p);
            float scale = fScale;
            if (Flag(28) && pAVEffect && !EffectSetting_IsExplosionScaleOverridden(pAVEffect))
                scale = pAVEffect->explosionScale;
            TESObjectREFR *target = 0;
            if (ImpactsA.size) {
                NiPointer<TESObjectREFR> spcollidee;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ImpactsA.data[0].collidee, spcollidee.p);
                target = AsActor(spcollidee.p);
            }
            SpawnExplosionData data;
            data.pExplosion = pExplosion;
            data.pOwner = 0;
            data.pSource = 0;
            data.pSpell = 0;
            data.pEffect = 0;
            data.pUnk = 0;
            data.scale = real_3f800000;
            data.pTarget = target;
            data.pCell = pCell;
            if (Flag(13) && ImpactsA.size) {
                data.location = ImpactsA.data[0].location;
                data.location.x += ImpactsA.data[0].normal.x;
                data.location.y += ImpactsA.data[0].normal.y;
                data.location.z += ImpactsA.data[0].normal.z;
            } else {
                data.location = location;
            }
            CopyRow(data.rotation.m_pEntry[0], rot.m_pEntry[0]);
            CopyRow(data.rotation.m_pEntry[1], rot.m_pEntry[1]);
            CopyRow(data.rotation.m_pEntry[2], rot.m_pEntry[2]);
            data.pSpell = pSpell;
            data.scale = scale;
            data.pEffect = pSpell ? MagicItem_GetCostliestEffect(pSpell, MagicSystem::DELIVERY_COUNT, true) : 0;
            data.pSource = this;
            if (!Flag(10)) {
                if (spActorCause) {
                    ActorHandle h = spActorCause->actor;
                    NiPointer<Actor> spactorOwner;
                    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(h, spactorOwner);
                    data.pOwner = spactorOwner.p;
                } else {
                    data.pOwner = static_cast<Actor *>(spshooter.p);
                }
            }
            pResult = Explosion_SpawnExplosion(data);
            if (pResult) {
                TESObjectREFR *resolved = 0;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hDesiredTarget, resolved);
                NiPointer<TESObjectREFR> sptarget(resolved);
                BGSTriggerMineExplosionEvent mineEvent(sptarget.p, this);
                BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSTriggerMineExplosionEvent_uiIndex, &mineEvent);
                if (ImpactsA.size && vf198()) {
                    __declspec(align(16)) NiPoint3A n;
                    n.x = ImpactsA.data[0].normal.x;
                    n.y = ImpactsA.data[0].normal.y;
                    n.z = ImpactsA.data[0].normal.z;
                    pResult->hitNormal = n;
                }
                if (WeaponSource.pObject)
                    BGSObjectInstance_operator_assign(&pResult->weaponSource, WeaponSource);
            }
            if (Flag(15)) {
                if (BSTSingletonSDMBase_pinstanceS_VATS->mode == 1)
                    vf208();
                Projectile_Kill(this);
            }
            if (pExplosion->Data_fDamage > 0.0f && Flag(10)) {
                TESObjectREFR *resolved = 0;
                ObjectHandle desired = hDesiredTarget;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(desired, resolved);
                NiPointer<TESObjectREFR> sptriggeringActor(resolved);
                if (sptriggeringActor.p) {
                    Actor *victim = AsActor(sptriggeringActor.p);
                    if (victim) {
                        Actor *killer = AsActor(spshooter.p);
                        if (killer) {
                            Event ev;
                            ev.pTarget = victim;
                            ev.pPlacer = killer;
                            ev.pProjectile = this;
                            BSTEventSource_InventoryKill_Event_Notify(InventoryKill_QEventSource(), ev);
                            Actor_Kill(victim, killer, 0.0f, true, false);
                            AIProcess *proc = killer->pCurrentProcess;
                            AIProcess_SetActorsDetectionEvent(proc, killer, victim->data.Location, BGSExplosion_GetSoundLevelValue(pExplosion), victim);
                        }
                    }
                }
            } else if (vf210()) {
                TESObjectREFR *resolved = 0;
                ObjectHandle desired = hDesiredTarget;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(desired, resolved);
                NiPointer<TESObjectREFR> spcollidee(resolved);
                if (spcollidee.p) {
                    Actor *collidee = AsActor(spcollidee.p);
                    if (collidee) {
                        AIProcess *proc = collidee->pCurrentProcess;
                        if (proc)
                            AIProcess_SetActorsDetectionEvent(proc, collidee, this->data.Location, BGSExplosion_GetSoundLevelValue(pExplosion), this);
                    }
                }
            }
        }
    }
    return pResult;
}
}   // namespace ns_Projectile_CheckExplosion
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("VF1")
