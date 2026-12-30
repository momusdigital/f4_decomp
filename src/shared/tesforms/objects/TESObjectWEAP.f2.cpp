// Functions of shared/tesforms/objects/TESObjectWEAP in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "shared/SavedContext.h"
#include "shared/BGSAimModel.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSZoomData.h"
#include "types/BGSMaterialSwap.h"
#include "types/TBO_InstanceData.h"
#include "enums/WEAPON_RUMBLE_PATTERN.h"

// @f4 0x140348370  shared/tesforms/objects/TESObjectWEAP.cpp:2915
namespace ns_TESObjectWEAP_RangedData_operator_eq {
struct Cls {
    uint64_t unk00;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
};

extern "C" bool TESObjectWEAP_RangedData_operator_eq(const Cls* self, const Cls* arCompare)
{
    if (self->unk08 == arCompare->unk08 &&
        self->unk0c == arCompare->unk0c &&
        self->unk10 == arCompare->unk10 &&
        self->unk14 == arCompare->unk14 &&
        self->unk18 == arCompare->unk18 &&
        self->unk1c == arCompare->unk1c &&
        self->unk20 == arCompare->unk20 &&
        self->unk2c == arCompare->unk2c &&
        self->unk00 == arCompare->unk00 &&
        self->unk28 == arCompare->unk28 &&
        self->unk24 == arCompare->unk24)
    {
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectWEAP_RangedData_operator_eq

// @f4 0x140348cd0  shared/tesforms/objects/TESObjectWEAP.cpp:975
namespace ns_TESObjectWEAP_InstanceData_operator_eq {
class ActorValueInfo;
class SpellItem;
class TESAmmo;
class TESLevItem;
class EnchantmentItem;
struct BGSTypedFormValuePair { union SharedVal; };
template<class First, class Second> struct BSTTuple;
template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray;

class TESObjectWEAP {
public:
    struct RangedData {
        bool TESObjectWEAP_RangedData_operator_eq(const RangedData& rhs) const;
    };
    struct InstanceData : TBO_InstanceData {
        BGSSoundDescriptorForm* attackSound;
        BGSSoundDescriptorForm* attackSound2D;
        BGSSoundDescriptorForm* attackLoop;
        BGSSoundDescriptorForm* attackFailSound;
        BGSSoundDescriptorForm* idleSound;
        BGSSoundDescriptorForm* equipSound;
        BGSSoundDescriptorForm* unEquipSound;
        BGSSoundDescriptorForm* fastEquipSound;
        BGSBlockBashData* blockBashData;
        BGSImpactDataSet* impactDataSet;
        TESLevItem* npcAddAmmoList;
        TESAmmo* ammo;
        BGSEquipSlot* equipSlot;
        SpellItem* effect;
        BGSKeywordForm* keywords;
        BGSAimModel* aimModel;
        BGSZoomData* zoomData;
        RangedData* rangedData;
        BSTArray<EnchantmentItem*>* enchantments;
        BSTArray<BGSMaterialSwap*>* materialSwaps;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* damageTypes;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* actorValues;
        float attackSeconds;
        float reloadSpeed;
        float speed;
        float reach;
        float minRange;
        float maxRange;
        float attackDelaySec;
        float damageToWeaponMult;
        float outOfRangeDamageMult;
        float secondaryDamage;
        float criticalChargeBonus;
        float weight;
        float soundLevelMult;
        float attackActionPointCost;
        float fullPowerSeconds;
        float minPowerPerShot;
        float colorRemappingIndex;
        float criticalDamageMult;
        int32_t staggerValue;
        uint32_t value;
        uint32_t flags;
        int32_t soundLevel;
        int32_t hitBehavior;
        ActorValueInfo* skill;
        ActorValueInfo* resistance;
        uint16_t ammoCapacity;
        uint16_t attackDamage;
        uint16_t rank;
        int8_t accuracyBonus;
        uint8_t type;
        bool operator==(const InstanceData& rhs) const;
    };
};

// src: RTTI and modding community, TESObjectWEAP::InstanceData fields
bool TESObjectWEAP::InstanceData::operator==(const InstanceData& rhs) const {
    return attackSound == rhs.attackSound &&
           attackSound2D == rhs.attackSound2D &&
           attackLoop == rhs.attackLoop &&
           attackFailSound == rhs.attackFailSound &&
           idleSound == rhs.idleSound &&
           equipSound == rhs.equipSound &&
           unEquipSound == rhs.unEquipSound &&
           fastEquipSound == rhs.fastEquipSound &&
           blockBashData == rhs.blockBashData &&
           impactDataSet == rhs.impactDataSet &&
           npcAddAmmoList == rhs.npcAddAmmoList &&
           ammo == rhs.ammo &&
           equipSlot == rhs.equipSlot &&
           effect == rhs.effect &&
           keywords == rhs.keywords &&
           aimModel == rhs.aimModel &&
           zoomData == rhs.zoomData &&
           attackSeconds == rhs.attackSeconds &&
           reloadSpeed == rhs.reloadSpeed &&
           speed == rhs.speed &&
           reach == rhs.reach &&
           minRange == rhs.minRange &&
           maxRange == rhs.maxRange &&
           attackDelaySec == rhs.attackDelaySec &&
           damageToWeaponMult == rhs.damageToWeaponMult &&
           outOfRangeDamageMult == rhs.outOfRangeDamageMult &&
           secondaryDamage == rhs.secondaryDamage &&
           criticalChargeBonus == rhs.criticalChargeBonus &&
           weight == rhs.weight &&
           soundLevelMult == rhs.soundLevelMult &&
           accuracyBonus == rhs.accuracyBonus &&
           attackActionPointCost == rhs.attackActionPointCost &&
           fullPowerSeconds == rhs.fullPowerSeconds &&
           minPowerPerShot == rhs.minPowerPerShot &&
           value == rhs.value &&
           flags == rhs.flags &&
           soundLevel == rhs.soundLevel &&
           hitBehavior == rhs.hitBehavior &&
           skill == rhs.skill &&
           resistance == rhs.resistance &&
           ammoCapacity == rhs.ammoCapacity &&
           criticalDamageMult == rhs.criticalDamageMult &&
           attackDamage == rhs.attackDamage &&
           rank == rhs.rank &&
           type == rhs.type &&
           staggerValue == rhs.staggerValue &&
           colorRemappingIndex == rhs.colorRemappingIndex &&
           ((!rangedData && !rhs.rangedData) ||
            (rangedData && rhs.rangedData && rangedData->TESObjectWEAP_RangedData_operator_eq(*rhs.rangedData)));
}
}   // namespace ns_TESObjectWEAP_InstanceData_operator_eq

// @f4 0x140349150  shared/tesforms/objects/TESObjectWEAP.cpp:1033
namespace ns_TESObjectWEAP_InstanceData_SetupBowData {
// src: PC_PDB_2019 0x140349150
// Copy the bow ranged data into the instance, allocating a default block first
// when the source still holds all default values.

namespace TESObjectWEAP
{
    struct RangedData
    {
        void* pOverrideProjectile;
        float fFireSeconds;
        float fFiringRumbleLeftMotorStrength;
        float fFiringRumbleRightMotorStrength;
        float fFiringRumbleDuration;
        float fReloadSeconds;
        float fBoltChargeSeconds;
        float fSightedTransitionSeconds;
        unsigned int fRumblePeriod;
        unsigned int eRumblePattern;
        unsigned char cNumProjectiles;
    };

    struct InstanceData
    {
        unsigned char reserved[0x98];
        RangedData* pRangedData;
        void SetupBowData(const RangedData& arRangedData);
    };
}

struct CtxSaved { unsigned int value; };

class MemoryManager
{
    friend void TESObjectWEAP::InstanceData::SetupBowData(const TESObjectWEAP::RangedData&);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apiState);
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiFlags, bool abZero);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
static __declspec(thread) unsigned char tlsLead[0x9c0];
extern __declspec(thread) unsigned int etMemContextS;

void TESObjectWEAP::InstanceData::SetupBowData(const RangedData& arRangedData)
{
    if (!pRangedData)
    {
        if (0.0f != arRangedData.fFireSeconds ||
            0.5f != arRangedData.fFiringRumbleLeftMotorStrength ||
            1.0f != arRangedData.fFiringRumbleRightMotorStrength ||
            0.33f != arRangedData.fFiringRumbleDuration ||
            0.0f != arRangedData.fReloadSeconds ||
            0.0f != arRangedData.fBoltChargeSeconds ||
            0.25f != arRangedData.fSightedTransitionSeconds ||
            1 != arRangedData.cNumProjectiles ||
            nullptr != arRangedData.pOverrideProjectile ||
            0 != arRangedData.eRumblePattern ||
            0 != arRangedData.fRumblePeriod)
        {
            CtxSaved savedCtx; savedCtx.value = etMemContextS; etMemContextS = 0x62;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            RangedData* pNew = (RangedData*)MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false);
            if (pNew)
            {
                pNew->pOverrideProjectile = nullptr;
                pNew->fFireSeconds = 0.0f;
                pNew->fFiringRumbleLeftMotorStrength = 0.5f;
                pNew->fFiringRumbleRightMotorStrength = 1.0f;
                pNew->fFiringRumbleDuration = 0.33f;
                pNew->fReloadSeconds = 0.0f;
                pNew->fBoltChargeSeconds = 0.0f;
                pNew->fSightedTransitionSeconds = 0.25f;
                pNew->fRumblePeriod = 0;
                pNew->eRumblePattern = RUMBLE_CONSTANT;
                pNew->cNumProjectiles = 1;
            }
            else
                pNew = 0;
            pRangedData = pNew;
            etMemContextS = savedCtx.value;
        }
    }
    if (pRangedData)
        *pRangedData = arRangedData;
}
}   // namespace ns_TESObjectWEAP_InstanceData_SetupBowData

// @f4 0x14034c910  shared/tesforms/objects/TESObjectWEAP.cpp:2082
namespace ns_TESObjectWEAP_SetIronSightFOV {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton
// The default iron-sight field of view: no zoom data is made just to hold it.
extern const float BGSZoomData_fDefaultFOVMult;

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

// src: PC_PDB_2019
class TESForm
{
public:
    void SetTemporary() throw();
};

// src: PC_PDB_2019
class TESImageSpaceModifier;
class BGSZoomData : public TESForm
{
public:
    BGSZoomData() throw();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    char m_pad[0x20];
    float fFOVMult;                         // +0x20
    int iOverlay;                           // +0x24
    uint32_t uiImageSpaceModFormID;         // +0x28
    float fCameraOffset[3];                 // +0x2c
    TESImageSpaceModifier* pImageSpaceModifier;              // +0x38
};

// src: PC_PDB_2019
class TESObjectWEAP
{
public:
    void SetIronSightFOV(float afVal);

