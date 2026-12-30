// Functions of game/ai/combat/AimModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "shared/ArrayCount.h"
#include "shared/EntryManager.h"
#include "shared/FlagValue.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/PointerPair.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "TESForm.h"
#include "Actor.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSEquipSlot.h"
#include "AIProcess.h"
#include "NiPoint2.h"
#include "enums/BSContainer.h"

// @f4 0x140842090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AimModel_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool AimModel_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_AimModel_lambda_3917b636_operator_call

// @f4 0x1408420e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AimModel_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool AimModel_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_AimModel_lambda_4b841932_operator_call

// @f4 0x140842150  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int AimModel_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1408421b0  bsmain/Setting.h:728
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t AimModel_lambda_8070c6ed_operator_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}

// @f4 0x1408421f0  game/ai/combat/AimModel.cpp:81
namespace ns_AimModel_Component_dtor {
// The destructor of AimModel::Component: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace AimModel {
// src: RTTI
class Component {
public:
    virtual ~Component();
};
}

AimModel::Component::~Component()
{
}
}   // namespace ns_AimModel_Component_dtor

// @f4 0x140842210  game/ai/combat/AimModel.cpp:82
// Does nothing (an empty override or callback).
void AimModel_Component_Update()
{
}

// @f4 0x140842220  game/ai/combat/AimModel.cpp:83
// Does nothing (an empty override or callback).
void AimModel_Component_ApplyAimAdjust()
{
}

// @f4 0x140842230  game/ai/combat/AimModel.cpp:92
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned int u50;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned int u64;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned int u98;
};
#pragma pack(pop)

extern unsigned __int64 NiPoint2_ZERO;
void BGSAimModel_Data_ctor_2(Object*, unsigned __int64);

Object* AimModel_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	BGSAimModel_Data_ctor_2(apThis, auiArg2);
	apThis->u40 = NiPoint2_ZERO;
	unsigned __int64 v0 = NiPoint2_ZERO;
	apThis->u50 = 0x3f800000;
	apThis->u48 = v0;
	apThis->u54 = NiPoint2_ZERO;
	unsigned __int64 v1 = NiPoint2_ZERO;
	apThis->u64 = 0x3f800000;
	apThis->u5c = v1;
	apThis->u68 = NiPoint2_ZERO;
	apThis->u70 = NiPoint2_ZERO;
	apThis->u78 = NiPoint2_ZERO;
	unsigned __int64 v2 = NiPoint2_ZERO;
	apThis->u88 = auiArg1;
	apThis->u80 = v2;
	apThis->u90 = 0;
	apThis->u98 = 0;
	return apThis;
}

// @f4 0x1408422e0  game/ai/combat/AimModel.cpp:97
// Does nothing (an empty override or callback).
void AimModel_dtor()
{
}

