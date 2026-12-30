// Functions of game/interface/menus/VATSMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>
#include "Actor.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "shared/BSTArrayIteratorBase.h"

// @f4 0x140bda3c0  game/interface/menus/VATSMenu.cpp:2129
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS


class VatsEffectTarget;
extern void VatsEffectTarget_dtor(VatsEffectTarget *);

class VatsEffectTarget {
  long refCount;
public:
  long DecRef() { return _InterlockedDecrement(&refCount); }
  ~VatsEffectTarget() { VatsEffectTarget_dtor(this); }
  static void operator delete(void *object) {
    MemoryManager::Instance().Deallocate(object, false);
  }
};

template <class T, template<class> class Policy> class BSTSmartPointer {
  T *ptr;
public:
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && old->DecRef() == 0)
      delete old;
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  void Release(T *object) { if (object) object->DecRefCount(); }
  NiPointer &operator=(const NiPointer &other) {
    T *old = m_pObject;
    T *next = other.m_pObject;
    if (old != next) {
      if (next) next->IncRefCount();
      m_pObject = next;
      Release(old);
    }
    return *this;
  }
  ~NiPointer() { Release(m_pObject); }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};

// The handle result uses a hidden output pointer and the conditional copies its bits.
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectHandle;
struct RefHandle : ObjectHandle {
  RefHandle() {}
  RefHandle(const ObjectHandle &other) { iBits = other.iBits; }
  RefHandle(const RefHandle &other) { iBits = other.iBits; }
};
extern RefHandle BSUntypedPointerHandle_21_5_hNull;
// The member receives this first and the result slot second.
extern ObjectHandle *TESObjectREFR_GetHandle(TESObjectREFR *self, ObjectHandle *result);

namespace VATSMenuPrivate {
struct TargetHeading {
  unsigned index;
  float heading;
};
struct PotentialVATSTarget {
  unsigned targetHandle;
  size_t targetIndex;
  BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> effectTarget;
  float distance;
  bool selected;
};
} // namespace VATSMenuPrivate

template <class T> inline T *ArrayData(BSTArray<T, BSTArrayHeapAllocator>& array) {
  return static_cast<T *>(array.data);
}

extern BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator> VATSMenuPrivate_PotentialTargets;

class PlayerCharacter : public Actor {
public:
  // The player's heading comes from the primary virtual table at slot 199.
  float GetHeading() {
    typedef float (*HeadingFunction)(PlayerCharacter *);
    return (*reinterpret_cast<HeadingFunction **>(this))[199](this);
  }
};
extern NiPointer<PlayerCharacter> pPlayer_2;

extern bool BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_SetSize(void *self, unsigned aiNewSize);
extern float MovementUtils_ComputeHeadingFromVector(const NiPoint3 &aVector);
extern unsigned ArrayPartitionRecursive_VATSMenuPrivate(void *arArray, void *arFunctor, unsigned aiLowIndex,
                              unsigned aiHighIndex);
extern void ArrayQuickSortRecursive_VATSMenuPrivate(void *arArray, void *arFunctor, unsigned aiLowIndex,
                          unsigned aiHighIndex);
extern int VATSMenu_lambda_60c89b6a_operator_call(void *functor, void *element);
// The partition and sort calls take the address of the same heading comparator.
extern int VATSMenuPrivate_TargetHeadingComparator;
extern const float real_40490fdb;

namespace VATSMenuPrivate {
class VatsMenuObj {
private:
  void CollectTargets();
public:
  char pad0[0x220];
  BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;
  BSTArray<TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;
  char pad1[0x1230 - 0x238 - sizeof(BSTArray<TargetHeading, BSTArrayHeapAllocator>)];
  unsigned uiHeadingTargetIndex;
};
} // namespace VATSMenuPrivate

struct PotentialTargetIterator : BSTArrayIteratorBase {
  VATSMenuPrivate::PotentialVATSTarget *current;
  PotentialTargetIterator(VATSMenuPrivate::PotentialVATSTarget *item) : current(item) {}
  PotentialTargetIterator &operator++() { ++current; return *this; }
};

struct TargetFinder {
  VATSMenuPrivate::VatsMenuObj *pThis;
};
struct IsTargetedLambda {
  RefHandle *handle;
  TargetFinder *finder;
  VATSMenuPrivate::VatsMenuObj *self;
};

// The menu object precedes the output reference in the member call.
// @f4-second-body 0x140bdb7a0
bool VATSMenuPrivate_VatsMenuObj_GetCurrentTarget(VATSMenuPrivate::VatsMenuObj *self, NiPointer<TESObjectREFR> &aspTarget) {
  if (self->uiHeadingTargetIndex < self->TargetsByHeadingA.size) {
    unsigned index = ArrayData(self->TargetsByHeadingA)[self->uiHeadingTargetIndex].index;
    aspTarget = ArrayData(self->TargetsA)[index];
  } else if (aspTarget.m_pObject) {
    TESObjectREFR *old = aspTarget.m_pObject;
    aspTarget.m_pObject = nullptr;
    aspTarget.Release(old);
  }
  return aspTarget != nullptr;
}

