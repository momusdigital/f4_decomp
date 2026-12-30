// Functions of game/magic/CloakEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"
#include "NiPointer.h"
#include "shared/ProcessLists.h"
#include "types/EffectItem.h"

// @f4 0x140c57280  game/magic/CloakEffect.cpp:99
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  unsigned char formPad[5];
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;

  void DecRefCount() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};

class MagicItem;
namespace MagicSystem {
enum Delivery { kDeliveryCloak = 5 };
}
class Actor;

extern NiPoint3 NiPoint3_ZERO;
extern float real_41aaaaab;
extern float fCloakEffectUpdateInterval_uValue_str;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void UnkRefr001(); virtual void UnkRefr002();
  virtual void UnkRefr003(); virtual void UnkRefr004();
  virtual void UnkRefr005(); virtual void UnkRefr006();
  virtual void UnkRefr007(); virtual void UnkRefr008();
  virtual void UnkRefr009(); virtual void UnkRefr010();
  virtual void UnkRefr011(); virtual void UnkRefr012();
  virtual void UnkRefr013(); virtual void UnkRefr014();
  virtual void UnkRefr015(); virtual void UnkRefr016();
  virtual void UnkRefr017(); virtual void UnkRefr018();
  virtual void UnkRefr019(); virtual void UnkRefr020();
  virtual void UnkRefr021(); virtual void UnkRefr022();
  virtual void UnkRefr023(); virtual void UnkRefr024();
  virtual void UnkRefr025(); virtual void UnkRefr026();
  virtual void UnkRefr027(); virtual void UnkRefr028();
  virtual void UnkRefr029(); virtual void UnkRefr030();
  virtual void UnkRefr031(); virtual void UnkRefr032();
  virtual void UnkRefr033(); virtual void UnkRefr034();
  virtual void UnkRefr035(); virtual void UnkRefr036();
  virtual void UnkRefr037(); virtual void UnkRefr038();
  virtual void UnkRefr039(); virtual void UnkRefr040();
  virtual void UnkRefr041(); virtual void UnkRefr042();
  virtual void UnkRefr043(); virtual void UnkRefr044();
  virtual void UnkRefr045(); virtual void UnkRefr046();
  virtual void UnkRefr047(); virtual void UnkRefr048();
  virtual void UnkRefr049(); virtual void UnkRefr050();
  virtual void UnkRefr051(); virtual void UnkRefr052();
  virtual void UnkRefr053(); virtual void UnkRefr054();
  virtual void UnkRefr055(); virtual void UnkRefr056();
  virtual void UnkRefr057(); virtual void UnkRefr058();
  virtual void UnkRefr059(); virtual void UnkRefr060();
  virtual void UnkRefr061(); virtual void UnkRefr062();
  virtual void UnkRefr063(); virtual void UnkRefr064();
  virtual void UnkRefr065(); virtual void UnkRefr066();
  virtual void UnkRefr067(); virtual void UnkRefr068();
  virtual void UnkRefr069(); virtual void UnkRefr070();
  virtual void UnkRefr071(); virtual void UnkRefr072();
  virtual void UnkRefr073(); virtual void UnkRefr074();
  virtual void UnkRefr075(); virtual void UnkRefr076();
  virtual void UnkRefr077(); virtual void UnkRefr078();
  virtual void UnkRefr079(); virtual void UnkRefr080();
  virtual void UnkRefr081(); virtual void UnkRefr082();
  virtual void UnkRefr083(); virtual void UnkRefr084();
  virtual void UnkRefr085(); virtual void UnkRefr086();
  virtual void UnkRefr087(); virtual void UnkRefr088();
  virtual void UnkRefr089(); virtual void UnkRefr090();
  virtual void UnkRefr091(); virtual void UnkRefr092();
  virtual void UnkRefr093(); virtual void UnkRefr094();
  virtual void UnkRefr095(); virtual void UnkRefr096();
  virtual void UnkRefr097(); virtual void UnkRefr098();
  virtual void UnkRefr099(); virtual void UnkRefr100();
  virtual void UnkRefr101(); virtual void UnkRefr102();
  virtual void UnkRefr103(); virtual void UnkRefr104();
  virtual void UnkRefr105(); virtual void UnkRefr106();
  virtual void UnkRefr107(); virtual void UnkRefr108();
  virtual void UnkRefr109(); virtual void UnkRefr110();
  virtual void UnkRefr111(); virtual void UnkRefr112();
  virtual void UnkRefr113(); virtual void UnkRefr114();
  virtual void UnkRefr115(); virtual void UnkRefr116();
  virtual void UnkRefr117(); virtual void UnkRefr118();
  virtual void UnkRefr119(); virtual void UnkRefr120();
  virtual void UnkRefr121(); virtual void UnkRefr122();
  virtual void UnkRefr123(); virtual void UnkRefr124();
  virtual void UnkRefr125(); virtual void UnkRefr126();
  virtual void UnkRefr127(); virtual void UnkRefr128();
  virtual void UnkRefr129(); virtual void UnkRefr130();
  virtual void UnkRefr131(); virtual void UnkRefr132();
  virtual void UnkRefr133(); virtual void UnkRefr134();
  virtual void UnkRefr135(); virtual void UnkRefr136();
  virtual void UnkRefr137(); virtual void UnkRefr138();
  virtual void UnkRefr139(); virtual void UnkRefr140();
  virtual void UnkRefr141(); virtual void UnkRefr142();
  virtual void UnkRefr143(); virtual void UnkRefr144();
  virtual void UnkRefr145(); virtual void UnkRefr146();
  virtual void UnkRefr147(); virtual void UnkRefr148();
  virtual void UnkRefr149(); virtual void UnkRefr150();
  virtual void UnkRefr151(); virtual void UnkRefr152();
  virtual void UnkRefr153(); virtual void UnkRefr154();
  virtual void UnkRefr155(); virtual void UnkRefr156();
  virtual void UnkRefr157(); virtual void UnkRefr158();
  virtual void UnkRefr159(); virtual void UnkRefr160();
  virtual void UnkRefr161(); virtual void UnkRefr162();
  virtual void UnkRefr163(); virtual void UnkRefr164();
  virtual void UnkRefr165(); virtual void UnkRefr166();
  virtual void UnkRefr167(); virtual void UnkRefr168();
  virtual void UnkRefr169(); virtual void UnkRefr170();
  virtual void UnkRefr171(); virtual void UnkRefr172();
  virtual void UnkRefr173(); virtual void UnkRefr174();
  virtual void UnkRefr175(); virtual void UnkRefr176();
  virtual void UnkRefr177(); virtual void UnkRefr178();
  virtual void UnkRefr179(); virtual void UnkRefr180();
  virtual void UnkRefr181(); virtual void UnkRefr182();
  virtual void UnkRefr183(); virtual void UnkRefr184();
  virtual void UnkRefr185(); virtual void UnkRefr186();
  virtual void UnkRefr187(); virtual void UnkRefr188();
  virtual void UnkRefr189(); virtual void UnkRefr190();
  virtual void UnkRefr191();
  virtual bool IsDead(bool abNotEssential);
};

class MagicTarget {
public:
  struct AddTargetData;
  virtual void UnkTarget00();
  virtual bool AddTarget(AddTargetData &arData);
  virtual TESObjectREFR *GetTargetStatsObject();
};

class Actor : public TESObjectREFR {
public:
  virtual void UnkActor193(); virtual void UnkActor194();
  virtual void UnkActor195(); virtual void UnkActor196();
  virtual void UnkActor197(); virtual void UnkActor198();
  virtual void UnkActor199(); virtual void UnkActor200();
  virtual void UnkActor201(); virtual void UnkActor202();
  virtual void UnkActor203(); virtual void UnkActor204();
  virtual void UnkActor205(); virtual void UnkActor206();
  virtual void UnkActor207(); virtual void UnkActor208();
  virtual void UnkActor209(); virtual void UnkActor210();
  virtual void UnkActor211(); virtual void UnkActor212();
  virtual void UnkActor213(); virtual void UnkActor214();
  virtual void UnkActor215(); virtual void UnkActor216();
  virtual void UnkActor217(); virtual void UnkActor218();
  virtual void UnkActor219(); virtual void UnkActor220();
  virtual void UnkActor221(); virtual void UnkActor222();
  virtual void UnkActor223(); virtual void UnkActor224();
  virtual void UnkActor225(); virtual void UnkActor226();
  virtual void UnkActor227(); virtual void UnkActor228();
  virtual void UnkActor229(); virtual void UnkActor230();
  virtual void UnkActor231(); virtual void UnkActor232();
  virtual void UnkActor233(); virtual void UnkActor234();
  virtual void UnkActor235(); virtual void UnkActor236();
  virtual void UnkActor237(); virtual void UnkActor238();
  virtual void UnkActor239(); virtual void UnkActor240();
  virtual void UnkActor241(); virtual void UnkActor242();
  virtual void UnkActor243(); virtual void UnkActor244();
  virtual void UnkActor245(); virtual void UnkActor246();
  virtual void UnkActor247(); virtual void UnkActor248();
  virtual void UnkActor249(); virtual void UnkActor250();
  virtual void UnkActor251(); virtual void UnkActor252();
  virtual void UnkActor253(); virtual void UnkActor254();
  virtual void UnkActor255(); virtual void UnkActor256();
  virtual void UnkActor257(); virtual void UnkActor258();
  virtual void UnkActor259(); virtual void UnkActor260();
  virtual void UnkActor261(); virtual void UnkActor262();
  virtual void UnkActor263();
  virtual void ApplyEffectTick(void *apItem, float afAmount, MagicItem *apMagicItem);
  char actorData[0x110 - sizeof(TESObjectREFR)];
  MagicTarget magicTarget;
};


struct EffectSpecifics {
  EffectItem *pEffect;
  void *pData;
  float fValue;
  bool bFlag;
};

struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {};

class MagicItem : public TESForm {
public:
  virtual void UnkItem001(); virtual void UnkItem002();
  virtual void UnkItem003(); virtual void UnkItem004();
  virtual void UnkItem005(); virtual void UnkItem006();
  virtual void UnkItem007(); virtual void UnkItem008();
  virtual void UnkItem009(); virtual void UnkItem010();
  virtual void UnkItem011(); virtual void UnkItem012();
  virtual void UnkItem013(); virtual void UnkItem014();
  virtual void UnkItem015(); virtual void UnkItem016();
  virtual void UnkItem017(); virtual void UnkItem018();
  virtual void UnkItem019(); virtual void UnkItem020();
  virtual void UnkItem021(); virtual void UnkItem022();
  virtual void UnkItem023(); virtual void UnkItem024();
  virtual void UnkItem025(); virtual void UnkItem026();
  virtual void UnkItem027(); virtual void UnkItem028();
  virtual void UnkItem029(); virtual void UnkItem030();
  virtual void UnkItem031(); virtual void UnkItem032();
  virtual void UnkItem033(); virtual void UnkItem034();
  virtual void UnkItem035(); virtual void UnkItem036();
  virtual void UnkItem037(); virtual void UnkItem038();
  virtual void UnkItem039(); virtual void UnkItem040();
  virtual void UnkItem041(); virtual void UnkItem042();
  virtual void UnkItem043(); virtual void UnkItem044();
  virtual void UnkItem045(); virtual void UnkItem046();
  virtual void UnkItem047(); virtual void UnkItem048();
  virtual void UnkItem049(); virtual void UnkItem050();
  virtual void UnkItem051(); virtual void UnkItem052();
  virtual void UnkItem053(); virtual void UnkItem054();
  virtual void UnkItem055(); virtual void UnkItem056();
  virtual void UnkItem057(); virtual void UnkItem058();
  virtual void UnkItem059(); virtual void UnkItem060();
  virtual void UnkItem061(); virtual void UnkItem062();
  virtual void UnkItem063(); virtual void UnkItem064();
  virtual void UnkItem065(); virtual void UnkItem066();
  virtual void UnkItem067(); virtual void UnkItem068();
  virtual void UnkItem069(); virtual void UnkItem070();
  virtual void UnkItem071(); virtual void UnkItem072();
  virtual void UnkItem073(); virtual void UnkItem074();
  virtual void UnkItem075(); virtual void UnkItem076();
  virtual void UnkItem077(); virtual void UnkItem078();
  virtual void UnkItem079(); virtual void UnkItem080();
  virtual void UnkItem081(); virtual void UnkItem082();
  virtual void UnkItem083(); virtual void UnkItem084();
  virtual void UnkItem085(); virtual void UnkItem086();
  virtual void UnkItem087(); virtual void UnkItem088();
  virtual void UnkItem089(); virtual void UnkItem090();
  virtual void UnkItem091(); virtual void UnkItem092();
  virtual void UnkItem093(); virtual void UnkItem094();
  virtual void UnkItem095(); virtual void UnkItem096();
  virtual void UnkItem097(); virtual void UnkItem098();
  virtual void UnkItem099(); virtual void UnkItem100();
  virtual void UnkItem101(); virtual void UnkItem102();
  virtual void UnkItem103(); virtual void UnkItem104();
  virtual void UnkItem105(); virtual void UnkItem106();
  virtual void UnkItem107(); virtual void UnkItem108();
  virtual void UnkItem109(); virtual void UnkItem110();
  virtual void UnkItem111(); virtual void UnkItem112();
  virtual void UnkItem113(); virtual void UnkItem114();
  virtual void UnkItem115();
  virtual bool GetEffectSpecifics(EffectSpecifics &arData);
  char itemData[0x98 - sizeof(TESForm)];
  EffectArray effects;
  EffectItem *GetCostliestEffect(MagicSystem::Delivery aeDelivery, bool abAreaOnly) const;
};