// @f4 0x1408429a0  game/ai/combat/AimModel.cpp:206
namespace ns_AimModel_ApplyShotRecoil {
enum GunState { Sighted = 6, FireSighted = 8 };
struct Actor {
  char actorState[0x134];
  unsigned stanceFlags : 14;
  unsigned gunState : 4;
  unsigned interactingFlags : 14;
  unsigned gunStateValue() const { return gunState; }
};
extern unsigned CombatFormulas_GetNumCrippledAttackConditions(const Actor *);
extern float BSRandom_Float(float low, float high);

extern float fAimModelRecoilArcDegMultipleCrippledLimbMult_uValue_str, fAimModelRecoilArcDegSingleCrippledLimbMult_uValue_str, fAimModelRecoilMinDegMultipleCrippledLimbMult_uValue_str, fAimModelRecoilMinDegSingleCrippledLimbMult_uValue_str,
    fAimModelRecoilMaxDegMultipleCrippledLimbMult_uValue_str, fAimModelRecoilMaxDegSingleCrippledLimbMult_uValue_str;
extern float DEG_TO_RAD_AimModel, fAimModelRecoilRunawayExp_uValue_str, fAimModelRecoilMaxYawDeg_uValue_str;

struct NiPoint2 {
  float yaw, pitch;
};
struct AimModel {
  float minConeDegrees, maxConeDegrees;
  float coneIncrease;
  float coneDecreasePerSec;
  unsigned coneDecreaseDelayMs;
  float coneSneakMultiplier, diminishSpringForce, diminishSightsMultiplier;
  float recoilMaxDeg, recoilMinDeg, hipFireMultiplier;
  unsigned runawayShots;
  float arcDeg, rotationDeg;
  float coneSightMultiplier, baseStability;
  char recoilSpring[0x14], diminishSpring[0x14];
  NiPoint2 targetRecoilHead;
  NiPoint2 currentRecoilHead, previousRecoil, preShotAim;
  Actor *actor;
  float cone, sinceShot;
  unsigned shots;
  void ApplyShotRecoil();
};

void AimModel::ApplyShotRecoil() {
  sinceShot = 0.0f;
  unsigned crippledLimbs = CombatFormulas_GetNumCrippledAttackConditions(actor);
  float arc = (crippledLimbs > 1 ? fAimModelRecoilArcDegMultipleCrippledLimbMult_uValue_str
               : crippledLimbs   ? fAimModelRecoilArcDegSingleCrippledLimbMult_uValue_str
                                 : 1.0f) *
              arcDeg;
  float low = (crippledLimbs > 1 ? fAimModelRecoilMinDegMultipleCrippledLimbMult_uValue_str
               : crippledLimbs   ? fAimModelRecoilMinDegSingleCrippledLimbMult_uValue_str
                                 : 1.0f) *
              recoilMinDeg;
  float high = (crippledLimbs > 1 ? fAimModelRecoilMaxDegMultipleCrippledLimbMult_uValue_str
                : crippledLimbs   ? fAimModelRecoilMaxDegSingleCrippledLimbMult_uValue_str
                                  : 1.0f) *
               recoilMaxDeg;
  // Choose an angle within the model arc, then rotate it into the aim frame.
  float angle =
      BSRandom_Float(-0.5f * DEG_TO_RAD_AimModel * arc, 0.5f * DEG_TO_RAD_AimModel * arc) +
      rotationDeg * DEG_TO_RAD_AimModel;
  NiPoint2 impulse = {sinf(angle), cosf(angle)};
  float ratio = 1.0f - (high > 0 ? low / high : 1.0f);
  float t = runawayShots ? float(shots) / float(runawayShots) : 1.0f;
  float ramp = powf(t, fAimModelRecoilRunawayExp_uValue_str);
  ramp = ramp > 1.0f ? 1.0f : ramp >= 0.0f ? ramp : 0.0f;
  float amount = low + ratio * high * ramp;

  if (actor->gunStateValue() != Sighted &&
      actor->gunStateValue() != FireSighted)
    amount *= hipFireMultiplier;
  NiPoint2 totalRecoilRad = targetRecoilHead;
  float radians = amount * DEG_TO_RAD_AimModel;
  impulse.yaw *= radians;
  impulse.pitch *= radians;
  totalRecoilRad.yaw += impulse.yaw;
  totalRecoilRad.pitch += impulse.pitch;
  float limit = fAimModelRecoilMaxYawDeg_uValue_str * DEG_TO_RAD_AimModel;
  totalRecoilRad.yaw = totalRecoilRad.yaw > limit   ? limit
               : totalRecoilRad.yaw >= 0.0f ? totalRecoilRad.yaw
                                    : 0.0f;
  targetRecoilHead = totalRecoilRad;
  float spread = coneIncrease + cone;
  cone = spread > 1.0f ? 1.0f : spread;
  ++shots;
}
}   // namespace ns_AimModel_ApplyShotRecoil