// src: PC_PDB_2019 0x140bda3c0
void VATSMenuPrivate::VatsMenuObj::CollectTargets() {
  NiPointer<TESObjectREFR> spcurrentTarget;
  VATSMenuPrivate_VatsMenuObj_GetCurrentTarget(this, spcurrentTarget);
  ObjectHandle handle;
  RefHandle hcurrentTarget =
      spcurrentTarget ? RefHandle(*TESObjectREFR_GetHandle(spcurrentTarget, &handle)) : BSUntypedPointerHandle_21_5_hNull;
  uiHeadingTargetIndex = 0xffffffff;
  auto &targets = TargetsA;
  if (targets.data) {
    unsigned count = targets.size;
    if (count) {
      NiPointer<TESObjectREFR> *p = ArrayData(targets);
      size_t remaining = count;
      do {
        p->~NiPointer();
        ++p;
      } while (--remaining);
    }
    TargetsA.size = 0;
  }
  auto &byHeading = TargetsByHeadingA;
  if (byHeading.data)
    byHeading.size = 0;

  TargetFinder isREFRTargeted;
  isREFRTargeted.pThis = this;
  IsTargetedLambda targetFinder;
  targetFinder.handle = &hcurrentTarget;
  targetFinder.finder = &isREFRTargeted;
  targetFinder.self = this;
  {
    PotentialTargetIterator it =
        !VATSMenuPrivate_PotentialTargets.size ? 0 : ArrayData(VATSMenuPrivate_PotentialTargets);
    VATSMenuPrivate::PotentialVATSTarget *end =
        !VATSMenuPrivate_PotentialTargets.size ? 0 : ArrayData(VATSMenuPrivate_PotentialTargets) + VATSMenuPrivate_PotentialTargets.size;
    while (it.current != end) {
      if (VATSMenu_lambda_60c89b6a_operator_call(&targetFinder, it.current) != 1)
        break;
      ++it;
    }
  }
  if (VATSMenuPrivate_PotentialTargets.data) {
    unsigned count = VATSMenuPrivate_PotentialTargets.size;
    if (count) {
      VATSMenuPrivate::PotentialVATSTarget *item = ArrayData(VATSMenuPrivate_PotentialTargets);
      for (unsigned i = 0; i < count; ++i, ++item)
        item->~PotentialVATSTarget();
    }
    VATSMenuPrivate_PotentialTargets.Deallocate();
    VATSMenuPrivate_PotentialTargets.size = 0;
  }

  BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_SetSize(&byHeading, TargetsA.size);
  float playerHeading = pPlayer_2->GetHeading();
  float playerX = pPlayer_2->data.Location.x;
  float playerY = pPlayer_2->data.Location.y;
  float playerZ = pPlayer_2->data.Location.z;
  for (unsigned i = 0; i < TargetsA.size; ++i) {
    TargetHeading *headings = ArrayData(byHeading);
    __declspec(align(16)) NiPoint3A playerPosition(NiPoint3(playerX, playerY, playerZ));
    __declspec(align(16)) float direction[4];
    _mm_store_ps(direction, _mm_sub_ps(ArrayData(TargetsA)[i]->data.Location, playerPosition));
    NiPoint3 targetDir(direction[0], direction[1], direction[2]);
    headings[i].index = i;
    float h = MovementUtils_ComputeHeadingFromVector(targetDir) - playerHeading;
    if (h > real_40490fdb)
      h = fmodf(h - (-3.14159274f), 6.28318548f) - real_40490fdb;
    else if (!(h >= (-3.14159274f)))
      h = fmodf(h - (-3.14159274f), 6.28318548f) + real_40490fdb;
    headings[i].heading = h;
  }
  unsigned count = byHeading.size;
  if (count > 1) {
    unsigned high = count - 1;
    if (high) {
      unsigned pivot = ArrayPartitionRecursive_VATSMenuPrivate(&byHeading, &VATSMenuPrivate_TargetHeadingComparator, 0, high);
      if (pivot)
        ArrayQuickSortRecursive_VATSMenuPrivate(&byHeading, &VATSMenuPrivate_TargetHeadingComparator, 0, pivot - 1);
      if (pivot < byHeading.size - 1)
        ArrayQuickSortRecursive_VATSMenuPrivate(&byHeading, &VATSMenuPrivate_TargetHeadingComparator, pivot + 1, high);
    }
  }
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
