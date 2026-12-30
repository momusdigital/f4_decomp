// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include <math.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <new>
#include <stdlib.h>
#include "shared/BSTIteratorBase.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/TESFaction.h"
#include "types/TrespassPackage.h"
#include "types/BGSEquipSlot.h"
#include "types/EquippedItemData.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x140d84a60  game/ai/Actor.cpp:26091
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Actor_TrespassAlarm {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
class Crime;
class PlayerCharacter;
class ProcessLists;
class TESNPC;

// The caller passes a separate copy of each handle by address.
template <class T> class CrimeHandle : public BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> {
public:
  CrimeHandle() {}
  CrimeHandle(const CrimeHandle &other) { this->iBits = other.iBits; }
};
typedef CrimeHandle<Actor> ActorHandle;
typedef CrimeHandle<TESObjectREFR> ObjectRefHandle;
// Each handle comes back in caller storage and then passes by address.
extern ActorHandle BSPointerHandleManagerInterface_Actor_HandleManager_GetHandle(Actor *);
extern ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(TESObjectREFR *);

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The lookup reads a const handle and writes an owning pointer.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}
class ActorSmartPointer : public NiPointer<Actor> {
public:
  ActorSmartPointer(ActorHandle handle) { BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, *this); }
};
class RefSmartPointer : public NiPointer<TESObjectREFR> {
public:
  RefSmartPointer(ObjectRefHandle handle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
};

struct ActorHandleScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  ~ActorHandleScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  const ActorHandle &operator[](unsigned i) const { return static_cast<const ActorHandle *>(data)[i]; }
};
struct ActorMethods {
  void *beforeIsDead[192];
  bool (*IsDead)(Actor *, bool);
  void *beforeIsInFaction[73];
  bool (*IsInFaction)(Actor *, TESFaction *);
};
static inline const ActorMethods &Methods(Actor *actor) {
  return **reinterpret_cast<ActorMethods *const *>(actor);
}
static inline bool GetFormFlag(Actor *actor, unsigned bit) { return (actor->iFormFlags >> bit) & 1; }
static inline bool GetFlag(Actor *actor, unsigned bit) {
  unsigned flags;
  memcpy(&flags, actor->m_uFlags, sizeof(flags));
  return (flags >> bit) & 1;
}
class PlayerCharacter : public Actor {
public:
  char playerState[0xbe0 - sizeof(Actor)];
  unsigned pCrimeCounts[7];
  char playerFlags[0xdff - 0xbfc];
  bool bTarget3DDistant : 1;
  bool bPlayerInCombat : 1;
  bool bAttemptedYieldInCurrentCombat : 1;
  bool bCurrentAlchemyIsPoison : 1;
  bool bPositioning : 1;
  bool bCrimeReporting : 1;
};
struct PlayerCharacterPtr {
  operator PlayerCharacter *() const { return pPlayer; }
  PlayerCharacter *operator->() const { return pPlayer; }
  PlayerCharacter *pPlayer;
};
extern PlayerCharacterPtr pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
namespace PackageNS {
enum CRIME_TYPE { CRIME_TRESPASS = 2 };
}
class TESActorBaseData {
public:
  void *vtable;
  unsigned iActorBaseFlags;
  bool GetFlag(unsigned bit) const { return (iActorBaseFlags >> bit) & 1; }
};
class TESNPC : public TESForm {
public:
  char boundObject[0x68 - 0x20];
  TESActorBaseData actorData;
  char npcData[0x2c8 - 0x78];
  TESFaction *pCrimeFaction;
};
struct FormIterator : BSTArrayIteratorBase {
  TESForm **pos;
  FormIterator(TESForm **p = 0) : pos(p) {}
  FormIterator(const FormIterator &other) : pos(other.pos) {}
  TESForm *operator*() const { return *pos; }
  void operator++() { ++pos; }
  bool operator!=(const FormIterator &other) const { return pos != other.pos; }
};
class TESDataHandler {
public:
  char precedingForms[0x4a0];
  TESForm **forms;
  __forceinline FormIterator begin() { return FormIterator(!size ? 0 : forms); }
  __forceinline FormIterator end() { return FormIterator(!size ? 0 : forms + size); }
  unsigned capacity, reserved, size;
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void *operator_new(size_t);
class Crime {
public:
  unsigned iRefCount;
  PackageNS::CRIME_TYPE ecrime;
  ObjectRefHandle hCrimetarget;
  ActorHandle hCriminal;
  bool breported;
  TESBoundObject *pObjectStolen;
  unsigned iNumberstolen;
  BSTArray<ActorHandle, BSTArrayHeapAllocator> pActorsknowofCrime;
  TESForm *pOwnership;
  int iCrimeNumber;
  bool bguardrespond;
  unsigned iCrimeStamp;
  AITimeStamp fCrimeTimeStamp;
  int iCrimeGoldAdded;
  TESFaction *pCrimeFaction;
  bool bCanNotRemove;
  unsigned short iNumberComments;
  unsigned iValue;
  float fWeight;
  bool bProcessed;
  unsigned iCrimeDay;
  BSReadWriteLock Lock;
};
// The constructor receives storage first, then the crime type and two indirect handle copies.
extern Crime *Crime_ctor_PackageNS(Crime *, PackageNS::CRIME_TYPE, ObjectRefHandle, ActorHandle,
                            BGSObjectInstance *, int, TESForm *);
// The method consumes an indirect copy of the actor handle.
extern void Crime_AddtoActorKnowList(Crime *, ActorHandle);
class ProcessLists {
public:
  // Both overloads fill a handle in caller storage after the receiver.
  ActorHandle GetActorRefInHigh(TESFaction *, bool, bool);
  ActorHandle GetActorRefInHigh(TESNPC *, bool);
};
struct FindActorsToRespondToCrimeinHighListVisitor {
  FindActorsToRespondToCrimeinHighListVisitor(ActorHandleScrapArray &actors, Crime *crime)
      : pArray(&actors), spCriminal(crime->hCriminal), spVictim(crime->hCrimetarget) {}
  ActorHandleScrapArray *pArray;
  ActorSmartPointer spCriminal;
  RefSmartPointer spVictim;
};
class BGSTrespassEvent {
public:
  BGSTrespassEvent(TESObjectREFR *, TESObjectREFR *, BGSLocation *, bool);
  char eventData[0x18];
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern unsigned BGSTrespassEvent_uiIndex;
extern void ProcessLists_AddtoGlobalCrimeList(ProcessLists *self, class Crime *apCrime);
extern class TrespassPackage *ExtraDataList_GetTrespassPackage(ExtraDataList *self);
extern class Crime *ProcessLists_GetCrimeinGlobalCrimeList(ProcessLists *self, int aeType, unsigned int aiCrime);
extern bool TESActorBaseData_IsInFaction(TESActorBaseData const *self, class TESFaction const *apFaction);
extern class Actor *TESNPC_GetUniqueActor(class TESNPC *apNPC);
extern unsigned int Crime_CalculateValueofStolenItem(Crime const *self);
extern unsigned short Actor_CalculateCrimeGold(Actor *self, int aeType, class TESFaction *apCrimeFaction,
                                    unsigned int aiValue);
extern void TESFaction_ModCrimeGoldValue(TESFaction *self, class TESNPC *apNPC, int aiValue);
extern void Actor_AddCrimeTrackingFactionCrimeGold(Actor *self, class Crime *apCrime);
extern void AIProcess_CallforHelp(AIProcess *self, class Actor *apActor, class Crime *apCrime);
// The visitor carries the two resolved references and the response array.
extern void ProcessLists_ForHighProcessArray_FindActorsToRespondToCrimeinHighListVisitor(ProcessLists *self, FindActorsToRespondToCrimeinHighListVisitor *aVisitor);
extern void AIProcess_SetCrimeReaction(AIProcess *self, class Crime *apCrime);
extern class BGSLocation *TESObjectREFR_GetCurrentLocation(TESObjectREFR const *self);
extern class BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern unsigned int BGSStoryEventManager_AddEvent(BGSStoryEventManager *self, unsigned int auiIndex,
                                  void const *apEvent);

static __forceinline Actor *FindWitness(TESFaction *faction) {
  Actor *found = 0;
  TESNPC *ownerNPC = 0;
  for (TESForm *form : *BSTSingletonSDMBase_pinstanceS_TESDataHandler) {
    if (!form)
      continue;
    TESNPC *npc = form->cFormType == 45 ? static_cast<TESNPC *>(form) : 0;
    if (!npc || !npc->actorData.GetFlag(5))
      continue;
    if (!ownerNPC && TESActorBaseData_IsInFaction(&npc->actorData, faction))
      ownerNPC = npc;
    found = TESNPC_GetUniqueActor(npc);
    if (found && Methods(found).IsInFaction(found, faction))
      break;
    found = 0;
  }
  return found;
}
// The shared Actor declaration lacks TrespassAlarm. Its receiver precedes the three explicit arguments.
// src: PC_PDB_2019 0x140d84a60
void TrespassAlarm(Actor *self, TESObjectREFR *apRef, TESForm *apOwnership, int aiCrime) {
  Actor *trespasser = self;
  if (GetFlag(self, 26)) {
    TrespassAlarm(pPlayer_2, apRef, apOwnership, aiCrime);
  } else {
    if (trespasser != TESObjectREFR_pPlayerRefr || !pPlayer_2->bCrimeReporting)
      return;
    if (!trespasser->pCurrentProcess)
      return;
    Crime *crime;
    if (aiCrime == -1) {
      Crime *storage = static_cast<Crime *>(operator_new(sizeof(Crime)));
      crime = storage ? Crime_ctor_PackageNS(storage, PackageNS::CRIME_TRESPASS, BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(apRef),
                                      BSPointerHandleManagerInterface_Actor_HandleManager_GetHandle(trespasser), 0, 0, 0)
                      : 0;
      ProcessLists_AddtoGlobalCrimeList(BSTSingletonSDMBase_pinstanceS_ProcessLists, crime);
      TrespassPackage *package = ExtraDataList_GetTrespassPackage(trespasser->spExtraList.pPtr);
      if (package)
        package->iCrimeNumber = crime->iCrimeNumber;
    } else {
      crime = ProcessLists_GetCrimeinGlobalCrimeList(BSTSingletonSDMBase_pinstanceS_ProcessLists, PackageNS::CRIME_TRESPASS, aiCrime);
    }
    if (!crime)
      return;
    if (trespasser == pPlayer_2)
      ++pPlayer_2->pCrimeCounts[PackageNS::CRIME_TRESPASS];
    if (apOwnership) {
      Actor *witness = 0;

      if (apOwnership->cFormType == 14) {
        TESFaction *faction = static_cast<TESFaction *>(apOwnership);
        witness = ActorSmartPointer(BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh(faction, false, true));
        if (!witness) {
          witness = FindWitness(faction);
        }
      } else {
        TESNPC *npc = static_cast<TESNPC *>(apOwnership);
        // A resolved owner goes straight to the report after releasing the temporary.
        if ((witness = ActorSmartPointer(BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh(npc, false))))
          goto report;
        TESFaction *faction = npc->pCrimeFaction;
        if (faction) {
          int crimeType = crime->ecrime;
          unsigned value = Crime_CalculateValueofStolenItem(crime);
          int amount = Actor_CalculateCrimeGold(trespasser, crimeType, faction, value);
          crime->iCrimeGoldAdded = amount;
          crime->pCrimeFaction = faction;
          TESFaction_ModCrimeGoldValue(faction, npc, amount);
        }
      }
      if (witness) {
      report:
        Actor_AddCrimeTrackingFactionCrimeGold(witness, crime);
        if (crime->pCrimeFaction)
          AIProcess_CallforHelp(trespasser->pCurrentProcess, trespasser, crime);
      }
    }
    Actor *criminal;
    if (crime->pCrimeFaction && !((criminal = ActorSmartPointer(crime->hCriminal)) &&
                                  (GetFormFlag(criminal, 11) || GetFormFlag(criminal, 5) ||
                                   Methods(criminal).IsDead(criminal, true)))) {
      ActorHandleScrapArray actorarray;
      FindActorsToRespondToCrimeinHighListVisitor CrimeVisitor(actorarray, crime);
      ProcessLists_ForHighProcessArray_FindActorsToRespondToCrimeinHighListVisitor(BSTSingletonSDMBase_pinstanceS_ProcessLists, &CrimeVisitor);
      for (unsigned i = 0; i < actorarray.size; ++i) {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(actorarray[i], spactor);
        if (spactor) {
          Crime_AddtoActorKnowList(crime, actorarray[i]);
          AIProcess_SetCrimeReaction(spactor->pCurrentProcess, crime);
        }
      }
    }
    bool guardRespond = crime->bguardrespond;
    BGSLocation *location = TESObjectREFR_GetCurrentLocation(trespasser);
    BGSTrespassEvent trespassActorEvent(apRef, trespasser, location, guardRespond);
    BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSTrespassEvent_uiIndex, &trespassActorEvent);
    crime->bProcessed = true;
  }
}
}   // namespace ns_Actor_TrespassAlarm
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140d8fd20  game/ai/Actor.cpp:11515
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Actor_Disarm {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class AIProcess;
class Actor;
class CombatController;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDest) const;

    // Calls the functor on each item until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& aFunctor)
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (aFunctor(*it) != BSContainer::kContinue)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char pad00[0x1a];
    uint8_t ucFormType;     // 0x1a
};

// src: PC_PDB_2019 (TBO_InstanceData: virtual destructor, then the intrusive count)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;
};


struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};


// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);     // 0x1402f7b50

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (EquippedItem, 0x28 bytes)
class EquippedItem
{
public:
    BGSObjectInstance item;
    const BGSEquipSlot* pEquipSlot;
    uint32_t uiStackID;
    NiPointer<EquippedItemData> spData;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSSpinLock* GetEquippedItemArrayLock();                                                    // src: PC_PDB_2019 (AIProcess::GetEquippedItemArray, the lock overload)
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* GetEquippedItemArray();           // src: PC_PDB_2019 (AIProcess::GetEquippedItemArray)
};

// src: PC_PDB_2019 (CombatController)
class CombatController
{
public:
    void Disarmed(Actor* apAttacker);
};

// src: PC_PDB_2019 (Actor; only what disarming touches)
class Actor
{
public:
    virtual ~Actor();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void Virtual0a();
    virtual void Virtual0b();
    virtual void Virtual0c();
    virtual void Virtual0d();
    virtual void Virtual0e();
    virtual void Virtual0f();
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
    virtual void Virtual1a();
    virtual void Virtual1b();
    virtual void Virtual1c();
    virtual void Virtual1d();
    virtual void Virtual1e();
    virtual void Virtual1f();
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
    virtual void Virtual2a();
    virtual void Virtual2b();
    virtual void Virtual2c();
    virtual void Virtual2d();
    virtual void Virtual2e();
    virtual void Virtual2f();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void Virtual3a();
    virtual void Virtual3b();
    virtual void Virtual3c();
    virtual void Virtual3d();
    virtual void Virtual3e();
    virtual void Virtual3f();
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
    virtual void Virtual4a();
    virtual void Virtual4b();
    virtual void Virtual4c();
    virtual void Virtual4d();
    virtual void Virtual4e();
    virtual void Virtual4f();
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
    virtual void Virtual5a();
    virtual void Virtual5b();
    virtual void Virtual5c();
    virtual void Virtual5d();
    virtual void Virtual5e();
    virtual void Virtual5f();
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
    virtual void Virtual6a();
    virtual void Virtual6b();
    virtual void Virtual6c();
    virtual void Virtual6d();
    virtual void Virtual6e();
    virtual void Virtual6f();
    virtual void Virtual70();
    virtual void Virtual71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void Virtual7a();
    virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e();
    virtual void Virtual7f();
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
    virtual void Virtual8a();
    virtual void Virtual8b();
    virtual void Virtual8c();
    virtual void Virtual8d();
    virtual void Virtual8e();
    virtual void Virtual8f();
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
    virtual void Virtual9a();
    virtual void Virtual9b();
    virtual void Virtual9c();
    virtual void Virtual9d();
    virtual void Virtual9e();
    virtual void Virtual9f();
    virtual void Virtuala0();
    virtual void Virtuala1();
    virtual void Virtuala2();
    virtual void Virtuala3();
    virtual void Virtuala4();
    virtual void Virtuala5();
    virtual void Virtuala6();
    virtual void Virtuala7();
    virtual void Virtuala8();
    virtual void Virtuala9();
    virtual void Virtualaa();
    virtual void Virtualab();
    virtual void Virtualac();
    virtual void Virtualad();
    virtual void Virtualae();
    virtual void Virtualaf();
    virtual void Virtualb0();
    virtual void Virtualb1();
    virtual void Virtualb2();
    virtual void Virtualb3();
    virtual void Virtualb4();
    virtual void Virtualb5();
    virtual void Virtualb6();
    virtual void Virtualb7();
    virtual void Virtualb8();
    virtual void Virtualb9();
    virtual void Virtualba();
    virtual void Virtualbb();
    virtual void Virtualbc();
    virtual void Virtualbd();
    virtual void Virtualbe();
    virtual void Virtualbf();
    virtual bool IsDead(bool abNotEssential) const;                 // 0x600  src: reasoned name

    bool CanBeDisarmed() const;
    bool Disarm(Actor* apAttacker);

    char pad008[0x300 - 8];
    AIProcess* pCurrentProcess;                                     // 0x300
    char pad308[0x328 - 0x308];
    CombatController* pCombatController;                            // 0x328
};

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiCount, const BGSEquipSlot* apSlot,
                       unsigned int auiStackID, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow,
                       const BGSEquipSlot* apSlotBeingReplaced);
};
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern Actor* TESObjectREFR_pPlayerRefr;            // the player
extern const char* sPlayerDisarmedMessage_uValue_str;       // the "you have been disarmed" message

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

// src: PC_PDB_2019 (DisarmedEvent::Event)
namespace DisarmedEvent
{
struct Event
{
    Actor* pAttacker;
    Actor* pDisarmed;
};
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

namespace DisarmedEvent
{
namespace
{
BSTEventSource<Event>& QEventSource();
}
}

// The test Disarm runs on each equipped item.  src: PC_PDB_2019 (<lambda_31ff2ca609117dfbcd029adba8696161>, 0x140dc74e0)
struct lambda_31ff2ca609117dfbcd029adba8696161
{
    // The game keeps the body out of line at 0x140dc74e0; the symbol map has no name for it.
    BSContainer::ForEachResult operator()(EquippedItem& arItem) const { return Actor_lambda_31ff2ca6_operator_call(arItem); }
    BSContainer::ForEachResult Actor_lambda_31ff2ca6_operator_call(EquippedItem& arItem) const;