// @f4 0x140842c40  game/ai/combat/AimModel.cpp:288
namespace ns_AimModel_GetFireConeRadiusExtents {
enum GunState { Sighted = 6, FireSighted = 8 };
struct Actor;
struct AimFlagTable {
  void (*baseMethods[267])();
  bool (*isSet)(Actor *, unsigned char);
};
struct Actor {
  AimFlagTable *methods;
  char actorState[0x12c];
  unsigned stanceFlags : 14;
  unsigned gunState : 4;
  unsigned interactingFlags : 14;
  char processState[0x1c8];
  AIProcess* pCurrentProcess;
  unsigned gunStateValue() const { return gunState; }
};
extern unsigned CombatFormulas_GetNumCrippledAttackConditions(const Actor *);

struct AimModel {
  float minConeDegrees, maxConeDegrees;
  float coneIncrease;
  float coneDecreasePerSec;
  unsigned coneDecreaseDelayMs;
  float coneSneakMultiplier, diminishSpringForce, diminishSightsMultiplier;
  float recoilMaxDeg, recoilMinDeg, hipFireMultiplier;
  unsigned runawayShots;
  float arcDeg, rotationDeg;
  float coneSightMultiplier, baseStability;
  char recoilSpring[0x14], diminishSpring[0x14];
  NiPoint2 targetRecoilHead;
  NiPoint2 currentRecoilHead, previousRecoil, preShotAim;
  Actor *actor;
  float cone, sinceShot;
  unsigned shots;
  void AimModel_GetFireConeRadiusExtents(float &maximum, float &minimum) const;
};

extern Actor *TESObjectREFR_pPlayerRefr;
struct CameraState {
  char data[0x20];
  unsigned id;
};
struct Camera {
  char cameraData[0x28];
  CameraState *state;
};
struct ViewSettings {
  char settings[0xe01];
  unsigned char flags;
};
extern Camera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern ViewSettings *pPlayer_2;
extern float fAimModelPlayer3rdSightsConeMultMin_uValue_str, fAimModelAIIronSightsConeMult_uValue_str, fAimModelConeIronsightsMultipleCrippledLimbMult_uValue_str, fAimModelConeIronSightsSingleCrippledLimbMult_uValue_str;
extern bool bAimModelCrippledLimbsAffectPlayer_uValue_str;
extern float fAimModelMinConeMultipleCrippledLimbMult_uValue_str, fAimModelMinConeSingleCrippledLimbMult_uValue_str, fAimModelMaxConeMultipleCrippledLimbMult_uValue_str, fAimModelMaxConeSingleCrippledLimbMult_uValue_str;
extern float fAimModelConePerceptionCrippledLimbMult_uValue_str, fAimModelAIAccuracyConeMinExtentOffsetMax_uValue_str, fAimModelAIAccuracyConeMaxExtentOffsetMax_uValue_str, fAimModelAIAccuracyConeMinExtentOffsetMin_uValue_str,
    fAimModelAIAccuracyConeMaxExtentOffsetMin_uValue_str;
extern float fAimModelFireConeAngleLimitMax_uValue_str, fAimModelFireConeAngleLimitMin_uValue_str;
struct AimConditions {
  char conditions[0x178];
  void *keyword;
};
extern AimConditions *BSTSingletonImplicit_ActorValue_QInstance();
extern bool CombatFormulas_IsConditionCrippled(Actor *, void *);
extern float CombatFormulas_CalculateActorAccuracyMult(Actor *);
struct ConeAdjustment {
  const AimModel *model;
  float *multiplier;
};
extern void AIProcess_ForEachEquippedWeapon_lambda_28bbe9e8(void *, const ConeAdjustment &);

inline float toRadians(float degrees) {
  return degrees * 0.017453292519943295f;
}
void AimModel::AimModel_GetFireConeRadiusExtents(float &arfMax, float &arfMin) const {
  float stance = ((actor->stanceFlags >> 11) == 1) ? coneSneakMultiplier : 1.0f;
  unsigned limbs = CombatFormulas_GetNumCrippledAttackConditions(actor);
  float sights = 1.0f;
  if (actor->gunStateValue() == Sighted ||
      actor->gunStateValue() == FireSighted) {
    if (actor == TESObjectREFR_pPlayerRefr) {
      sights = coneSightMultiplier;
      CameraState *state = BSTSingletonSDMBase_pinstanceS_PlayerCamera->state;
      if (state && state->id >= 8 && !(pPlayer_2->flags & 4))
        sights = sights > fAimModelPlayer3rdSightsConeMultMin_uValue_str ? sights : fAimModelPlayer3rdSightsConeMultMin_uValue_str;
    } else {
      sights = fAimModelAIIronSightsConeMult_uValue_str;
    }
    sights *= limbs > 1 ? fAimModelConeIronsightsMultipleCrippledLimbMult_uValue_str : limbs ? fAimModelConeIronSightsSingleCrippledLimbMult_uValue_str : 1.0f;
  }
  float maxFactor = 1.0f, minFactor = 1.0f;
  if (actor != TESObjectREFR_pPlayerRefr || bAimModelCrippledLimbsAffectPlayer_uValue_str) {
    maxFactor *= limbs > 1 ? fAimModelMinConeMultipleCrippledLimbMult_uValue_str : limbs ? fAimModelMinConeSingleCrippledLimbMult_uValue_str : 1.0f;
    minFactor *= limbs > 1 ? fAimModelMaxConeMultipleCrippledLimbMult_uValue_str : limbs ? fAimModelMaxConeSingleCrippledLimbMult_uValue_str : 1.0f;
    bool affected = CombatFormulas_IsConditionCrippled(actor, BSTSingletonImplicit_ActorValue_QInstance()->keyword);
    maxFactor += affected ? fAimModelConePerceptionCrippledLimbMult_uValue_str : 0.0f;
    minFactor += affected ? fAimModelConePerceptionCrippledLimbMult_uValue_str : 0.0f;
  }
  float maxOffset = 0.0f, minOffset = 0.0f;
  if (actor != TESObjectREFR_pPlayerRefr) {
    float t = CombatFormulas_CalculateActorAccuracyMult(actor);
    minOffset = fAimModelAIAccuracyConeMinExtentOffsetMin_uValue_str + (fAimModelAIAccuracyConeMinExtentOffsetMax_uValue_str - fAimModelAIAccuracyConeMinExtentOffsetMin_uValue_str) * t;
    maxOffset = fAimModelAIAccuracyConeMaxExtentOffsetMin_uValue_str + (fAimModelAIAccuracyConeMaxExtentOffsetMax_uValue_str - fAimModelAIAccuracyConeMaxExtentOffsetMin_uValue_str) * t;
  }
  float fentryPointMult = 1.0f;
  void *process = actor->pCurrentProcess;
  if (process && actor->methods->isSet(actor, 0x86)) {
    ConeAdjustment args = {this, &fentryPointMult};
    AIProcess_ForEachEquippedWeapon_lambda_28bbe9e8(process, args);
  }
  float scale = 0.5f * stance * sights * fentryPointMult;
  float hi = scale * maxFactor * maxConeDegrees + maxOffset;
  if (hi >= fAimModelFireConeAngleLimitMax_uValue_str)
    hi = fAimModelFireConeAngleLimitMax_uValue_str;
  arfMax = toRadians(hi);
  float lo = scale * minFactor * minConeDegrees + minOffset;
  if (lo >= fAimModelFireConeAngleLimitMin_uValue_str)
    lo = fAimModelFireConeAngleLimitMin_uValue_str;
  arfMin = toRadians(lo);
}
}   // namespace ns_AimModel_GetFireConeRadiusExtents

