// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimeStamp.h"
#include <intrin.h>
#include <type_traits>
#include "Setting.h"
#include <string.h>
#include "TESForm.h"
#include "NiPointer.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include "shared/BSIntToType.h"
#include "shared/EntryManager.h"
#include "shared/HandleManager.h"
#include "shared/Member20_Object.h"
#include "shared/Member28_Object.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/CombatState.h"
#include "shared/CombatViewController.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "shared/CombatBlackboardKey.h"
#include "shared/EffectItemData.h"
#include "shared/TESCondition.h"
#include "BSTSingletonSDM.h"
#include "BSTSingletonImplicit.h"
#include "shared/EffectSetting.h"
#include "types/EffectItem.h"
#include "types/CombatController.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "AITimer.h"
#include "types/CombatGroup.h"
#include "types/CombatInventory.h"
#include "types/CombatEventSource.h"
#include "types/CombatBlackboard.h"
#include "types/CombatBehaviorController.h"
#include "types/TESCombatStyle.h"
#include "types/TESObjectCELL.h"
#include "types/CombatMagicEffectData.h"
#include "types/CombatUtilities.h"
#include "enums/MagicSystem.h"

// @f4 0x141053a70  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatMagicCaster_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x141053ac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatMagicCaster_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatMagicCaster_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatMagicCaster_lambda_4b841932_operator_call

// @f4 0x141053b10  game/ai/combat/CombatMagicCaster.cpp:354
namespace ns_CombatMagicItemData_ctor {
class MagicItem {
public:
    const void* const* methods;
    int GetCastingType() const {
        typedef int (*Query)(const MagicItem*);
        return reinterpret_cast<Query>(methods[105])(this);
    }
    int GetDelivery() const {
        typedef int (*Query)(const MagicItem*);
        return reinterpret_cast<Query>(methods[107])(this);
    }
};
template<class T> class NiPointer {T* ptr;public:NiPointer():ptr(0) {}};
class MagicItemTraversalFunctor {
public:
    SETTING_VALUE result;
    MagicItemTraversalFunctor(){memset(&result,0,sizeof(result));}
    virtual bool Visit(EffectItem*)=0;
};
class CombatMagicItemData:public MagicItemTraversalFunctor {
public:
    const MagicItem* pMagic;
    CombatController* pCombatController;
    NiPointer<Actor> spAttacker,spTarget;
    EffectItem* pBestEffect;
    float fBestEffectScore;
    CombatMagicEffectData* pBestEffectData;
    float fTotalScore;
    bool bSelf,bConcentration;
    CombatMagicItemData(const MagicItem* magic,CombatController* controller);
    virtual bool Visit(EffectItem*);
};
// src: PC_PDB_2019 0x141053b10
CombatMagicItemData::CombatMagicItemData(const MagicItem* apMagic,CombatController* apCombatController)
    :pMagic(apMagic),pCombatController(apCombatController),pBestEffect(0),fBestEffectScore(-1.0f),pBestEffectData(0),fTotalScore(0) {
    bConcentration=pMagic->GetCastingType()==2;
    bSelf=pMagic->GetDelivery()==0;
}
}   // namespace ns_CombatMagicItemData_ctor

// @f4 0x141053d70  game/ai/combat/CombatMagicCaster.cpp:411
namespace ns_CombatMagicItemData_operator_call {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}
namespace EffectArchetypes {
enum ArchetypeID {};
bool IsFlagSet(ArchetypeID aeID, unsigned int aiFlag);
} // namespace EffectArchetypes
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, uint64_t auiData, unsigned int aInitialValue);
}
class ActorValueInfo : public TESForm {};

class EffectSetting : public TESForm {
public:
  struct EffectSettingData {
    char pad00[0x5c];
    float fSecondaryAVWeight;
    EffectArchetypes::ArchetypeID eArchetype;
    ActorValueInfo *pPrimaryAV;
    class BGSProjectile *pProjectileBase;
    class BGSExplosion *pExplosion;
    unsigned int eCastingType;
    unsigned int eDelivery;
    ActorValueInfo *pSecondaryAV;
  };
  char components[0x40];
  void *pFilterValidationFunction;
  void *pFilterValidationItem;
  EffectSettingData data;
  ActorValueInfo *GetPrimaryActorValue() const { return data.pPrimaryAV; }
};


class EffectItem {
public:
  EffectItemData data;
  EffectSetting *pEffectSetting;
  bool IsHostile();
};

struct CombatMagicEffectData;
struct CombatMagicEffectKey {
  bool bHostile;
  bool bSelf;
  EffectArchetypes::ArchetypeID eArchetype;
  unsigned int uiActorValueID;
  CombatMagicEffectKey(bool abHostile, bool abSelf, EffectArchetypes::ArchetypeID aeArchetype,
                       unsigned int auiActorValueID)
      : bHostile(abHostile), bSelf(abSelf), eArchetype(aeArchetype), uiActorValueID(auiActorValueID) {}

  uint64_t GetKey() const {
    return (uint64_t(uiActorValueID) << 32) | (uint64_t(eArchetype & 0xffff) << 16) |
           (uint64_t(bHostile) << 1) | uint64_t(bSelf);
  }
};

struct EffectDataEntry {
  uint64_t key;
  CombatMagicEffectData *pData;
  EffectDataEntry *pNext;
};

class CombatMagicEffectDataManager {
public:
  char pad00[0x14];
  unsigned int uiCapacity;
  unsigned int uiFree, uiGood;
  EffectDataEntry *pSentinel;
  uint64_t allocator;
  EffectDataEntry *pEntries;
  bool GetAt(const uint64_t &aKey, CombatMagicEffectData *&apData) {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, aKey, 0);
    EffectDataEntry *pFound = 0;
    if (pEntries) {
      EffectDataEntry *pEntry = pEntries + ((uiCapacity - 1) & uiHash);
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->key == aKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
      }
    }
    bool bFound = pFound != 0;
    if (bFound)
      apData = pFound->pData;
    return bFound;
  }
};
extern CombatMagicEffectDataManager *BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;

class MagicItemTraversalFunctor {
public:
  virtual BSContainer::ForEachResult operator()(EffectItem *apEffect) = 0;
  char pad08[8];
};

class MagicItem;
class CombatController;

class CombatMagicItemData : public MagicItemTraversalFunctor {
public:
  const MagicItem *pMagic;
  CombatController *pCombatController;
  NiPointer<Actor> spAttacker;
  NiPointer<Actor> spTarget;
  EffectItem *pBestEffect;
  float fBestEffectScore;
  CombatMagicEffectData *pBestEffectData;
  float fTotalScore;
  bool bSelf;
  bool bConcentration;
  virtual BSContainer::ForEachResult operator()(EffectItem *apEffect);

protected:
  void AddEffect(EffectItem *apEffect, CombatMagicEffectData *apEffectData, float afWeight);
};

// src: PC_PDB_2019 0x141053d70
BSContainer::ForEachResult CombatMagicItemData::operator()(EffectItem *apEffect) {
  EffectSetting *pEffectSetting = apEffect->pEffectSetting;
  bool bValueModifier = EffectArchetypes::IsFlagSet(pEffectSetting->data.eArchetype, 2);
  ActorValueInfo *pPrimaryAV = bValueModifier ? pEffectSetting->GetPrimaryActorValue() : 0;
  CombatMagicEffectData *pEffectData;
  if (BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager->GetAt(CombatMagicEffectKey(apEffect->IsHostile(), bSelf, pEffectSetting->data.eArchetype,
                                                pPrimaryAV ? pPrimaryAV->iFormID : 0)
                               .GetKey(),
                           pEffectData))
    AddEffect(apEffect, pEffectData, 1.0f);
  if (bValueModifier && pEffectSetting->data.pSecondaryAV) {
    if (BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager->GetAt(CombatMagicEffectKey(apEffect->IsHostile(), bSelf,
                                                  pEffectSetting->data.eArchetype,
                                                  pEffectSetting->data.pSecondaryAV->iFormID)
                                 .GetKey(),
                             pEffectData))
      AddEffect(apEffect, pEffectData,
                pEffectSetting->data.pSecondaryAV ? pEffectSetting->data.fSecondaryAVWeight : 0.0f);
  }
  return BSContainer::kContinue;
}
}   // namespace ns_CombatMagicItemData_operator_call

// @f4 0x141053f70  game/ai/combat/CombatMagicCaster.cpp:466
namespace ns_CombatMagicItemData_CreateMagicItem {
class CombatInventoryItemMagic;
class CombatMagicItemData;
namespace CombatInventoryItem {
enum TYPE {};
}
class CombatMagicItemData {
public:
    CombatInventoryItemMagic * CreateMagicItem(CombatInventoryItem::TYPE aeType, TESForm * apItem, float afScore) const;
};

// src: PC_PDB_2019 0x141053f70
CombatInventoryItemMagic * CombatMagicItemData::CreateMagicItem(CombatInventoryItem::TYPE aeType, TESForm * apItem, float afScore) const
{
    uint8_t *self = (uint8_t *)this;
    uint32_t a1 = (uint32_t)aeType;
    uint8_t * a2 = (uint8_t *)apItem;
    int v1;
    uint8_t *v2;
    float v3;
    float v4;
    float v5;

    v2 = (uint8_t *)(*(uint64_t (**)(uint32_t, uint8_t *, float))(*(int64_t *)(self + 0x40) + 0x18))(a1,a2,afScore);
    if (self[0x4d] != (uint8_t)0x0) {
        v4 = 0.0f;
    }
    else {
        v1 = ((EffectItem *)(*(uint8_t **)(self + 0x30)))->GetDuration();
        v4 = (float)v1;
    }
    *(uint64_t *)(v2 + 0x38) = *(uint64_t *)(self + 0x30);
    v5 = 1.0f;
    if (v4 > 1.0f) {
        v5 = v4;
    }
    v3 = ((EffectItem *)(*(uint8_t **)(self + 0x30)))->GetMagnitude();
    *(float *)(v2 + 0x44) = v3 * v5;
    *(float *)(v2 + 0x40) = v4;
    return (CombatInventoryItemMagic *)(v2);
}
}   // namespace ns_CombatMagicItemData_CreateMagicItem

// @f4 0x141054010  game/ai/combat/CombatMagicCaster.cpp:377
namespace ns_CombatMagicItemData_CalculateCost {
struct Weapon;
struct ContextGate;

struct NiRefObject {
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long referenceState;
};

class TESFileArray;
struct Actor {
    void* dispatch;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    void* baseObject;
    NiRefObject handleReference;
};

struct CombatController {
    uint8_t sourceState[0x68];
    uint32_t hAttacker;
    uint8_t targetingState[0x10c];
    Actor* spCachedAttacker;
};

struct DamageScale {
    void* dispatch;
    float multiplier;
};

struct CombatMagicEffectData {
    void* dispatch;
    void* owner;
    DamageScale* scale;
};

struct CombatMagicItemData {
    void* attacker;
    void* result;
    Weapon* pMagic;
    CombatController* pCombatController;
    Actor* spAttacker;
    Actor* spTarget;
    ContextGate* pBestEffect;
    void* effect;
    CombatMagicEffectData* pBestEffectData;

    float CombatMagicItemData_CalculateCost();
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, Actor** target);
extern void* MagicUtilities_GetAssociatedResource(Weapon* weapon, int32_t slot);
extern float MagicItem_GetCost(Weapon* weapon, Actor* target);
extern bool MagicUtilities_UsesResourceWhileCasting(Weapon* weapon, int32_t slot);

struct AttackTarget {
    Actor* retained;
    Actor* selected;
    Actor* direct;
    uint32_t handle;

    void Resolve(const CombatController& source) {
        uint32_t sourceHandle = source.hAttacker;
        Actor* directTarget = source.spCachedAttacker;
        const uint32_t& lookupHandle = directTarget ? BSUntypedPointerHandle_21_5_hNull : sourceHandle;
        direct = directTarget;
        handle = lookupHandle;
        retained = 0;
        if (handle) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &retained);
            selected = retained;
        } else {
            selected = direct;
        }
    }

    static void Release(Actor* object) {
        if (object) {
            NiRefObject* reference = &object->handleReference;
            const long remaining = _InterlockedExchangeAdd(&reference->referenceState, -1) - 1;
            if ((remaining & 0x3ff) == 0)
                reference->DeleteThis();
        }
    }
};

float CombatMagicItemData::CombatMagicItemData_CalculateCost() {
    void* projectile = MagicUtilities_GetAssociatedResource(pMagic, MagicSystem::LEFT_HAND);
    if (!pBestEffect || !projectile)
        return 0.0f;

    AttackTarget spattacker;
    spattacker.Resolve(*pCombatController);
    Actor* retained = spattacker.retained;
    float damage = MagicItem_GetCost(pMagic, spattacker.selected);
    if (MagicUtilities_UsesResourceWhileCasting(pMagic, MagicSystem::LEFT_HAND))
        damage *= pBestEffectData->scale->multiplier;
    spattacker.Release(retained);
    return damage;
}
}   // namespace ns_CombatMagicItemData_CalculateCost

// @f4 0x141054140  game/ai/combat/CombatMagicCaster.cpp:438
namespace ns_CombatMagicItemData_AddEffect {


struct MagicItem
{
    unsigned char pad00[0x70];
    unsigned int flags;
    unsigned char pad74[0x2c];
    float listOfEffects_iAllocSize;
    unsigned char padA4[0x24];
    float fC8;
};

struct EffectItem
{
    EffectItemData data;
    MagicItem* pEffectSetting;
    float fRawCost;
    unsigned int pad1C;
    TESCondition Conditions;
};

class CombatMagicItemData;

struct CombatMagicEffectData
{
    unsigned int eArchetype;
    unsigned int ActorValueID;
    bool bSelf;
    bool bHostile;
    unsigned char pad0A[2];
    float fScoreMult;
    void* pMinimumCastTime;
    void* CreateItem;
    float (*GetEffectMagnitude)();
    float (*GetEffectScore)(CombatMagicItemData*, EffectItem*, CombatMagicEffectData*, float);
};

class CombatController;
class Actor;
class CombatMagicItemData
{
 public:
    unsigned char pad00[0x10];
    const MagicItem* pMagic;
    CombatController* pCombatController;
    Actor* spAttacker;
    Actor* spTarget;
    EffectItem* pBestEffect;
    float fBestEffectScore;
    CombatMagicEffectData* pBestEffectData;
    float fTotalScore;
    bool bSelf;
    bool bConcentration;

    void AddEffect(EffectItem* apEffect, CombatMagicEffectData* apEffectData, float afWeight);
};

extern "C" float fCombatMagicConcentrationScoreDuration_uValue_str;
extern "C" const float real_3f800000;
extern "C" const float real_3f000000;
extern "C" int EffectItem_GetDuration(EffectItem* apEffect);

// src: PC_PDB_2019 0x141054140
void CombatMagicItemData::AddEffect(EffectItem* apEffect, CombatMagicEffectData* apEffectData, float afWeight)
{
    float score = apEffectData->GetEffectMagnitude() * afWeight;

    float weight;
    if (bConcentration)
    {
        weight = fCombatMagicConcentrationScoreDuration_uValue_str;
    }
    else
    {
        weight = (float)EffectItem_GetDuration(apEffect);
        weight = (weight > real_3f800000) ? weight : real_3f800000;
    }

    MagicItem* setting = apEffect->pEffectSetting;
    if ((setting->flags & 0x600) == 0)
    {
        float fC8 = setting->fC8;
        if (fC8 > 0.0f)
        {
            MagicItem* settingAgain = apEffect->pEffectSetting;
            float listOfEffects_iAllocSize = 0.0f;
            if ((settingAgain->flags & 0x600) == 0)
                listOfEffects_iAllocSize = settingAgain->listOfEffects_iAllocSize;
            weight += listOfEffects_iAllocSize * fC8 * real_3f000000;
        }
    }
    weight *= score;

    float effectScore = apEffectData->GetEffectScore(this, apEffect, apEffectData, weight);
    effectScore *= apEffectData->fScoreMult;

    bool better = effectScore > fBestEffectScore;
    fTotalScore += effectScore;
    if (better && apEffectData->CreateItem != nullptr)
    {
        fBestEffectScore = effectScore;
        pBestEffect = apEffect;
        pBestEffectData = apEffectData;
    }
}
}   // namespace ns_CombatMagicItemData_AddEffect

// @f4 0x141054240  game/ai/combat/CombatMagicCaster.cpp:332
namespace ns_CombatMagicEffectDataManager_ctor {
// src: PC_PDB_2019 0x141054240 (function name)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and parameter names, and the layouts of the
// stand-in types; untouched ranges are gaps named by their offset)

class CombatMagicEffectDataManager;
struct CombatMagicEffectData;

// The static-buffer singleton instance pointer (pinstanceS, src: PDB 1.10.155; no shared-map name).
extern CombatMagicEffectDataManager* BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer)
template <class TManager>
struct BSTSingletonSDMOpStaticBuffer
{
};


// src: PDB 1.10.155 (struct template BSTSingletonSDMBase)
template <class TTraits>
struct BSTSingletonSDMBase;

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase specialization over BSTSDMTraits)
template <class TManager, class TSingletonOp>
struct BSTSingletonSDMBase<BSTSDMTraits<TManager, TSingletonOp> > : public BSTSDMTraits<TManager, TSingletonOp>, public TSingletonOp
{
};

// src: PDB 1.10.155 (class template BSTSingletonSDM; private copy of flag-only BSTSingletonSDM.h so the base constructor
// records the instance pointer where the game emits the store)
template <class TManager, template <class> class TSingletonOp>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<TManager, TSingletonOp<TManager> > >
{
public:
    BSTSingletonSDM()
    {
        BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager = static_cast<TManager*>(this);
    }
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInitialValue);
}

namespace BSCRC32
{
    // src: PDB 1.10.155 (CRC size-dispatch helper)
    template <class TCrcData>
    unsigned int CRC(const TCrcData& arData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *&arData, auiInitialValue);
        return uiCRC;
    }

    // src: PDB 1.10.155 (CRC helper)
    template <class TCrcData>
    unsigned int CRC(const TCrcData& arData, unsigned int auiInitialValue)
    {
        return CRC(arData, auiInitialValue, BSIntToType<sizeof(TCrcData)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key and Value)
template <class TScatterKey, class TScatterValue>
struct BSTScatterTableDefaultKVStorage
{
    TScatterKey Key;
    TScatterValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TScatterKey>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TScatterKey& arKey) const
    {
        return BSCRC32::CRC(arKey, 0);
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: protected storage base and pNext)
template <class TScatterKey, class TScatterValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TScatterKey, TScatterValue>
{
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// The terminator entry every scatter table points at before it has a table (src: PDB 1.10.155; no shared-map name).
extern BSTScatterTableEntry<unsigned __int64, CombatMagicEffectData*, BSTScatterTableDefaultKVStorage> BSTScatterTableKernel_deadbeef_CombatMagicEffectData;

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TScatterKey, class TScatterValue, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TScatterKey KeyType;
    typedef TScatterValue ValueType;
    typedef BSTScatterTableEntry<TScatterKey, TScatterValue, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members, NoOpPreviousValueFunctor, SetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    // src: PC_PDB_2019 0x14105d010 (the instance for CombatMagicEffectData*)
    template <class TPreviousFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, const ValueType& arValue, TPreviousFunctor& arPreviousFunctor);

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_CombatMagicEffectData)
    {
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, pTable, SetAtImpl, Rehash)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase()
        : pTable(0)
    {
    }

protected:
    template <class TPreviousFunctor>
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TPreviousFunctor& arPreviousValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        bool bSuccess = KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue);
        while (!bSuccess)
        {
            Rehash();
            bSuccess = KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue);
        }
        return bSuccess;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        typename KernelType::NoOpPreviousValueFunctor previousFunctor;
        return SetAtImpl(aKey, aValue, previousFunctor);
    }

public:
    EntryType* pTable;

private:
    // src: PC_PDB_2019 0x141083740 (the instance for CombatMagicEffectData*)
    void Rehash();
};

// src: PDB 1.10.155 (class template BSTScatterTable)
template <class TScatterKey, class TScatterValue, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TScatterKey, TScatterValue, TStorage, THashPolicy<TScatterKey>, TAllocator<BSTScatterTableEntry<TScatterKey, TScatterValue, TStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable)
template <class TScatterKey, class TScatterValue>
struct BSTDefaultScatterTable : public BSTScatterTable<TScatterKey, TScatterValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TScatterKey, class TScatterValue, class TTable>
struct BSTHashMapTraits
{
    typedef TScatterKey KeyType;
    typedef TScatterValue ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool SetAt(const typename TTraits::KeyType& arKey, const typename TTraits::ValueType& arValue)
    {
        return TTraits::TableType::SetAtImpl(arKey, arValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap)
template <class TScatterKey, class TScatterValue, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TScatterKey, TScatterValue, TTable<TScatterKey, TScatterValue> > >
{
};

// src: PDB 1.10.155 (class CombatInventoryItem and nested enum TYPE)
class CombatInventoryItem
{
public:
    enum TYPE
    {
    };
};

struct CombatInventoryItemMagic;
class TESForm;
class EffectItem;
class MagicItem;
class CombatController;
template <class TSettingData> struct SettingT;
class GameSettingCollection;

// src: PDB 1.10.155 (class MagicItemTraversalFunctor; size 0x10)
class MagicItemTraversalFunctor
{
public:
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (namespace EffectArchetypes, enum ArchetypeID and the enumerators used here)
namespace EffectArchetypes
{
    enum ArchetypeID : int
    {
        VALUE_MODIFIER = 0,
        ABSORB = 4,
        DUAL_VALUE_MODIFIER = 5,
        ACCUMULATING_MAGNITUDE = 32,
        PEAK_VALUE_MODIFIER = 34
    };
}

// src: PDB 1.10.155 (struct CombatMagicEffectData, all members; size 0x30)
struct CombatMagicEffectData
{
    EffectArchetypes::ArchetypeID eArchetype;     // 0x00
    unsigned int ActorValueID;                    // 0x04
    bool bSelf;                                   // 0x08
    bool bHostile;                                // 0x09
    float fScoreMult;                             // 0x0c
    SettingT<GameSettingCollection>* pMinimumCastTime;  // 0x10
    CombatInventoryItemMagic* (*CreateItem)(CombatInventoryItem::TYPE, TESForm*, float);  // 0x18
    float (*GetEffectMagnitude)(const class CombatMagicItemData*, EffectItem*, CombatMagicEffectData*);  // 0x20
    float (*GetEffectScore)(const class CombatMagicItemData*, EffectItem*, CombatMagicEffectData*, float);  // 0x28
};

// src: PDB 1.10.155 (class template NiPointer: m_pObject)
// src: PDB 1.10.155 (class CombatMagicItemData, base, all members, CalculateEffectKey; size 0x50)
class CombatMagicItemData : public MagicItemTraversalFunctor
{
public:
    static unsigned __int64 CalculateEffectKey(EffectArchetypes::ArchetypeID aeArchetype, unsigned int aActorValueID, bool abHostile, bool abSelf)
    {
        return (static_cast<unsigned __int64>(aActorValueID) << 32) |
               (static_cast<unsigned __int64>(aeArchetype & 0xffff) << 16) |  // the key's archetype field is sixteen bits wide
               (static_cast<unsigned __int64>(abHostile) << 1) |
               static_cast<unsigned __int64>(abSelf);
    }

    const MagicItem* pMagic;                        // 0x10
    CombatController* pCombatController;            // 0x18
    NiPointer<Actor> spAttacker;                    // 0x20
    NiPointer<Actor> spTarget;                      // 0x28
    EffectItem* pBestEffect;                        // 0x30
    float fBestEffectScore;                         // 0x38
    CombatMagicEffectData* pBestEffectData;         // 0x40
    float fTotalScore;                              // 0x48
    bool bSelf;                                     // 0x4c
    bool bConcentration;                            // 0x4d
};

// CombatMagicEffectDataArray (src: PDB 1.10.155; no shared-map name): the registered effect data table.
extern CombatMagicEffectData CombatMagicEffectDataArray[];
// File-static entry count of CombatMagicEffectDataArray (27 entries; no shared-map name): internal linkage lets the
// compiler prove the map-constructor stores cannot alias the count and schedule the loop-entry compare ahead of them.
static unsigned int uiCombatMagicEffectDataCount = 27;

// src: PDB 1.10.155 (class CombatMagicEffectDataManager, base, EffectDataMap, AddEffectData; size 0x38)
class CombatMagicEffectDataManager : public BSTSingletonSDM<CombatMagicEffectDataManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    CombatMagicEffectDataManager();
    // src: PC_PDB_2019 0x141076160 (defined in the class, as the original header defines it: the compiler inlines it at
    // the first call in the constructor and keeps the other four calls out of line)
    void AddEffectData(unsigned __int64 auiKey, CombatMagicEffectData* apEffectData)
    {
        EffectDataMap.SetAt(auiKey, apEffectData);
    }

    BSTHashMap<unsigned __int64, CombatMagicEffectData*> EffectDataMap;  // 0x08
};

// src: PC_PDB_2019 0x141054240
CombatMagicEffectDataManager::CombatMagicEffectDataManager()
{
    for (unsigned int uiIndex = 0; uiIndex < uiCombatMagicEffectDataCount; ++uiIndex)  // index of the registered entry being recorded
    {
        CombatMagicEffectData* pEffectData = &CombatMagicEffectDataArray[uiIndex];  // the entry being recorded, used at every registration below
        AddEffectData(CombatMagicItemData::CalculateEffectKey(pEffectData->eArchetype, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
        if (pEffectData->eArchetype == EffectArchetypes::VALUE_MODIFIER)
        {
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::DUAL_VALUE_MODIFIER, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::ACCUMULATING_MAGNITUDE, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::ABSORB, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::PEAK_VALUE_MODIFIER, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
        }
    }
}
}   // namespace ns_CombatMagicEffectDataManager_ctor

// @f4 0x141054430  game/ai/combat/CombatMagicCaster.cpp:481
namespace ns_CombatMagicItemSkillChecker_ctor {
struct Actor;
struct MagicItem;

class SkillChecker {
public:
    SkillChecker(Actor* a) { memset(&unk08, 0, 8); actor = a; }
    virtual ~SkillChecker();

    void*  unk08; // 0x08
    Actor* actor; // 0x10
};

class CombatMagicItemSkillChecker : public SkillChecker {
public:
    CombatMagicItemSkillChecker(Actor* a, MagicItem* i);
    virtual ~CombatMagicItemSkillChecker();

    MagicItem* item;    // 0x18
    bool       enabled; // 0x20
};

CombatMagicItemSkillChecker::CombatMagicItemSkillChecker(Actor* apCaster, MagicItem* apMagic)
    : SkillChecker(apCaster), item(apMagic), enabled(true)
{
}
}   // namespace ns_CombatMagicItemSkillChecker_ctor

// @f4 0x141054460  game/ai/combat/CombatMagicCaster.cpp:489
namespace ns_CombatMagicItemSkillChecker_operator_call {
// src: PC_PDB_2019 0x141054460

struct BSContainer {
    enum ForEachResult { kContinue = 0, kStop = 1 };
};

class ActorValueInfo;
struct EffectSetting {
    char pad0[0x80];
    ActorValueInfo* pField80;
    char pad1[0xb8 - 0x88];
    int skillLevel;  // 0xb8
};

struct EffectItem {
    char pad0[16];
    EffectSetting* pEffectSetting;  // 0x10
};

struct SkillValueSource {
    virtual void Slot0() {}
    virtual float GetValue(void* p) { return 0.0f; }
};

struct Actor {
    char pad0[0x58];
    SkillValueSource source;  // 0x58
};

struct MagicItemTraversalFunctor {
    virtual void Slot0();
    char pad0[8];
};

class MagicItem;
struct CombatMagicItemSkillChecker : MagicItemTraversalFunctor {
    Actor* pCaster;       // 0x10
    const MagicItem* pMagic;   // 0x18
    bool bValid;          // 0x20

    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect);
};

BSContainer::ForEachResult CombatMagicItemSkillChecker::operator()(EffectItem* apEffect) {
    EffectSetting* setting = apEffect->pEffectSetting;
    void* f80 = setting->pField80;
    if (f80 != 0) {
        int level = setting->skillLevel;
        float value = pCaster->source.GetValue(f80);
        bValid = value >= (float)level;
    }
    return static_cast<BSContainer::ForEachResult>(bValid != false);
}
}   // namespace ns_CombatMagicItemSkillChecker_operator_call

// @f4 0x1410544c0  game/ai/combat/CombatMagicCaster.cpp:501
namespace ns_CombatMagicItemSkillChecker_CheckValid {
struct CombatMagicItemSkillChecker;

struct CombatMagicItemSkillChecker
{
	char pad00[0x18];
	unsigned __int64 pMagic;
	unsigned char bValid;
    unsigned int CheckValid();
};

void MagicItem_Traverse(unsigned __int64, CombatMagicItemSkillChecker*);

unsigned int CombatMagicItemSkillChecker::CheckValid()
{
	MagicItem_Traverse(pMagic, this);
	return bValid;
}
}   // namespace ns_CombatMagicItemSkillChecker_CheckValid

// @f4 0x1410544f0  game/ai/combat/CombatMagicCaster.cpp:513
namespace ns_CombatMagicCaster_ctor {
extern long NiRefObject_ms_uiObjects;
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCaster_vftable[];

struct RefObject
{
    const void* const* dispatch;
    long referenceCount;

    RefObject() : dispatch(NiRefObject_vftable), referenceCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
};

struct MagicItem : RefObject
{
    const void* GetEffect()
    {
        typedef const void* (*GetEffectFunction)(MagicItem*);
        return reinterpret_cast<GetEffectFunction>(dispatch[22])(this);
    }
};

struct MagicItemPointer
{
    MagicItem* item;

    explicit MagicItemPointer(MagicItem* value) : item(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

struct CombatMagicCaster : RefObject
{
    MagicItemPointer magicItem;
    const void* effect;

    CombatMagicCaster* CombatMagicCaster_ctor(MagicItem* item);
};

CombatMagicCaster* CombatMagicCaster::CombatMagicCaster_ctor(MagicItem* apMagicItem)
{
    this->RefObject::RefObject();
    dispatch = CombatMagicCaster_vftable;
    magicItem.MagicItemPointer::MagicItemPointer(apMagicItem);
    effect = magicItem.item->GetEffect();
    return this;
}
}   // namespace ns_CombatMagicCaster_ctor

// @f4 0x141054550  game/ai/combat/CombatMagicCaster.cpp:120
namespace ns_CombatMagicCaster_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCaster_dtor

// @f4 0x141054590  game/ai/combat/CombatMagicCaster.cpp:521
void CombatMagicCaster_CheckCost();

void CombatMagicCaster_CheckStartCast(void)
{
    CombatMagicCaster_CheckCost();
    return;
}

// @f4 0x1410545a0  game/ai/combat/CombatMagicCaster.cpp:121
class CombatMagicCaster;

bool CombatMagicCaster_CheckStopCast(const CombatMagicCaster*)
{
    return false;
}

// @f4 0x1410545b0  game/ai/combat/CombatMagicCaster.cpp:122
extern "C" float real_3f800000;

// src: reasoned — getter for a global float
float CombatMagicCaster_CalcCastMagicChance()
{
    return real_3f800000;
}

// @f4 0x1410545c0  game/ai/combat/CombatMagicCaster.cpp:123
extern "C" float real_3c23d70a;

// src: reasoned — getter for a global float
float CombatMagicCaster_CalcMagicHoldTime()
{
    return real_3c23d70a;
}

// @f4 0x1410545d0  game/ai/combat/CombatMagicCaster.cpp:654
namespace ns_CombatMagicCaster_GetMagicTarget {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void CombatMagicCaster_GetMagicTarget_MagicItem(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 CombatMagicCaster_GetMagicTarget(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 apCombatController)
{
	CombatMagicCaster_GetMagicTarget_MagicItem(auiArg1, apCombatController, apThis->u18);
	return auiArg1;
}
}   // namespace ns_CombatMagicCaster_GetMagicTarget

// @f4 0x141054600  game/ai/combat/CombatMagicCaster.cpp:124
class CombatMagicCaster;

// src: RTTI (slot 11 of CombatMagicCaster's vtable, shared with 14 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatMagicCaster_NotifyStartCast(CombatMagicCaster* object)
{
}

// @f4 0x141054610  game/ai/combat/CombatMagicCaster.cpp:125
class CombatMagicCaster;

// src: RTTI (slot 12 of CombatMagicCaster's vtable, shared with 8 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatMagicCaster_NotifyStopCast(CombatMagicCaster* object)
{
}

// @f4 0x141054620  game/ai/combat/CombatMagicCaster.cpp:126
class CombatMagicCaster;

// src: RTTI (slot 13 of CombatMagicCaster's vtable, shared with 15 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatMagicCaster_SetupAimController(CombatMagicCaster* object)
{
}

// @f4 0x141054630  game/ai/combat/CombatMagicCaster.cpp:769
namespace ns_CombatMagicCaster_SaveGame {
struct CombatMagicCaster;

struct CombatMagicCaster
{
	char pad00[0x10];
	unsigned __int64 spMagicItem;
};

void CombatObjectT_SaveGame_CombatFormObject();
void CombatObjectT_Save_CombatFormObject(unsigned __int64, unsigned __int64);

void CombatMagicCaster_SaveGame(const CombatMagicCaster* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatObjectT_SaveGame_CombatFormObject();
	CombatObjectT_Save_CombatFormObject(apSaveGameBuffer, apThis->spMagicItem);
}
}   // namespace ns_CombatMagicCaster_SaveGame

// @f4 0x141054670  game/ai/combat/CombatMagicCaster.cpp:778
namespace ns_CombatMagicCaster_LoadGame {
uint64_t CombatObjectT_LoadGame_CombatFormObject();
uint64_t CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer(uint64_t);
class CombatInventoryItemMagic {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t GetMagic() = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t CombatMagicCaster_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatFormObject();
    const uint64_t callResult241 = CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer(apLoadGameBuffer);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value291 == callResult241)) {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0x10) = callResult241;
        if (!(value291 == 0)) {
            const uint32_t atomicValue561 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (!(atomicValue561 != 0)) {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value291);
                reinterpret_cast<NiRefObject*>(value291)->DeleteThis();
            }
        }
    }
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t callResult751 = reinterpret_cast<CombatInventoryItemMagic*>(value681)->GetMagic();
    *reinterpret_cast<uint64_t*>(self + 0x18) = callResult751;
    return callResult751;
}
}   // namespace ns_CombatMagicCaster_LoadGame

// @f4 0x141054980  game/ai/combat/CombatMagicCaster.cpp:630
namespace ns_CombatMagicCaster_CheckAlreadyCast_Actor {
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void vfn01() = 0; virtual void vfn02() = 0; virtual void vfn03() = 0; virtual void vfn04() = 0;
    virtual void vfn05() = 0; virtual void vfn06() = 0; virtual void vfn07() = 0; virtual void vfn08() = 0;
    virtual void vfn09() = 0; virtual void vfn0a() = 0; virtual void vfn0b() = 0; virtual void vfn0c() = 0;
    virtual void vfn0d() = 0; virtual void vfn0e() = 0; virtual void vfn0f() = 0; virtual void vfn10() = 0;
    virtual void vfn11() = 0; virtual void vfn12() = 0; virtual void vfn13() = 0; virtual void vfn14() = 0;
    virtual void vfn15() = 0; virtual void vfn16() = 0; virtual void vfn17() = 0; virtual void vfn18() = 0;
    virtual void vfn19() = 0; virtual void vfn1a() = 0; virtual void vfn1b() = 0; virtual void vfn1c() = 0;
    virtual void vfn1d() = 0; virtual void vfn1e() = 0; virtual void vfn1f() = 0; virtual void vfn20() = 0;
    virtual void vfn21() = 0; virtual void vfn22() = 0; virtual void vfn23() = 0; virtual void vfn24() = 0;
    virtual void vfn25() = 0; virtual void vfn26() = 0; virtual void vfn27() = 0; virtual void vfn28() = 0;
    virtual void vfn29() = 0; virtual void vfn2a() = 0; virtual void vfn2b() = 0; virtual void vfn2c() = 0;
    virtual void vfn2d() = 0; virtual void vfn2e() = 0; virtual void vfn2f() = 0; virtual void vfn30() = 0;
    virtual void vfn31() = 0; virtual void vfn32() = 0; virtual void vfn33() = 0; virtual void vfn34() = 0;
    virtual void vfn35() = 0; virtual void vfn36() = 0; virtual void vfn37() = 0; virtual void vfn38() = 0;
    virtual void vfn39() = 0; virtual void vfn3a() = 0; virtual void vfn3b() = 0; virtual void vfn3c() = 0;
    virtual void vfn3d() = 0; virtual void vfn3e() = 0; virtual void vfn3f() = 0; virtual void vfn40() = 0;
    virtual void vfn41() = 0; virtual void vfn42() = 0; virtual void vfn43() = 0; virtual void vfn44() = 0;
    virtual void vfn45() = 0; virtual void vfn46() = 0; virtual void vfn47() = 0; virtual void vfn48() = 0;
    virtual void vfn49() = 0; virtual void vfn4a() = 0; virtual void vfn4b() = 0; virtual void vfn4c() = 0;
    virtual void vfn4d() = 0; virtual void vfn4e() = 0; virtual void vfn4f() = 0; virtual void vfn50() = 0;
    virtual void vfn51() = 0; virtual void vfn52() = 0; virtual void vfn53() = 0; virtual void vfn54() = 0;
    virtual void vfn55() = 0; virtual void vfn56() = 0; virtual void vfn57() = 0; virtual void vfn58() = 0;
    virtual void vfn59() = 0; virtual void vfn5a() = 0; virtual void vfn5b() = 0; virtual void vfn5c() = 0;
    virtual void vfn5d() = 0; virtual void vfn5e() = 0; virtual void vfn5f() = 0; virtual void vfn60() = 0;
    virtual void vfn61() = 0; virtual void vfn62() = 0; virtual void vfn63() = 0; virtual void vfn64() = 0;
    virtual void vfn65() = 0; virtual void vfn66() = 0; virtual void vfn67() = 0; virtual void vfn68() = 0;
    virtual int GetCastingType() const = 0;
};

struct ActiveEffect
{
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t HitEffectController_pEffect;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t spSourceNode_m_pObject;
    const MagicItem* pSpell;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct It { T* p; It(T* a) : p(a) {} bool operator!=(const It& o) const { return p != o.p; } void operator++() { ++p; } T& operator*() const { return *p; } };
    It begin() { return !size ? 0 : static_cast<T*>(data); }
    It end() { return !size ? 0 : static_cast<T*>(data) + size; }
};

struct ActiveEffectList
{
    BSTArray<ActiveEffect*> effects;
    uint8_t cIterating;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void vfn01() = 0;
    virtual void vfn02() = 0;
    virtual void vfn03() = 0;
    virtual void vfn04() = 0;
    virtual void vfn05() = 0;
    virtual void vfn06() = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
};

class Actor : public TESObjectREFR, public MagicTarget
{
};

class CombatMagicCaster
{
protected:
    static bool CheckAlreadyCast(Actor* apTarget, MagicItem const* apMagic);
};

// src: PC_PDB_2019 0x141054980
bool CombatMagicCaster::CheckAlreadyCast(Actor* apTarget, MagicItem const* apMagic)
{
    bool bResult = false;
    if (apTarget && apMagic->GetCastingType() != 2)
    {
        ActiveEffectList* pList = apTarget->GetActiveEffectList();
        if (pList)
        {
            ++pList->cIterating;
            for (ActiveEffect* pEffect : pList->effects)
            {
                if (pEffect && pEffect->pSpell == apMagic)
                {
                    bResult = true;
                    break;
                }
                bResult = false;
            }
            --pList->cIterating;
        }
    }
    return bResult;
}
}   // namespace ns_CombatMagicCaster_CheckAlreadyCast_Actor

// @f4 0x141054a30  game/ai/combat/CombatMagicCaster.cpp:645
namespace ns_CombatMagicCaster_GetMagicTarget_MagicItem {
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

struct Actor;
struct CombatGroup;
struct CombatState;
struct CombatInventory;
struct CombatBlackboard;
struct CombatBehaviorController;
struct TESCombatStyle;
struct CombatAimController;
struct CombatViewController;
struct CombatArea;
struct CombatTargetSelector;
struct CombatObject;

template <class T>
struct CombatHandlePtrProxy {
  T* pObject;
  unsigned int hObject;

  CombatHandlePtrProxy() : pObject(0), hObject(0) {}

  CombatHandlePtrProxy(const CombatHandlePtrProxy& other)
      : pObject(other.pObject), hObject(other.hObject) {}

  CombatHandlePtrProxy(T* object, unsigned int handle)
      : pObject(object), hObject(0) {
    const unsigned int& chosen = object ? BSUntypedPointerHandle_21_5_hNull : handle;
    hObject = chosen;
  }
};

class MagicItem {
 public:
  virtual void Slot0();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Slot5();
  virtual void Slot6();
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
  virtual void Slot50();
  virtual void Slot51();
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
  virtual void IsBoundAnimObject();
  virtual void GetWaterType();
  virtual void IsAutoCalc();
  virtual void SetAutoCalc();
  virtual void Slot78();
  virtual void UnClone3D();
  virtual void IsMarker();
  virtual void IsOcclusionMarker();
  virtual void Slot82();
  virtual void IncRef();
  virtual void DecRef();
  virtual void LoadGraphics();
  virtual void CreateInstanceData();
  virtual void GetBaseInstanceData();
  virtual void GetAttachedMarkersVisible();
  virtual void SetAttachedMarkersVisible();
  virtual void QSupportsCountPerInstance();
  virtual void SetObjectVoiceType();
  virtual void GetObjectVoiceType();
  virtual void GetSoundForTag();
  virtual void Slot94();
  virtual void Slot95();
  virtual void GetActivateText();
  virtual void CalculateDoFavor();
  virtual void HandleRemoveItemFromContainer();
  virtual void OnRemove3D();
  virtual void OnCheckModels();
  virtual void OnCopyReference();
  virtual void OnFinishScale();
  virtual void GetSpellType();
  virtual void SetCastingType();
  virtual void GetCastingType();
  virtual void SetDelivery();
  virtual int GetMagicTargetType();  // reasoned name; slot at 0x358
};

struct CombatArray {
  void* pEntries;
  unsigned long long uiCapacity;
  unsigned long long uiSize;
};

struct CombatController {
  char eventSource[64];
  CombatGroup* pCombatGroup;
  CombatState* pCombatState;
  CombatInventory* pCombatInventory;
  CombatBlackboard* pCombatBlackboard;
  CombatBehaviorController* pBehaviorController;
  unsigned int hAttacker;
  unsigned int hTarget;
  unsigned int hLastTarget;
  int eCurrentStance;
  int eDesiredStance;
  TESCombatStyle* pCurrentCombatStyle;
  char timer[8];
  float fLowMovementDelta;
  unsigned int pad98;
  CombatArray AimControllerArray;
  CombatAimController* pActiveAimController;
  CombatAimController* pCurrentAimController;
  CombatArray ViewControllerArray;
  CombatViewController* pActiveViewController;
  CombatArray CombatAreaArray;
  CombatArea* pActiveCombatArea;
  CombatArray TargetSelectorArray;
  CombatTargetSelector* spDefaultTargetSelector;
  CombatTargetSelector* pActiveTargetSelector;
  CombatArray CombatObjectArray;
  char behaviorTreeMap[48];
  unsigned int uiCacheCount;
  Actor* spCachedAttacker;
  Actor* spCachedTarget;
};

class CombatMagicCaster {
 public:
  static CombatHandlePtrProxy<Actor> GetMagicTarget(
      const CombatController* apCombatController, const MagicItem* apMagic);
};

// src: PC_PDB_2019 0x141054a30
CombatHandlePtrProxy<Actor> CombatMagicCaster::GetMagicTarget(
    const CombatController* apCombatController, const MagicItem* apMagic) {
  return const_cast<MagicItem*>(apMagic)->GetMagicTargetType() == 0
             ? CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker,
                                           apCombatController->hAttacker)
             : CombatHandlePtrProxy<Actor>(apCombatController->spCachedTarget,
                                           apCombatController->hTarget);
}
}   // namespace ns_CombatMagicCaster_GetMagicTarget_MagicItem

// @f4 0x141054de0  game/ai/combat/CombatMagicCaster.cpp:662
namespace ns_CombatMagicCaster_CheckTargetValid {
class CombatController;
struct CombatMagicCaster;
struct Object2;
struct Object3;
struct Object4;
struct NiRefObject;

class CombatInventoryItemMagic;
struct CombatMagicCaster
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetCategory();
    virtual void CheckStartCast();
    virtual void CheckStopCast();
    virtual void CalcCastMagicChance();
    virtual void CalcMagicHoldTime();
    virtual Object2* GetMagicTarget(void*, void*);
    uint8_t pad8[0x8];
    CombatInventoryItemMagic* spMagicItem; // +0x10
    int CheckTargetValid(void* apArg2);
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(Object3*, void*);
unsigned char CombatMagicCaster_CheckTargetValid_Actor(void*, void*, void*);

int CombatMagicCaster::CheckTargetValid(void* apCombatController)
{
    unsigned char tmp[16];
    StackObj20 sptarget;
    Object2* result = (Object2*)(GetMagicTarget(tmp, apCombatController));
    sptarget.m0 = 0;
    Object3* sub = (Object3*)&result->m8;
    Object4* value5;
    void* value6;
    if (sub->m0 != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(sub, &sptarget);
        value5 = (Object4*)sptarget.m0;
        value6 = sptarget.m0;
    }
    else
    {
        value5 = 0;
        value6 = result->m0;
    }
    void* value7 = spMagicItem;
    sptarget.m8 = value6;
    unsigned char result3 = CombatMagicCaster_CheckTargetValid_Actor(apCombatController, value6, value7);
    if (value5 != 0)
    {
        NiRefObject* sub2 = (NiRefObject*)&value5->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub2->m_uiRefCount, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub2->DeleteThis();
        }
    }
    return result3;
}
}   // namespace ns_CombatMagicCaster_CheckTargetValid

// @f4 0x141054e80  game/ai/combat/CombatMagicCaster.cpp:681
namespace ns_CombatMagicCaster_CheckAlreadyCast_CombatController {
class CombatController;
struct ObjectRefPointer
{
    TESObjectREFR* object;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t& handle, ObjectRefPointer& out);

struct CombatTargetRef
{
    TESObjectREFR* ref;
    uint32_t handle;
};

class Actor;

bool CombatMagicCaster_CheckAlreadyCast_Actor(TESObjectREFR* target, Actor* actor);

struct ResolvedTarget
{
    ObjectRefPointer holder;
    TESObjectREFR* ref;

    ResolvedTarget(const CombatTargetRef& target)
    {
        holder.object = 0;
        if (target.handle) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(target.handle, holder);
            ref = holder.object;
        } else {
            ref = target.ref;
        }
    }
};

class CombatInventoryItemMagic;
class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetCategory();
    virtual void CheckStartCast();
    virtual void CheckStopCast();
    virtual void CalcCastMagicChance();
    virtual void CalcMagicHoldTime();
    virtual CombatTargetRef GetTarget(void* context);

    uint32_t refCount;
    CombatInventoryItemMagic* spMagicItem_m_pObject;
    Actor* actor;

    bool CheckAlreadyCast(void* context);
};

// Resolves the current target (by handle when one is set) and tests it against the caster's actor.
bool CombatMagicCaster::CheckAlreadyCast(void* apCombatController)
{
    ResolvedTarget sptarget(GetTarget(apCombatController));
    TESObjectREFR* held = sptarget.holder.object;
    bool result = CombatMagicCaster_CheckAlreadyCast_Actor(sptarget.ref, actor);
    if (held)
        held->DecRefCount();
    return result;
}
}   // namespace ns_CombatMagicCaster_CheckAlreadyCast_CombatController

// @f4 0x141054f10  game/ai/combat/CombatMagicCaster.cpp:128
class CombatMagicCasterOffensive;

int CombatMagicCasterOffensive_GetCategory(const CombatMagicCasterOffensive*)
{
    return 0;
}

// @f4 0x141054f20  game/ai/combat/CombatMagicCaster.cpp:793
namespace ns_CombatMagicCasterOffensive_CheckStartCast {
// Whether the caster should start casting: the time since the start at +0x28 has reached the wait at +0x2C, and the cost check passes.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float AITimer_fTimer;   // the current time

class CombatController;

// src: RTTI (CombatMagicCasterOffensive; base CombatMagicCaster); the timer fields are named by their offset
class CombatMagicCasterOffensive
{
public:
    virtual ~CombatMagicCasterOffensive();
    bool CheckStartCast(CombatController* controller);
    bool CombatMagicCaster_CheckCost(CombatController* controller);   // checks the cost

    unsigned char unknown008[0x20];
    float WaitTimer_fStartTime;   // 028
    float WaitTimer_fTargetTime;   // 02C
};

bool CombatMagicCasterOffensive::CheckStartCast(CombatController* apCombatController)
{
    return AITimer_fTimer - WaitTimer_fStartTime >= WaitTimer_fTargetTime && CombatMagicCaster_CheckCost(apCombatController);
}
}   // namespace ns_CombatMagicCasterOffensive_CheckStartCast

// @f4 0x141054f60  game/ai/combat/CombatMagicCaster.cpp:801
namespace ns_CombatMagicCasterOffensive_CheckStopCast {
// Whether the caster should stop casting: the time since the start at +0x20 has reached the duration at +0x24.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float AITimer_fTimer;   // the current time

class CombatController;

// src: RTTI (CombatMagicCasterOffensive; base CombatMagicCaster); the timer fields are named by their offset
class CombatMagicCasterOffensive
{
public:
    virtual ~CombatMagicCasterOffensive();
    bool CheckStopCast(CombatController*);

    unsigned char unknown008[0x18];
    float CastTimer_fStartTime;   // 020
    float CastTimer_fTargetTime;   // 024
};

bool CombatMagicCasterOffensive::CheckStopCast(CombatController*)
{
    return AITimer_fTimer - CastTimer_fStartTime >= CastTimer_fTargetTime;
}
}   // namespace ns_CombatMagicCasterOffensive_CheckStopCast

// @f4 0x141055180  game/ai/combat/CombatMagicCaster.cpp:811
namespace ns_CombatMagicCasterOffensive_NotifyStartCast {
struct MagicItem;

struct Object2Vtbl
{
    void* pad0[105];
    int (*vf105)(MagicItem*, void*);
};

struct MagicItem
{
    Object2Vtbl* vtbl;
};

struct CombatMagicCasterOffensive
{
    uint8_t pad0[0x18];
    MagicItem* pMagic;
    float CastTimer_fStartTime;
    float CastTimer_fTargetTime;
};

struct CombatController
{
    uint8_t pad0[0x68];
    int hAttacker;
    uint8_t pad6c[0x10c];
    Actor* spCachedAttacker;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
    int m18;
};

extern int BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
extern "C" void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
extern "C" float CombatAIFormulas_CalcCastOffensiveConcentrationMagicCastTime(void*, void*);

void CombatMagicCasterOffensive_NotifyStartCast(CombatMagicCasterOffensive* apArg1, CombatController* apCombatController)
{
    int tmp;
    StackObj20 spattacker;
    MagicItem* obj = apArg1->pMagic;
    int result = obj->vtbl->vf105(obj, apCombatController);
    if (result == 2)
    {
        void* value2 = apCombatController->spCachedAttacker;
        tmp = apCombatController->hAttacker;
        spattacker.m10 = value2;
        int* sub = value2 != 0 ? &BSUntypedPointerHandle_21_5_hNull : &tmp;
        int value4 = *sub;
        spattacker.m0 = 0;
        spattacker.m18 = value4;
        void* value6;
        Object5* value8;
        if (value4 != 0)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&spattacker.m18, &spattacker);
            value8 = (Object5*)spattacker.m0;
            value6 = value8;
            spattacker.m8 = value8;
        }
        else
        {
            value6 = value2;
            value8 = 0;
            spattacker.m8 = value2;
        }
        float result3 = CombatAIFormulas_CalcCastOffensiveConcentrationMagicCastTime(value6, apArg1->pMagic);
        apArg1->CastTimer_fStartTime = AITimer_fTimer;
        apArg1->CastTimer_fTargetTime = result3;
        if (value8 != 0)
        {
            NiRefObject* sub2 = (NiRefObject*)&value8->m20;
            long result4 = _InterlockedExchangeAdd((long*)&sub2->m_uiRefCount, -1);
            if (((result4 - 1) & 0x3ff) == 0)
            {
                sub2->DeleteThis();
            }
        }
    }
}
}   // namespace ns_CombatMagicCasterOffensive_NotifyStartCast

// @f4 0x141055330  game/ai/combat/CombatMagicCaster.cpp:867
namespace ns_CombatMagicCasterOffensive_SaveGame {
struct CombatMagicCasterOffensive;

struct CombatMagicCasterOffensive
{
	char pad00[0x10];
	unsigned __int64 spMagicItem;
	char pad18[0x8];
	Member20_Object k20;
	Member28_Object k28;
};

void CombatObjectT_SaveGame_CombatFormObject();
void CombatObjectT_Save_CombatFormObject(unsigned __int64, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatMagicCasterOffensive_SaveGame(CombatMagicCasterOffensive* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatObjectT_SaveGame_CombatFormObject();
	CombatObjectT_Save_CombatFormObject(apSaveGameBuffer, apThis->spMagicItem);
	AITimer_SaveGame(&apThis->k20, apSaveGameBuffer);
	AITimer_SaveGame(&apThis->k28, apSaveGameBuffer);
}
}   // namespace ns_CombatMagicCasterOffensive_SaveGame

// @f4 0x141055380  game/ai/combat/CombatMagicCaster.cpp:877
namespace ns_CombatMagicCasterOffensive_LoadGame {


// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // The base LoadGame, which reads nothing.
    void CombatObjectT_LoadGame_CombatFormObject(LoadBuffer* apLoadGameBuffer);
};

// A combat object tied to forms.  src: PC_PDB_2019 CombatFormObject
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class MagicItem;

// An inventory item of the combat AI.  src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem : public CombatFormObject {
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void Unk_15();
};

// A spell, staff or potion as a combat inventory item.  src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual MagicItem* GetMagic() const;
};


// Casts the magic of an inventory item.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        CombatObjectT_LoadGame_CombatFormObject(apLoadGameBuffer);
        spMagicItem = static_cast<CombatInventoryItemMagic*>(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        pMagic = spMagicItem->GetMagic();
    }

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// Casts an offensive spell.  src: PC_PDB_2019 CombatMagicCasterOffensive
class CombatMagicCasterOffensive : public CombatMagicCaster {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    AITimer CastTimer;
    AITimer WaitTimer;
};

// Reads the magic item and both timers from a save game.  src: PC_PDB_2019 0x141055380
void CombatMagicCasterOffensive::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatMagicCaster::LoadGame(apLoadGameBuffer);
    CastTimer.LoadGame(apLoadGameBuffer);
    WaitTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatMagicCasterOffensive_LoadGame

// @f4 0x141055400  game/ai/combat/CombatMagicCaster.cpp:129
extern uint32_t CombatMagicCasterOffensive_GetClassType_local_static_guard, CombatMagicCasterOffensive_GetClassType_uiclassType;
extern const char str_CombatMagicCasterOffensive[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterOffensive; caches the registered type ID.
uint32_t CombatMagicCasterOffensive_GetObjectType() {
    if (!(CombatMagicCasterOffensive_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterOffensive_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterOffensive_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterOffensive);
    }
    return CombatMagicCasterOffensive_GetClassType_uiclassType;
}

// @f4 0x141055460  game/ai/combat/CombatMagicCaster.cpp:130
extern float fCombatMagicBuffDuration_uValue_str; // the threshold

struct CombatMagicCasterWard_GetCategory_Data
{
    uint8_t unk00[0x40];
    float   value; // 0x40
};

// Reasoned: 3 when the data's value (0x10) is below the threshold, else 2.
struct CombatMagicCasterWard_GetCategory_Owner
{
    int32_t CombatMagicCasterWard_GetCategory() const;

    uint8_t             unk00[0x10];
    CombatMagicCasterWard_GetCategory_Data* data; // 0x10
};

int32_t CombatMagicCasterWard_GetCategory_Owner::CombatMagicCasterWard_GetCategory() const
{
    return (fCombatMagicBuffDuration_uValue_str > data->value) + 2;
}

// @f4 0x141055480  game/ai/combat/CombatMagicCaster.cpp:901
namespace ns_CombatMagicCasterWard_CheckShouldEquip {
class HandleManager;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ActorValueInfo;
class ActorValue {
public:
  ActorValueInfo *pABSORB_CHANCE, *pACTION_POINTS;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long *>(&value->m_uiRefCount));
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0 - 0x30];
  NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  float GetActorValuePercentage(const ActorValueInfo &) const;
  bool IsPointInAimCone(const NiPoint3 &, float) const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatState {
public:
  char targetState[0x20];
  bool bTargetDetected;
  bool CheckTargetEngaged() const;
};
class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  class CombatInventory *pCombatInventory;
  char state2[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  CombatState *GetState() const { return pCombatState; }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
};
class MagicItem;
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemData[0x38];
  float fDuration;
  MagicItem *GetMagicItem() const throw() {
    return methods->GetMagicItem(this);
  }
};

class CombatUtilities {
public:
  static bool IsInAttackRange(Actor *, TESObjectREFR *, float);
};
class CombatMagicCaster {
protected:
  static bool CheckAlreadyCast(Actor *, const MagicItem *);
  static bool CheckTargetValid(const CombatController *, Actor *,
                               const CombatInventoryItemMagic *);
};
class CombatMagicCasterWard : public CombatMagicCaster {
public:
  static bool CheckShouldEquip(const CombatController *,
                               const CombatInventoryItemMagic *) throw();
};
extern float fCombatMagicWardMagickaEquipLimit_uValue_str, fCombatMagicWardAttackRangeDistance_uValue_str, fCombatMagicDefaultLongDuration_uValue_str, fCombatMagicDefaultShortDuration_uValue_str,
    DEG_120_CombatMagicCaster;
// src: PC_PDB_2019 0x141055480
bool CombatMagicCasterWard::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool equip = false;
  ActorRef spattacker(apCombatController->Attacker());
  ActorValue &values = BSTSingletonImplicit<ActorValue>::QInstance();
  float minimum = fCombatMagicWardMagickaEquipLimit_uValue_str;
  if (spattacker.actor->GetActorValuePercentage(*values.pACTION_POINTS) >
          minimum &&
      !CheckAlreadyCast(spattacker.actor, apMagicItem->GetMagicItem()) &&
      CheckTargetValid(apCombatController, spattacker.actor, apMagicItem)) {
    ActorRef sptarget(apCombatController->Target());
    if (CombatUtilities::IsInAttackRange(sptarget.actor, spattacker.actor,
                                         fCombatMagicWardAttackRangeDistance_uValue_str)) {
      if (apMagicItem->fDuration > fCombatMagicDefaultLongDuration_uValue_str)
        equip = apCombatController->GetState()->bTargetDetected;
      else if (apMagicItem->fDuration > fCombatMagicDefaultShortDuration_uValue_str)
        equip = apCombatController->GetState()->CheckTargetEngaged();
      else
        equip = sptarget.actor->IsPointInAimCone(spattacker.actor->location,
                                                 DEG_120_CombatMagicCaster);
    }
  }
  return equip;
}
}   // namespace ns_CombatMagicCasterWard_CheckShouldEquip

// @f4 0x1410556a0  game/ai/combat/CombatMagicCaster.cpp:932
namespace ns_CombatMagicCasterWard_CheckStartCast {
// src: reasoned layout from this function: the caster's spell data (a float at +0x40)
struct CombatInventoryItemMagic {
    uint8_t unk00[0x40];
    float fDuration;   // 40
};

// src: reasoned layout from this function: the target's data (a flag at +0x20)
struct CombatState {
    uint8_t unk00[0x20];
    bool bTargetDetected;    // 20
};

// src: reasoned layout from this function: the combat context (the target's data at +0x48)
struct CombatController {
    uint8_t unk00[0x48];
    CombatState* pCombatState;   // 48
};

// src: RTTI (.?AVCombatMagicCasterWard@@, a CombatMagicCaster); fields from this function
struct CombatMagicCasterWard {
    uint8_t unk00[0x10];
    CombatInventoryItemMagic* spMagicItem;   // 10
};

extern float fCombatMagicDefaultLongDuration_uValue_str;   // the upper threshold
extern float fCombatMagicDefaultShortDuration_uValue_str;   // the lower threshold
bool CombatMagicCaster_CheckCost(CombatMagicCasterWard* caster, CombatController* context);                 // first base check
bool CombatMagicCaster_CheckAlreadyCast_CombatController(CombatMagicCasterWard* caster, CombatController* context);                 // the blocking check
bool CombatMagicCaster_CheckTargetValid(CombatMagicCasterWard* caster, CombatController* context);                 // second base check
bool CombatState_CheckTargetEngaged(CombatState* target);                                                  // the target test
bool CombatMagicCasterWard_CheckForHostileTarget(CombatMagicCasterWard* caster, CombatController* context, uint32_t flags);  // a further check
bool CombatMagicCasterWard_CheckForIncomingProjectile(CombatMagicCasterWard* caster, CombatController* context);                 // the last check

// src: RTTI (slot 6 of CombatMagicCasterWard's vtable); the function's name is not known. After the three base
// checks, answers by the caster's +0x40 value: above the upper threshold the target's flag, above the lower one the
// target test, otherwise either of the two further checks.
bool CombatMagicCasterWard_CheckStartCast(CombatMagicCasterWard* caster, CombatController* apCombatController)
{
    if (!CombatMagicCaster_CheckCost(caster, apCombatController) || CombatMagicCaster_CheckAlreadyCast_CombatController(caster, apCombatController) || !CombatMagicCaster_CheckTargetValid(caster, apCombatController)) {
        return false;
    }
    float value = caster->spMagicItem->fDuration;
    if (value > fCombatMagicDefaultLongDuration_uValue_str) {
        return apCombatController->pCombatState->bTargetDetected;
    }
    if (value > fCombatMagicDefaultShortDuration_uValue_str) {
        return CombatState_CheckTargetEngaged(apCombatController->pCombatState);
    }
    if (CombatMagicCasterWard_CheckForHostileTarget(caster, apCombatController, 0) || CombatMagicCasterWard_CheckForIncomingProjectile(caster, apCombatController)) {
        return true;
    }
    return false;
}
}   // namespace ns_CombatMagicCasterWard_CheckStartCast

// @f4 0x1410558c0  game/ai/combat/CombatMagicCaster.cpp:1118
namespace ns_CombatMagicCasterWard_SaveGame {
struct CombatMagicCasterWard;

struct CombatMagicCasterWard
{
	char pad00[0x10];
	unsigned __int64 spMagicItem;
	char pad18[0x8];
	Member20_Object k20;
};

void CombatObjectT_SaveGame_CombatFormObject();
void CombatObjectT_Save_CombatFormObject(unsigned __int64, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatMagicCasterWard_SaveGame(CombatMagicCasterWard* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatObjectT_SaveGame_CombatFormObject();
	CombatObjectT_Save_CombatFormObject(apSaveGameBuffer, apThis->spMagicItem);
	AITimer_SaveGame(&apThis->k20, apSaveGameBuffer);
}
}   // namespace ns_CombatMagicCasterWard_SaveGame

// @f4 0x141055900  game/ai/combat/CombatMagicCaster.cpp:1127
namespace ns_CombatMagicCasterWard_LoadGame {


// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // The base LoadGame, which reads nothing.
    void CombatObjectT_LoadGame_CombatFormObject(LoadBuffer* apLoadGameBuffer);
};

// A combat object tied to forms.  src: PC_PDB_2019 CombatFormObject
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class MagicItem;

// An inventory item of the combat AI.  src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem : public CombatFormObject {
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void Unk_15();
};

// A spell, staff or potion as a combat inventory item.  src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual MagicItem* GetMagic() const;
};


// Casts the magic of an inventory item.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        CombatObjectT_LoadGame_CombatFormObject(apLoadGameBuffer);
        spMagicItem = static_cast<CombatInventoryItemMagic*>(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        pMagic = spMagicItem->GetMagic();
    }

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// Casts a ward.  src: PC_PDB_2019 CombatMagicCasterWard
class CombatMagicCasterWard : public CombatMagicCaster {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    AITimer CooldownTimer;
};

// Reads the magic item and the cooldown timer from a save game.  src: PC_PDB_2019 0x141055900
void CombatMagicCasterWard::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatMagicCaster::LoadGame(apLoadGameBuffer);
    CooldownTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatMagicCasterWard_LoadGame

// @f4 0x141055980  game/ai/combat/CombatMagicCaster.cpp:131
extern uint32_t CombatMagicCasterWard_GetClassType_local_static_guard, CombatMagicCasterWard_GetClassType_uiclassType;
extern const char str_CombatMagicCasterWard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterWard; caches the registered type ID.
uint32_t CombatMagicCasterWard_GetObjectType() {
    if (!(CombatMagicCasterWard_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterWard_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterWard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterWard);
    }
    return CombatMagicCasterWard_GetClassType_uiclassType;
}

// @f4 0x141055e30  game/ai/combat/CombatMagicCaster.cpp:1142
namespace ns_CombatMagicCasterRestore_ctor {
// addr: 0x141055e30
// src: public symbol PC_PDB_2019 0x141055e30
// CombatMagicCasterRestore::CombatMagicCasterRestore(CombatInventoryItemMagic*)

extern void* NiRefObject_vftable[];
extern void* CombatMagicCaster_vftable[];
extern void* CombatMagicCasterRestore_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

struct ActorValueInfo_141055e30;
struct EffectSetting_141055e30 { unsigned char pad[0xd8]; ActorValueInfo_141055e30* pPrimaryAV; };
struct EffectItem_141055e30 { unsigned char pad[0x10]; EffectSetting_141055e30* pSetting; };

struct Item_141055e30 {
    void** vftable;
    long m_uiRefCount;
    void* GetItem() throw() { return ((void* (*)(Item_141055e30*))vftable[0xb0 / 8])(this); }
};

struct MagicItem_141055e30 : Item_141055e30 {
    unsigned char pad2[0x38 - 0x10];
    EffectItem_141055e30* pEffect;
};

struct RefObj_141055e30 {
    void** vftable;
    long m_uiRefCount;
    __forceinline RefObj_141055e30() throw() : vftable(NiRefObject_vftable), m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};

struct ItemPtr_141055e30 {
    Item_141055e30* m_pObject;
    __forceinline ItemPtr_141055e30(Item_141055e30* p) throw() : m_pObject(p) { if (m_pObject) _InterlockedIncrement(&m_pObject->m_uiRefCount); }
    __forceinline Item_141055e30* operator->() const throw() { return m_pObject; }
};

struct Caster_141055e30 : RefObj_141055e30 {
    ItemPtr_141055e30 pItem;
    void* pData;
    __forceinline Caster_141055e30(Item_141055e30* apItem) throw() : pItem((vftable = CombatMagicCaster_vftable, apItem)) {
        pData = pItem->GetItem();
    }
};

struct TimeStamp_141055e30 { float fTime; __forceinline TimeStamp_141055e30(float f) throw() : fTime(f) {} };

struct CasterRestore_141055e30 : Caster_141055e30 {
    TimeStamp_141055e30 fCastStartTimeStamp;
    float fTotalMagnitude;
    ActorValueInfo_141055e30* pActorValue;
    CasterRestore_141055e30(MagicItem_141055e30* apMagicItem) throw();
};

CasterRestore_141055e30::CasterRestore_141055e30(MagicItem_141055e30* apMagicItem) throw() : Caster_141055e30(apMagicItem), fCastStartTimeStamp((vftable = CombatMagicCasterRestore_vftable, -FLT_MAX))
{
    fTotalMagnitude = 0.0f;
    pActorValue = apMagicItem->pEffect->pSetting->pPrimaryAV;
}
}   // namespace ns_CombatMagicCasterRestore_ctor

// @f4 0x141055ec0  game/ai/combat/CombatMagicCaster.cpp:132
class CombatMagicCasterRestore;

unsigned int CombatMagicCasterRestore_GetCategory(const CombatMagicCasterRestore*)
{
    return 0x1u;
}

// @f4 0x1410560a0  game/ai/combat/CombatMagicCaster.cpp:1172
namespace ns_CombatMagicCasterRestore_CheckStartCast {
class ActorValueInfo;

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


// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by the caller.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, the object it stands for at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the address of an object, also of a temporary)
template <class T>
inline const T* AddressOf(const T& arObject)
{
    return &arObject;
}

// src: reasoned name (the clock the combat timers are measured against)
extern float AITimer_fTimer;

// src: PC_PDB_2019 (AITimer; 8 bytes)
// src: reasoned name (the two times the timer keeps)
class AITimer
{
public:
    // src: reasoned name (the time since the start has reached the target time)
    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    float fStartTime;           // 00
    float fTargetTime;          // 04
};


// src: PC_PDB_2019 (CombatBlackboard)
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

// src: PC_PDB_2019 0x1409baf30
template <>
AITimer CombatBlackboard::GetValue<AITimer>(const CombatBlackboardKey<AITimer>& arKey) const;

// src: reasoned name (the blackboard key of the timer that spaces out the casts)
extern CombatBlackboardKey<AITimer> MagicRestoreRestrictionTimerKey;

// src: PC_PDB_2019 (CombatController; its blackboard at 58)
class CombatState;
class CombatController
{
public:
    uint64_t unk00;                         // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t Map_pTerminator;                         // 18
    uint64_t unk20;                         // 20
    uint64_t Map_pTable;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    CombatGroup* pCombatGroup;                     // 40
    CombatState* pCombatState;                     // 48
    CombatInventory* pCombatInventory;                 // 50
    CombatBlackboard* pCombatBlackboard;    // 58
};


// src: PC_PDB_2019 (CombatInventoryItemMagic)
// src: reasoned layout (the effect of the spell at 38)
class CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemMagic();

    uint64_t unk08;                     // 08
    uint64_t Item_pObject;                     // 10
    uint64_t Item_spInstanceData_pPtr;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Slot_pEquipSlot;                     // 28
    uint64_t unk30;                     // 30
    EffectItem* pEffect;                // 38
};

// src: PC_PDB_2019 (CombatMagicCaster: its CombatFormObject base, a counted object, is at 0)
// src: RTTI (the virtual functions: CheckStartCast in slot 6)
class MagicItem;
class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();                                               // 00
    virtual void DeleteThis();                                                       // 08
    virtual void GetObjectType();                                                       // 10
    virtual void SaveGame();                                                       // 18
    virtual void LoadGame();                                                       // 20
    virtual void GetCategory();                                                       // 28
    virtual bool CheckStartCast(const CombatController* apCombatController);   // 30
    virtual void CheckStopCast();                                                       // 38
    virtual void CalcCastMagicChance();                                                       // 40
    virtual void CalcMagicHoldTime();                                                       // 48
    // src: reasoned name (the actor the caster aims its spell at)
    virtual CombatHandlePtr<Actor> GetTarget(const CombatController* apCombatController) const;   // 50

protected:
    bool CheckCost(const CombatController* apCombatController) const;          // src: PC_PDB_2019 0x141054cc0
    bool CheckTargetValid(const CombatController* apCombatController) const;   // src: PC_PDB_2019 0x141054de0
    bool CheckAlreadyCast(const CombatController* apCombatController) const;   // src: PC_PDB_2019 0x141054e80

    long m_uiRefCount;                          // 08
    CombatInventoryItemMagic* pMagicItem;       // 10
    MagicItem* pMagic;                               // 18
};


// src: PC_PDB_2019 (CombatMagicCasterRestore; 0x30 bytes)
class CombatMagicCasterRestore : public CombatMagicCaster
{
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);

    // src: PC_PDB_2019 0x1410563d0
    static bool CheckRestoreTarget(const CombatController* apCombatController, Actor* apTarget,
        const EffectSetting& arEffectSetting, const ActorValueInfo* apActorValue, bool abCheckMagnitude);

    AITimeStamp fCastStartTimeStamp;        // 20
    float fTotalMagnitude;                  // 24
    const ActorValueInfo* pActorValue;      // 28
};

// src: PC_PDB_2019 0x1410560a0
bool CombatMagicCasterRestore::CheckStartCast(const CombatController* apCombatController)
{
    // Q14: one result local and one return; with an early return of the result and a separate return of false,
    // the release loads the virtual table into rdx instead of rax.
    bool bResult = false;
    // Cast only when the wait since the last cast is over, the cost can be paid, the spell is not already
    // working and the target is valid.
    if (apCombatController->pCombatBlackboard->GetValue<AITimer>(MagicRestoreRestrictionTimerKey).IsExpired() &&
        CheckCost(apCombatController) &&
        !CheckAlreadyCast(apCombatController) &&
        CheckTargetValid(apCombatController))
    {
        // Q14: the target is read through a pointer to the returned value; read from a named copy, the handle
        // and the cached pointer are addressed through the stack and the code is 5 bytes longer.
        const CombatHandlePtr<Actor>* pTargetPtr = AddressOf(GetTarget(apCombatController));
        // The target is looked up by its handle when it has one, else the cached pointer is used.
        // Q14: the looked-up pointer is also kept in a plain local that is released by hand; released through the
        // proxy's own pointer, that pointer is zeroed and reloaded through the stack.
        Actor* pLookedUp = 0;
        CombatHandlePtrProxy<Actor> sptarget;
        if (pTargetPtr->hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pTargetPtr->hObject,
                sptarget.spObject);
            pLookedUp = sptarget.spObject;
            sptarget.pObject = pLookedUp;
        } else {
            sptarget.pObject = pTargetPtr->pObject;
        }
        Actor* pTarget = sptarget.pObject;
        // Q14: the effect setting is read into a local before the call; passed as an argument expression, its
        // loads take other registers.
        const EffectSetting* pEffectSetting = pMagicItem->pEffect->pEffectSetting;
        // See whether the target needs the restore.
        bResult = CheckRestoreTarget(apCombatController, pTarget, *pEffectSetting, pActorValue, false);
        // Drop the reference the lookup added.
        if (pLookedUp)
            pLookedUp->DecRefCount();
    }
    return bResult;
}
}   // namespace ns_CombatMagicCasterRestore_CheckStartCast

// @f4 0x1410562e0  game/ai/combat/CombatMagicCaster.cpp:1212
namespace ns_CombatMagicCasterRestore_NotifyStartCast {
class CombatController;
extern float AITimer_fTimer;

struct Actor
{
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
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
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
    virtual int GetState();
};

struct CombatInventoryItemMagic
{
    char pad[0x44];
    float fMagnitude;            // 0x44
};

struct CombatMagicCasterRestore
{
    virtual void Pad0();
    char pad08[8];
    CombatInventoryItemMagic* config;       // 0x10
    Actor* actor;         // 0x18
    uint32_t timer;                 // 0x20
    float elapsed;                  // 0x24

    void CombatMagicCasterRestore_NotifyStartCast(void* context);
};

void CombatMagicCasterRestore_CheckTotalMagnitude(CombatMagicCasterRestore* self, void* context, float value);

void CombatMagicCasterRestore::CombatMagicCasterRestore_NotifyStartCast(void* apCombatController)
{
    union { float f; uint32_t u; } start;
    start.f = AITimer_fTimer;
    timer = start.u;
    if (actor->GetState() != 2)
    {
        elapsed = config->fMagnitude + elapsed;
        CombatMagicCasterRestore_CheckTotalMagnitude(this, apCombatController, 0.0f);
    }
}
}   // namespace ns_CombatMagicCasterRestore_NotifyStartCast

// @f4 0x141056520  game/ai/combat/CombatMagicCaster.cpp:1298
namespace ns_CombatMagicCasterRestore_Unequip {
extern "C" float CombatAIFormulas_CalcRestoreRestrictTime(void* self);
extern "C" void CombatBlackboard_Set_AITimer(void* self, void* a, void* b);
extern "C" float AITimer_fTimer;
extern "C" char MagicRestoreRestrictionTimerKey;


struct CombatInventoryItemMagic {
    uint8_t unk00[0x38];
    EffectItem* pEffect;
};

extern "C" void CombatMagicCasterRestore_Unequip(const CombatController* self, const CombatInventoryItemMagic* apMagicItem)
{
    void* rax = apMagicItem->pEffect;
    void* rdx = *reinterpret_cast<void**>(static_cast<uint8_t*>(rax) + 0x10);
    void* rcx = *reinterpret_cast<void**>(static_cast<uint8_t*>(rdx) + 0xd8);
    float xmm0 = CombatAIFormulas_CalcRestoreRestrictTime(rcx);
    float buf[2];
    buf[0] = AITimer_fTimer;
    buf[1] = xmm0;
    CombatBlackboard_Set_AITimer(self->pCombatBlackboard, &MagicRestoreRestrictionTimerKey, buf);
}
}   // namespace ns_CombatMagicCasterRestore_Unequip

// @f4 0x141056580  game/ai/combat/CombatMagicCaster.cpp:1307
namespace ns_CombatMagicCasterRestore_SaveGame {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct BGSSaveFormBuffer {
    void* vtable;
    char* Buffer;         // 08
    uint32_t iBufferSize;  // 10
    uint32_t iBufferPosition;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void CasterRestoreWrite(BGSSaveFormBuffer* buffer, T value)
{
    uint32_t size = buffer->iBufferPosition + sizeof(T);
    if (size > buffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->Buffer + buffer->iBufferPosition) = value;
    buffer->iBufferPosition = size;
}

void CombatObjectT_Save_CombatFormObject(BGSSaveFormBuffer* buffer, void* object);       // writes a combat object reference
void AITimeStamp_SaveGame(void* value, BGSSaveFormBuffer* buffer);         // saves the member at +0x20
void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveFormBuffer* buffer, void* form, int unk);  // writes a form reference

// src: RTTI (.?AVCombatMagicCasterRestore@@, a CombatMagicCaster); fields from this function
class CombatInventoryItemMagic;
class MagicItem;
class ActorValueInfo;
struct CombatMagicCasterRestore {
    void* vtable;
    void* unk08;
    CombatInventoryItemMagic* spMagicItem;         // 10
    MagicItem* pMagic;
    uint32_t fCastStartTimeStamp;      // 20
    float fTotalMagnitude;         // 24
    ActorValueInfo* pActorValue;         // 28
};

void CombatObjectT_SaveGame_CombatFormObject(CombatMagicCasterRestore* caster, BGSSaveFormBuffer* buffer);  // CombatObject's save

// src: RTTI (slot 3 of CombatMagicCasterRestore's vtable); the function's name is not known. Saves the base object,
// the object at +0x10, the member at +0x20, the float at +0x24 and the form at +0x28.
void CombatMagicCasterRestore_SaveGame(CombatMagicCasterRestore* caster, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatObjectT_SaveGame_CombatFormObject(caster, apSaveGameBuffer);
    CombatObjectT_Save_CombatFormObject(apSaveGameBuffer, caster->spMagicItem);
    AITimeStamp_SaveGame(&caster->fCastStartTimeStamp, apSaveGameBuffer);
    CasterRestoreWrite(apSaveGameBuffer, caster->fTotalMagnitude);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, caster->pActorValue, 0);
}
}   // namespace ns_CombatMagicCasterRestore_SaveGame

// @f4 0x141056610  game/ai/combat/CombatMagicCaster.cpp:1318
namespace ns_CombatMagicCasterRestore_LoadGame {
class CasterRestoreLoadBuffer;

class ActorValueInfo : public TESForm {
};

// src: modding community (NiRefObject: vtable, then the reference count at +8; slot 1 deletes the object)
class CombatInventoryItemMagic {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetObjectType(); virtual void SaveGame(); virtual void LoadGame(); virtual void GetMinRange(); virtual void GetMaxRange();
    virtual void GetOptimalRange(); virtual void GetEquipRange(); virtual void CalculateScore(); virtual void Clone(); virtual void CheckBusy();
    virtual void CheckShouldEquip(); virtual void GetResource(); virtual void Equip(); virtual void Unequip(); virtual void IsValid();
    virtual void GetDescription(); virtual void GetType(); virtual void GetEquipType(); virtual void GetCategory(); virtual void CreateCaster();
    virtual void* GetMagic();   // slot 22: the value stored at +0x18
    volatile long refCount;  // 08
};

// src: modding community (NiPointer: holds one reference)
struct CasterRestorePointer {
    CombatInventoryItemMagic* object;
    CasterRestorePointer& operator=(CombatInventoryItemMagic* other) throw()
    {
        CombatInventoryItemMagic* old = object;
        if (old != other) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }
};

CombatInventoryItemMagic* CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer(CasterRestoreLoadBuffer* buffer);                                     // reads a caster
void BGSLoadGameBuffer_LoadFormID(CasterRestoreLoadBuffer* buffer, uint32_t* formID);                                   // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(CasterRestoreLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);    // reads raw bytes
TESForm* TESForm_GetFormByNumericID(uint32_t formID);                                                                 // TESForm::GetFormByID (modding-community name)

// src: RTTI (.?AVCombatMagicCasterRestore@@, a CombatMagicCaster); fields from this function
class MagicItem;
struct CombatMagicCasterRestore {
    uint8_t unk00[0x10];
    CasterRestorePointer spMagicItem;   // 10
    void* pMagic;                  // 18
    uint8_t unk20[4];             // 20
    uint32_t fTotalMagnitude;               // 24
    ActorValueInfo* pActorValue;        // 28
};

void CombatObjectT_LoadGame_CombatFormObject(CombatMagicCasterRestore* caster, CasterRestoreLoadBuffer* buffer);  // the base class's load
void AITimeStamp_LoadGame(void* value, CasterRestoreLoadBuffer* buffer);                    // loads the member at +0x20

// src: RTTI (slot 4 of CombatMagicCasterRestore's vtable); the function's name is not known. Loads the base, the
// caster at +0x10 (and the value its slot 22 gives, at +0x18), the member at +0x20, the field at +0x24 and the
// actor value at +0x28 (read as a form ID).
void CombatMagicCasterRestore_LoadGame(CombatMagicCasterRestore* restore, CasterRestoreLoadBuffer* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatFormObject(restore, apLoadGameBuffer);
    restore->spMagicItem = CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer(apLoadGameBuffer);
    restore->pMagic = restore->spMagicItem.object->GetMagic();
    AITimeStamp_LoadGame(restore->unk20, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &restore->fTotalMagnitude, 4, 4);
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formID);
    restore->pActorValue = dynamic_cast<ActorValueInfo*>(TESForm_GetFormByNumericID(formID));
}
}   // namespace ns_CombatMagicCasterRestore_LoadGame

// @f4 0x1410566e0  game/ai/combat/CombatMagicCaster.cpp:133
extern uint32_t CombatMagicCasterRestore_GetClassType_local_static_guard, CombatMagicCasterRestore_GetClassType_uiclassType;
extern const char str_CombatMagicCasterRestore[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterRestore; caches the registered type ID.
uint32_t CombatMagicCasterRestore_GetObjectType() {
    if (!(CombatMagicCasterRestore_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterRestore_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterRestore_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterRestore);
    }
    return CombatMagicCasterRestore_GetClassType_uiclassType;
}

// @f4 0x141056940  game/ai/combat/CombatMagicCaster.cpp:134
namespace ns_CombatMagicCasterSummon_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

class CombatInventoryItemMagic;
struct CombatMagicCasterSummon
{
    uint8_t pad0[0x10];
    void* spMagicItem;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterSummon_GetCategory(const CombatMagicCasterSummon* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->spMagicItem);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterSummon_GetCategory

// @f4 0x141056c10  game/ai/combat/CombatMagicCaster.cpp:1393
namespace ns_CombatMagicCasterSummon_NotifyStopCast {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Local10
{
	float f0;
	float f4;
};

extern float AITimer_fTimer;
extern char MagicSummonRestrictionTimerKey[];
void CombatBlackboard_Set_AITimer(unsigned __int64, void*, void*);

void CombatMagicCasterSummon_NotifyStopCast(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	unsigned __int64 u582 = apArg1->u58;
	float v1 = AITimer_fTimer;
	kLocal10.f0 = v1;
	kLocal10.f4 = 30.0f;
	CombatBlackboard_Set_AITimer(u582, MagicSummonRestrictionTimerKey, &kLocal10);
}
}   // namespace ns_CombatMagicCasterSummon_NotifyStopCast

// @f4 0x141056c50  game/ai/combat/CombatMagicCaster.cpp:135
extern uint32_t CombatMagicCasterSummon_GetClassType_local_static_guard, CombatMagicCasterSummon_GetClassType_uiclassType;
extern const char str_CombatMagicCasterSummon[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterSummon; caches the registered type ID.
uint32_t CombatMagicCasterSummon_GetObjectType() {
    if (!(CombatMagicCasterSummon_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterSummon_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterSummon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterSummon);
    }
    return CombatMagicCasterSummon_GetClassType_uiclassType;
}

// @f4 0x141056cb0  game/ai/combat/CombatMagicCaster.cpp:136
namespace ns_CombatMagicCasterStagger_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

class CombatInventoryItemMagic;
struct CombatMagicCasterStagger
{
    uint8_t pad0[0x10];
    void* spMagicItem;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterStagger_GetCategory(const CombatMagicCasterStagger* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->spMagicItem);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterStagger_GetCategory

// @f4 0x141056cd0  game/ai/combat/CombatMagicCaster.cpp:1418
namespace ns_CombatMagicCasterStagger_CheckShouldEquip {
struct TimeRange {
    float start;
    float duration;
};

struct TimerKey;
extern TimerKey MagicStaggerRestrictionTimerKey;
extern float AITimer_fTimer;

struct CombatBlackboard {
    TimeRange* CombatBlackboard_GetValue_AITimer(TimeRange* out, const TimerKey& key);
};

struct CombatController {
    bool CombatController_IsFleeing();
    bool CombatMagicCasterStagger_CheckShouldEquip(void* unused);

    uint8_t unk00[0x58];
    CombatBlackboard* timers;
};

// Returns whether the timer has expired.
bool CombatController::CombatMagicCasterStagger_CheckShouldEquip(void* unused) {
    if (!CombatController_IsFleeing()) {
        TimeRange range;
        const TimeRange* current = timers->CombatBlackboard_GetValue_AITimer(&range, MagicStaggerRestrictionTimerKey);
        if (AITimer_fTimer - current->start >= current->duration) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatMagicCasterStagger_CheckShouldEquip

// @f4 0x141056d20  game/ai/combat/CombatMagicCaster.cpp:1427
namespace ns_CombatMagicCasterStagger_CheckStartCast {
class CombatBlackboard;
class CombatController;
class MagicItem;

class AITimer {
public:
    float fStartTime;
    float fTimer;

    bool IsFinished() const;
};

extern float AITimer_fTimer;

inline bool AITimer::IsFinished() const {
    return (AITimer_fTimer - fStartTime) >= fTimer;
}


extern CombatBlackboardKey<AITimer> MagicStaggerRestrictionTimerKey;

class CombatBlackboard {
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};


class CombatState;
class CombatController : public CombatEventSource {
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
};

struct StaggerTargetFilter {
};

extern bool CombatMagicCaster_CheckTargetValid_lambda_f3c0c492(const CombatController* apCombatController,
                          const MagicItem* apMagicItem,
                          const StaggerTargetFilter& arFilter);

class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster();

protected:
    bool CheckCost(const CombatController* apCombatController) const;
    bool CheckAlreadyCast(const CombatController* apCombatController) const;

    uint64_t unk08;
    MagicItem* pMagicItem;
    uint64_t pMagic;
};

class CombatMagicCasterStagger : public CombatMagicCaster {
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141056d20
bool CombatMagicCasterStagger::CheckStartCast(const CombatController* apCombatController) {
    bool bResult = false;
    if (apCombatController->pCombatBlackboard->GetValue(MagicStaggerRestrictionTimerKey).IsFinished() &&
        CheckCost(apCombatController) &&
        !CheckAlreadyCast(apCombatController)) {
        if (CombatMagicCaster_CheckTargetValid_lambda_f3c0c492(apCombatController, pMagicItem, StaggerTargetFilter())) {
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_CombatMagicCasterStagger_CheckStartCast

// @f4 0x141056dd0  game/ai/combat/CombatMagicCaster.cpp:1448
namespace ns_CombatMagicCasterStagger_CheckStopCast {
// The engine's type-cast helper: the address of a type-id field is resolved to
// an intrusive reference-counted object, which is written through out.
// src: RTTI (call site and type-id layout)
extern void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* typeId, struct CountedObject** out);

// The counted part of an engine object.  Its second virtual slot releases the
// object when the low ten bits of the count reach zero.  src: RTTI (vtable)
struct NiRefObject
{
    virtual void slot00() {}
    virtual void release() {}
    volatile long refCount; // +0x08
};

// An engine object with the counted header embedded at +0x20.  src: RTTI
struct CountedObject
{
    uint64_t unk00, unk08, unk10, unk18;
    NiRefObject header; // +0x20
    uint8_t pad[0x104];
    uint32_t flags;
};

// The descriptor returned by the caster lookup.  src: reasoned name
struct CasterLookup
{
    CountedObject* object; // +0x00
    uint32_t typeId;       // +0x08
};

// The lookup output the virtual call fills.  src: reasoned name
struct LookupOutput
{
    uint64_t value;
};

// Locals grouped for the lookup.  src: reasoned name
struct CallLocals
{
    CountedObject* counted; // +0x00
    CountedObject* target;  // +0x08
    LookupOutput output;    // +0x10
};

// The virtual table of the caster.  src: RTTI
struct CasterVTable
{
    void (*vf00)(void*);
    void (*vf01)(void*);
    void (*vf02)(void*);
    void (*vf03)(void*);
    void (*vf04)(void*);
    void (*vf05)(void*);
    void (*vf06)(void*);
    void (*vf07)(void*);
    void (*vf08)(void*);
    void (*vf09)(void*);
    CasterLookup* (*getLookup)(void* self, LookupOutput* out, void* arg); // +0x50
};

// A magic caster whose first word is its virtual table.  src: reasoned name
struct MagicCaster
{
    CasterVTable* vtable;
};

// CombatMagicCasterStagger, virtual function slot 7.  src: RTTI + owner
bool CombatMagicCasterStagger_IsStaggered(MagicCaster* self, void* apCombatController)
{
    CallLocals sptarget;
    bool result = false;
    CasterLookup* lookup = self->vtable->getLookup(self, &sptarget.output, apCombatController);

    sptarget.counted = nullptr;
    uint32_t typeId = lookup->typeId;
    if (typeId != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&lookup->typeId, &sptarget.counted);
        sptarget.target = sptarget.counted;
    }
    else
    {
        sptarget.target = lookup->object;
    }

    if (sptarget.target == nullptr || ((uint8_t)(sptarget.target->flags >> 9) & 1))
        result = true;

    if (sptarget.counted != nullptr)
    {
        NiRefObject* header = &sptarget.counted->header;
        long remaining = _InterlockedDecrement(&header->refCount);
        if ((remaining & 0x3ff) == 0)
            header->release();
    }
    return result;
}
}   // namespace ns_CombatMagicCasterStagger_CheckStopCast

// @f4 0x141056e60  game/ai/combat/CombatMagicCaster.cpp:1461
namespace ns_CombatMagicCasterStagger_NotifyStopCast {
float BSRandom_Float(float minimum, float maximum);
void CombatBlackboard_Set_AITimer(void* graph, const void* variable, const float* values);

extern float fCombatMagicStaggerRestrictTimeMin_uValue_str;
extern float fCombatMagicStaggerRestrictTimeMax_uValue_str;
extern float AITimer_fTimer;
extern char MagicStaggerRestrictionTimerKey;


// The stagger reaction of a combat magic caster.  src: RTTI
class CombatMagicCasterStagger {
public:
    void NotifyStopCast(const CombatController* state);
};

// Picks a random stagger strength and sends it with the fixed direction to the actor's graph.
void CombatMagicCasterStagger::NotifyStopCast(const CombatController* state) {
    float strength = BSRandom_Float(fCombatMagicStaggerRestrictTimeMin_uValue_str, fCombatMagicStaggerRestrictTimeMax_uValue_str);
    float values[2] = { AITimer_fTimer, strength };
    CombatBlackboard_Set_AITimer(state->pCombatBlackboard, &MagicStaggerRestrictionTimerKey, values);
}
}   // namespace ns_CombatMagicCasterStagger_NotifyStopCast

// @f4 0x141056ec0  game/ai/combat/CombatMagicCaster.cpp:137
extern uint32_t CombatMagicCasterStagger_GetClassType_local_static_guard, CombatMagicCasterStagger_GetClassType_uiclassType;
extern const char str_CombatMagicCasterStagger[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterStagger; caches the registered type ID.
uint32_t CombatMagicCasterStagger_GetObjectType() {
    if (!(CombatMagicCasterStagger_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterStagger_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterStagger_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterStagger);
    }
    return CombatMagicCasterStagger_GetClassType_uiclassType;
}

// @f4 0x141056f00  game/ai/combat/CombatMagicCaster.cpp:138
class CombatMagicCasterDisarm;

unsigned int CombatMagicCasterDisarm_GetCategory(const CombatMagicCasterDisarm*)
{
    return 0x4u;
}

// @f4 0x141056f10  game/ai/combat/CombatMagicCaster.cpp:1478
namespace ns_CombatMagicCasterDisarm_CheckShouldEquip {
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  bool CanBeDisarmed() const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x140023870
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool IsExpired() const throw() {
    return AITimer_fTimer - fStartTime >= fTargetTime;
  }
};
class CombatBlackboard {
public:
  template <class T>
  T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimer> MagicDisarmRestrictionTimerKey;

extern float CombatUtilities_CalculateItemAttackRange(Actor *, TESObjectREFR *) throw();
extern float fCombatMagicDisarmDistance_uValue_str;
class CombatController {
public:
  char state[0x50];
  CombatInventory *pCombatInventory;
  CombatBlackboard *pBlackboard; // 58
  char state2[0x8];
  unsigned hAttacker, hTarget; // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget; // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};

class MagicItem {
public:
  struct Methods {
    void *magicItemMethods[107];
    int (*GetDelivery)(const MagicItem *) throw();
  } *methods;
  int GetDelivery() const throw() { return methods->GetDelivery(this); }
};
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  MagicItem *GetMagicItem() const throw() {
    return methods->GetMagicItem(this);
  }
};

class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool
  CheckTargetValid(const CombatController *apCombatController, Actor *apTarget,
                   const CombatInventoryItemMagic *apMagicItem) throw();
};
class CombatMagicCasterDisarm : public CombatMagicCaster {
public:
  static bool
  CheckShouldEquip(const CombatController *apCombatController,
                   const CombatInventoryItemMagic *apMagicItem) throw();
};

// src: PC_PDB_2019 0x141056f10
bool CombatMagicCasterDisarm::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing() &&
      apCombatController->pBlackboard->GetValue(MagicDisarmRestrictionTimerKey).IsExpired()) {
    ActorSource target = apMagicItem->GetMagicItem()->GetDelivery() == 0
                             ? apCombatController->Attacker()
                             : apCombatController->Target();
    ActorRef sptarget(target);
    if (sptarget.actor && sptarget.actor->CanBeDisarmed()) {
      ActorRef spattacker(apCombatController->Attacker());
      if (CheckCost(apCombatController, apMagicItem) &&
          CheckTargetValid(apCombatController, sptarget.actor, apMagicItem)) {
        float range = CombatUtilities_CalculateItemAttackRange(sptarget.actor, spattacker.actor);
        if (range + fCombatMagicDisarmDistance_uValue_str >
            apCombatController->pCombatInventory->fEffectiveDistanceMin)
          result = true;
      }
    }
  }
  return result;
}
}   // namespace ns_CombatMagicCasterDisarm_CheckShouldEquip

// @f4 0x1410573d0  game/ai/combat/CombatMagicCaster.cpp:1536
namespace ns_CombatMagicCasterDisarm_NotifyStopCast {
extern float AITimer_fTimer;
extern float fCombatMagicDisarmRestrictTime_uValue_str;
extern char MagicDisarmRestrictionTimerKey;

struct DisarmSource { char pad[0x58]; void* caster; };

// Applies a disarm effect to the caster held by the source object.
void CombatBlackboard_Set_AITimer(void* caster, const char* keyword, float* values);

void CombatMagicCasterDisarm_NotifyStopCast(void* /*self*/, DisarmSource* source)
{
    float values[2] = { AITimer_fTimer, fCombatMagicDisarmRestrictTime_uValue_str };
    CombatBlackboard_Set_AITimer(source->caster, &MagicDisarmRestrictionTimerKey, values);
}
}   // namespace ns_CombatMagicCasterDisarm_NotifyStopCast

// @f4 0x141057410  game/ai/combat/CombatMagicCaster.cpp:139
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatMagicCasterDisarm_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterDisarm_GetClassType_local_static_guard;

// Returns the type id of the combat disarm behaviour, looked up by name on first use.
uint32_t CombatMagicCasterDisarm_GetObjectType()
{
    if (!(CombatMagicCasterDisarm_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterDisarm_GetClassType_local_static_guard |= 1;
        CombatMagicCasterDisarm_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
    }
    return CombatMagicCasterDisarm_GetClassType_uiclassType;
}

// @f4 0x141057470  game/ai/combat/CombatMagicCaster.cpp:140
namespace ns_CombatMagicCasterCloak_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

class CombatInventoryItemMagic;
struct CombatMagicCasterCloak
{
    uint8_t pad0[0x10];
    void* spMagicItem;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterCloak_GetCategory(const CombatMagicCasterCloak* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->spMagicItem);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterCloak_GetCategory

// @f4 0x141057910  game/ai/combat/CombatMagicCaster.cpp:1622
namespace ns_CombatMagicCasterCloak_CheckStopCast {
extern float fCombatMagicCloakDistanceMax_uValue_str;
extern float fMagicUnitsPerFoot_uValue_str;


struct CombatInventoryItemMagic
{
    char pad[0x38];
    EffectItem* pEffect;
};


struct MagicItemHandle
{
    CombatInventoryItemMagic* m_pObject;
    CombatInventoryItemMagic* operator->() const { return m_pObject; }
};

struct CombatMagicCasterCloak
{
    virtual bool CheckStopCast(CombatController const* apCombatController);
    char pad[8];
    MagicItemHandle spMagicItem;
};

// src: PC_PDB_2019 0x141057910
bool CombatMagicCasterCloak::CheckStopCast(CombatController const* apCombatController)
{
    float factor = fMagicUnitsPerFoot_uValue_str;
    bool bResult = false;
    EffectItem* pEffect = spMagicItem->pEffect;
    float magnitude = pEffect->GetMagnitude();
    float scaled = magnitude * factor;
    float sum = fCombatMagicCloakDistanceMax_uValue_str + scaled;
    if (!(sum >= apCombatController->pCombatInventory->fEffectiveDistanceMin))
        bResult = true;
    return bResult;
}
}   // namespace ns_CombatMagicCasterCloak_CheckStopCast

// @f4 0x141057980  game/ai/combat/CombatMagicCaster.cpp:141
extern uint32_t CombatMagicCasterCloak_GetClassType_local_static_guard, CombatMagicCasterCloak_GetClassType_uiclassType;
extern const char str_CombatMagicCasterCloak[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterCloak; caches the registered type ID.
uint32_t CombatMagicCasterCloak_GetObjectType() {
    if (!(CombatMagicCasterCloak_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterCloak_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterCloak_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterCloak);
    }
    return CombatMagicCasterCloak_GetClassType_uiclassType;
}

// @f4 0x1410579c0  game/ai/combat/CombatMagicCaster.cpp:142
class CombatMagicCasterLight;

unsigned int CombatMagicCasterLight_GetCategory(const CombatMagicCasterLight*)
{
    return 0x4u;
}

// @f4 0x1410579d0  game/ai/combat/CombatMagicCaster.cpp:1645
namespace ns_CombatMagicCasterLight_CheckShouldEquip {
// CombatMagicCasterTargetEffect::CheckShouldEquip  // src: PC_PDB_2019 0x1410579d0

class Actor;
class MagicItem;
class CombatController;
class CombatInventoryItemMagic;

extern unsigned char BSUntypedPointerHandle_21_5_hNull[];  // the invalid handle value

// src: PDB 1.10.155
template <unsigned int INDEX_BITS = 21, unsigned int FLAG_BITS = 3>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle()
    {
        iBits = *BSUntypedPointerHandle_21_5_hNull;
    }

    BSUntypedPointerHandle(const BSUntypedPointerHandle &a_rhs) : iBits(a_rhs.iBits) {}

    unsigned int iBits;  // 0x00
};

// src: PDB 1.10.155
template <class T, class Handle = BSUntypedPointerHandle<21, 3> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle &a_rhs) : Handle(a_rhs) {}
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer &a_rhs) : m_pObject(a_rhs.m_pObject) {}

    T *m_pObject;  // 0x00
};

class CombatHandlePtr;


// src: PDB 1.10.155
class BSHandleRefObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;  // 0x08

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155
class Actor
{
public:
    unsigned char pad00[0x20];          // 0x00
    BSHandleRefObject handleRefObject;  // 0x20
};

// src: PDB 1.10.155
struct MagicItemVtbl
{
    unsigned char pad00[0x358];                      // 0x00
    int(__fastcall *GetDelivery)(const MagicItem *);  // 0x358
};

// src: PDB 1.10.155
class MagicItem
{
public:
    MagicItemVtbl *vtable;  // 0x00
};

// src: reasoned
struct InventoryItemMagicVtbl
{
    unsigned char pad00[0xb0];                                              // 0x00
    MagicItem *(__fastcall *GetMagic)(const CombatInventoryItemMagic *);    // 0xb0
};

// src: PDB 1.10.155
class CombatInventoryItemMagic
{
public:
    InventoryItemMagicVtbl *vtable;  // 0x00
};

// src: PDB 1.10.155
class CombatController
{
public:
    unsigned char pad00[0x68];           // 0x00
    BSUntypedPointerHandle<> hAttacker;  // 0x68
    BSUntypedPointerHandle<> hTarget;    // 0x6c
    unsigned char pad70[0x108];          // 0x70
    NiPointer<Actor> spCachedAttacker;   // 0x178
    NiPointer<Actor> spCachedTarget;     // 0x180

    bool IsSearching() const;
    bool IsFleeing() const;
};

// src: PDB 1.10.155
class CombatMagicCaster
{
public:
    static bool CheckCost(const CombatController *apCombatController,
                          const CombatInventoryItemMagic *apMagicItem);
    static bool CheckAlreadyCast(Actor *apActor, const MagicItem *apMagicItem);
    static bool CheckTargetValid(const CombatController *apCombatController, Actor *apActor,
                                 const CombatInventoryItemMagic *apMagicItem);
};

// A handle together with the cached pointer it stands for.
// src: reasoned
class CombatHandleSource
{
public:
    CombatHandleSource(Actor *apObject, BSPointerHandle<Actor> a_handle)
        : pObject(apObject),
          hHandle(apObject != nullptr
                      ? *reinterpret_cast<const BSPointerHandle<Actor> *>(BSUntypedPointerHandle_21_5_hNull)
                      : a_handle)
    {
    }

    Actor *pObject;                  // 0x00
    BSPointerHandle<Actor> hHandle;  // 0x08
};

// A handle that has been turned into a smart pointer.
// src: reasoned
class CombatHandlePtr
{
public:
    NiPointer<Actor> spObject;  // 0x00
    Actor *pObject;             // 0x08
};

// src: PDB 1.10.155
class CombatMagicCasterTargetEffect : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController *apCombatController,
                                 const CombatInventoryItemMagic *apMagicItem);
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor> &a_handle, NiPointer<Actor> &a_spObject) throw();
bool CombatMagicCaster_CheckCost_CombatInventoryItemMagic(const CombatController *apController, const CombatInventoryItemMagic *apItem) throw();
bool CombatMagicCaster_CheckAlreadyCast_Actor(Actor *apActor, const MagicItem *apMagicItem) throw();
bool CombatMagicCaster_CheckTargetValid_Actor(const CombatController *apController, Actor *apActor, const CombatInventoryItemMagic *apItem) throw();

bool Actor_CalculateDarkEnoughForTorch(Actor *apActor) throw();

class CombatMagicCasterLight
{
public:
    static bool CheckShouldEquip(const CombatController *apCombatController,
                                 const CombatInventoryItemMagic *apMagicItem);
};

// src: PC_PDB_2019 0x1410579d0
bool CombatMagicCasterLight::CheckShouldEquip(const CombatController *apCombatController,
                                             const CombatInventoryItemMagic *apMagicItem)
{
    bool bShouldEquip = false;
    if (apCombatController->IsSearching() && !apCombatController->IsFleeing())
    {
        CombatHandleSource source(apCombatController->spCachedAttacker.m_pObject,
                                  apCombatController->hAttacker);
        Actor *pResolved = nullptr;
        Actor *pActor = source.pObject;
        CombatHandlePtr spattacker;
        spattacker.spObject.m_pObject = nullptr;

        if (source.hHandle.iBits != 0)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.hHandle, spattacker.spObject);
            pResolved = spattacker.spObject.m_pObject;
            pActor = spattacker.spObject.m_pObject ? pResolved : nullptr;
            spattacker.pObject = pActor;
        }
        else
        {
            spattacker.pObject = pActor;
        }

        if (CombatMagicCaster_CheckCost_CombatInventoryItemMagic(apCombatController, apMagicItem))
        {
            MagicItem *pMagic = apMagicItem->vtable->GetMagic(apMagicItem);
            if (!CombatMagicCaster_CheckAlreadyCast_Actor(pActor, pMagic))
            {
                if (Actor_CalculateDarkEnoughForTorch(pActor))
                    bShouldEquip = true;
            }
        }

        if (pResolved != nullptr)
            pResolved->handleRefObject.DecRefHandle();
    }
    return bShouldEquip;
}
}   // namespace ns_CombatMagicCasterLight_CheckShouldEquip

// @f4 0x141057af0  game/ai/combat/CombatMagicCaster.cpp:1667
namespace ns_CombatMagicCasterLight_CheckStartCast {
class CombatController;
// The object these tests run on (nothing of its layout is read here).
struct CombatMagicCasterLight
{
	bool CombatMagicCaster_CheckCost(void* a_target);
	bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* a_target);

	bool CombatMagicCasterLight_CheckStartCast(void* a_target);
};

// True when CombatMagicCaster_CheckCost passes for the target and CombatMagicCaster_CheckAlreadyCast_CombatController fails for the target.
bool CombatMagicCasterLight::CombatMagicCasterLight_CheckStartCast(void* apCombatController)
{
	bool result = false;
	if (CombatMagicCaster_CheckCost(apCombatController)) {
		if (!CombatMagicCaster_CheckAlreadyCast_CombatController(apCombatController)) {
			result = true;
		}
	}
	return result;
}
}   // namespace ns_CombatMagicCasterLight_CheckStartCast

// @f4 0x141057b60  game/ai/combat/CombatMagicCaster.cpp:1680
uint8_t CombatController_IsSearching(void*);

bool CombatMagicCasterLight_CheckStopCast(void*, void* object)
{
    return CombatController_IsSearching(object) == 0;
}

// @f4 0x141057b80  game/ai/combat/CombatMagicCaster.cpp:143
extern uint32_t CombatMagicCasterLight_GetClassType_local_static_guard, CombatMagicCasterLight_GetClassType_uiclassType;
extern const char str_CombatMagicCasterLight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterLight; caches the registered type ID.
uint32_t CombatMagicCasterLight_GetObjectType() {
    if (!(CombatMagicCasterLight_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterLight_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterLight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterLight);
    }
    return CombatMagicCasterLight_GetClassType_uiclassType;
}

// @f4 0x141057be0  game/ai/combat/CombatMagicCaster.cpp:144
namespace ns_CombatMagicCasterInvisibility_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

class CombatInventoryItemMagic;
struct CombatMagicCasterInvisibility
{
    uint8_t pad0[0x10];
    void* spMagicItem;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterInvisibility_GetCategory(const CombatMagicCasterInvisibility* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->spMagicItem);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterInvisibility_GetCategory

// @f4 0x141057d30  game/ai/combat/CombatMagicCaster.cpp:1733
namespace ns_CombatMagicCasterInvisibility_CheckStartCast {
class CombatController;
// The object these tests run on (nothing of its layout is read here).
struct CombatMagicCasterInvisibility
{
	bool CombatMagicCaster_CheckCost(void* a_target);
	bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* a_target);

	bool CombatMagicCasterInvisibility_CheckStartCast(void* a_target);
};

// True when CombatMagicCaster_CheckCost passes for the target and CombatMagicCaster_CheckAlreadyCast_CombatController fails for the target.
bool CombatMagicCasterInvisibility::CombatMagicCasterInvisibility_CheckStartCast(void* apCombatController)
{
	bool result = false;
	if (CombatMagicCaster_CheckCost(apCombatController)) {
		if (!CombatMagicCaster_CheckAlreadyCast_CombatController(apCombatController)) {
			result = true;
		}
	}
	return result;
}
}   // namespace ns_CombatMagicCasterInvisibility_CheckStartCast

// @f4 0x141057da0  game/ai/combat/CombatMagicCaster.cpp:145
extern uint32_t CombatMagicCasterInvisibility_GetClassType_local_static_guard, CombatMagicCasterInvisibility_GetClassType_uiclassType;
extern const char str_CombatMagicCasterInvisibility[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterInvisibility; caches the registered type ID.
uint32_t CombatMagicCasterInvisibility_GetObjectType() {
    if (!(CombatMagicCasterInvisibility_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterInvisibility_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterInvisibility_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterInvisibility);
    }
    return CombatMagicCasterInvisibility_GetClassType_uiclassType;
}

// @f4 0x141057e00  game/ai/combat/CombatMagicCaster.cpp:146
namespace ns_CombatMagicCasterChameleon_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

class CombatInventoryItemMagic;
struct CombatMagicCasterChameleon
{
    uint8_t pad0[0x10];
    void* spMagicItem;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterChameleon_GetCategory(const CombatMagicCasterChameleon* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->spMagicItem);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterChameleon_GetCategory

// @f4 0x141057f10  game/ai/combat/CombatMagicCaster.cpp:1774
namespace ns_CombatMagicCasterChameleon_CheckStartCast {
class CombatController;
// The object these tests run on (nothing of its layout is read here).
struct CombatMagicCasterChameleon
{
	bool CombatMagicCaster_CheckCost(void* a_target);
	bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* a_target);

	bool CombatMagicCasterChameleon_CheckStartCast(void* a_target);
};

// True when CombatMagicCaster_CheckCost passes for the target and CombatMagicCaster_CheckAlreadyCast_CombatController fails for the target.
bool CombatMagicCasterChameleon::CombatMagicCasterChameleon_CheckStartCast(void* apCombatController)
{
	bool result = false;
	if (CombatMagicCaster_CheckCost(apCombatController)) {
		if (!CombatMagicCaster_CheckAlreadyCast_CombatController(apCombatController)) {
			result = true;
		}
	}
	return result;
}
}   // namespace ns_CombatMagicCasterChameleon_CheckStartCast

// @f4 0x141057f80  game/ai/combat/CombatMagicCaster.cpp:147
extern uint32_t CombatMagicCasterChameleon_GetClassType_local_static_guard, CombatMagicCasterChameleon_GetClassType_uiclassType;
extern const char str_CombatMagicCasterChameleon[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterChameleon; caches the registered type ID.
uint32_t CombatMagicCasterChameleon_GetObjectType() {
    if (!(CombatMagicCasterChameleon_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterChameleon_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterChameleon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterChameleon);
    }
    return CombatMagicCasterChameleon_GetClassType_uiclassType;
}

// @f4 0x141057fe0  game/ai/combat/CombatMagicCaster.cpp:148
namespace ns_CombatMagicCasterBoundItem_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

class CombatInventoryItemMagic;
struct CombatMagicCasterBoundItem
{
    uint8_t pad0[0x10];
    void* spMagicItem;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterBoundItem_GetCategory(const CombatMagicCasterBoundItem* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->spMagicItem);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterBoundItem_GetCategory

// @f4 0x141058000  game/ai/combat/CombatMagicCaster.cpp:1800
namespace ns_CombatMagicCasterBoundItem_CheckShouldEquip {
class CombatController;
class CombatInventory;
class CombatInventoryItemMagic;
class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;
class MagicItem;
class TESAmmo;


// src: modding community for the form type and weapon ammunition
class TESFileArray;
class TESForm {
public:
    enum FormType : uint8_t {
        Weapon = 0x2b
    };

    virtual ~TESForm();

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};


// src: PC_PDB_2019 0x140023870
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}

    void Release()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    T* ptr;
};

// src: PC_PDB_2019 0x140023870
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : handle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    Handle handle;

    bool HasValue() const { return handle.value != 0; }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;
extern const float fCombatBoundWeaponDPSBonus_uValue_str;
extern const float fCombatMagicBoundItemDistance_uValue_str;

// src: PC_PDB_2019 0x140898120 and 0x1408aab30
struct CombatTargetPtrProxy {
    CombatTargetPtrProxy(Actor* cached, const BSPointerHandle<Actor>& targetHandle)
        : cachedActor(cached), handle(targetHandle)
    {}

    Actor* cachedActor;
    BSPointerHandle<Actor> handle;
};

struct CombatTargetPtr {
    explicit CombatTargetPtr(const CombatTargetPtrProxy& actorHandle)
    {
        if (actorHandle.handle.HasValue()) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(actorHandle.handle, ownedActor);
            actor = ownedActor.ptr;
        } else {
            actor = actorHandle.cachedActor;
        }
    }

    Actor* get() const { return actor; }

    NiPointer<Actor> ownedActor;
    Actor* actor;
};

// src: PC_PDB_2019 0x141058000
class CombatController {
public:
    bool IsFleeing() const;
    bool IsTargetReachable(float range) const;

    CombatTargetPtrProxy GetAttackerHandle() const
    {
        const BSPointerHandle<Actor> attackerHandle = hAttacker;
        Actor* cachedAttacker = spCachedAttacker.ptr;
        const BSPointerHandle<Actor>& handle = cachedAttacker ? BSUntypedPointerHandle_21_5_hNull : attackerHandle;
        return CombatTargetPtrProxy(cachedAttacker, handle);
    }

    std::aligned_storage<0x40, 8>::type combatEventSource;
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    int eCurrentStance;
    int eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    std::aligned_storage<8, 4>::type UpdateTimer;
    float fLowMovementDelta;
    std::aligned_storage<24, 8>::type AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    std::aligned_storage<24, 8>::type ViewControllerArray;
    CombatViewController* pActiveViewController;
    std::aligned_storage<24, 8>::type CombatAreaArray;
    CombatArea* pActiveCombatArea;
    std::aligned_storage<24, 8>::type TargetSelectorArray;
    CombatTargetSelector* spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    std::aligned_storage<24, 8>::type CombatObjectArray;
    std::aligned_storage<48, 8>::type BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class TESObjectWEAP : public TESForm {
public:
    std::aligned_storage<0x1e0, 8>::type weaponComponents;
    TESAmmo* ammo;
};

// src: PC_PDB_2019 0x1402f7b50 and reasoned reference counting
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data = nullptr);

    void Release()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: reasoned name for the form associated with the bound-item effect
class EffectSetting {
public:
    std::aligned_storage<0x78, 8>::type effectProperties;
    TESForm* associatedForm;
};

class EffectItem {
public:
    float magnitude;
    uint32_t area;
    uint32_t duration;
    float rawCost;
    EffectSetting* effectSetting;
};

// src: PC_PDB_2019 0x141058000 and reasoned name for the virtual magic accessor
class CombatInventoryItem {
public:
    enum CATEGORY {
        Weapon
    };

    virtual ~CombatInventoryItem();

    // The remaining base-class virtual slots have yet to be identified.
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();

    std::aligned_storage<0x30, 8>::type inventoryItemState;
};

class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual void UnidentifiedMagicSlot();
    virtual const MagicItem* GetMagicItem() const;

    EffectItem* pEffect;
};

// src: PC_PDB_2019 0x14103f730, with a reasoned name for the range threshold
class CombatInventory {
public:
    float GetMaximumScore(CombatInventoryItem::CATEGORY category) const;
    float CalculateItemScore(const BGSObjectInstance& instance, TESForm* ammo) const;

    std::aligned_storage<0x1c4, 4>::type inventoryState;
    float fMinimumWeaponRange;
};

class CombatUtilities {
public:
    static float CalculateItemMaxRange(Actor* actor, const BGSObjectInstance& instance, TESForm* ammo);
};

class CombatMagicCaster {
protected:
    static bool CheckCost(const CombatController* controller, const CombatInventoryItemMagic* item);
    static bool CheckAlreadyCast(Actor* actor, const MagicItem* magic);
    static bool CheckTargetValid(const CombatController* controller, Actor* actor, const CombatInventoryItemMagic* item);
};

class CombatMagicCasterBoundItem : public CombatMagicCaster {
public:
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141058000
bool CombatMagicCasterBoundItem::CheckShouldEquip(
    const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem)
{
    bool shouldEquip = false;
    if (!apCombatController->IsFleeing() && CheckCost(apCombatController, apMagicItem)) {
        CombatTargetPtr spattacker(apCombatController->GetAttackerHandle());
        Actor* attacker = spattacker.get();
        if (!CheckAlreadyCast(attacker, apMagicItem->GetMagicItem())
            && CheckTargetValid(apCombatController, attacker, apMagicItem)) {
            TESForm* form = apMagicItem->pEffect->effectSetting->associatedForm;
            if (form) {
                const CombatInventory* inventory = apCombatController->pCombatInventory;
                TESForm* ammo = nullptr;
                if (form->formType == TESForm::Weapon)
                    ammo = reinterpret_cast<TESForm*>(static_cast<TESObjectWEAP*>(form)->ammo);

                float score;
                {
                    BGSObjectInstance instance(form);
                    score = apCombatController->pCombatInventory->CalculateItemScore(instance, ammo);
                    if (instance.instanceData) {
                        instance.Release();
                        attacker = spattacker.get();
                    }
                }
                if (score - fCombatBoundWeaponDPSBonus_uValue_str > apCombatController->pCombatInventory->GetMaximumScore(CombatInventoryItem::Weapon)) {
                    float range;
                    {
                        BGSObjectInstance instance(form);
                        range = CombatUtilities::CalculateItemMaxRange(attacker, instance, ammo);
                        instance.Release();
                    }
                    if (fCombatMagicBoundItemDistance_uValue_str + range > inventory->fMinimumWeaponRange
                        && apCombatController->IsTargetReachable(range))
                        shouldEquip = true;
                }
            }
        }
        spattacker.ownedActor.Release();
    }
    return shouldEquip;
}
}   // namespace ns_CombatMagicCasterBoundItem_CheckShouldEquip

// @f4 0x141058340  game/ai/combat/CombatMagicCaster.cpp:149
extern uint32_t CombatMagicCasterBoundItem_GetClassType_local_static_guard, CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern const char str_CombatMagicCasterBoundItem[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterBoundItem; caches the registered type ID.
uint32_t CombatMagicCasterBoundItem_GetObjectType() {
    if (!(CombatMagicCasterBoundItem_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterBoundItem_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterBoundItem_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterBoundItem);
    }
    return CombatMagicCasterBoundItem_GetClassType_uiclassType;
}

// @f4 0x1410583a0  game/ai/combat/CombatMagicCaster.cpp:150
namespace ns_CombatMagicCasterArmor_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

class CombatInventoryItemMagic;
struct CombatMagicCasterArmor
{
    uint8_t pad0[0x10];
    void* spMagicItem;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterArmor_GetCategory(const CombatMagicCasterArmor* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->spMagicItem);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterArmor_GetCategory

// @f4 0x1410583c0  game/ai/combat/CombatMagicCaster.cpp:1867
namespace ns_CombatMagicCasterArmor_CheckShouldEquip {
class TESObjectCELL;


class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;

class CombatController {
public:
  char state[0x50];
  CombatInventory *pCombatInventory;
  char state2[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};
class MagicItem;
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemData[0x38];
  float fDuration;
  MagicItem *GetMagicItem() const throw() { return methods->GetMagicItem(this); }
};
extern float CombatUtilities_CalculatePhysicalAttackRange(Actor *apAttacker, TESObjectREFR *apTarget) throw();
extern float fCombatMagicTacticalDuration_uValue_str, fCombatMagicArmorDistanceMin_uValue_str;
class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool CheckAlreadyCast(Actor *apTarget, const MagicItem *apMagic) throw();
};
class CombatMagicCasterArmor : public CombatMagicCaster {
public:
  static bool CheckShouldEquip(const CombatController *apCombatController,
                               const CombatInventoryItemMagic *apMagicItem) throw();
};
// src: PC_PDB_2019 0x1410583c0
bool CombatMagicCasterArmor::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing()) {
    ActorRef spattacker(apCombatController->Attacker());
    if (CheckCost(apCombatController, apMagicItem) &&
        !CheckAlreadyCast(spattacker.actor, apMagicItem->GetMagicItem())) {
      ActorRef sptarget(apCombatController->Target());
      float fRange = CombatUtilities_CalculatePhysicalAttackRange(sptarget.actor, spattacker.actor);
      if (fRange > 0.0f) {
        if (!(fCombatMagicTacticalDuration_uValue_str > apMagicItem->fDuration))
          result = true;
        else if (fRange + fCombatMagicArmorDistanceMin_uValue_str >
                 apCombatController->pCombatInventory->fEffectiveDistanceMin)
          result = true;
      }
    }
  }
  return result;
}
}   // namespace ns_CombatMagicCasterArmor_CheckShouldEquip

// @f4 0x1410585d0  game/ai/combat/CombatMagicCaster.cpp:1897
namespace ns_CombatMagicCasterArmor_CheckStartCast {
class CombatController;
// The object these tests run on (nothing of its layout is read here).
struct CombatMagicCasterArmor
{
	bool CombatMagicCaster_CheckCost(void* a_target);
	bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* a_target);

	bool CombatMagicCasterArmor_CheckStartCast(void* a_target);
};

// True when CombatMagicCaster_CheckCost passes for the target and CombatMagicCaster_CheckAlreadyCast_CombatController fails for the target.
bool CombatMagicCasterArmor::CombatMagicCasterArmor_CheckStartCast(void* apCombatController)
{
	bool result = false;
	if (CombatMagicCaster_CheckCost(apCombatController)) {
		if (!CombatMagicCaster_CheckAlreadyCast_CombatController(apCombatController)) {
			result = true;
		}
	}
	return result;
}
}   // namespace ns_CombatMagicCasterArmor_CheckStartCast

// @f4 0x1410587d0  game/ai/combat/CombatMagicCaster.cpp:151
extern uint32_t CombatMagicCasterArmor_GetClassType_local_static_guard, CombatMagicCasterArmor_GetClassType_uiclassType;
extern const char str_CombatMagicCasterArmor[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterArmor; caches the registered type ID.
uint32_t CombatMagicCasterArmor_GetObjectType() {
    if (!(CombatMagicCasterArmor_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterArmor_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterArmor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterArmor);
    }
    return CombatMagicCasterArmor_GetClassType_uiclassType;
}

// @f4 0x141058870  game/ai/combat/CombatMagicCaster.cpp:1941
namespace ns_CombatMagicCasterTargetEffect_CheckShouldEquip {
// CombatMagicCasterTargetEffect::CheckShouldEquip  // src: PC_PDB_2019 0x141058870

class Actor;
class MagicItem;
class CombatController;
class CombatInventoryItemMagic;

extern unsigned char BSUntypedPointerHandle_21_5_hNull[];  // the invalid handle value

// src: PDB 1.10.155
template <unsigned int INDEX_BITS = 21, unsigned int FLAG_BITS = 3>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle()
    {
        iBits = *BSUntypedPointerHandle_21_5_hNull;
    }

    BSUntypedPointerHandle(const BSUntypedPointerHandle &a_rhs) : iBits(a_rhs.iBits) {}

    unsigned int iBits;  // 0x00
};

// src: PDB 1.10.155
template <class T, class Handle = BSUntypedPointerHandle<21, 3> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle &a_rhs) : Handle(a_rhs) {}
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer &a_rhs) : m_pObject(a_rhs.m_pObject) {}

    T *m_pObject;  // 0x00
};

