// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <functional>
#include <math.h>
#include <xmmintrin.h>
#include "Actor.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <immintrin.h>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <atomic>
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "shared/Point3.h"
#include "shared/BGSEquipIndex.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "BSTEventSource.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include "shared/CombatTarget.h"
#include "types/BSTimer.h"
#include "types/TESObjectCELL.h"
#include "types/BGSCameraPath.h"
#include "types/ImageSpaceModifierInstanceForm.h"
#include "types/ImageSpaceModifierInstanceRB.h"
#include "types/BGSCameraShot.h"
#include "types/VATSCameraContext.h"
#include "enums/DETECTION_PRIORITY.h"
#include "types/BGSEntryPoint.h"
#include "types/bhkCharacterController.h"

// @f4 0x140fe3670  game/ai/combat/VATS.cpp:2497
namespace ns_VATS_GetTargetPos {
extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;



struct Actor {
    uint64_t unk00;
    uint64_t SourceFiles;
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
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    __m128 offset;
};

struct VATS {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t CommandsA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    VATSCameraContext* rCameraContext;
    uint64_t unk50;
    uint64_t spFirstProjectile;
    uint64_t spLastProjectile;
    uint64_t unk68;
    uint64_t pMeleeAttack;
    uint64_t spVATSLight;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t spVATSTarget;
    Actor* spVATSAttacker;
    void GetTargetPos(NiPoint3* out);
};

NiPoint3* BGSCameraShot_GetTargetPos(void* source, NiPoint3* temp);
extern "C" float Actor_GetEyeLevel(Actor* effect);

void VATS::GetTargetPos(NiPoint3* arPos)
{
    VATSCameraContext* reference = rCameraContext;
    arPos->x = NiPoint3_INFINITY_POINT3;
    arPos->y = NiPoint3_INFINITY_POINT3_y;
    arPos->z = NiPoint3_INFINITY_POINT3_z;

    if (reference->pCamera != 0) {
        NiPoint3 temp;
        NiPoint3* result = BGSCameraShot_GetTargetPos(reference->pCamera, &temp);
        *arPos = *result;
    }

    if (NiPoint3_INFINITY_POINT3 != arPos->x || NiPoint3_INFINITY_POINT3_y != arPos->y || NiPoint3_INFINITY_POINT3_z != arPos->z)
        return;

    if (spVATSAttacker != 0) {
        float offsetDelta = Actor_GetEyeLevel(spVATSAttacker);
        Actor* effect = spVATSAttacker;
        __m128 addend;
        addend.m128_f32[0] = 0.0f;
        addend.m128_f32[1] = 0.0f;
        addend.m128_f32[2] = offsetDelta;
        __m128 sum = _mm_add_ps(effect->offset, addend);
        arPos->x = sum.m128_f32[0];
        arPos->y = sum.m128_f32[1];
        arPos->z = sum.m128_f32[2];
    }
}
}   // namespace ns_VATS_GetTargetPos

// @f4 0x140fe39f0  game/ai/combat/VATS.cpp:2574
namespace ns_VATS_SetMagicTimeSlowdown {

extern BSTimer appTimer;

struct VATS
{
    uint8_t padding[0x84];
    float magicTimeSlowdown;
    float magicPlayerSlowdown;

    void SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult);
};

extern float real_3f800000;

// src: PC_PDB_2019 0x140fe39f0
void VATS::SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult)
{
    if (afTimeMult > 0.0f)
    {
        appTimer.SetGlobalTimeMultiplier(afTimeMult, false);
        magicTimeSlowdown = afTimeMult;
        magicPlayerSlowdown = afPlayerMult;
        return;
    }

    if (magicTimeSlowdown > 0.0f)
    {
        appTimer.SetGlobalTimeMultiplier(real_3f800000, false);
        magicTimeSlowdown = afTimeMult;
        magicPlayerSlowdown = afPlayerMult;
        return;
    }

    magicTimeSlowdown = afTimeMult;
    magicPlayerSlowdown = afPlayerMult;
}
}   // namespace ns_VATS_SetMagicTimeSlowdown

