#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/HandleManager.h"

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
#include "hkPlanarPrelude.h"
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};


struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags;
  char bodyState[0x90 - 0x44];
  bool isValid() const { return (m_flags & 3) != 0; }
};

class hknpBSWorld {
public:
  char bodyManagerState[0x20];
  hkArray<hknpBody> m_bodies;
  char simulationState[0x690 - 0x30];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  struct ReadAccess {
    hknpThreadSafetyCheck *check;
    __forceinline ReadAccess(hknpThreadSafetyCheck *c) throw() : check(c) {
      check->acquireReadAccess();
    }
    void Release() throw() { check->releaseReadAccess(); }
  };
  unsigned isBodyValid(hknpBodyId aId) const throw() {
    ReadAccess access(&m_threadSafetyCheck);
    unsigned valid = aId.isValid() &&
                     aId.value() < (unsigned)m_bodies.getCapacity() &&
                     m_bodies[(int)aId.value()].isValid();
    access.Release();
    return valid;
  }
};

class TESWaterForm;
class TESObjectCELL;
struct LOADED_REF_DATA {
  char bounds[0x10];
  TESWaterForm *pCurrentWaterType;
  float fRelevantWaterHeight;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0x88];
  TESObjectCELL *pParentCell;
  char transformData[0x30];
  LOADED_REF_DATA *pLoadedData;
  float GetRelevantWaterHeight() const;
  bool QUnderwater();
  void SetUnderwater(bool);
  bool ProcessInWater(hknpBodyId id, float height, float delta) {
    struct Methods {
      void *referenceMethods[193];
      bool (*processInWater)(TESObjectREFR *, hknpBodyId, float, float);
    };
    return (*reinterpret_cast<Methods **>(this))
        ->processInWater(this, id, height, delta);
  }
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRef();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRef();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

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
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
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
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

namespace BSCurrent {
class ActionArray;
}
class bhkWorld {
public:
  char state[0x60];
  hknpBSWorld *world;
};
class TESObjectCELL {
public:
  bhkWorld *GetHavokWorld();
};
class hknpCharacterContext {};
extern int hknpCharacterContext_getState(const hknpCharacterContext *);
extern float fBS2HkScaleSC_BGSWaterCollisionManager;
class bhkCharacterController {
public:
  char controlData[0x2a0];
  hknpCharacterContext Context;
  char motionState[0x7f];
  float fWaterHeight;
  void SetWaterHeight(float height) { fWaterHeight = fBS2HkScaleSC_BGSWaterCollisionManager * height; }
};
class Actor : public TESObjectREFR {
public:
  bhkCharacterController *GetCharController() const;
};
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T, template <class> class Policy> class BSTSet {
public:
  void *policy;
  char kernel[40];
};
extern bool BSTScatterTableBase_SetAtImpl_hknpBodyId_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void *, const hknpBodyId &, const hknpBodyId &);
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T *heap;
    unsigned char local[sizeof(T) * N];
  };
  unsigned size;
  const T &operator[](unsigned i) const {
    return (capacity & 0x80000000 ? reinterpret_cast<const T *>(local)
                                  : heap)[i];
  }
};
extern float fHk2BSScaleSC_BGSWaterCollisionManager;
namespace BGSWaterCollisionManager {
void ApplyCurrent(float, TESObjectREFR *, hknpBodyId,
                  const BSCurrent::ActionArray &);
class RefInWater {
public:
  BSTSmallArray<hknpBodyId, 1> BodyIdA;
  ObjectRefHandle hRef;
  hknpBodyId CameraBodyId;
  bool Update(float, float, TESWaterForm *, const BSCurrent::ActionArray *,
              bool,
              BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> &) const;
};
// src: PC_PDB_2019 0x1407dae30
bool RefInWater::Update(float afDeltaTime, float afWaterHeight,
                        TESWaterForm *apWaterType,
                        const BSCurrent::ActionArray *apCurrents,
                        bool abSwimmable,
                        BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy>
                            &arBodyToRemoveSet) const {
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(hRef, spref);
  bool underwater = false;
  if (TESObjectREFR *ref = spref) {
    if (abSwimmable) {
      float height = afWaterHeight * fHk2BSScaleSC_BGSWaterCollisionManager;
      if (ref->pLoadedData && height > ref->pLoadedData->fRelevantWaterHeight)
        ref->pLoadedData->fRelevantWaterHeight = height;
      if (ref->pLoadedData)
        ref->pLoadedData->pCurrentWaterType = apWaterType;
      if (Actor *actor = ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0) {
        bhkCharacterController *controller = actor->GetCharController();
        if (controller && hknpCharacterContext_getState(&controller->Context) == 5)
          controller->SetWaterHeight(ref->GetRelevantWaterHeight());
      }
    }
    bhkWorld *physics =
        ref->pParentCell ? ref->pParentCell->GetHavokWorld() : 0;
    hknpBSWorld *world = physics ? physics->world : 0;
    for (unsigned i = 0; i < BodyIdA.size; ++i) {
      if (world && !world->isBodyValid(BodyIdA[i])) {
        const hknpBodyId &id = BodyIdA[i];
        BSTScatterTableBase_SetAtImpl_hknpBodyId_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(arBodyToRemoveSet.kernel, id, id);
      } else if (ref->ProcessInWater(BodyIdA[i], afWaterHeight, afDeltaTime)) {
        underwater = true;
        if (apCurrents)
          ApplyCurrent(afDeltaTime, ref, BodyIdA[i], *apCurrents);
      }
    }
    if (ref->QUnderwater() != underwater)
      ref->SetUnderwater(underwater);
  }
  return underwater;
}
} // namespace BGSWaterCollisionManager
