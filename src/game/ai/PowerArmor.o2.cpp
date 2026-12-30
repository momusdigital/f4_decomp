// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "Actor.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include <intrin.h>
#include "shared/TESLeveledList.h"
#include "types/BGSKeyword.h"
#include "types/BGSEquipSlot.h"

// @f4 0x1409d5820  game/ai/PowerArmor.cpp:3385
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
class TESBoundObject : public TESForm {};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {}
  explicit BSScrapArray(unsigned count) throw() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    InitialReserve(allocator, count, sizeof(T));
  }
  bool empty() const { return size == 0; }
  T *begin() { return empty() ? 0 : static_cast<T *>(QBuffer()); }
  T *end() { return empty() ? 0 : static_cast<T *>(QBuffer()) + size; }
  ~BSScrapArray() throw() {
    if (data) {
      T *item = static_cast<T *>(data);
      for (unsigned i = 0, count = size; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
};
class ContainerItemExtra {
public:
  ~ContainerItemExtra() throw();
  TESForm *ownerForm;
  union {
    TESForm *ownerGlobal;
    int ownerRank;
  } conditional;
  float healthMult;
};
struct KeywordChance {
  BGSKeyword *keyword;
  unsigned chance;
};
struct INSTANCE_FILTER {
  unsigned levelOverride;
  unsigned char tierStartLevel, altLevelsPerTier;
  bool epic;
  BSScrapArray<KeywordChance> keywordChances;
};
struct CALCED_OBJECT {
  TESBoundObject *object;
  const char *overrideName;
  int count;
  ContainerItemExtra itemExtra;
  INSTANCE_FILTER instanceFilter;
};
class TESLevItem : public TESBoundObject {
public:
  char objectData[0x68 - sizeof(TESBoundObject)];
  TESLeveledList leveledList;
};

struct ContainerObject {
  int count;
  TESBoundObject *object;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *data = instanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
  TESForm *object;
  TBO_InstanceData *instanceData;
};
class ActorEquipManager;
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern unsigned short TESObjectREFR_GetCalcLevel_bool(TESObjectREFR const *self,
                                    bool abAllowShift) throw();
extern void TESLeveledList_CalculateCurrentFormList(TESLeveledList *self, unsigned short asLevel,
                          unsigned short asCount, void *arOutCont,
                          int aeAllBelowForce, bool abClampToPlayer,
                          struct INSTANCE_FILTER *apInstanceFilter,
                          char const *apOverrideName) throw();
extern void TESObjectREFR_AddCalcedObjectsToInventory(TESObjectREFR *self, void *arObjects, bool abSilent,
                          class TESForm *apLevItemSource) throw();
extern bool ActorEquipManager_EquipObject(ActorEquipManager *self, class Actor *apActor,
                          class BGSObjectInstance const &arObject,
                          unsigned int auiStackID, unsigned int auiNumber,
                          class BGSEquipSlot const *apSlot, bool abQueueEquip,
                          bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                          bool abLocked) throw();
extern bool PowerArmor_IsPowerArmorBattery(class TESBoundObject const *apItemData) throw();
extern void HandleBatteryAddedToEnteringActor(class TESBoundObject &arBattery,
                          void *arspNewArmorExtra) throw();

typedef BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>
    InventoryExtra;
extern void TESObjectREFR_AddInventoryItem(TESObjectREFR *, TESBoundObject *,
                          const InventoryExtra &, unsigned, TESObjectREFR *,
                          const INSTANCE_FILTER *, const TESForm *) throw();
struct EquipCalculatedItem {
  Actor *actor;
  int *batteryCount;
  void *equipment;
  InventoryExtra *batteryExtra;
};
extern int PowerArmor_lambda_0c015b9e_operator_call(EquipCalculatedItem *, CALCED_OBJECT &) throw();
struct lambda_ccdf11394f32ab79a8fea2f7eef785f5 : EquipCalculatedItem {
  int operator()(ContainerObject *apContObj) const;
};
// src: PC_PDB_2019 0x1409d5820
int lambda_ccdf11394f32ab79a8fea2f7eef785f5::operator()(
    ContainerObject *apContObj) const {
  if (apContObj && apContObj->object) {
    if (apContObj->object->cFormType == 0x38) {
      unsigned short level = TESObjectREFR_GetCalcLevel_bool(actor, false);
      TESLevItem *leveled = static_cast<TESLevItem *>(apContObj->object);
      BSScrapArray<CALCED_OBJECT> calcobjA(16);
      TESLeveledList_CalculateCurrentFormList(&leveled->leveledList, level, 1, &calcobjA, 0, true, 0, 0);
      TESObjectREFR_AddCalcedObjectsToInventory(actor, &calcobjA, true, 0);
      EquipCalculatedItem equip = *this;
      for (CALCED_OBJECT *it = calcobjA.begin(), *end = calcobjA.end();
           it != end; ++it)
        if (PowerArmor_lambda_0c015b9e_operator_call(&equip, *it) != 1)
          break;
    } else if (apContObj->object->cFormType == 0x1d) {
      InventoryExtra extra = {0};
      TESObjectREFR_AddInventoryItem(actor, apContObj->object, extra, 1, 0, 0, 0);
      BGSObjectInstance instance(apContObj->object, 0);
      ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, actor, instance, 0, 1, 0, false, false,
                    false, false, false);
    } else if (PowerArmor_IsPowerArmorBattery(apContObj->object) && !*batteryCount) {
      HandleBatteryAddedToEnteringActor(*apContObj->object, batteryExtra);
      ++*batteryCount;
    }
  }
  return 1;
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