// @f4 0x140842f40  game/ai/combat/AimModel.cpp:355
struct Blend
{
    float AimModel_GetFireConeRadius();
    void  AimModel_GetFireConeRadiusExtents(float* to, float* from); // the two end values

    uint8_t unk00[0x90];
    float   amount; // 0x90
};

// Interpolates between the two end values by the amount.
float Blend::AimModel_GetFireConeRadius()
{
    float to = 0.0f;
    float from = 0.0f;
    AimModel_GetFireConeRadiusExtents(&to, &from);
    return (to - from) * amount + from;
}

// @f4 0x140843130  game/ai/AIProcess.h:1380
namespace ns_AimModel_lambda_6bae4bf4_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t AimModel_lambda_6bae4bf4_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_AimModel_lambda_6bae4bf4_operator_call

// @f4 0x140843160  game/ai/AIProcess.h:1395
namespace ns_AimModel_lambda_4a983c78_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t AimModel_lambda_4a983c78_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_AimModel_lambda_4a983c78_operator_call

// @f4 0x140843180  game/ai/combat/AimModel.cpp:149
namespace ns_AimModel_lambda_f0b5c00c_operator_call {
// src: PC_PDB_2019 0x140843180

float BSAngleWrapAndAbs(float a_angle);

typedef struct {
    float operator()(float afAngle1, float afRadius1, float afAngle2, float afRadius2) const;
} AimModelDistanceSqFunctor;

float AimModelDistanceSqFunctor::operator()(float afAngle1, float afRadius1, float afAngle2, float afRadius2) const
{
    float angleDiff = BSAngleWrapAndAbs(afAngle1 - afAngle2);
    return (afRadius1 * afRadius1 + afRadius2 * afRadius2) - (afRadius1 * 2.0f * afRadius2 * cosf(angleDiff));
}
}   // namespace ns_AimModel_lambda_f0b5c00c_operator_call