    char m_pad[0x228];
    BGSZoomData* pZoomData;  // +0x228 (WeaponData +0x90)
};

// src: PC_PDB_2019 0x14034c910
void TESObjectWEAP::SetIronSightFOV(float afVal)
{
    if (afVal != BGSZoomData_fDefaultFOVMult && !pZoomData)
    {
        MemoryContextScope scope(0x62);
        pZoomData = new BGSZoomData;
        pZoomData->SetTemporary();
    }
    if (pZoomData)
        pZoomData->fFOVMult = afVal;
}
}   // namespace ns_TESObjectWEAP_SetIronSightFOV

// @f4 0x14034ca00  shared/tesforms/objects/TESObjectWEAP.cpp:2936
namespace ns_TESObjectWEAP_CalcSightsAdjustedFOV {
extern float BGSZoomData_fDefaultFOVMult;     // "unset" sentinel
extern float DEG_TO_RAD_TESObjectWEAP;
extern float real_3f000000;
extern float real_40000000;
extern float RAD_TO_DEG_TESObjectWEAP;

struct BGSZoomData
{
    char pad00[0x20];
    float ZoomData_fFOVMult;                // 0x20
};

struct InstanceData
{
    char pad00[0x90];
    BGSZoomData* pZoomData;      // 0x90
};

struct TESObjectWEAP
{
    char pad00[0x228];
    BGSZoomData* WeaponData_pZoomData;      // 0x228

