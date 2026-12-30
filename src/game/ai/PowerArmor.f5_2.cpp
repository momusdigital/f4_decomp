// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "types/TESObjectCELL.h"

// @f4 0x1409cbfb0  game/ai/PowerArmor.cpp:1720
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PowerArmor_HandleAddInventoryItem {
#define BSTARRAY_SPECIAL_MEMBERS

class TESBoundObject;
class ActorValueInfo;
struct ActorValue {
  char values[0x190];
  ActorValueInfo *pPOWER_ARMOR_BATTERY;
};
struct ActorValueOwner {
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
  virtual void ModBaseActorValue(const ActorValueInfo &, float);
  virtual void ModActorValue(int, const ActorValueInfo &, float);
  virtual float GetModifier(int, const ActorValueInfo &) const;
  virtual void RestoreActorValue(const ActorValueInfo &, float);
  virtual void SetActorValue(const ActorValueInfo &, float);
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  NiPointer &operator=(T *apObject) throw() {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits) { this->iBits = bits; }
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &src) { this->iBits = src.iBits; }
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;

struct ExtraDataList {
  long refCount;
};
struct BSTSmartPointerIntrusiveRefCount {};
extern void ExtraDataList_dtor(ExtraDataList *) throw();
template <class T, class Policy> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&const_cast<ExtraDataList *>(ptr)->refCount);
  }
  __forceinline ~BSTSmartPointer() {
    ExtraDataList *extra = const_cast<ExtraDataList *>(ptr);
    if (extra && !_InterlockedDecrement(&extra->refCount)) {
      ExtraDataList_dtor(extra);
      MemoryManager::Instance().Deallocate(extra, false);
    }
  }
};
struct RemoveItemData;
struct Actor {
  struct Interface {
    void *formAndReferenceMethods[109];
    void (*RemoveItem)(Actor *, ObjectHandle *, RemoveItemData &);
  } *methods;
  char baseComponents[0x50];
  ActorValueOwner valueOwner;
  char referenceState[0x100 - 0x60];
  ExtraDataList *extra;
};
struct BSTSmallArrayHeapAllocatorCore {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    unsigned *heap;
    unsigned buffer[4];
  };
  BSTSmallArrayHeapAllocatorCore() {
    capacity = 0;
    local = 1;
  }
  unsigned *data() { return local ? buffer : heap; }
};
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
struct StackIndices : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  __forceinline ~StackIndices() {
    if (data()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
  }
  __forceinline void Add(unsigned value) {
    struct Functor {
      const void **vtable;
      BSTSmallArrayHeapAllocatorCore *allocator;
    };
    Functor functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable, this};
    unsigned index =
        AddUninitialized(reinterpret_cast<const IAllocatorFunctor &>(functor), capacity, sizeof(unsigned));
    if (index != ~0u)
      new (data() + index) unsigned(value);
  }
};
struct RemoveItemData {
  StackIndices stacks;
  TESBoundObject *object;
  int count, reason;
  TESObjectREFR *otherContainer;
  void *dropLocation;
  void *rotation;
  RemoveItemData(TESBoundObject *obj)
      : object(obj), count(1), reason(0), otherContainer(0), dropLocation(0), rotation(0) {}
};
extern float PowerArmor_fNewBatteryCapacity_uValue_str;
extern Actor *TESObjectREFR_pPlayerRefr;
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance() throw();
extern bool PowerArmor_IsPowerArmorBattery(const TESBoundObject *) throw();
extern bool ExtraDataList_GetPowerArmorHandle(const ExtraDataList *, ObjectHandle &) throw();

extern bool PowerArmor_ReferenceHasBattery(TESObjectREFR &) throw();
extern float ExtraDataList_GetHealthPerc(const ExtraDataList *) throw();
extern void Actor_DeleteModifiers(Actor *, const ActorValueInfo &) throw();
extern void PowerArmor_AddRemoveBatteryMod(Actor &, bool) throw();
namespace PowerArmor {
// src: PC_PDB_2019 0x1409cbfb0
void HandleAddInventoryItem(Actor &arWearer, TESBoundObject *apObj,
                            BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra) {
  if (&arWearer == TESObjectREFR_pPlayerRefr && apObj) {
    const ActorValueInfo &battery = *BSTSingletonImplicit_ActorValue_QInstance().pPOWER_ARMOR_BATTERY;
    if (arWearer.valueOwner.GetActorValue(battery) <= 0.0f && PowerArmor_IsPowerArmorBattery(apObj)) {
      ObjectHandle harmorFurn(0);
      ExtraDataList_GetPowerArmorHandle(arWearer.extra, harmorFurn);
      NiPointer<TESObjectREFR> sparmorFurn;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(harmorFurn, sparmorFurn);
      TESObjectREFR *furniture = sparmorFurn.m_pObject;
      if (furniture) {
        RemoveItemData data(apObj);
        data.stacks.Add(0);
        data.otherContainer = (!PowerArmor_ReferenceHasBattery(*furniture)) ? furniture : 0;
        ObjectHandle removed;
        arWearer.methods->RemoveItem(&arWearer, &removed, data);
      }
      float health = aspExtra.ptr ? ExtraDataList_GetHealthPerc(aspExtra.ptr) : -1.0f;
      float fullCharge = PowerArmor_fNewBatteryCapacity_uValue_str;
      const ActorValueInfo &newBattery = *BSTSingletonImplicit_ActorValue_QInstance().pPOWER_ARMOR_BATTERY;
      arWearer.valueOwner.SetActorValue(newBattery, fullCharge);
      Actor_DeleteModifiers(&arWearer, *BSTSingletonImplicit_ActorValue_QInstance().pPOWER_ARMOR_BATTERY);
      if (health >= 0.0f) {
        float charge = PowerArmor_fNewBatteryCapacity_uValue_str;
        const ActorValueInfo &battery = *BSTSingletonImplicit_ActorValue_QInstance().pPOWER_ARMOR_BATTERY;
        arWearer.valueOwner.ModActorValue(2, battery, charge * health - charge);
      }
      PowerArmor_AddRemoveBatteryMod(arWearer, true);
    }
  }
}
} // namespace PowerArmor
}   // namespace ns_PowerArmor_HandleAddInventoryItem
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409d2c70  game/ai/PowerArmor.cpp:1224
namespace ns_PowerArmor_lambda_8b84efe2_operator_call {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESBoundObject: TESForm at 0; the base object a reference is made from)
// src: reasoned name (the members up to the flags at 130 that this callback tests)
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t ObjectTemplate_ItemA_pBuffer;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    uint64_t PreviewTransform_pTransform;                         // 58
    uint64_t SoundTagComponent;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    uint64_t unkb8;                         // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint8_t uiObjectFlags;                  // 130  bit 1 tested here
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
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
    // src: modding-community layout (the parent cell, then a rotation, a position and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESBoundObject* pObjectReference;       // e0

    // src: PC_PDB_2019 0x1403f8540
    float GetScale() const;
    // src: PC_PDB_2019 0x14040f5b0
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

extern const float fAutoDoorActivateDistance_uValue_str;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/PowerArmor.cpp: the point searched around and the found flag,
// both captured by reference)
struct lambda_8b84efe274851cdef829927212ac9d4d
{
    const NiPoint3& kPoint;
    bool& bFound;

    BSContainer::ForEachResult operator()(const uint32_t& __formal, BSPointerHandle<TESObjectREFR>& ahRef) const;
};


// src: PC_PDB_2019 0x1409d2c70
// Sets the found flag once a reference whose base object has flag bit 1 lies within its scaled radius of the
// point; the search stops as soon as the flag is set.
BSContainer::ForEachResult lambda_8b84efe274851cdef829927212ac9d4d::operator()(const uint32_t&,
    BSPointerHandle<TESObjectREFR>& ahRef) const
{
    // Look the reference up by its handle and read its base object.
    // Q14: the lookup fills a plain pointer and a second holder takes over the release; the base object is read
    // from the plain pointer before that holder is declared. With the holder declared first (or one holder handed
    // straight to the lookup) the missing reference skips straight to the end, and the code differs from the game's.
    NiPointer<TESObjectREFR> pref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, pref);
    TESBoundObject* pBase = pref ? pref->pObjectReference : 0;
    BSScopedHandleRef<TESObjectREFR> spref(pref);
    if (pBase && (pBase->uiObjectFlags & 2)) {
        // The radius grows with the reference's scale; compare squared distances.
        float fFactor = fAutoDoorActivateDistance_uValue_str;
        float fRadiusSq = spref->GetScale() * fFactor * fFactor;
        float fDistanceSq = spref->GetDistanceSqFromPoint(kPoint);
        if (fDistanceSq < spref->GetScale() * fRadiusSq)
            bFound = true;
    }
    // Go on searching until one is found.
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_PowerArmor_lambda_8b84efe2_operator_call