class CombatHandlePtr;


// src: PDB 1.10.155
class BSHandleRefObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;  // 0x08

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155
class Actor
{
public:
    unsigned char pad00[0x20];          // 0x00
    BSHandleRefObject handleRefObject;  // 0x20
};

// src: PDB 1.10.155
struct MagicItemVtbl
{
    unsigned char pad00[0x358];                      // 0x00
    int(__fastcall *GetDelivery)(const MagicItem *);  // 0x358
};

// src: PDB 1.10.155
class MagicItem
{
public:
    MagicItemVtbl *vtable;  // 0x00
};

// src: reasoned
struct InventoryItemMagicVtbl
{
    unsigned char pad00[0xb0];                                              // 0x00
    MagicItem *(__fastcall *GetMagic)(const CombatInventoryItemMagic *);    // 0xb0
};

// src: PDB 1.10.155
class CombatInventoryItemMagic
{
public:
    InventoryItemMagicVtbl *vtable;  // 0x00
};

// src: PDB 1.10.155
class CombatController
{
public:
    unsigned char pad00[0x68];           // 0x00
    BSUntypedPointerHandle<> hAttacker;  // 0x68
    BSUntypedPointerHandle<> hTarget;    // 0x6c
    unsigned char pad70[0x108];          // 0x70
    NiPointer<Actor> spCachedAttacker;   // 0x178
    NiPointer<Actor> spCachedTarget;     // 0x180

    bool IsFleeing() const;
};

// src: PDB 1.10.155
class CombatMagicCaster
{
public:
    static bool CheckCost(const CombatController *apCombatController,
                          const CombatInventoryItemMagic *apMagicItem);
    static bool CheckAlreadyCast(Actor *apActor, const MagicItem *apMagicItem);
    static bool CheckTargetValid(const CombatController *apCombatController, Actor *apActor,
                                 const CombatInventoryItemMagic *apMagicItem);
};

// A handle together with the cached pointer it stands for.
// src: reasoned
class CombatHandleSource
{
public:
    CombatHandleSource(Actor *apObject, BSPointerHandle<Actor> a_handle)
        : pObject(apObject),
          hHandle(apObject != nullptr
                      ? *reinterpret_cast<const BSPointerHandle<Actor> *>(BSUntypedPointerHandle_21_5_hNull)
                      : a_handle)
    {
    }

    Actor *pObject;                  // 0x00
    BSPointerHandle<Actor> hHandle;  // 0x08
};

// A handle that has been turned into a smart pointer.
// src: reasoned
class CombatHandlePtr
{
public:
    NiPointer<Actor> spObject;  // 0x00
    Actor *pObject;             // 0x08
};

// src: PDB 1.10.155
class CombatMagicCasterTargetEffect : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController *apCombatController,
                                 const CombatInventoryItemMagic *apMagicItem);
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor> &a_handle, NiPointer<Actor> &a_spObject) throw();
bool CombatMagicCaster_CheckCost_CombatInventoryItemMagic(const CombatController *apController, const CombatInventoryItemMagic *apItem) throw();
bool CombatMagicCaster_CheckAlreadyCast_Actor(Actor *apActor, const MagicItem *apMagicItem) throw();
bool CombatMagicCaster_CheckTargetValid_Actor(const CombatController *apController, Actor *apActor, const CombatInventoryItemMagic *apItem) throw();

// src: PC_PDB_2019 0x141058870
bool CombatMagicCasterTargetEffect::CheckShouldEquip(const CombatController *apCombatController,
                                                     const CombatInventoryItemMagic *apMagicItem)
{
    bool bShouldEquip = false;

    if (!apCombatController->IsFleeing())
    {
        MagicItem *pMagic = apMagicItem->vtable->GetMagic(apMagicItem);
        CombatHandleSource source =
            pMagic->vtable->GetDelivery(pMagic) == 0
                ? CombatHandleSource(apCombatController->spCachedAttacker.m_pObject,
                                     apCombatController->hAttacker)
                : CombatHandleSource(apCombatController->spCachedTarget.m_pObject,
                                     apCombatController->hTarget);

        Actor *pResolved = nullptr;
        CombatHandlePtr sptarget;
        sptarget.spObject.m_pObject = nullptr;
        Actor *pActor = source.pObject;

        if (source.hHandle.iBits != 0)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.hHandle,
                                                                                  sptarget.spObject);
            pResolved = sptarget.spObject.m_pObject;
            pActor = sptarget.spObject.m_pObject ? pResolved : nullptr;
            sptarget.pObject = pActor;
        }
        else
        {
            sptarget.pObject = pActor;
        }

        if (CombatMagicCaster_CheckCost_CombatInventoryItemMagic(apCombatController, apMagicItem))
        {
            MagicItem *pCastedMagic = apMagicItem->vtable->GetMagic(apMagicItem);
            if (!CombatMagicCaster_CheckAlreadyCast_Actor(pActor, pCastedMagic))
            {
                if (CombatMagicCaster_CheckTargetValid_Actor(apCombatController, pActor, apMagicItem))
                    bShouldEquip = true;
            }
        }

        if (pResolved != nullptr)
            pResolved->handleRefObject.DecRefHandle();
    }

    return bShouldEquip;
}
}   // namespace ns_CombatMagicCasterTargetEffect_CheckShouldEquip

// @f4 0x141058a00  game/ai/combat/CombatMagicCaster.cpp:1962
namespace ns_CombatMagicCasterTargetEffect_CheckStartCast {
class CombatController;
class CombatMagicCasterTargetEffect
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetCategory();
    virtual bool CheckStartCast(void* target);       // slot 6

    bool CombatMagicCaster_CheckCost(void* target);
    bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* target);
    bool CombatMagicCaster_CheckTargetValid(void* target);
};

bool CombatMagicCasterTargetEffect::CheckStartCast(void* apCombatController)
{
    bool result = false;
    if (CombatMagicCaster_CheckCost(apCombatController) && !CombatMagicCaster_CheckAlreadyCast_CombatController(apCombatController))
    {
        if (CombatMagicCaster_CheckTargetValid(apCombatController))
            result = true;
    }
    return result;
}
}   // namespace ns_CombatMagicCasterTargetEffect_CheckStartCast

// @f4 0x141058a80  game/ai/combat/CombatMagicCaster.cpp:153
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_local_static_guard, CombatMagicCasterTargetEffect_GetClassType_uiclassType;
extern const char str_CombatMagicCasterTargetEffect[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterTargetEffect; caches the registered type ID.
uint32_t CombatMagicCasterTargetEffect_GetObjectType() {
    if (!(CombatMagicCasterTargetEffect_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterTargetEffect_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterTargetEffect_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterTargetEffect);
    }
    return CombatMagicCasterTargetEffect_GetClassType_uiclassType;
}

// @f4 0x141058b00  game/ai/combat/CombatMagicCaster.cpp:1989
namespace ns_CombatMagicCasterReanimate_ctor {
struct CombatMagicCasterReanimate;
struct CombatInventoryItemMagic;
struct Object3;

class MagicItem;
class CombatProjectileAimController;
struct CombatMagicCasterReanimate
{
    void* m0; // +0x0
    int m_uiRefCount; // +0x8
    uint8_t padc[0x4];
    Object3* spMagicItem; // +0x10
    void* pMagic; // +0x18
    CombatProjectileAimController* spAimController; // +0x20
    int hTarget; // +0x28
};

struct CombatInventoryItemMagic
{
    uint8_t pad0[0x8];
    int m_uiRefCount; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual void* GetMagic(CombatInventoryItemMagic*);
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatMagicCaster_vftable[];
extern unsigned char CombatMagicCasterReanimate_vftable[];

void* CombatMagicCasterReanimate_ctor(CombatMagicCasterReanimate* apArg1, CombatInventoryItemMagic* apMagicItem)
{
    apArg1->m_uiRefCount = 0;
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = CombatMagicCaster_vftable;
    (&apArg1->spMagicItem)[0] = (Object3*)apMagicItem;
    if (apMagicItem != 0)
    {
        _InterlockedIncrement((long*)&apMagicItem->m_uiRefCount);
    }
    apArg1->pMagic = apArg1->spMagicItem->GetMagic(apMagicItem);
    apArg1->m0 = CombatMagicCasterReanimate_vftable;
    (&apArg1->spAimController)[0] = 0;
    apArg1->hTarget = 0;
    return apArg1;
}
}   // namespace ns_CombatMagicCasterReanimate_ctor

// @f4 0x141058b80  game/ai/combat/CombatMagicCaster.cpp:1994
namespace ns_CombatMagicCasterReanimate_dtor {
struct CombatMagicCasterReanimate;
struct CombatProjectileAimController;
struct CombatInventoryItemMagic;

struct CombatMagicCasterReanimate
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    CombatInventoryItemMagic* spMagicItem; // +0x10
    uint8_t pad18[0x8];
    CombatProjectileAimController* spAimController; // +0x20
};

struct CombatProjectileAimController
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct CombatInventoryItemMagic
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char CombatMagicCaster_vftable[];
extern unsigned char CombatMagicCasterReanimate_vftable[];
void CombatObjectBase_dtor(void*);

void CombatMagicCasterReanimate_dtor(CombatMagicCasterReanimate* apArg1)
{
    apArg1->m0 = CombatMagicCasterReanimate_vftable;
    if (apArg1->spAimController != 0)
    {
        CombatProjectileAimController* value = apArg1->spAimController;
        if (_InterlockedDecrement((long*)&apArg1->spAimController->m_uiRefCount) == 0)
        {
            value->DeleteThis();
        }
    }
    CombatInventoryItemMagic* value3 = apArg1->spMagicItem;
    apArg1->m0 = CombatMagicCaster_vftable;
    if (value3 != 0)
    {
        long count1 = _InterlockedDecrement((long*)&value3->m_uiRefCount);
        if (count1 == 0)
        {
            value3->DeleteThis();
        }
    }
    CombatObjectBase_dtor(apArg1);
}
}   // namespace ns_CombatMagicCasterReanimate_dtor

// @f4 0x141058c40  game/ai/combat/CombatMagicCaster.cpp:155
namespace ns_CombatMagicCasterReanimate_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

class EffectSetting {
public:
    char precedingFields[0xD0];
    uint32_t archetype;
};

struct EffectItem {
    float magnitude;
    unsigned int area;
    unsigned int duration;
    EffectSetting* baseEffect;
};

class CombatInventoryItem {
public:
    enum CATEGORY { LongRangeMagic = 4, ShortRangeMagic = 5 };
};

class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    char precedingFields[0x38];
    EffectItem* effect;
    float range;

    float GetReanimateRange() const {
        const uint32_t unlimitedRangeArchetype = 0x2f;
        return effect->baseEffect->archetype == unlimitedRangeArchetype ? FLT_MAX : range;
    }
};

class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster();

protected:
    uint32_t refCount;
    CombatInventoryItemMagic* item;
};

class CombatMagicCasterReanimate : public CombatMagicCaster {
public:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

// src: PC_PDB_2019 0x141058c40
CombatInventoryItem::CATEGORY CombatMagicCasterReanimate::GetCategory() const {
    return item->GetReanimateRange() >= fCombatMagicTacticalDuration_uValue_str ? CombatInventoryItem::LongRangeMagic
                                                   : CombatInventoryItem::ShortRangeMagic;
}
}   // namespace ns_CombatMagicCasterReanimate_GetCategory

// @f4 0x141058c90  game/ai/combat/CombatMagicCaster.cpp:154
namespace ns_CombatMagicCasterReanimate_GetMagicTarget {
struct CombatMagicCasterReanimate;
struct CombatController;

struct CombatMagicCasterReanimate
{
	char pad00[0x28];
	unsigned int hTarget;
};

struct CombatController
{
	unsigned __int64 u0;
	unsigned int u8;
};

CombatController* CombatMagicCasterReanimate_GetMagicTarget(CombatMagicCasterReanimate* apThis, CombatController* apArg1)
{
	unsigned int u282 = apThis->hTarget;
	apArg1->u0 = 0;
	apArg1->u8 = u282;
	return apArg1;
}
}   // namespace ns_CombatMagicCasterReanimate_GetMagicTarget

// @f4 0x141058df0  game/ai/combat/CombatMagicCaster.cpp:2035
namespace ns_CombatMagicCasterReanimate_CheckStartCast {


class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *const &value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:

};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(ActorHandle h) throw() {
    ActorManager::GetSmartPointer(h, held);
    actor = held.ptr;
  }
  void Assign(const ActorRef& rhs) throw() {
    held.Set(rhs.held.ptr);
    actor = rhs.actor;
  }
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool IsExpired() const throw() { return AITimer_fTimer - fStartTime >= fTargetTime; }
};
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimer> MagicReanimateRestrictionTimerKey;

class CombatController {
public:
  char state[0x58];
  CombatBlackboard *pBlackboard;   // 58
  char state2[0x8];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }

};

class CombatInventoryItemMagic;
class MagicItem;
class CombatProjectileAimController {
public:
  char aimState[0x24];
  ActorHandle hTarget;
  void SetTarget(ActorHandle h) { hTarget = h; }
};
class CombatMagicCaster {
protected:
  virtual ~CombatMagicCaster();
  char casterState[8];
  CombatInventoryItemMagic* pMagicItem;
  MagicItem* pMagic;
  bool CheckCost(const CombatController*) const throw();
  static bool CheckAlreadyCast(Actor*, const MagicItem*) throw();
};
class CombatMagicCasterReanimate : public CombatMagicCaster {
protected:
  static ActorHandle FindTarget(const CombatController*, const CombatInventoryItemMagic*) throw();
  static bool IsTargetValid(const CombatController*, const CombatInventoryItemMagic*, Actor*) throw();
  CombatProjectileAimController* spAimController;
  ActorHandle hTarget;
public:
  virtual bool CheckStartCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141058df0
bool CombatMagicCasterReanimate::CheckStartCast(const CombatController* apCombatController) {
  bool result = false;
  ActorRef spattacker(apCombatController->Attacker());
  if (apCombatController->pBlackboard->GetValue(MagicReanimateRestrictionTimerKey).IsExpired() &&
      CheckCost(apCombatController) && !CheckAlreadyCast(spattacker.actor, pMagic)) {
    ActorRef sptarget(hTarget);
    if (!IsTargetValid(apCombatController, pMagicItem, sptarget.actor)) {
      hTarget = FindTarget(apCombatController, pMagicItem);
      sptarget.Assign(ActorRef(hTarget));
      if (spAimController) spAimController->SetTarget(hTarget);
    }
    if (sptarget.actor) result = true;
  }
  return result;
}
}   // namespace ns_CombatMagicCasterReanimate_CheckStartCast