// @f4 0x1408431f0  game/ai/combat/AimModel.cpp:149
namespace ns_AimModel_lambda_f0b5c00c_helper_func_cdecl {
extern float BSAngleWrapAndAbs(float angle);

extern "C" float AimModel_lambda_f0b5c00c_helper_func_cdecl(float afAngle1, float afRadius1, float afAngle2, float afRadius2) {
    float r1Sq = afRadius1 * afRadius1;
    float r2Sq = afRadius2 * afRadius2;
    return (r1Sq + r2Sq) - (cosf(BSAngleWrapAndAbs(afAngle1 - afAngle2)) * (afRadius1 * 2.0f * afRadius2));
}
}   // namespace ns_AimModel_lambda_f0b5c00c_helper_func_cdecl

// @f4 0x140843290  game/ai/combat/AimModel.cpp:335
namespace ns_AimModel_lambda_28bbe9e8_operator_call {
// src: reasoned name. The actor the event is about: what it is sent to at +0x88.
struct EventActor {
    char unk00[0x88];
    void* target;  // 88
};

// src: reasoned name. A functor: the actor and the extra argument.
struct ActorEventFunctor {
    EventActor* actor;  // 00
    void* extra;        // 08
};

// src: reasoned name. What the event is checked against: its owner at +0x20.
struct OwnedLink {
    char unk00[0x20];
    EventActor* owner;  // 20
};

// src: reasoned name. The item visited: its link at +0x20.
struct LinkedItem {
    char unk00[0x20];
    OwnedLink* link;  // 20
};

void BGSEntryPoint_HandleEntryPoint(uint32_t event, void* target, LinkedItem* item, void* extra);  // sends the event

// src: reasoned name (one instance of a visitor template). For an item owned by the actor, sends event 0x86 and
// stops (0); otherwise asks for the next item.
uint32_t AimModel_lambda_28bbe9e8_operator_call(ActorEventFunctor* functor, LinkedItem* arWeapon)
{
    if (arWeapon->link->owner == functor->actor) {
        BGSEntryPoint_HandleEntryPoint(0x86, functor->actor->target, arWeapon, functor->extra);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AimModel_lambda_28bbe9e8_operator_call

// @f4 0x1408432e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AimModel_lambda_44b991b4_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool AimModel_lambda_44b991b4_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_AimModel_lambda_44b991b4_operator_call

// @f4 0x140843360  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AimModel_lambda_e7434047_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool AimModel_lambda_e7434047_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_AimModel_lambda_e7434047_operator_call

// @f4 0x140843410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AimModel_lambda_759377ae_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool AimModel_lambda_759377ae_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AimModel_lambda_759377ae_operator_call

// @f4 0x140843430  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AimModel_lambda_759377ae_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool AimModel_lambda_759377ae_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AimModel_lambda_759377ae_helper_func_cdecl

// @f4 0x140843480  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AimModel_lambda_7186d0a3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AimModel_lambda_7186d0a3_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AimModel_lambda_7186d0a3_operator_call

// @f4 0x1408434d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AimModel_lambda_7186d0a3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AimModel_lambda_7186d0a3_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AimModel_lambda_7186d0a3_helper_func_cdecl

// @f4 0x140843550  game/ai/AIProcess.h:1441
namespace ns_AimModel_lambda_cd81819d_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int AimModel_lambda_cd81819d_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_AimModel_lambda_cd81819d_operator_call

// @f4 0x140843590  game/ai/AIProcess.h:1453
namespace ns_AimModel_lambda_b6543f91_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t AimModel_lambda_b6543f91_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_AimModel_lambda_b6543f91_operator_call

// @f4 0x1408435c0  game/ai/AIProcess.h:1453
namespace ns_AimModel_lambda_2024637e_operator_call {
// src: reasoned name. The target whose handler is at +0x88.
struct HandledTarget {
    char unk00[0x88];
    void* handler;  // 88
};

// src: reasoned name. What the event refers to: its owner at +0x20.
struct OwnedRef {
    char unk00[0x20];
    HandledTarget* owner;  // 20
};

// src: reasoned name. An event with its reference at +0x20.
struct RefEvent {
    char unk00[0x20];
    OwnedRef* ref;  // 20
};

// src: reasoned name. The target to match and an extra value.
struct TargetAndExtra {
    HandledTarget* target;  // 00
    void* extra;            // 08
};

// src: reasoned name. A functor holding the target and extra.
struct TargetEventFunctor {
    TargetAndExtra* context;  // 00
};

void BGSEntryPoint_HandleEntryPoint(uint32_t event, void* target, RefEvent* subject, void* extra);  // sends the event

// src: reasoned name (one instance of a visitor template). Sends event 0x86 to the target's handler when the event
// belongs to it and stops; otherwise asks for the next one.
uint32_t AimModel_lambda_2024637e_operator_call(TargetEventFunctor* functor, RefEvent* arEquippedItem)
{
    TargetAndExtra* context = functor->context;
    if (arEquippedItem->ref->owner == context->target) {
        BGSEntryPoint_HandleEntryPoint(0x86, context->target->handler, arEquippedItem, context->extra);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AimModel_lambda_2024637e_operator_call

// @f4 0x140843630  game/ai/AIProcess.h:1441
namespace ns_AimModel_lambda_87045905_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int AimModel_lambda_87045905_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_AimModel_lambda_87045905_operator_call

// @f4 0x140843690  game/ai/AIProcess.h:1441
namespace ns_AimModel_lambda_40d6f3c0_operator_call {
struct Inner { char pad[0x88]; void* field88; };
struct Pair { Inner* first; void* second; };
struct Mid { char pad[0x20]; Inner* inner; };
struct Obj { char pad[0x1a]; uint8_t flag; };
struct Event { Obj* obj; char pad[0x18]; Mid* mid; };
struct Ctx { uint8_t* flag; Pair** pairs; };

void BGSEntryPoint_HandleEntryPoint(uint32_t code, void* a, Event* event, void* b);

int AimModel_lambda_40d6f3c0_operator_call(Ctx* ctx, Event* arEquippedItem)
{
    if (arEquippedItem->obj->flag == *ctx->flag) {
        Pair* pair = *ctx->pairs;
        int result = 1;
        if (arEquippedItem->mid->inner == pair->first) {
            BGSEntryPoint_HandleEntryPoint(0x86, pair->first->field88, arEquippedItem, pair->second);
            result = 0;
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AimModel_lambda_40d6f3c0_operator_call

// @f4 0x1408436f0  bscore/BSTArray.inl:641
namespace ns_BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_Add_float_float {
struct Pair
{
    Pair(float a, float b) : x(a), y(b) {}

    float x, y;
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    Pair* data;       // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

// Appends the pair; returns its index (0xFFFFFFFF on failure).
uint32_t BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_Add_float_float(ScrapArray* array, float aP0, float aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(Pair));
    if (index != 0xffffffff)
        new (&array->data[index]) Pair(aP0, aP1);
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_Add_float_float

// @f4 0x1408437b0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_40d6f3c0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};




// src: PC_PDB_2019 (BGSEntryPoint::HandleEntryPoint)
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// The object the aim model belongs to (its actor at 0x88).  src: offsets this function reads
struct AimModelOwner
{
    char cData[0x88];
    Actor* pActor;
};

// The data kept with an equipped item (the owner of its aim model at 0x20).  src: offsets this function reads
struct EquippedItemData
{
    char cData[0x20];
    AimModelOwner* pOwner;
};

// src: PC_PDB_2019 (EquippedItem, 40 bytes)
struct EquippedItem
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    const BGSEquipSlot* pEquipSlot;
    unsigned int uiEquipIndex;
    EquippedItemData* spData;
};

// What the enclosing lambda in AimModel.cpp captures: the owner to match, and the value the entry point adjusts.
struct ApplyAimEntryPointCaptures
{
    AimModelOwner* pOwner;
    float* pfValue;
};

// The lambda in AimModel.cpp that applies the perk entry point (134) for the equipped item of a type that belongs to the owner.
class lambda_40d6f3c05cccfaa51bba349557747f15
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == rcFormType)
        {
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            const ApplyAimEntryPointCaptures* pCaptures = rpCaptures;
            if (arItem.spData->pOwner == pCaptures->pOwner)
            {
                BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(134), pCaptures->pOwner->pActor, &arItem, pCaptures->pfValue);
                eResult = BSContainer::Stop;
            }
            return eResult;
        }
        return BSContainer::Continue;
    }

    const unsigned char& rcFormType;
    const ApplyAimEntryPointCaptures* const& rpCaptures;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1408437b0
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EquippedItem>::ForEach<lambda_40d6f3c05cccfaa51bba349557747f15>(
    const lambda_40d6f3c05cccfaa51bba349557747f15& functor) const;
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_40d6f3c0

// @f4 0x140843870  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_2024637e {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_40d6f3c0(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_2024637e(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_40d6f3c0(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_2024637e

// @f4 0x140843920  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_28bbe9e8 {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_40d6f3c0(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_28bbe9e8(AIProcess* self, void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_40d6f3c0(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_28bbe9e8

// @f4 0x1408439c0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_float_float_ctor {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_BSTTuple_float_float_ctor(ScrapArray8* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 8);
    return array;
}
}   // namespace ns_BSScrapArray_BSTTuple_float_float_ctor

// @f4 0x140843a30  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_ctor {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_ctor(ScrapArray8* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_ctor

// @f4 0x140843ab0
namespace ns_BSScrapArray_BSTTuple_float_float_dtor {
struct BSTTupleFloatFloat;  // BSTTuple<float,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,float>, BSScrapArrayAllocator>
struct BSTTupleFloatFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_float_float_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatFloatArrayScrap::BSScrapArray_BSTTuple_float_float_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_float_float_dtor

// @f4 0x140843ae0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_dtor

// @f4 0x140843b20
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* AimModel_Component_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct AimModelComponent
{
    const void** vtable;

    AimModelComponent* AimModel_Component_scalar_deleting_dtor(uint8_t deleteFlags);
};

AimModelComponent* AimModelComponent::AimModel_Component_scalar_deleting_dtor(uint8_t deleteFlags)
{
    vtable = AimModel_Component_vftable;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}

// @f4 0x140843b70  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_AddUninitialized(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140843bb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_Clear

// @f4 0x140843bf0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_BSTTuple_float_float_BSScrapArrayAllocator_InitialReserve

// @f4 0x140843c30  shared/ai/ActorValue.h:238
namespace ns_ActorValue_QPERCEPTION_CONDITION {
// src: reasoned name. What the getter returns: a record whose word at +0x178 is wanted.
struct GotRecord178 {
    char unk00[0x178];
    void* field;  // 178
};

GotRecord178* BSTSingletonImplicit_ActorValue_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x178 of the source's record.
void* ActorValue_QPERCEPTION_CONDITION(void* source)
{
    return BSTSingletonImplicit_ActorValue_QInstance(source)->field;
}
}   // namespace ns_ActorValue_QPERCEPTION_CONDITION

// @f4 0x142a70310  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AimModel {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AimModel();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AimModel() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AimModel);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AimModel

// @f4 0x142a70340  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AimModel()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a70350  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModel {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModel();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModel()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModel

// @f4 0x142a70360  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModel {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModel();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModel()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModel

// @f4 0x142a70370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModel {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModel();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModel()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModel

// @f4 0x142a70380  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModel {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModel();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModel()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModel

// @f4 0x142a70390  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AimModel {
extern float DEG_1_AimModel;
extern float real_41700000;
extern float DEG_15_AimModel;

void init_DEG_15_AimModel()
{
	DEG_15_AimModel = real_41700000 * DEG_1_AimModel;
}
}   // namespace ns_init_DEG_15_AimModel

// @f4 0x142a703b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AimModel {
extern float DEG_TO_RAD_AimModel;
extern float DEG_1_AimModel;

void init_DEG_1_AimModel()
{
    DEG_1_AimModel = DEG_TO_RAD_AimModel;
}
}   // namespace ns_init_DEG_1_AimModel

// @f4 0x142a703d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AimModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AimModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AimModel, 0);
}

// @f4 0x142a70910  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AimModel {
extern float fHk2BSScaleSC_AimModel;
extern float fBS2HkScaleSC_AimModel;

float init_bhkConvert_fBS2HkScaleSC_AimModel()
{
    fBS2HkScaleSC_AimModel = 1.0f / fHk2BSScaleSC_AimModel;
    return 1.0f / fHk2BSScaleSC_AimModel;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AimModel

// @f4 0x142a70930  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AimModel {
extern float DEG_15_AimModel;
extern float fMaxAngleToConsiderForwardC_AimModel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AimModel()
{
    fMaxAngleToConsiderForwardC_AimModel = DEG_15_AimModel;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AimModel

// @f4 0x142a70950  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AimModel {
extern float DEG_15_AimModel;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AimModel;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AimModel()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AimModel = DEG_15_AimModel;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AimModel

// @f4 0x142a70970  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AimModel {
extern float DEG_1_AimModel;
extern float fSmallAngleS_AimModel;

void init_Movement_Constants_fSmallAngleS_AimModel()
{
    fSmallAngleS_AimModel = DEG_1_AimModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AimModel

// @f4 0x142a70990  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AimModel {
extern float DEG_1_AimModel;
extern float fSmallAngleSpeedS_AimModel;

void init_Movement_Constants_fSmallAngleSpeedS_AimModel()
{
    fSmallAngleSpeedS_AimModel = DEG_1_AimModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AimModel

// @f4 0x142a70a70  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_AimModel {
extern float fBS2HkScaleSC_AimModel;
extern float vBS2HkScaleSC_AimModel;
extern float vBS2HkScaleSC_m128_f32_1_AimModel;
extern float vBS2HkScaleSC_m128_f32_2_AimModel;

void init_bhkConvert_vBS2HkScaleSC_AimModel()
{
	vBS2HkScaleSC_AimModel = fBS2HkScaleSC_AimModel;
	vBS2HkScaleSC_m128_f32_1_AimModel = fBS2HkScaleSC_AimModel;
	vBS2HkScaleSC_m128_f32_2_AimModel = fBS2HkScaleSC_AimModel;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AimModel

// @f4 0x142a70aa0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AimModel {
extern float fHk2BSScaleSC_AimModel;
extern float vHk2BSScaleSC_AimModel;
extern float vHk2BSScaleSC_m128_f32_1_AimModel;
extern float vHk2BSScaleSC_m128_f32_2_AimModel;

void init_bhkConvert_vHk2BSScaleSC_AimModel()
{
	vHk2BSScaleSC_AimModel = fHk2BSScaleSC_AimModel;
	vHk2BSScaleSC_m128_f32_1_AimModel = fHk2BSScaleSC_AimModel;
	vHk2BSScaleSC_m128_f32_2_AimModel = fHk2BSScaleSC_AimModel;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AimModel

// @f4 0x142bc46f0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AimModel()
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

// @f4 0x142bc4750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModel

// @f4 0x142bc4760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModel

// @f4 0x142bc4770
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModel

// @f4 0x142bc4780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModel
