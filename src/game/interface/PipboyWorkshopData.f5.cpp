// Functions of game/interface/PipboyWorkshopData in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "ActorValue.h"
#include "BSFixedString.h"
#include <math.h>
#include <new>
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/PipboyDataGroup.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"

// @f4 0x140c47e50  game/interface/PipboyWorkshopData.cpp:77
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<TESObjectREFR *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = nullptr;
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class BSFixedStringCS {
public:
  BSFixedStringCS(const char *text);
  ~BSFixedStringCS();
  const char *data;
};

// The keyword interface calls slot one with a keyword and a null context.
class KeywordQuery {
public:
  virtual ~KeywordQuery();
  virtual bool HasKeyword(const BGSKeyword *keyword, const void *data) const;
};
namespace Workshop {
struct WorkshopModeEvent;
int GetPowerRating(const TESObjectREFR &);
int GetFoodRating(const TESObjectREFR &);
int GetWaterRating(const TESObjectREFR &);
int GetSafetyRating(const TESObjectREFR &);
int GetBedsRating(const TESObjectREFR &);
int GetHappinessRating(const TESObjectREFR &);
} // namespace Workshop

// The handle expression completes before the smart pointer is initialized.
class WorkshopRef : public NiPointer<TESObjectREFR> {
public:
  explicit WorkshopRef(const ObjectRefHandle &handle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
};

// The workshop array supplies a pair of handle iterators, both null when empty.
class HandleArray : public BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> {
public:
  class const_iterator {
  public:
    const_iterator(const ObjectRefHandle *entry) : entry(entry) {}
    const ObjectRefHandle &operator*() const { return *entry; }
    const_iterator &operator++() {
      ++entry;
      return *this;
    }
    bool operator!=(const const_iterator &other) const { return entry != other.entry; }
    const ObjectRefHandle *entry;
  };
  const_iterator begin() const {
    return size == 0 ? 0 : static_cast<const ObjectRefHandle *>(data);
  }
  const_iterator end() const {
    return size == 0 ? 0 : static_cast<const ObjectRefHandle *>(data) + size;
  }
};

static inline void *AllocateValue(unsigned __int64 size) {
  return MemoryManager::Instance().Allocate(size, 0, false);
}

class PipboyValue {
public:
  PipboyValue(unsigned __int64 parent);
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
  __forceinline PipboyPrimitiveValue(PipboyValue *owner, T initial)
      : PipboyValue((unsigned __int64)owner), value(initial) {}
  T value;
};
class PipboyObject;
extern void PipboyObject_AddMember(PipboyObject *self, const BSFixedString &arName, PipboyValue *apMember);
class PipboyArray;
extern void PipboyArray_AddElement(PipboyArray *self, PipboyValue *apElement);

class PipboyObject : public PipboyValue {
public:
  PipboyObject(PipboyValue *owner);
  template <class T> __forceinline void CreateMember(const BSFixedString &name, const T &value) {
    void *mem = AllocateValue(0x20);
    PipboyValue *member = mem ? new (mem) PipboyPrimitiveValue<T>(this, value) : 0;
    PipboyObject_AddMember(this, name, member);
  }
  template <class T>
  __forceinline T *CreateMemberObject(const BSFixedString &name, unsigned __int64 size) {
    void *mem = AllocateValue(size);
    T *member = mem ? new (mem) T(this) : 0;
    PipboyObject_AddMember(this, name, member);
    return member;
  }
};
class PipboyArray : public PipboyValue {
public:
  PipboyArray(PipboyValue *owner);
  template <class T> __forceinline T &AddElement(unsigned __int64 size) {
    void *mem = AllocateValue(size);
    T *element = mem ? new (mem) T(this) : 0;
    PipboyArray_AddElement(this, element);
    return *element;
  }
};
extern PipboyPrimitiveValue<BSFixedStringCS> &
PipboyObject_CreateMember_BSFixedStringCS(PipboyObject *self, const BSFixedString &arName, const BSFixedStringCS &aValue);

extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
extern void BSCRC32_GenerateCRC_2(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);

typedef unsigned (*GetValueFunction)(const TESObjectREFR &);
typedef int (*RatingFunction)(const TESObjectREFR &);
// SetAt receives the kernel, table, key and value by address. The handler is empty.
struct ObjectKernel;
struct FunctionKernel;
extern bool BSTScatterTableKernel_SetAt_PipboyObject_NoOpPreviousValueFunctor(ObjectKernel *self, void *apTable, unsigned auiHashValue,
                          const unsigned &aKey, PipboyObject *const &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_uint_PipboyObject(ObjectKernel *self);
extern bool BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_NoOpPreviousValueFunctor(FunctionKernel *self, void *apTable, unsigned auiHashValue,
                          const BSFixedStringCS &aKey, const GetValueFunction &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_BSFixedStringCS_TESObjectREFR(FunctionKernel *self);

struct ObjectKernel {
  unsigned flags, capacity, freeCount, lastFree;
  void *sentinel;
  void *allocator;
  void *entries;
  __forceinline void SetAt(const unsigned &key, PipboyObject *const &value) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    unsigned hashValue = hash;
    NoOpPreviousValueFunctor handler;
    while (!BSTScatterTableKernel_SetAt_PipboyObject_NoOpPreviousValueFunctor(this, entries, hashValue, key, value, handler))
      BSTScatterTableBase_Rehash_uint_PipboyObject(this);
  }
};
struct FunctionKernel {
  unsigned flags, capacity, freeCount, lastFree;
  void *sentinel;
  void *allocator;
  void *entries;
  __forceinline void SetAt(const BSFixedStringCS &key, const GetValueFunction &value) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key.data, 0);
    unsigned hashValue = hash;
    NoOpPreviousValueFunctor handler;
    while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_TESObjectREFR_NoOpPreviousValueFunctor(this, entries, hashValue, key, value, handler))
      BSTScatterTableBase_Rehash_BSFixedStringCS_TESObjectREFR(this);
  }
};
struct ObjectMap {
  void *state;
  ObjectKernel kernel;
};
struct FunctionMap {
  void *state;
  FunctionKernel kernel;
};


extern void Workshop_RegisterForWorkshopModeEvent(BSTEventSink<Workshop::WorkshopModeEvent> *apSink);
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern const char *ActorValueInfo_GetActorValueName(const ActorValueInfo *self);
extern const HandleArray &Workshop_QAllWorkshopsArray();
extern void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink(BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *self,
                          BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *pSink);
extern BGSLocation *TESObjectREFR_GetCurrentLocation(const TESObjectREFR *self);
extern const char *TESFullName_GetFullName_TESForm(const TESForm *apObj);
extern unsigned Workshop_GetPopulation(const TESObjectREFR &arWorkshop);
extern unsigned Workshop_GetFood(const TESObjectREFR &arWorkshop);
extern unsigned Workshop_GetWater(const TESObjectREFR &arWorkshop);
extern unsigned Workshop_GetGeneratedPower(const TESObjectREFR &arWorkshop);
extern unsigned Workshop_GetSafety(const TESObjectREFR &arWorkshop);
extern unsigned Workshop_GetBeds(const TESObjectREFR &arWorkshop);
extern unsigned Workshop_GetHappiness(const TESObjectREFR &arWorkshop);
extern ObjectRefHandle Workshop_GetMapMarkerFromWorkshop(const TESObjectREFR &arRefr);

extern const float real_38d1b717;
extern ActorValueInfo *WorkshopPopulation_DO_pForm;
extern ActorValueInfo *WorkshopHappiness_DO_pForm;
extern BGSKeyword *MapMarkerRaider_DO_pForm;
extern BSFixedString PipboyWorkshopData_OwnedKeySC, PipboyWorkshopData_TextKeySC, PipboyWorkshopData_WorkshopDataListKeySC, PipboyWorkshopData_RaiderKeySC, PipboyWorkshopData_RatingKeySC,
    PipboyWorkshopData_MapMarkerIDKeySC;

class PipboyWorkshopData : public PipboyDataGroup,
                           public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                           public BSTEventSink<Workshop::WorkshopModeEvent> {
public:
  virtual void Populate(bool);
  PipboyArray &rWorkshopArray;
  ObjectMap WorkshopMap;
  FunctionMap RatingUpdateFunctions;
  FunctionMap GetValueFunctions;
};
extern void PipboyWorkshopData_SetRatingAndGetFunctions(PipboyWorkshopData *self, const ActorValueInfo &arInfo,
                          const RatingFunction &arRating, const GetValueFunction &arGet);
extern void PipboyWorkshopData_PopulateEntry_BSFixedStringCS(const TESObjectREFR &arWorkshop, const BSFixedStringCS &arTextKey,
                          unsigned aValue, int aRating, PipboyArray &arWorkshopDataSection);
extern void PipboyWorkshopData_UpdateWorkshopRatings(PipboyWorkshopData *self, PipboyObject &arWorkshopEntry,
                          TESObjectREFR &arWorkshop);

// src: PC_PDB_2019 0x140c47e50
void PipboyWorkshopData::Populate(bool) {
  Workshop_RegisterForWorkshopModeEvent(this);
  PipboyWorkshopData_SetRatingAndGetFunctions(this, *BSTSingletonImplicit_ActorValue_QInstance().pPOWER_GENERATED, Workshop::GetPowerRating, Workshop_GetGeneratedPower);
  PipboyWorkshopData_SetRatingAndGetFunctions(this, *BSTSingletonImplicit_ActorValue_QInstance().pRESOURCE_FOOD, Workshop::GetFoodRating, Workshop_GetFood);
  PipboyWorkshopData_SetRatingAndGetFunctions(this, *BSTSingletonImplicit_ActorValue_QInstance().pRESOURCE_WATER, Workshop::GetWaterRating, Workshop_GetWater);
  PipboyWorkshopData_SetRatingAndGetFunctions(this, *BSTSingletonImplicit_ActorValue_QInstance().pRESOURCE_SAFETY, Workshop::GetSafetyRating, Workshop_GetSafety);
  PipboyWorkshopData_SetRatingAndGetFunctions(this, *BSTSingletonImplicit_ActorValue_QInstance().pRESOURCE_BED, Workshop::GetBedsRating, Workshop_GetBeds);
  if (WorkshopPopulation_DO_pForm) {
    BSFixedStringCS actorName(ActorValueInfo_GetActorValueName(WorkshopPopulation_DO_pForm));
    GetValueFunctions.kernel.SetAt(actorName, Workshop_GetPopulation);
  }
  if (WorkshopHappiness_DO_pForm)
    PipboyWorkshopData_SetRatingAndGetFunctions(this, *WorkshopHappiness_DO_pForm, Workshop::GetHappinessRating, Workshop_GetHappiness);

  const HandleArray &workshops = Workshop_QAllWorkshopsArray();
  for (HandleArray::const_iterator it = workshops.begin(), last = workshops.end(); it != last;
       ++it) {
    WorkshopRef spworkshop(*it);
    if (spworkshop) {
      TESObjectREFR &workshop = *spworkshop;
      BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink(&workshop, this);
      PipboyObject &entry = rWorkshopArray.AddElement<PipboyObject>(0x98);
      PipboyObject *workshopEntry = &entry;
      BGSLocation *location = TESObjectREFR_GetCurrentLocation(&workshop);
      const ActorValueInfo &owned = *BSTSingletonImplicit_ActorValue_QInstance().pWORKSHOP_PLAYER_OWNED;
      entry.CreateMember<bool>(PipboyWorkshopData_OwnedKeySC, fabsf(workshop.GetActorValue(owned)) > real_38d1b717);
      PipboyObject_CreateMember_BSFixedStringCS(&entry, PipboyWorkshopData_TextKeySC,
                    BSFixedStringCS(TESFullName_GetFullName_TESForm(location)));
      PipboyArray *ratings = entry.CreateMemberObject<PipboyArray>(PipboyWorkshopData_WorkshopDataListKeySC, 0x80);
      if (WorkshopPopulation_DO_pForm) {
        BSFixedStringCS actorName(ActorValueInfo_GetActorValueName(WorkshopPopulation_DO_pForm));
        PipboyWorkshopData_PopulateEntry_BSFixedStringCS(workshop, actorName, Workshop_GetPopulation(workshop), 0, *ratings);
      }
      {
        BSFixedStringCS actorName(ActorValueInfo_GetActorValueName(BSTSingletonImplicit_ActorValue_QInstance().pRESOURCE_FOOD));
        PipboyWorkshopData_PopulateEntry_BSFixedStringCS(workshop, actorName, Workshop_GetFood(workshop), 0, *ratings);
      }
      {
        BSFixedStringCS actorName(ActorValueInfo_GetActorValueName(BSTSingletonImplicit_ActorValue_QInstance().pRESOURCE_WATER));
        PipboyWorkshopData_PopulateEntry_BSFixedStringCS(workshop, actorName, Workshop_GetWater(workshop), 0, *ratings);
      }
      {
        BSFixedStringCS actorName(ActorValueInfo_GetActorValueName(BSTSingletonImplicit_ActorValue_QInstance().pPOWER_GENERATED));
        PipboyWorkshopData_PopulateEntry_BSFixedStringCS(workshop, actorName, Workshop_GetGeneratedPower(workshop), 0, *ratings);
      }
      {
        BSFixedStringCS actorName(ActorValueInfo_GetActorValueName(BSTSingletonImplicit_ActorValue_QInstance().pRESOURCE_SAFETY));
        PipboyWorkshopData_PopulateEntry_BSFixedStringCS(workshop, actorName, Workshop_GetSafety(workshop), 0, *ratings);
      }
      {
        BSFixedStringCS actorName(ActorValueInfo_GetActorValueName(BSTSingletonImplicit_ActorValue_QInstance().pRESOURCE_BED));
        PipboyWorkshopData_PopulateEntry_BSFixedStringCS(workshop, actorName, Workshop_GetBeds(workshop), 0, *ratings);
      }
      if (WorkshopHappiness_DO_pForm) {
        BSFixedStringCS actorName(ActorValueInfo_GetActorValueName(WorkshopHappiness_DO_pForm));
        PipboyWorkshopData_PopulateEntry_BSFixedStringCS(workshop, actorName, Workshop_GetHappiness(workshop), 0, *ratings);
      }
      entry.CreateMember<bool>(PipboyWorkshopData_RaiderKeySC, reinterpret_cast<const KeywordQuery &>(
                                                  static_cast<const IKeywordFormBase &>(workshop))
                                                      .HasKeyword(MapMarkerRaider_DO_pForm, 0) != 0);
      entry.CreateMember<int>(PipboyWorkshopData_RatingKeySC, 0);
      PipboyWorkshopData_UpdateWorkshopRatings(this, entry, workshop);
      WorkshopRef spworkshopMapMarker(Workshop_GetMapMarkerFromWorkshop(workshop));
      entry.CreateMember<unsigned>(PipboyWorkshopData_MapMarkerIDKeySC,
                                   spworkshopMapMarker ? spworkshopMapMarker->iFormID : 0);
      WorkshopMap.kernel.SetAt(workshop.GetFormID(), workshopEntry);
    }
  }
}
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