// @f4 0x140fe4ed0  game/ai/combat/VATS.cpp:2853
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_VATS_UpdateVATSLight {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct ReferenceDispatch
{
    void* baseMethods[0x460 / 8];
    NiAVObject* (*get3D)(TESObjectREFR*);
};

// The reference returns its scene object through the virtual slot at 0x460.
static inline NiAVObject* get3D(TESObjectREFR* ref)
{
    return (*reinterpret_cast<ReferenceDispatch**>(ref))->get3D(ref);
}

static inline Actor* asActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

static inline AIProcess* getProcess(const Actor* actor)
{
    return actor->pCurrentProcess;
}

struct NiPointLight;
struct LightDispatch
{
    void* sceneMethods[0x168 / 8];
    void (*update)(NiPointLight*, unsigned);
};

struct NiPointLight
{
    LightDispatch* dispatch;
    unsigned char transforms[0x98];
    NiPoint3 position;
    unsigned char lightState[0x80];
    NiPoint3 diffuse, radius;
};

struct BSLight
{
    unsigned char handleState[0xb8];
    NiPointLight* light;
};

// The light writes reload the stored pointer between updates.
struct LightPointer : NiPointer<BSLight>
{
    using NiPointer<BSLight>::m_pObject;
};

class VATS
{
  public:
    unsigned char state[0x78];
    LightPointer spVATSLight;
    NiPointLight* pointLight() const { return spVATSLight.m_pObject->light; }
    void UpdateVATSLight(const NiPoint3& arAttackerPos, const NiPointer<TESObjectREFR>& aspVictim);
};

// Minimum and maximum scene light, yaw, distance and elevation settings.
extern float fVATSLightLevelMin_uValue_str, fVATSLightLevelMax_uValue_str, fVATSLightAngle_uValue_str, fVATSLightDistance_uValue_str, fVATSLightElevation_uValue_str;
// Red, green and blue light settings.
extern float fVatsLightColorR_uValue_str, fVatsLightColorG_uValue_str, fVatsLightColorB_uValue_str;
extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMIdentityR2;
extern const float real_42c80000;
extern void DirectX_XMScalarSinCos(float* sine, float* cosine, float angle);

// Both light queries take only the actor process as their receiver.
extern float AIProcess_GetActorLightLevel(const AIProcess* process);
extern float AIProcess_CalculateDynamicLightValue(const AIProcess* process);

static inline NiPoint3 rotateAboutZ(const NiMatrix3& m, const NiPoint3& v)
{
    NiPoint3 result;
    result.y = m.m_pEntry[1].v.x * v.x + m.m_pEntry[1].v.y * v.y + m.m_pEntry[1].v.z * v.z;
    result.z = m.m_pEntry[2].v.x * v.x + m.m_pEntry[2].v.y * v.y + m.m_pEntry[2].v.z * v.z;
    result.x = m.m_pEntry[0].v.x * v.x + m.m_pEntry[0].v.y * v.y + m.m_pEntry[0].v.z * v.z;
    return result;
}

static inline float interpolate(float t, float from, float to)
{
    float slope = to - from;
    float term = t * slope;
    return from + term;
}

// src: PC_PDB_2019 0x140fe4ed0
void VATS::UpdateVATSLight(const NiPoint3& arAttackerPos, const NiPointer<TESObjectREFR>& aspVictim)
{
    if (!aspVictim || !get3D(aspVictim) || !spVATSLight.m_pObject)
        return;
    Actor* actor = asActor(aspVictim);
    AIProcess* process = actor ? getProcess(actor) : 0;
    if (!actor || !process)
        return;

    const auto root = std::cref(*get3D(aspVictim));
    NiPoint3 vec;
    vec = arAttackerPos - aspVictim->data.Location;
    NiMatrix3 basis;
    float sinAngle, cosAngle;
    DirectX_XMScalarSinCos(&sinAngle, &cosAngle, -fVATSLightAngle_uValue_str);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    __m128 row = _mm_unpacklo_ps(c, s);
    _mm_store_ps(basis.m_pEntry[0].m_pt, row);
    _mm_store_ps(basis.m_pEntry[1].m_pt, _mm_mul_ps(_mm_shuffle_ps(row, row, 0xe1), DirectX_g_XMNegateX));
    _mm_store_ps(basis.m_pEntry[2].m_pt, DirectX_g_XMIdentityR2);
    vec.Unitize();
    NiPoint3 position = root.get().m_kWorldBound.m_kCenter
                      + rotateAboutZ(basis, vec) * fVATSLightDistance_uValue_str;
    position.z += fVATSLightElevation_uValue_str;

    float ambient = AIProcess_GetActorLightLevel(process);
    ambient -= real_42c80000 * AIProcess_CalculateDynamicLightValue(process);
    NiPoint3 color(fVatsLightColorR_uValue_str, fVatsLightColorG_uValue_str, fVatsLightColorB_uValue_str);
    float t = (ambient - fVATSLightLevelMin_uValue_str) / (fVATSLightLevelMax_uValue_str - fVATSLightLevelMin_uValue_str);
    float intensity = interpolate(t, 1.0f, 0.0f);

    float weight = 1.0f;
    if (!(intensity > weight))
    {
        weight = 0.0f;
        if (intensity >= weight)
            weight = intensity;
    }
    color = color * weight;
    NiPoint3 offset = position - get3D(aspVictim)->m_kWorldBound.m_kCenter;
    float diameter = sqrtf(offset.Dot(offset)) * 2.0f;

    NiPointLight* light = pointLight();
    light->position = position;
    light->radius = NiPoint3(diameter, diameter, diameter);
    pointLight()->diffuse = color;
    light = pointLight();
    light->dispatch->update(light, 0);
}
}   // namespace ns_VATS_UpdateVATSLight
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140fe5930  game/ai/combat/VATS.cpp:4083
#pragma push_macro("GetActorValues")
#pragma push_macro("HandleEntryPoint")
#pragma push_macro("PlayMenuSound")
#pragma push_macro("RandomFloat0To1")
#pragma push_macro("ReleaseVATSCommand")
namespace ns_VATS_ProcessEvent_TESDeathEvent {
#define GetActorValues BSTSingletonImplicit_ActorValue_QInstance
#define ReleaseVATSCommand BSTSmartPointerIntrusiveRefCount_VATSCommand_Release
#define PlayMenuSound UIUtils_PlayMenuSound_char
#define RandomFloat0To1 BSRandom_Float0To1
#define HandleEntryPoint BGSEntryPoint_HandleEntryPoint

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refs;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *p = spInstanceData;
    if (p && !_InterlockedDecrement(&p->refs))
      delete p;
  }
  BGSObjectInstance &operator=(const BGSObjectInstance &) throw();
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  ~BGSObjectInstanceT() throw() {}
};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const throw();
  virtual float GetPermanentActorValue(const ActorValueInfo &) const throw();
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
  virtual void ModBaseActorValue(const ActorValueInfo &, float);
  virtual void ModActorValue(unsigned, const ActorValueInfo &, float);
  virtual float GetModifier(unsigned, const ActorValueInfo &) const;
  virtual void RestoreActorValue(const ActorValueInfo &, float) throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char eventAndGraphInterfaces[0x28];
  ActorValueOwner values;
};
class Actor : public TESObjectREFR {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const
      throw();
  BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const throw();
};
class ActorValue {
public:
  ActorValueInfo *health, *actionPoints;
};
extern ActorValue &GetActorValues() throw();
extern Actor *pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern bool HandleEntryPoint(int, Actor *, ...) throw();
extern float RandomFloat0To1() throw();
extern void IncreaseCriticalCharge_float(float, bool) throw();

extern void PlayMenuSound(const char *) throw();
extern void SpendCriticalCharge() throw();
extern void IncreaseCriticalCharge_VATS() throw();
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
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
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = rEntry.spPointer.m_pObject;
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