    Actor* const pthis;
    bool& bresult;
};

// src: PC_PDB_2019 0x140d8fd20
bool Actor::Disarm(Actor* apAttacker)
{
    bool bresult = false;
    if (!IsDead(false) && CanBeDisarmed())
    {
        BSScrapArray<EquippedItem> equippedItemArray;
        {
            AIProcess* pProcess = pCurrentProcess;
            BSAutoLock<BSSpinLock> lock(pProcess->GetEquippedItemArrayLock());
            const BSTArray<EquippedItem, BSTArrayHeapAllocator>* pItems = pProcess->GetEquippedItemArray();
            if (pItems)
                pItems->CopyTo(equippedItemArray);
        }
        const lambda_31ff2ca609117dfbcd029adba8696161 finder = { this, bresult };
        equippedItemArray.ForEach(finder);
        if (bresult)
        {
            if (pCombatController)
                pCombatController->Disarmed(apAttacker);
            for (BSScrapArray<EquippedItem>::iterator it = equippedItemArray.begin(), itEnd = equippedItemArray.end(); it != itEnd; ++it)
            {
                TESForm* pObject = (*it).item.pObject;
                if (pObject->ucFormType == 0x22 || pObject->ucFormType == 0x1d)
                {
                    BGSObjectInstance instance(pObject, 0);
                    BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(this, instance, 1, (*it).pEquipSlot, 0xffffffff, false, false, true, false, 0);
                }
            }
            if (this == TESObjectREFR_pPlayerRefr)
                SendHUDMessage::ShowHUDMessage(sPlayerDisarmedMessage_uValue_str, 0, true, true);
            if (apAttacker)
            {
                DisarmedEvent::Event event = { apAttacker, this };
                DisarmedEvent::QEventSource().Notify(event);
            }
        }
    }
    return bresult;
}
}   // namespace ns_Actor_Disarm
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140daff70  game/ai/Actor.cpp:21744
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Actor_ModifyMovementTypeBasedOnAnimationState {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve)
    {
        InitialReserve(Functor(this), auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace AnimationSpeedInformationTypes
{
// A requested speed (only the value is read here).
struct RequestedSpeed
{
    float fSpeed;
};
}

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> AngleSpeed;

// A clip-based speed contour (reference counted); only what this function uses is modelled.
class AnimationSpeedContour
{
public:
    virtual ~AnimationSpeedContour();
    virtual void GetGraphSpeedForRequestedSpeedAndDirectionImpl();
    // the speeds the contour gives for a movement angle (name reasoned)
    virtual bool GetSpeedsForAngle(float afAngle, BSTArray<float, BSScrapArrayAllocator>& arSpeeds) const;   // 0x10

    volatile long iRefCount;                                         // 0x08
    BSTArray<AngleSpeed, BSTArrayHeapAllocator> WalkSpeeds;          // 0x10 (name reasoned)
    BSTArray<AngleSpeed, BSTArrayHeapAllocator> RunSpeeds;           // 0x28 (name reasoned)
};

template<> class BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        AnimationSpeedContour* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
            delete pOld;
    }
    AnimationSpeedContour* operator->() const { return pPtr; }

    AnimationSpeedContour* pPtr;
};

namespace Movement
{
// The maximum speeds of a movement type, per direction and speed (layout from PC_PDB_2019: 0x70 bytes).
struct MaxSpeeds
{
    float Speeds[7][4];
};

struct TypeData
{
    BSFixedString TypeName;    // 0x00
    MaxSpeeds DefaultData;     // 0x08
    float fFloatHeight;        // 0x78
    float fFlightAngleGain;    // 0x7C
};
}

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
struct Event;
}


class Actor : public TESObjectREFR
{
public:
    void ModifyMovementTypeBasedOnAnimationState(Movement::TypeData& arInOutMovementTypeData) const;
};

namespace BGSAnimationSystemUtils
{
bool UseSpeedContoursForMovementCalculations(const Actor& arActor);
}

namespace AnimationSystemUtils
{
bool GetActiveContourFromHolder(const IAnimationGraphManagerHolder& arHolder, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>& arspContour);
}

// Constants of the direction lookup's angle normalization (roles read from the kept copy 0x140dd1830; values not checked).
extern float TWOPI_Actor;          // the turn used for [0, turn) angles
extern const float real_40490fdb;    // the upper bound of the signed range
extern const float real_c0490fdb;    // the lower bound of the signed range
extern const float real_40c90fdb;    // the signed range's width
extern const float DEG_180_Actor;    // the key value that selects the [0, turn) range
extern const float fSmallAngleS_Actor;    // the match tolerance

// The direction lookup's predicate: an entry whose angle (normalized like the key) is within the tolerance of it.
// src: PC_PDB_2019 (<lambda_8485bb643c65a7f99d9bba635dceec35>)
struct lambda_8485bb643c65a7f99d9bba635dceec35
{
    bool operator()(const AngleSpeed& arEntry, const float& afAngle) const
    {
        float fAngle = arEntry.first;
        if (afAngle == DEG_180_Actor)
        {
            if (TWOPI_Actor >= 0.0f)
            {
                if (fAngle > TWOPI_Actor)
                    fAngle = fmodf(fAngle, TWOPI_Actor);
                else if (fAngle < 0.0f)
                    fAngle = fmodf(fAngle, TWOPI_Actor) + TWOPI_Actor;
            }
        }
        else if (fAngle > real_40490fdb)
            fAngle = fmodf(fAngle - real_c0490fdb, real_40c90fdb) - real_40490fdb;
        else if (fAngle < real_c0490fdb)
            fAngle = fmodf(fAngle - real_c0490fdb, real_40c90fdb) + real_40490fdb;
        const float fDiff = fAngle - afAngle;
        return fSmallAngleS_Actor > (fDiff < 0.0f ? -fDiff : fDiff);
    }
};

// Find<BSTTuple<float,RequestedSpeed>, <lambda_8485bb643c65a7f99d9bba635dceec35>, BSTArrayHeapAllocator, float>: the
// first entry from auiStart the predicate accepts. Carried under its address: the caller's code depends on its body
// being known (the speed array's buffer stays in a register across the calls).
uint32_t Find_lambda_8485bb64(const BSTArray<AngleSpeed, BSTArrayHeapAllocator>& arArray, const float& afKey, uint32_t auiStart, const lambda_8485bb643c65a7f99d9bba635dceec35& arFunc)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    const uint32_t uiSize = arArray.size;
    for (uint32_t i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arFunc(arArray[i], afKey))
            uiIndex = i;
    }
    return uiIndex;
}

extern const float fDirectionToAngleSC[4];   // the angle of each movement direction
extern uint32_t uiMaxExpectedOptimalSpeedsSC;         // the speed array's initial size

// src: PC_PDB_2019 0x140daff70
void Actor::ModifyMovementTypeBasedOnAnimationState(Movement::TypeData& arInOutMovementTypeData) const
{
    BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> spcontour;
    if (BGSAnimationSystemUtils::UseSpeedContoursForMovementCalculations(*this)
        && AnimationSystemUtils::GetActiveContourFromHolder(*this, spcontour))
    {
        lambda_8485bb643c65a7f99d9bba635dceec35 directionFindFunctor;
        for (uint32_t i = 0; i < 4; ++i)
        {
            float fangleC = fDirectionToAngleSC[i];
            float* pfSpeeds = arInOutMovementTypeData.DefaultData.Speeds[i];
            BSTArray<float, BSScrapArrayAllocator> optimalSpeedA(uiMaxExpectedOptimalSpeedsSC);
            if (spcontour->GetSpeedsForAngle(fangleC, optimalSpeedA) && optimalSpeedA.size)
            {
                pfSpeeds[1] = (!(optimalSpeedA[0] >= pfSpeeds[1]) ? optimalSpeedA[0] : pfSpeeds[1]);
                pfSpeeds[2] = (!(optimalSpeedA[optimalSpeedA.size - 1] >= pfSpeeds[2]) ? optimalSpeedA[optimalSpeedA.size - 1] : pfSpeeds[2]);
            }
            else
            {
                uint32_t uiIndex = Find_lambda_8485bb64(spcontour->WalkSpeeds, fangleC, 0, directionFindFunctor);
                pfSpeeds[1] = uiIndex != 0xFFFFFFFF ? (!(spcontour->WalkSpeeds[uiIndex].second.fSpeed >= pfSpeeds[1]) ? spcontour->WalkSpeeds[uiIndex].second.fSpeed : pfSpeeds[1]) : 0.0f;
                uiIndex = Find_lambda_8485bb64(spcontour->RunSpeeds, fangleC, 0, directionFindFunctor);
                pfSpeeds[2] = uiIndex != 0xFFFFFFFF ? (!(spcontour->RunSpeeds[uiIndex].second.fSpeed >= pfSpeeds[2]) ? spcontour->RunSpeeds[uiIndex].second.fSpeed : pfSpeeds[2]) : 0.0f;
            }
        }
    }
}
}   // namespace ns_Actor_ModifyMovementTypeBasedOnAnimationState
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140db8a90  game/ai/Actor.cpp:31405
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Actor_SetupTweenerForNextIdleTargetLocAndOrient_TESIdleForm {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFixedString: the interned string with its out-of-line constructors and destructor)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;      // guard of the shared empty string
extern BSFixedString BSFixedString_QEmptyString_empty;     // the shared empty string
extern const char str_empty[];      // ""
void atexit_BSFixedString_QEmptyString_empty();                   // destroys the shared empty string at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Clear();
            Allocator::Deallocate();
            size = 0;
        }
    }

    void Clear()
    {
        const uint32_t uiCount = size;
        T* pItem = static_cast<T*>(Allocator::QBuffer());
        for (uint32_t i = 0; i < uiCount; ++i, ++pItem)
            pItem->~T();
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 (AnimationSystemUtils::UtilsClipData, 32 bytes)
    struct UtilsClipData
    {
        ~UtilsClipData();

        char cData[0x20];
    };
}

namespace InteractionUtils
{
    // src: PC_PDB_2019 (InteractionUtils::InteractionData, 56 bytes)
    struct InteractionData
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> kClips;   // 0x00
        char cData20[0x8];
        BSFixedString strEvent;                                     // 0x28
        char cData30[0x8];
    };
}

// src: PC_PDB_2019 (TESIdleForm, 112 bytes: the animation file name at 0x58)
class TESIdleForm : public TESForm
{
public:
    char cConditionsToAnimEvent[0x38];   // Conditions, data, pChildIdles, pParentIdle, pPrevIdle, BehaviorGraphName, AnimEventName
    BSFixedString AnimFileName;          // 0x58
};

// src: PC_PDB_2019 (IdleMovementData)
struct IdleMovementData
{
    IdleMovementData();

    char cData[0xd0];
};

// src: PC_PDB_2019 (IdleResultMovementData)
struct IdleResultMovementData
{
    IdleResultMovementData() : uiFlags(0) {}

    IdleMovementData kMovement;   // 0x00
    BSFixedString strEvent;       // 0xd0
    unsigned int uiFlags;         // 0xd8
};

namespace InteractionUtils
{
    bool GetInteractionDataForIdle(const TESObjectREFR& arRef, const TESIdleForm& arIdle, const BSFixedString& arEvent, BSScrapArray<InteractionData>& arData);
}

namespace MovementTweenerAnimationUtils
{
    bool GetAnimationMovementData(const TESObjectREFR& arRef, unsigned int auiIdleID, const BSFixedString& arEvent, const BSScrapArray<AnimationSystemUtils::UtilsClipData>& arClips, IdleResultMovementData& arResult, bool abFlag);
}

// src: PC_PDB_2019 (Actor, 1168 bytes: TESObjectREFR is its first base)
class Actor : public TESObjectREFR
{
public:
    bool SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm& arIdle, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrient);
    bool SetupTweenerForNextIdleTargetLocAndOrient(IdleResultMovementData* apIdleData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrient);
};

// Prepares the movement tweener for the idle's target location and orientation.
// src: PC_PDB_2019 0x140db8a90
bool Actor::SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm& arIdle, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrient)
{
    IdleResultMovementData idleData;
    BSScrapArray<InteractionUtils::InteractionData> interactionDataA;
    return InteractionUtils::GetInteractionDataForIdle(*this, arIdle, QEmptyString(), interactionDataA)
        && MovementTweenerAnimationUtils::GetAnimationMovementData(*this, arIdle.iFormID, arIdle.AnimFileName, interactionDataA[0].kClips, idleData, true)
        && SetupTweenerForNextIdleTargetLocAndOrient(&idleData, arTargetLocation, arTargetOrient);
}
}   // namespace ns_Actor_SetupTweenerForNextIdleTargetLocAndOrient_TESIdleForm
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