    float TESObjectWEAP_CalcSightsAdjustedFOV(float value, InstanceData* target);
};

float TESObjectWEAP::TESObjectWEAP_CalcSightsAdjustedFOV(float afDefaultFOV, InstanceData* apData)
{
    float sentinel = BGSZoomData_fDefaultFOVMult;
    float scale = sentinel;
    BGSZoomData* reference = 0;
    if (apData)
        reference = apData->pZoomData;
    if (!reference)
        reference = WeaponData_pZoomData;
    if (reference)
        scale = reference->ZoomData_fFOVMult;
    if (scale > 0.0f && afDefaultFOV != sentinel)
        return atanf(tanf(DEG_TO_RAD_TESObjectWEAP * afDefaultFOV * real_3f000000) / scale) * real_40000000 * RAD_TO_DEG_TESObjectWEAP;
    return afDefaultFOV;
}
}   // namespace ns_TESObjectWEAP_CalcSightsAdjustedFOV

// @f4 0x140352b60  shared/tesforms/objects/TESObjectWEAP.cpp:338
namespace ns_WeaponUtils_GetAnimationTimes {
enum WeaponFlagBit {
  unusedInCombat = 6,
  chargingAttack = 9,
  automatic = 15,
  notPlayable = 20,
  boltAction = 22
};
struct InstanceData {
  template <unsigned Bit> unsigned char bit() const {
    return static_cast<unsigned char>(flags >> Bit) & 1;
  }
  virtual void destroy();
  virtual void *animationData();
  char data[0x108];
  unsigned flags;
  char ammo[0x1c];
  unsigned short capacity;
};
struct TESObjectWEAP {
  char form[0x2a8];
  unsigned flags;
  char ammunition[0x1c];
  unsigned short capacity;
  char timing[5];
  signed char WeaponData_eType;
  template <unsigned Bit> unsigned char bit() const {
    return static_cast<unsigned char>(flags >> Bit) & 1;
  }
  template <unsigned Bit>
  unsigned char test(const InstanceData *instance) const {
    return instance ? instance->bit<Bit>() : bit<Bit>();
  }
};
struct ActorBase;
struct Actor;
struct ActorMethods {
  void (*methods[170])();
  void (*setBase)(Actor *, ActorBase *);
};
struct Actor {
  ActorMethods *methods;
};
struct DataHandler;
struct FindWeaponActor {
  ActorBase **result;
  TESObjectWEAP *weapon;
};
extern DataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern ActorBase *TESForm_GetFormByNumericID(unsigned);
extern void TESDataHandler_ForEachFormOfType_lambda_f4cfbecd(DataHandler *, unsigned, FindWeaponActor &);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool);
extern Actor *Actor_ctor(void *, unsigned);
extern void TESForm_SetTemporary(Actor *);
struct AnimationTag {
  const char *name;
};
extern const AnimationTag *BSFixedString_QEmptyString();
extern AnimationTag FixedStrings_strWeaponFire, FixedStrings_strReloadEnd;
extern float WeaponUtils_CalculateWeaponAnimationTime(ActorBase *, Actor *, TESObjectWEAP *, void *, unsigned,
                           const char *, const AnimationTag *);
extern unsigned *TESObjectREFR_GetHandle(Actor *, unsigned *);
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(unsigned *);
bool WeaponUtils_GetAnimationTimes(TESObjectWEAP *arWeapon, InstanceData *apInstanceData, float &arfAttackSeconds,
                   float &arfFireSeconds, float &reload, float &bolt) {
  arfAttackSeconds = arfFireSeconds = reload = bolt = -1.0f;
  if (!(arWeapon->test<unusedInCombat>(0))) {
    ActorBase *base = 0;
    if (!(arWeapon->test<notPlayable>(apInstanceData)))
      base = TESForm_GetFormByNumericID(7);
    else {
      FindWeaponActor search = {&base, arWeapon};
      TESDataHandler_ForEachFormOfType_lambda_f4cfbecd(BSTSingletonSDMBase_pinstanceS_TESDataHandler, NPC__ID, search);
    }
    if (base) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      void *memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x490, 16, true);
      Actor *actor = memory ? Actor_ctor(memory, 0) : 0;
      TESForm_SetTemporary(actor);
      actor->methods->setBase(actor, base);
      void *data = apInstanceData ? apInstanceData->animationData() : 0;
      unsigned action;
      if (unsigned(int(arWeapon->WeaponData_eType) + 1) <= 7)
        action = 37;
      else if (static_cast<unsigned char>(arWeapon->WeaponData_eType - 10) <= 1)
        action = 118;
      else
        action = arWeapon->test<automatic>(apInstanceData) ? 116 : 113;
      arfAttackSeconds =
          WeaponUtils_CalculateWeaponAnimationTime(base, actor, arWeapon, data, action,
                        "finding length of attack animation", BSFixedString_QEmptyString());
      if (arWeapon->test<chargingAttack>(apInstanceData))
        action = 114;
      arfFireSeconds =
          (arWeapon->WeaponData_eType == 7 || arWeapon->WeaponData_eType == 9) ||
                  (static_cast<unsigned char>(arWeapon->WeaponData_eType - 10) <= 1)
              ? WeaponUtils_CalculateWeaponAnimationTime(base, actor, arWeapon, data, action,
                              "length of fire animation",
                              action == 114 ? BSFixedString_QEmptyString() : &FixedStrings_strWeaponFire)
              : -1.0f;
      reload = (arWeapon->WeaponData_eType == 7 || arWeapon->WeaponData_eType == 9) &&
                       (apInstanceData ? apInstanceData->capacity : arWeapon->capacity)
                   ? WeaponUtils_CalculateWeaponAnimationTime(base, actor, arWeapon, data, 108,
                                   "length of reload animation", &FixedStrings_strReloadEnd)
                   : -1.0f;
      bolt = (arWeapon->WeaponData_eType == 7 || arWeapon->WeaponData_eType == 9) &&
                     (arWeapon->test<boltAction>(apInstanceData))
                 ? WeaponUtils_CalculateWeaponAnimationTime(base, actor, arWeapon, data, 109,
                                 "length of bolt charge animation",
                                 BSFixedString_QEmptyString())
                 : -1.0f;
      unsigned handle;
      BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(TESObjectREFR_GetHandle(actor, &handle));
    }
  }
  return arfAttackSeconds > 0 || arfFireSeconds >= 0 || reload > 0 || bolt > 0;
}
}   // namespace ns_WeaponUtils_GetAnimationTimes