class VATSCommand {
public:
  long uiRefCount;
  unsigned eAction;
  ObjectRefHandle hTarget;
  char limbAndHitData[0x121 - 12];
  bool bStranger : 1, bParalyzingPalm : 1, bLeftHandCast : 1,
      bExecuteAction : 1, bActionExecuteSuccess : 1,
      bNextShotCausesCritical : 1, bSpendCriticalCharge : 1,
      bAttackChanceHit : 1;
  bool bShotFired : 1, bCriticalAttack : 1, bSyncedAnim : 1, bAttemptChain : 1,
      bAllowWarp : 1, bMeleeSneakAttack : 1;
};
extern void ReleaseVATSCommand(VATSCommand *) throw();
struct CommandPtr {
  VATSCommand *ptr;
  CommandPtr() throw() : ptr(0) {}
  ~CommandPtr() throw() { ReleaseVATSCommand(ptr); }
  void Set(VATSCommand *next) throw() {
    VATSCommand *old = ptr;
    if (old != next) {
      ptr = next;
      if (next)
        _InterlockedIncrement(&next->uiRefCount);
      ReleaseVATSCommand(old);
    }
  }
  VATSCommand *operator->() const { return ptr; }
};
struct TESDeathEvent {
  TESObjectREFR *actorDying;
  Actor *actorKiller;
  bool dead;
};
enum BSEventNotifyControl { Continue };
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
class VATS : public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent> {
public:
  void *singletonStorage;
  struct CommandArray : BSTArrayHeapAllocator, BSTArrayBase {
  } CommandsA;
  char cameraAndTarget[0x98 - 0x40];
  Actor *spVATSAttacker;
  char otherCommands[0xcb - 0xa0];
  bool bFirstAttackFired;
  char shutdownState[4];
  BSSpinLock kSpinLock;
  virtual BSEventNotifyControl
  ProcessEvent(const TESDeathEvent &, BSTEventSource<TESDeathEvent> *) throw();
};
// src: PC_PDB_2019 0x140fe5930
BSEventNotifyControl
VATS::ProcessEvent(const TESDeathEvent &arEvent,
                   BSTEventSource<TESDeathEvent> *) throw() {
  CommandPtr command;
  if (!arEvent.dead) {
    bool current;
    {
      BSAutoLock<BSSpinLock> lock(kSpinLock);
      if (CommandsA.size) {
        VATSCommand *first = *static_cast<VATSCommand **>(CommandsA.data);
        command.Set(first);
      }
      current = command.ptr != 0;
    }

    if (current) {
      NiPointer<TESObjectREFR> sptarget;
      RefrHandles::GetSmartPointer(command->hTarget, sptarget);
      if (sptarget && sptarget == arEvent.actorDying &&
          arEvent.actorKiller == spVATSAttacker) {
        if (command->bStranger)
          PlayMenuSound("MUSMysteriousStrangerB");
        if (spVATSAttacker == TESObjectREFR_pPlayerRefr && command->bSyncedAnim &&
            !command->bShotFired) {
          if (command->bCriticalAttack && command->bSpendCriticalCharge)
            SpendCriticalCharge();
          else if (!command->bCriticalAttack && command->bAttackChanceHit &&
                   command->bActionExecuteSuccess)
            IncreaseCriticalCharge_VATS();
          command->bShotFired = true;
          bFirstAttackFired = true;
        }
        float fawardAPChance = 0;
        Actor *player = pPlayer_2;
        BGSObjectInstanceT<TESObjectWEAP> weapon =
            player->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        if (!weapon.pObject)
          static_cast<BGSObjectInstance &>(weapon) = player->GetUnarmedWeapon();
        HandleEntryPoint(107, pPlayer_2, &weapon, &pPlayer_2,
                         &fawardAPChance);
        const float chance = fawardAPChance;
        if (chance > 0 && RandomFloat0To1() <= chance) {
          ActorValueOwner &owner = pPlayer_2->values;
          ActorValueInfo *current = GetActorValues().actionPoints;
          ActorValueInfo *permanent = GetActorValues().actionPoints;
          ActorValueInfo *restore = GetActorValues().actionPoints;
          owner.RestoreActorValue(*restore,
                                  owner.GetPermanentActorValue(*permanent) -
                                      owner.GetActorValue(*current));

          float ffillCriticalCharge = 0;
          HandleEntryPoint(BGSEntryPoint::SET_VATS_CRIT_FILL_ON_AP_REWARD, pPlayer_2, &ffillCriticalCharge);
          if (ffillCriticalCharge > 0)
            IncreaseCriticalCharge_float(0, true);
        }
      }
    }
  }

  return Continue;
}
}   // namespace ns_VATS_ProcessEvent_TESDeathEvent
#pragma pop_macro("GetActorValues")
#pragma pop_macro("HandleEntryPoint")
#pragma pop_macro("PlayMenuSound")
#pragma pop_macro("RandomFloat0To1")
#pragma pop_macro("ReleaseVATSCommand")

// @f4 0x140fe6840  game/ai/combat/VATS.cpp:3019
namespace ns_VATS_DoVATSRangedKillCamera {
extern const __m128 DirectX_g_XMInfinity;
struct NiPoint3A {
  __m128 value;
  float Distance(const NiPoint3A &other) const {
    __m128 d = _mm_sub_ps(value, other.value), prod = _mm_mul_ps(d, d);
    __m128 zx = _mm_shuffle_ps(prod, prod, 0x66);
    prod = _mm_add_ss(prod, zx);
    zx = _mm_shuffle_ps(zx, zx, 0x55);
    __m128 sum = _mm_add_ss(prod, zx);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
    __m128 inf = DirectX_g_XMInfinity;
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(inf, len), len));
  }
};
class TESObjectREFR {
public:
  char referenceState[0xd0];
  NiPoint3A position;
};
class TESRace {
public:
  char raceData[0x1ac];
  unsigned eSize;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x338];
  TESRace *pRace;
};
class TESObjectWEAP {
public:
  char weaponData[0x2cf];
  signed char eType;
};
extern BGSEquipIndex BGSEquipIndex_INVALID;
extern float fVATSRangedLongDistance_uValue_str, fVATSRangedLowHealthPercent_uValue_str, fVATSRangedPercentSneakKill_uValue_str, fVATSRangedPercentTargetNoThreat_uValue_str,
    fVATSRangedTargetLowLevelMult_uValue_str, fVATSRangedPercentMin_uValue_str;
extern bool Actor_ShouldAttackKillActor(Actor *self, class Actor *apTarget);
extern unsigned short Actor_GetLevel(Actor const *self);
extern float Actor_GetHealthPercentage(Actor const *self);
extern bool BGSLocation_IsBoss(class TESObjectREFR const &arRef);
extern bool Actor_IsSneaking(Actor const *self);
extern int Actor_RequestDetectionLevel(Actor *self, class Actor *apTarget, int aePriority);
extern bool Actor_IsInCombatWithActor(Actor const *self, class Actor *apActor);
extern bool Actor_IsAttacking(Actor const *self, class BGSEquipIndex aEquipIndex);
extern float CombatFormulas_GetRandomBetween(float afMin, float afMax);
static inline bool Healthy(Actor *actor, float threshold) {
  return Actor_GetHealthPercentage(actor) * 100.f >= threshold;
}
class VATS {
protected:
  bool DoVATSRangedKillCamera(Actor *, Actor *, TESObjectWEAP *);
};
// src: PC_PDB_2019 0x140fe6840
bool VATS::DoVATSRangedKillCamera(Actor *apAttacker, Actor *apTarget,
                                  TESObjectWEAP *apWeapon) {
  if (!apAttacker || !apTarget)
    return false;
  float distance = apAttacker->position.Distance(apTarget->position);
  if (distance < fVATSRangedLongDistance_uValue_str && !Actor_ShouldAttackKillActor(apTarget, apAttacker) &&
      Actor_GetLevel(apAttacker) >= Actor_GetLevel(apTarget) &&
      Healthy(apAttacker, fVATSRangedLowHealthPercent_uValue_str) &&
      !(apTarget->pRace && apTarget->pRace->eSize >= bhkCharacterController::CS_SIZING &&
        apTarget->pRace->eSize <= 3) &&
      !BGSLocation_IsBoss(*apTarget)) {
    int type = apWeapon ? apWeapon->eType : 0;
    bool sneak = Actor_IsSneaking(apAttacker) && type == 7 &&
                 Actor_RequestDetectionLevel(apTarget, apAttacker, DETECTION_PRIORITY_NORMAL) <= 0;
    bool attacking = Actor_IsInCombatWithActor(apTarget, apAttacker) &&
                     Actor_IsAttacking(apTarget, BGSEquipIndex_INVALID);
    float bonus = sneak ? fVATSRangedPercentSneakKill_uValue_str : (!attacking ? fVATSRangedPercentTargetNoThreat_uValue_str : 0.f);
    float multiplier = fVATSRangedTargetLowLevelMult_uValue_str;
    if (Actor_GetLevel(apTarget) < Actor_GetLevel(apAttacker) * multiplier)
      bonus += fVATSRangedPercentTargetNoThreat_uValue_str;
    float roll = CombatFormulas_GetRandomBetween(0.f, 100.f);
    float percent = distance / (fVATSRangedLongDistance_uValue_str * .01f);
    if (roll > (fVATSRangedPercentMin_uValue_str > percent ? fVATSRangedPercentMin_uValue_str : percent) - bonus)
      return false;
  }
  return true;
}
}   // namespace ns_VATS_DoVATSRangedKillCamera

// @f4 0x140fe7450  game/ai/combat/VATS.cpp:236
namespace ns_GetTimesForClipFromEventOnActor {
extern float real_7f7fffff;

void BSTArrayBase_ctor(BSTArrayBase* self) throw();
void BSTArrayBase_dtor(BSTArrayBase* self) throw();

class BSStringPool { public: struct Entry; };

template <class T>
struct NiPointer
{
    T* m_pObject;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        if (ptr)
            ptr->DecRef();
    }
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    T* ptr;
};

class BSAnimationGraphManager
{
public:
    virtual void* DeleteThis(unsigned int flags) throw();
    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
    volatile long refCount;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void v0(); virtual void NotifyAnimationGraphImpl(); virtual void EventSuccessfullyProcessed(); virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& out) const throw();
};

class Actor
{
public:
    uint8_t unk00[0x48];
    IAnimationGraphManagerHolder animationGraphHolder;
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData() throw();
        uint8_t unk00[0x20];
    };
}

template <class T>
class BSScrapArray
{
public:
    BSScrapArray() throw()
    {
        alloc.heap = 0;
        alloc.data = 0;
        alloc.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray() throw()
    {
        T* items = (T*)alloc.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    items->~T();
                    ++items;
                }
            }
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator alloc;
    BSTArrayBase base;
};

namespace AnimationSystemUtils
{
    bool GetClipInfo(const BSAnimationGraphManager& manager, int clipIndex, BSScrapArray<UtilsClipData>& clipData) throw();
    bool GetTimesForClipDataFromEvent(const BSScrapArray<UtilsClipData>& clipData, const BSFixedString& eventName,
                                      float& eventTime, float& currentTime, bool unk) throw();
}

namespace {

// src: PC_PDB_2019 0x140fe7450
bool GetTimesForClipFromEventOnActor(const NiPointer<Actor>& arActor, const BSFixedString& arEventName,
                                     float& arEventTimeSec, float& arCurrentClipTimeSec) throw()
{
    float feventTime = 3.402823466e+38f;
    float fcurrentTime = 3.402823466e+38f;
    BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
    if (arActor.m_pObject->animationGraphHolder.GetAnimationGraphManager(spgraphManager))
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> rclipDataA;
        if (AnimationSystemUtils::GetClipInfo(*spgraphManager, -1, rclipDataA)
            && AnimationSystemUtils::GetTimesForClipDataFromEvent(rclipDataA, arEventName, feventTime, fcurrentTime, true))
        {
            arEventTimeSec = feventTime;
            arCurrentClipTimeSec = fcurrentTime;
        }
    }
    return feventTime != real_7f7fffff;
}

}
}   // namespace ns_GetTimesForClipFromEventOnActor

// @f4 0x140fe75a0  game/ai/combat/VATS.cpp:265
namespace ns_GetTimeUntilImpactFrameSec {
struct NiRefObject {
    virtual void s0();
    virtual unsigned char s1();
};

extern float real_7f7fffff;
extern unsigned char fVATSCameraAutoMeleeHitTimeSec_uValue_str[];
extern unsigned char FixedStrings_strHitFrame[];

unsigned char GetTimesForClipFromEventOnActor_NiPointer_Actor(__int64, __int64, __int64, __int64);
__int64 BSFixedString_ctor_char(__int64, __int64);
int BSFixedString_dtor(__int64);

unsigned char GetTimeUntilImpactFrameSec(__int64 arVATSAttacker, __int64 arVATSTarget, __int64 arHitFrameSec, unsigned char abSyncedAnim, unsigned char abAutomaticMelee)
{
    unsigned char ret_p2;
    struct { __int64 q[1]; } lframe;
    float v1006;
    __int64 v1001;
    __int64 v1009;
    __int64 v1010;
    __int64 sptarget;
    __int64 v1011;
    __int64 v1012;
    __int64 v1017;
    __int64 v1026;
    __int64 v1027;
    __int64 v1043;
    int v1048;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1060;
    float v1073;
    __int64 v1074;
    __int64 v1075;

    {
      char funused;
      __int64 t4;
      int t6;
      __int64 t14;
      unsigned int t16;
      v1006 = (float)(real_7f7fffff);
      std::atomic_signal_fence(std::memory_order_seq_cst);
      ((float*)arHitFrameSec)[0] = 3.402823466e+38f;
      if ((unsigned char)(abSyncedAnim) != (bool)0) {
          v1001 = (__int64)(*(__int64*)((char*)((__int64)(arVATSTarget))));
          v1009 = (unsigned int)((unsigned int)0);
          v1010 = (__int64)(((unsigned char)(&*(unsigned char*)((char*)(v1001) + 26))[0] == (unsigned char)65) ? v1001 : v1009);
          sptarget = (__int64)(v1010);
          if (v1010 != (__int64)0) {
              t4 = (__int64)((__int64)&*(int*)((char*)(v1010) + 40));
              t6 = (int)_InterlockedIncrement((long*)(t4));
              v1011 = (__int64)((__int64)"KillActor");
              v1012 = (__int64)((__int64)&lframe);
              v1017 = (__int64)BSFixedString_ctor_char((__int64)(v1012), (__int64)(v1011));
              v1026 = (__int64)((__int64)&funused);
              v1027 = (__int64)((__int64)&sptarget);
              GetTimesForClipFromEventOnActor_NiPointer_Actor((__int64)(v1027), (__int64)(v1017), (__int64)(arHitFrameSec), (__int64)(v1026));
              v1043 = (__int64)((__int64)&lframe);
              v1048 = (int)BSFixedString_dtor((__int64)(v1043));
              v1057 = (__int64)(v1010 + (__int64)32);
              v1058 = (unsigned int)((int)(-1));
              t14 = (__int64)((__int64)&*(int*)((char*)(v1057) + 8));
              v1001 = (unsigned int)_InterlockedDecrement((long*)(t14));
              t16 = (unsigned int)((unsigned int)(v1001) & (unsigned int)1023);
              if (t16 == (unsigned int)0) {
                  v1060 = (__int64)(*(__int64*)((char*)(v1057)));
                  v1001 = (unsigned char)((NiRefObject*)(v1057))->s1();
              }
              if (v1006 != (float)((float*)arHitFrameSec)[0]) { ret_p2 = (unsigned char)1; {
                return ret_p2;
              } }
          }
      }
      if ((unsigned char)(abAutomaticMelee) != (unsigned char)0) {
          v1073 = (float)(*(float*)fVATSCameraAutoMeleeHitTimeSec_uValue_str);
          ((float*)arHitFrameSec)[0] = (float)(v1073);
      } else {
          v1074 = (__int64)((__int64)&funused);
          v1075 = (__int64)((__int64)FixedStrings_strHitFrame);
          v1001 = (unsigned char)GetTimesForClipFromEventOnActor_NiPointer_Actor((__int64)(arVATSAttacker), (__int64)(v1075), (__int64)(arHitFrameSec), (__int64)(v1074));
      }
    }
    ret_p2 = (unsigned char)(v1006 != (float)((float*)arHitFrameSec)[0]);

    return ret_p2;
}
}   // namespace ns_GetTimeUntilImpactFrameSec

// @f4 0x140fe7690  game/ai/combat/VATS.cpp:296
namespace ns_IncreaseCriticalCharge_float {
// void `anonymous namespace'::IncreaseCriticalCharge(float afCritAdjust, bool abFillBar)
// src: PC_PDB_2019 0x140fe7690
class Actor;

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { kModCriticalChargeOnSneakHit = 0x89 };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace BSRandom { float Float0To1(); }

class Actor
{
public:
    char pad00[0xd48];
};

class PlayerCharacter : public Actor
{
public:
    void SetVATSCriticalCharge(float afCharge);
    void SetVATSCriticalCount(unsigned int auiCount);
    float fVATSCriticalCharge;         // +0xd48
    unsigned int uiVATSCriticalCount;  // +0xd4c
    unsigned int uiMaxVATSCriticalCount; // +0xd50
};

extern PlayerCharacter* pPlayer_2; // PlayerCharacter::GetSingleton()
extern const float fVATSCriticalChargeLimit_uValue_str;     // 1.0f

void IncreaseCriticalCharge_float(float afCritAdjust, bool abFillBar)
{
    float fCharge = afCritAdjust + pPlayer_2->fVATSCriticalCharge;
    if (fCharge >= fVATSCriticalChargeLimit_uValue_str)
    {
        unsigned int uiCount = pPlayer_2->uiVATSCriticalCount;
        unsigned int uiMax = pPlayer_2->uiMaxVATSCriticalCount;
        if (uiMax && uiCount < uiMax)
        {
            while (fCharge > fVATSCriticalChargeLimit_uValue_str && uiCount < uiMax)
            {
                ++uiCount;
                fCharge -= fVATSCriticalChargeLimit_uValue_str;
                float fextraCritChance = 0.0f;
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModCriticalChargeOnSneakHit, pPlayer_2, &fextraCritChance);
                const float fChance = fextraCritChance;
                if (!(BSRandom::Float0To1() > fChance))
                    fCharge += fVATSCriticalChargeLimit_uValue_str;
            }
            if (abFillBar && fCharge >= fVATSCriticalChargeLimit_uValue_str)
                ++uiCount;
            pPlayer_2->SetVATSCriticalCount(uiMax < uiCount ? uiMax : uiCount);
        }
    }
    if (abFillBar)
        fCharge = fVATSCriticalChargeLimit_uValue_str;
    pPlayer_2->SetVATSCriticalCharge(fVATSCriticalChargeLimit_uValue_str < fCharge ? fVATSCriticalChargeLimit_uValue_str : fCharge);
}
}   // namespace ns_IncreaseCriticalCharge_float

// @f4 0x140fe7990  game/ai/combat/VATS.cpp:354
namespace ns_SpendCriticalCharge {
struct PlayerCharacter
{
    uint8_t unk00[0xd48];
    float fVATSCriticalCharge;
    uint32_t uiVATSCriticalCount;
    uint32_t uiMaxVATSCriticalCount;
};

extern float fVATSCriticalChargeLimit_uValue_str;
extern PlayerCharacter* pPlayer_2;

void PlayerCharacter_SetVATSCriticalCharge(PlayerCharacter* state, float value);
void PlayerCharacter_SetVATSCriticalCount(PlayerCharacter* state, uint32_t index);
void BGSEntryPoint_HandleEntryPoint(uint32_t code, PlayerCharacter* state, float* out);
float BSRandom_Float0To1();

void SpendCriticalCharge()
{
    PlayerCharacter* state = pPlayer_2;
    if (state->fVATSCriticalCharge >= fVATSCriticalChargeLimit_uValue_str)
        PlayerCharacter_SetVATSCriticalCharge(pPlayer_2, 0.0f);
    else
    {
        uint32_t index = pPlayer_2->uiVATSCriticalCount;
        if (index != 0)
            PlayerCharacter_SetVATSCriticalCount(pPlayer_2, index - 1);
    }

    float fextraCritChance = 0.0f;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_VATS_CRIT_FILL_CHANCE_ON_USE, pPlayer_2, &fextraCritChance);
    float value = fextraCritChance;
    if (BSRandom_Float0To1() > value)
        return;

    float acc = fVATSCriticalChargeLimit_uValue_str + pPlayer_2->fVATSCriticalCharge;
    if (acc >= fVATSCriticalChargeLimit_uValue_str)
    {
        uint32_t index = pPlayer_2->uiVATSCriticalCount;
        uint32_t limit = pPlayer_2->uiMaxVATSCriticalCount;
        if (limit != 0 && index < limit)
        {
            while (acc > fVATSCriticalChargeLimit_uValue_str)
            {
                if (limit <= index)
                    break;
                ++index;
                acc -= fVATSCriticalChargeLimit_uValue_str;
                float sampleSlot = 0.0f;
                BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_VATS_CRIT_FILL_CHANCE_ON_BANK, pPlayer_2, &sampleSlot);
                float sample = sampleSlot;
                if (BSRandom_Float0To1() > sample)
                {
                }
                else
                    acc += fVATSCriticalChargeLimit_uValue_str;
            }
            if (limit < index)
                index = limit;
            PlayerCharacter_SetVATSCriticalCount(pPlayer_2, index);
        }
    }

    float result = fVATSCriticalChargeLimit_uValue_str;
    if (result >= acc)
        result = acc;
    PlayerCharacter_SetVATSCriticalCharge(pPlayer_2, result);
}
}   // namespace ns_SpendCriticalCharge

// @f4 0x140fe8190  game/ai/combat/VATS.cpp:1475
namespace ns_VATSUtils_HandleDeferredPath {
struct BSPathingSolution
{
	float ComputeTotalPathLength() const;
	bool FindPointOnPath(float afT, float afLength, bool abFlag, float& arfDistance, NiPoint3A& arPoint, float afScale) const;
	uint32_t refCount;
	char unk04[0xA0 - 0x04];
	uint32_t pointCount;
	uint32_t GetCount() const { return pointCount; }
};

struct CurveHandle
{
	BSPathingSolution* ptr;
};

struct PathSource
{
	char unk00[0x58];
	Point3 position;
};

extern float VATSUtils_fPathGenerationTimer;
extern float fVATSPathGenTimeMax_uValue_str;
extern float VATSUtils_fDesiredWarpRadius;
extern const float NiPoint3_INFINITY_POINT3;
extern const float NiPoint3_INFINITY_POINT3_y;
extern const float NiPoint3_INFINITY_POINT3_z;
extern const float real_7f7fffff;
extern const float real_3f800000;
extern PathSource* VATSUtils_DeferredPathHelper_spRequest_pPtr;
extern char VATSUtils_DeferredPathHelper;
extern bool VATSUtils_bWaitingForPath;
extern float VATSUtils_DeferredPathLoc;
extern float VATSUtils_DeferredPathLoc_y;
extern float VATSUtils_DeferredPathLoc_z;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

bool BGSDeferredPathHelper_CheckAndReturnDeferredPath(void* owner, CurveHandle* curve);
void BSPathingSolution_dtor(BSPathingSolution* curve);
void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

namespace VATSUtils
{
	bool HandleDeferredPath(float afTimeDelta);
}

// src: PC_PDB_2019 0x140fe8190 (Game/AI/Combat/VATS.cpp)
bool VATSUtils::HandleDeferredPath(float afTimeDelta)
{
	VATSUtils_fPathGenerationTimer += afTimeDelta;
	bool waiting = fVATSPathGenTimeMax_uValue_str > VATSUtils_fPathGenerationTimer;
	float x = NiPoint3_INFINITY_POINT3;
	float y = NiPoint3_INFINITY_POINT3_y;
	float z = NiPoint3_INFINITY_POINT3_z;
	CurveHandle spsolution;
	spsolution.ptr = 0;
	if (VATSUtils_DeferredPathHelper_spRequest_pPtr)
	{
		x = VATSUtils_DeferredPathHelper_spRequest_pPtr->position.x;
		y = VATSUtils_DeferredPathHelper_spRequest_pPtr->position.y;
		z = VATSUtils_DeferredPathHelper_spRequest_pPtr->position.z;
	}
	bool found = BGSDeferredPathHelper_CheckAndReturnDeferredPath(&VATSUtils_DeferredPathHelper, &spsolution);
	if (!found)
		VATSUtils_bWaitingForPath = true;
	if (found || !waiting)
		VATSUtils_bWaitingForPath = false;
	BSPathingSolution* curve = spsolution.ptr;
	if (curve && waiting)
	{
		if (VATSUtils_fDesiredWarpRadius != real_7f7fffff)
		{
			if (curve->ComputeTotalPathLength() > VATSUtils_fDesiredWarpRadius)
			{
				float funused;
				NiPoint3A newPos;

				if (spsolution.ptr->FindPointOnPath((float)(spsolution.ptr->GetCount() - 1), VATSUtils_fDesiredWarpRadius, false, funused, newPos, real_3f800000))

				{
					VATSUtils_DeferredPathLoc = newPos.x;
					VATSUtils_DeferredPathLoc_y = newPos.y;
					VATSUtils_DeferredPathLoc_z = newPos.z;
				}
			}
		}
		else if (x != NiPoint3_INFINITY_POINT3 || y != NiPoint3_INFINITY_POINT3_y || z != NiPoint3_INFINITY_POINT3_z)
		{
			VATSUtils_DeferredPathLoc = x;
			VATSUtils_DeferredPathLoc_y = y;
			VATSUtils_DeferredPathLoc_z = z;
		}
	}
	curve = spsolution.ptr;
	bool result = !VATSUtils_bWaitingForPath;
	if (curve && _InterlockedDecrement((long*)&curve->refCount) == 0)
	{
		BSPathingSolution_dtor(curve);
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, curve, false);
	}
	return result;
}
}   // namespace ns_VATSUtils_HandleDeferredPath

// @f4 0x140fe84c0  game/ai/combat/VATS.cpp:1551
namespace ns_VATSUtils_MoveToPathPosition {
extern "C" {
    extern const NiPoint3 NiPoint3_INFINITY_POINT3;
    extern const float VATSUtils_fDesiredWarpRadius;
    extern NiPoint3 VATSUtils_DeferredPathLoc;
}


template <class T>
class NiPointer {
public:
    T* m_pObject;
};


namespace VATSUtils {
    void ApplyPathStraightLine(NiPointer<Actor> const& attacker,
                               NiPointer<TESObjectREFR> const& target,
                               float value);
    void MoveToPathPosition(NiPointer<Actor> const& aspVATSAttacker,
                            NiPointer<TESObjectREFR> const& aspTargetRef);
}

typedef void (*PathCheckFn)(Actor*, NiPoint3*, unsigned char);
typedef void (*FinishFn)(Actor*, unsigned char);

// src: PC_PDB_2019 0x140fe84c0
void VATSUtils::MoveToPathPosition(
    NiPointer<Actor> const& aspVATSAttacker,
    NiPointer<TESObjectREFR> const& aspTargetRef)
{
    if (VATSUtils_DeferredPathLoc.x == NiPoint3_INFINITY_POINT3.x &&
        VATSUtils_DeferredPathLoc.y == NiPoint3_INFINITY_POINT3.y &&
        VATSUtils_DeferredPathLoc.z == NiPoint3_INFINITY_POINT3.z)
    {
        ApplyPathStraightLine(aspVATSAttacker, aspTargetRef, VATSUtils_fDesiredWarpRadius);
    }
    else
    {
        if (aspVATSAttacker.m_pObject && aspTargetRef.m_pObject)
        {
            ((PathCheckFn)(*(void***)aspVATSAttacker.m_pObject)[0x650 / 8])(
                aspVATSAttacker.m_pObject, &VATSUtils_DeferredPathLoc, 1);
            aspVATSAttacker.m_pObject->SetHeading(aspTargetRef.m_pObject);
            aspVATSAttacker.m_pObject->SettleActorAtLocation();
        }

        VATSUtils_DeferredPathLoc = NiPoint3_INFINITY_POINT3;
    }

    ((FinishFn)(*(void***)aspVATSAttacker.m_pObject)[0x280 / 8])(
        aspVATSAttacker.m_pObject, 1);
}
}   // namespace ns_VATSUtils_MoveToPathPosition