class EffectSetting {
public:
  char settingData[0x78];
  TESForm *pAssociatedForm;
};

extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, void *arFunctor,
                          unsigned int auiReserveSize,
                          unsigned int auiElemSize);
extern void ProcessLists_GetActorsWithinRangeOfReference(ProcessLists *self, TESObjectREFR *apReference,
                          float afRadius, void *aRetArray);
extern void MagicTarget_IPostCreationModification_dtor(void *self);

extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void *CloakEffectCallbackFunctor_vftable[];

struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};

struct ActorArray : BSScrapArrayAllocator, BSTArrayBase {
  ActorArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    ScrapFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    BSTArrayBase_InitialReserve(this, &functor, 0x20, 8);
  }
  void DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    NiPointer<Actor> *next = static_cast<NiPointer<Actor> *>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
      next->~NiPointer();
  }
  ~ActorArray() {
    if (data) {
      DestructItems(0, size);
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

struct CloakCallback {
  const void *const *vtable;
  EffectItem *pEffect;
  EffectItem *pCostliest;
};

struct MagicTarget::AddTargetData {
  Actor *pTarget;
  MagicItem *pMagicItem;
  EffectItem *pEffect;
  void *pCaster;
  CloakCallback *pCallback;
  void *pUnused;
  NiPoint3 location;
  float fMagnitude;
  int eDelivery;
  bool bFlagA;
  bool bFlagB;
};

class TESBoundObject;
class ActiveEffect {
public:
  virtual ~ActiveEffect();
  char effectData[0x58 - sizeof(void *)];
  MagicTarget *pTarget;
  TESBoundObject* pCaster;
  EffectSetting *QEffectSetting() const;
  float GetMagnitude() const;
};

class CloakEffect : public ActiveEffect {
public:
  char cloakData[0x98 - 0x68];
  unsigned __int64 uiNextTargetCheck;
  void FindTargets(float afSecondsElapsed);
};

// src: PC_PDB_2019 0x140c57280
void CloakEffect::FindTargets(float afSecondsElapsed) {
  if (afSecondsElapsed > 0.0f) {
    TESForm *form = QEffectSetting() ? QEffectSetting()->pAssociatedForm : 0;
    MagicItem *magicItem = static_cast<MagicItem *>(form);
    if (!magicItem || magicItem->formType != 0x19)
      magicItem = 0;
    TESObjectREFR *target = pTarget ? pTarget->GetTargetStatsObject() : 0;
    if (target && !target->IsDead(true) && magicItem) {
      Actor *targetActor =
          target->formType == 0x41 ? static_cast<Actor *>(target) : 0;
      ActorArray ActorsInRange;
      ProcessLists *processLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
      ProcessLists_GetActorsWithinRangeOfReference(processLists, target, GetMagnitude() * real_41aaaaab,
                    &ActorsInRange);
      for (unsigned i = 0; i < ActorsInRange.size; ++i) {
        Actor *actor = static_cast<Actor **>(ActorsInRange.data)[i];
        if (actor)
          _InterlockedIncrement(&actor->refCount);
        if (actor && actor != targetActor) {
          EffectItem *costliest =
              magicItem->GetCostliestEffect(MagicSystem::kDeliveryCloak, false);
          CloakCallback callback;
          callback.vtable = CloakEffectCallbackFunctor_vftable;
          callback.pEffect = 0;
          callback.pCostliest = costliest;
          for (unsigned j = 0; j < magicItem->effects.size; ++j) {
            callback.pEffect = static_cast<EffectItem **>(magicItem->effects.data)[j];
            MagicTarget::AddTargetData data;
            data.pEffect = static_cast<EffectItem **>(magicItem->effects.data)[j];
            data.pCaster = pCaster;
            data.pTarget = targetActor;
            data.pMagicItem = magicItem;
            data.pCallback = 0;
            data.pUnused = 0;
            data.location = NiPoint3_ZERO;
            data.fMagnitude = 1.0f;
            data.eDelivery = 3;
            data.bFlagA = false;
            data.bFlagB = false;
            data.fMagnitude = GetMagnitude();
            data.pCallback = &callback;
            if (actor->magicTarget.AddTarget(data)) {
              EffectSpecifics specifics;
              specifics.pEffect = static_cast<EffectItem **>(magicItem->effects.data)[j];
              specifics.pData = 0;
              specifics.fValue = 0.0f;
              specifics.bFlag = false;
              if (magicItem->GetEffectSpecifics(specifics))
                targetActor->ApplyEffectTick(specifics.pData,
                                             specifics.fValue * afSecondsElapsed,
                                             magicItem);
            }
          }
          MagicTarget_IPostCreationModification_dtor(&callback);
        }
        if (actor)
          actor->DecRefCount();
      }
      unsigned __int64 now = GetTickCount64();
      uiNextTargetCheck = now + static_cast<unsigned __int64>(fCloakEffectUpdateInterval_uValue_str) * 1000;
    } else {
      uiNextTargetCheck = 0xffffffffffffffffULL;
    }
  }
}

// @f4 0x142a949f0  game/magic/CloakEffect.cpp:32
namespace ns_init_fCloakEffectUpdateInterval {
// src: PC_PDB_2019 0x142a949f0: fCloakEffectUpdateInterval. One definition, two functions: its dynamic initializer 0x142a949f0 and its atexit
// destructor 0x142bd4aa0.
SettingT<INISettingCollection> fCloakEffectUpdateInterval("fCloakEffectUpdateInterval:General", 0.5f);
}   // namespace ns_init_fCloakEffectUpdateInterval

// @f4 0x142bd4aa0
// src: PC_PDB_2019 0x142a949f0: fCloakEffectUpdateInterval. One definition, two functions: its dynamic initializer 0x142a949f0 and its atexit
// destructor 0x142bd4aa0.
SettingT<INISettingCollection> fCloakEffectUpdateInterval("fCloakEffectUpdateInterval:General", 0.5f);