// @f4 0x140357150  shared/tesforms/objects/TESObjectWEAP.cpp:2117
namespace ns_SetRangedData_lambda_2a93d11d_float {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block at +0x1c.
extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_SetRangedData_lambda_2a93d11d_float
{
	explicit ContextSave_SetRangedData_lambda_2a93d11d_float(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct Settings_SetRangedData_lambda_2a93d11d_float
{
	Settings_SetRangedData_lambda_2a93d11d_float() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	int unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_SetRangedData_lambda_2a93d11d_float
{
	char pad00[0x98];
	Settings_SetRangedData_lambda_2a93d11d_float* settings;
};

struct Handler_SetRangedData_lambda_2a93d11d_float
{
	void SetRangedData_lambda_2a93d11d_float(Target_SetRangedData_lambda_2a93d11d_float* a_target, float a_old, float a_new);
};

void Handler_SetRangedData_lambda_2a93d11d_float::SetRangedData_lambda_2a93d11d_float(Target_SetRangedData_lambda_2a93d11d_float* arData, float aDefaultValue, float aSetValue)
{
	if (aSetValue != aDefaultValue && !arData->settings) {
		ContextSave_SetRangedData_lambda_2a93d11d_float save(0x62);
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Settings_SetRangedData_lambda_2a93d11d_float), 0, false);
		arData->settings = new (memory) Settings_SetRangedData_lambda_2a93d11d_float();
		save.Restore();
	}
	if (arData->settings)
		arData->settings->unk1C = aSetValue;
}
}   // namespace ns_SetRangedData_lambda_2a93d11d_float

// @f4 0x140357360  shared/tesforms/objects/TESObjectWEAP.cpp:2117
namespace ns_SetRangedData_lambda_4275b6a0_float {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block's unk10 field.
extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_SetRangedData_lambda_4275b6a0_float
{
	explicit ContextSave_SetRangedData_lambda_4275b6a0_float(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct Settings_SetRangedData_lambda_4275b6a0_float
{
	Settings_SetRangedData_lambda_4275b6a0_float() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	int unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_SetRangedData_lambda_4275b6a0_float
{
	char pad00[0x98];
	Settings_SetRangedData_lambda_4275b6a0_float* settings;
};

struct Handler_SetRangedData_lambda_4275b6a0_float
{
	void SetRangedData_lambda_4275b6a0_float(Target_SetRangedData_lambda_4275b6a0_float* a_target, float a_old, float a_new);
};

void Handler_SetRangedData_lambda_4275b6a0_float::SetRangedData_lambda_4275b6a0_float(Target_SetRangedData_lambda_4275b6a0_float* arData, float aDefaultValue, float aSetValue)
{
	if (aSetValue != aDefaultValue && !arData->settings) {
		ContextSave_SetRangedData_lambda_4275b6a0_float save(0x62);
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Settings_SetRangedData_lambda_4275b6a0_float), 0, false);
		arData->settings = new (memory) Settings_SetRangedData_lambda_4275b6a0_float();
		save.Restore();
	}
	if (arData->settings)
		arData->settings->unk10 = aSetValue;
}
}   // namespace ns_SetRangedData_lambda_4275b6a0_float

// @f4 0x140357470  shared/tesforms/objects/TESObjectWEAP.cpp:2117
namespace ns_SetRangedData_lambda_434967b2_float {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block's unk0C field.
extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_SetRangedData_lambda_434967b2_float
{
	explicit ContextSave_SetRangedData_lambda_434967b2_float(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct Settings_SetRangedData_lambda_434967b2_float
{
	Settings_SetRangedData_lambda_434967b2_float() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	int unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_SetRangedData_lambda_434967b2_float
{
	char pad00[0x98];
	Settings_SetRangedData_lambda_434967b2_float* settings;
};

struct Handler_SetRangedData_lambda_434967b2_float
{
	void SetRangedData_lambda_434967b2_float(Target_SetRangedData_lambda_434967b2_float* a_target, float a_old, float a_new);
};

void Handler_SetRangedData_lambda_434967b2_float::SetRangedData_lambda_434967b2_float(Target_SetRangedData_lambda_434967b2_float* arData, float aDefaultValue, float aSetValue)
{
	if (aSetValue != aDefaultValue && !arData->settings) {
		ContextSave_SetRangedData_lambda_434967b2_float save(0x62);
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Settings_SetRangedData_lambda_434967b2_float), 0, false);
		arData->settings = new (memory) Settings_SetRangedData_lambda_434967b2_float();
		save.Restore();
	}
	if (arData->settings)
		arData->settings->unk0C = aSetValue;
}
}   // namespace ns_SetRangedData_lambda_434967b2_float

// @f4 0x140357680  shared/tesforms/objects/TESObjectWEAP.cpp:2117
namespace ns_SetRangedData_lambda_8727fdf5_float {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block's unk20 field.
extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_SetRangedData_lambda_8727fdf5_float
{
	explicit ContextSave_SetRangedData_lambda_8727fdf5_float(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct Settings_SetRangedData_lambda_8727fdf5_float
{
	Settings_SetRangedData_lambda_8727fdf5_float() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	int unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_SetRangedData_lambda_8727fdf5_float
{
	char pad00[0x98];
	Settings_SetRangedData_lambda_8727fdf5_float* settings;
};

struct Handler_SetRangedData_lambda_8727fdf5_float
{
	void SetRangedData_lambda_8727fdf5_float(Target_SetRangedData_lambda_8727fdf5_float* a_target, float a_old, float a_new);
};

void Handler_SetRangedData_lambda_8727fdf5_float::SetRangedData_lambda_8727fdf5_float(Target_SetRangedData_lambda_8727fdf5_float* arData, float aDefaultValue, float aSetValue)
{
	if (aSetValue != aDefaultValue && !arData->settings) {
		ContextSave_SetRangedData_lambda_8727fdf5_float save(0x62);
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Settings_SetRangedData_lambda_8727fdf5_float), 0, false);
		arData->settings = new (memory) Settings_SetRangedData_lambda_8727fdf5_float();
		save.Restore();
	}
	if (arData->settings)
		arData->settings->unk20 = aSetValue;
}
}   // namespace ns_SetRangedData_lambda_8727fdf5_float

// @f4 0x140357990  shared/tesforms/objects/TESObjectWEAP.cpp:2117
namespace ns_SetRangedData_lambda_e6c73420_float {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block's unk18 field.
extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_SetRangedData_lambda_e6c73420_float
{
	explicit ContextSave_SetRangedData_lambda_e6c73420_float(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct Settings_SetRangedData_lambda_e6c73420_float
{
	Settings_SetRangedData_lambda_e6c73420_float() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0.0f),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	float unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_SetRangedData_lambda_e6c73420_float
{
	char pad00[0x98];
	Settings_SetRangedData_lambda_e6c73420_float* settings;
};

struct Handler_SetRangedData_lambda_e6c73420_float
{
	void SetRangedData_lambda_e6c73420_float(Target_SetRangedData_lambda_e6c73420_float* a_target, float a_old, float a_new);
};

void Handler_SetRangedData_lambda_e6c73420_float::SetRangedData_lambda_e6c73420_float(Target_SetRangedData_lambda_e6c73420_float* arData, float aDefaultValue, float aSetValue)
{
	if (aSetValue != aDefaultValue && !arData->settings) {
		ContextSave_SetRangedData_lambda_e6c73420_float save(0x62);
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Settings_SetRangedData_lambda_e6c73420_float), 0, false);
		arData->settings = new (memory) Settings_SetRangedData_lambda_e6c73420_float();
		save.Restore();
	}
	if (arData->settings)
		arData->settings->unk18 = aSetValue;
}
}   // namespace ns_SetRangedData_lambda_e6c73420_float

// @f4 0x140357aa0  shared/tesforms/objects/TESObjectWEAP.cpp:2117
namespace ns_SetRangedData_lambda_e82e9064_float {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;  // the thread's memory context

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

// 0x30-byte block a target creates on demand and keeps at +0x98.
struct ExtraData
{
    void* unk00;     // 00
    uint32_t unk08;  // 08
    float unk0C;     // 0C
    float unk10;     // 10
    float unk14;     // 14
    float unk18;     // 18
    uint32_t unk1C;  // 1C
    float unk20;     // 20
    float unk24;     // 24
    uint32_t unk28;  // 28
    bool unk2C;      // 2C

    void Init()
    {
        unk00 = 0;
        unk08 = 0;
        unk0C = 0.5f;
        unk10 = 1.0f;
        unk14 = 0.33f;
        unk18 = 0.0f;
        unk1C = 0;
        unk20 = 0.25f;
        unk24 = 0.0f;
        unk28 = 0;
        unk2C = true;
    }
};

struct Target
{
    ExtraData* GetExtra() const { return *reinterpret_cast<ExtraData* const*>(reinterpret_cast<const char*>(this) + 0x98); }
    void SetExtra(ExtraData* extra) { *reinterpret_cast<ExtraData**>(reinterpret_cast<char*>(this) + 0x98) = extra; }
};

struct Owner
{
    void SetRangedData_lambda_e82e9064_float(Target* target, float current, float value);
};

// Creates the target's block (in memory context 0x62) when the value changes and none exists yet, then stores the
// value in the block when there is one.
void Owner::SetRangedData_lambda_e82e9064_float(Target* arData, float aDefaultValue, float aSetValue)
{
    if (aSetValue != aDefaultValue && !arData->GetExtra()) {
        SavedContext saved = {etMemContextS};
        etMemContextS = 0x62;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        ExtraData* mem = static_cast<ExtraData*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ExtraData), 0, false));
        arData->SetExtra(mem ? (mem->Init(), mem) : 0);
        etMemContextS = saved.value;
    }
    ExtraData* extra = arData->GetExtra();
    if (extra) {
        extra->unk14 = aSetValue;
    }
}
}   // namespace ns_SetRangedData_lambda_e82e9064_float