// @f4 0x140feb2a0  game/ai/combat/VATS.cpp:3763
namespace ns_IdentifyNearestCombatantFunctor_operator_call {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference a lookup adds is dropped by the caller.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatMember, 0x18 bytes; only the member's handle is used here)
class CombatMember
{
public:
    BSPointerHandle<Actor> hActor;              // 00
    uint32_t fWeightedDPS;                             // 04
    uint64_t unk08;                             // 08
    uint64_t spCluster_m_pObject;                             // 10
};


// src: PC_PDB_2019 (CombatGroup; only the members up to MemberArray are used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                         // 00
    uint32_t uiGroupNum;                        // 04
    BSTArray<CombatTarget> TargetArray;         // 08
    BSTArray<CombatMember> MemberArray;         // 20
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// src: reasoned name (the player character)
extern "C" Actor* pPlayer_2;

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::IdentifyNearestCombatantFunctor)
    // src: reasoned layout (the nearest actor found so far, held counted, and its squared distance to the player)
    struct IdentifyNearestCombatantFunctor
    {
        BSContainer::ForEachResult operator()(CombatGroup* apGroup);

        Actor* pNearest;                        // 00
        float fNearestDistanceSq;               // 08
    };
}

// src: PC_PDB_2019 0x140feb2a0
BSContainer::ForEachResult IdentifyNearestCombatantFunctor::operator()(CombatGroup* apGroup)
{
    for (uint32_t i = 0; i < apGroup->MemberArray.GetSize(); ++i)
    {
        // Look the member up; members that no longer resolve are skipped.
        BSPointerHandle<Actor> hActor = apGroup->MemberArray[i].hActor;
        // Q14: the looked-up pointer lives in a block of its own; declared directly in the loop body, its
        // clearing moves after the handle copy.
        {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
            if (spactor)
            {
                // Squared distance from the player to this member.
                __m128 vDelta = _mm_sub_ps(_mm_load_ps(&pPlayer_2->location.x),
                                           _mm_load_ps(&spactor->location.x));
                // Q14: the difference is also kept as four floats; without that copy the frame shrinks and the
                // squaring is scheduled differently.
                __declspec(align(16)) float afDelta[4];
                _mm_store_ps(afDelta, vDelta);
                __m128 vDistanceSq = _mm_mul_ss(vDelta, vDelta);
                __m128 vY = _mm_shuffle_ps(vDelta, vDelta, 0x55);
                vDelta = _mm_shuffle_ps(vDelta, vDelta, 0xaa);
                vY = _mm_mul_ss(vY, vY);
                vDelta = _mm_mul_ss(vDelta, vDelta);
                vDistanceSq = _mm_add_ss(vDistanceSq, vY);
                vDistanceSq = _mm_add_ss(vDistanceSq, vDelta);

                // Keep the nearest member seen so far: hold the new one, drop the old one.
                if (_mm_cvtss_f32(vDistanceSq) < fNearestDistanceSq)
                {
                    // Q14: stored from the vector; a float local assigned here makes the old pointer load move
                    // ahead of this store.
                    _mm_store_ss(&fNearestDistanceSq, vDistanceSq);
                    Actor* pOld = pNearest;
                    if (pOld != spactor)
                    {
                        spactor->IncRefCount();
                        pNearest = spactor;
                        if (pOld)
                            pOld->DecRefCount();
                    }
                }

                // Drop the reference the lookup added.
                spactor->DecRefCount();
            }
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_IdentifyNearestCombatantFunctor_operator_call

// @f4 0x140fee850  game/ai/combat/VATS.cpp:542
namespace ns_VATSCameraContext_UpdateCurrentCameraAction {
// src: PC_PDB_2019 0x140fee850

enum ATTACK_STATE_ENUM {
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_SWING = 3
};

namespace ActionPoints {
    enum Action {
        kAction_None = 0
    };
}

extern bool ActionPoints_IsAttackAction(ActionPoints::Action aeAction);
extern bool ActionPoints_IsMeleeAttackAction(ActionPoints::Action aeAction);
extern bool bVATSCriticalDeathPlayback_uValue_str;
extern int32_t iVATSCameraHitDist_uValue_str;

struct __declspec(align(16)) NiPoint3A : public NiPoint3 {
    float w;

    NiPoint3A operator-(const NiPoint3A& arOther) const {
        NiPoint3A result;
        _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arOther.x)));
        return result;
    }

    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;
};

class TESObjectREFR {
public:
    virtual void vf000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf028(); virtual void vf030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vf190(); virtual void vf198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void vf260(); virtual void vf268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void vf380(); virtual void vf388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vf458();
    virtual void vf460(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin();
    virtual NiPoint3 GetBoundHalfExtents() const;
    virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void vf508(); virtual void vf510(); virtual void GetCurrentBiped();
    virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList();
    virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok();
    virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete();
    virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void vf598();
    virtual void vf5a0(); virtual void vf5a8(); virtual void vf5b0(); virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell();
    virtual bool IsDead(bool abNotEssential) const;

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
    uint64_t unk30; uint64_t unk38; uint64_t pAddonsA; uint64_t unk48;
    uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68;
    uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8;
    uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8;
    NiPoint3A position;
};

class Projectile : public TESObjectREFR {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release() {
        if (m_pObject) {
            m_pObject->handleRef.DecRefCount();
        }
    }

    T* m_pObject;
};

struct HandleEntry {
    uint32_t uiFlags;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct SmartPtr {
    SmartPtr() : m_pObject(0) {}
    void Release() {
        if (m_pObject) {
            m_pObject->handleRef.DecRefCount();
        }
    }
    void Assign(TESObjectREFR* apNew) {
        TESObjectREFR* old = m_pObject;
        if (old != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->handleRef.uiRefCount);
            }
            m_pObject = apNew;
            if (old) {
                old->handleRef.DecRefCount();
            }
        }
    }

    TESObjectREFR* m_pObject;
};

inline bool ResolveHandle(const unsigned int* apHandle, SmartPtr& arOut) {
    const unsigned int handle = *apHandle;
    if (handle == 0) {
        arOut.Assign(0);
        return false;
    }
    const unsigned int index = handle & 0x1fffff;
    const unsigned int age = handle & 0x3e00000;
    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    TESObjectREFR* obj = entry.pObject
        ? reinterpret_cast<TESObjectREFR*>(reinterpret_cast<char*>(entry.pObject) - 0x20)
        : 0;
    arOut.Assign(obj);
    if ((entry.uiFlags & 0x3e00000) == age && (entry.uiFlags & 0x4000000) != 0) {
        return arOut.m_pObject != 0;
    }
    arOut.Assign(0);
    return false;
}


class BGSCameraShot {
public:
    enum CAM_ACTION {
        kAction_Shoot = 0,
        kAction_Fly = 1,
        kAction_Hit = 2
    };

    uint64_t unk00; uint64_t SourceFiles_pArray; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t pAddonsA; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    CAM_ACTION eAction;
};

class SpellItem;
class VATSCommand {
public:
    uint32_t uiRefCount;
    ActionPoints::Action eAction;
    unsigned int hTarget;
    int32_t eLimb;
    NiAVObject* spAimAtObj;
    uint64_t unk18;
    uint64_t hitData[28];
    SpellItem* pMeleeImpactEffect;
    float fActionPointCost;
    float fMinActionTime;
    float fActionExecuteDelay;
    float fFakeShotFrequency;
    float fDamageMult;
    unsigned int uiLoadedAmmoCount;
    unsigned char ucFireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

class VATSCameraContext {
public:
    void UpdateCurrentCameraAction(
        const VATSCommand& arCommand,
        ATTACK_STATE_ENUM aeAttackerState,
        const NiPointer<Projectile>& aspFirstProjectile,
        const NiPointer<Projectile>& aspLastProjectile);

    BGSCameraPath* pForceCameraPath;
    BGSCameraPath* pCameraPath;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    ImageSpaceModifierInstanceRB* pTransitionImagespaceMod;
    BGSCameraShot::CAM_ACTION eCameraAction;
    VATSCommand* spCameraCommand;
    VATSCommand* spPreviousCommand;
    float fCameraTimer;
    float fCameraMinTimer;
    float fDynamicCamCutTime;
    float fDynamicCamShotTimer;
    float fDynamicCamActionTime;
    float fDynamicCamIntroTime;
    float fDynamicCamOutroTime;
    float fNextHitFrameSec;
    bool bAdvanceCameraShot;
    bool bHasFollowCamera;
    bool bHasHitCamera;
    bool bDynamicCameraTimes;
    bool bCalculateHitFrame;
    bool bForce1stPerson;
    bool bCameraPathFinished;
    NiPoint3 DollyStartingPos;
    float fDollyStartTime;
    float fDollyPercentage;
    float fDollyTime;
    bool bDollyToNewPos;
    bool bPlayCameraZoomSounds;
};

void VATSCameraContext::UpdateCurrentCameraAction(
    const VATSCommand& arCommand,
    ATTACK_STATE_ENUM aeAttackerState,
    const NiPointer<Projectile>& aspFirstProjectile,
    const NiPointer<Projectile>& aspLastProjectile) {
    SmartPtr spref;
    ResolveHandle(&arCommand.hTarget, spref);

    if (ActionPoints_IsMeleeAttackAction(arCommand.eAction)) {
        if (eCameraAction == BGSCameraShot::kAction_Shoot) {
            if (aeAttackerState >= ATTACK_STATE_SWING || (spref.m_pObject && spref.m_pObject->IsDead(false))) {
                eCameraAction = BGSCameraShot::kAction_Hit;
            }
            if (eCameraAction == BGSCameraShot::kAction_Hit && fCameraMinTimer == 0.0f) {
                bAdvanceCameraShot = true;
            }
        }
    } else if (bVATSCriticalDeathPlayback_uValue_str && ActionPoints_IsAttackAction(arCommand.eAction) && arCommand.bShotFired && arCommand.ucFireShots == 0) {
        eCameraAction = BGSCameraShot::kAction_Hit;
    } else if (bDynamicCameraTimes) {
        if (aspFirstProjectile.m_pObject && bHasFollowCamera) {
            eCameraAction = BGSCameraShot::kAction_Fly;
        } else if (!arCommand.bShotFired) {
            eCameraAction = BGSCameraShot::kAction_Shoot;
        } else if (bHasHitCamera) {
            eCameraAction = BGSCameraShot::kAction_Hit;
        }
    } else {
        if (aspFirstProjectile.m_pObject && eCameraAction == BGSCameraShot::kAction_Shoot) {
            eCameraAction = BGSCameraShot::kAction_Fly;
        }
        if (!aspFirstProjectile.m_pObject && !aspLastProjectile.m_pObject) {
            if (eCameraAction == BGSCameraShot::kAction_Fly) {
                eCameraAction = BGSCameraShot::kAction_Hit;
            }
        } else if (!aspFirstProjectile.m_pObject) {
            eCameraAction = BGSCameraShot::kAction_Hit;
        } else if (aspLastProjectile.m_pObject && (!pCamera || pCamera->eAction == BGSCameraShot::kAction_Hit)) {
            eCameraAction = BGSCameraShot::kAction_Hit;
        } else if (spref.m_pObject) {
            int32_t hitDist1 = iVATSCameraHitDist_uValue_str;
            float dist1 = (spref.m_pObject->position - aspFirstProjectile.m_pObject->position).Length();
            if (dist1 < static_cast<float>(hitDist1) + spref.m_pObject->GetBoundHalfExtents().y) {
                eCameraAction = BGSCameraShot::kAction_Hit;
            } else if (aspLastProjectile.m_pObject) {
                int32_t hitDist2 = iVATSCameraHitDist_uValue_str;
                float dist2 = (spref.m_pObject->position - aspLastProjectile.m_pObject->position).Length();
                if (dist2 < static_cast<float>(hitDist2) + spref.m_pObject->GetBoundHalfExtents().y) {
                    eCameraAction = BGSCameraShot::kAction_Hit;
                }
            }
        }
    }

    spref.Release();
}
}   // namespace ns_VATSCameraContext_UpdateCurrentCameraAction
