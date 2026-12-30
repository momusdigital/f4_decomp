// Functions of bspathfinding/BSDynamicNavmesh in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include "shared/NavMeshInfo.h"
#include "shared/TESChildCell.h"
#include "NiPointer.h"
#include "types/BSNavmeshObstacleData.h"
#include "types/BSThread.h"

// @f4 0x1424da2c0  bspathfinding/BSDynamicNavmesh.cpp:1031
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("QNavmeshInfo")
namespace ns_DynamicNavmesh_BuildThread_GetOrCreateNavmeshReplacementRecord {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  long refCount;
  char meshData[0x208 - 12];
  void ClearAllObstacles(bool);
  NavMeshInfo *QNavmeshInfo() const;
  void ClearAllClosedDoors();
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (rhs.ptr)
      _InterlockedIncrement(&rhs.ptr->refCount);
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  void set(T *p) {
    T *old = ptr;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
  virtual void *GetChildCell() const;
  NavMesh();
  void MakeCopy(BSTSmartPointer<NavMesh> &) const;
  void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  BSTArray(const BSTArray &);
  ~BSTArray() {
    T *p = static_cast<T *>(this->data);
    if (p) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i, ++p)
        p->~T();
      this->Deallocate();
      size = 0;
    }
  }
  T &operator[](intptr_t i) { return static_cast<T *>(this->data)[i]; }
  void Add(const T &item) {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<Allocator> alloc(this);
      index = AddUninitialized(static_cast<const IAllocatorFunctor &>(alloc),
                               this->capacity, sizeof(T));
    }
    if (index != ~0u)
      new (&(*this)[index]) T(item);
  }
};
class BSNavmeshObstacleCutter {
public:
  char cuttingState[0x28];
  BSNavmeshObstacleCutter();
  ~BSNavmeshObstacleCutter();
};
class AutoMemoryContext {
public:
  unsigned previous;
  AutoMemoryContext(unsigned n) : previous(etMemContextS) { etMemContextS = n; }
  void Restore() { etMemContextS = previous; }
};
class DynamicNavmesh {
public:
  class BuildThread : public BSThread {
    struct NavmeshReplacementRecord {
      NavMeshInfo *pInfo;
      BSTSmartPointer<NavMesh> spNewNavmesh, spOriginalNavmesh;
      BSTArray<NiPointer<BSNavmeshObstacleData>> spObstaclesA;
    };
    BSTArray<NavmeshReplacementRecord> CurrentNavmeshReplacementsA;
    NavmeshReplacementRecord &GetOrCreateNavmeshReplacementRecord(
        const BSTSmartPointer<NavMesh> &arspNavmesh) throw();
  };
};
// src: PC_PDB_2019 0x1424da2c0
DynamicNavmesh::BuildThread::NavmeshReplacementRecord &
DynamicNavmesh::BuildThread::GetOrCreateNavmeshReplacementRecord(
    const BSTSmartPointer<NavMesh> &arspNavmesh) throw() {
  AutoMemoryContext context(74);
  const unsigned count = CurrentNavmeshReplacementsA.size;
  unsigned cursor = 0;
  unsigned index = ~0u;
  for (intptr_t i = 0; i < (intptr_t)count; ++cursor, ++i) {
    NavmeshReplacementRecord &record = CurrentNavmeshReplacementsA[i];
    if (record.spOriginalNavmesh.ptr == arspNavmesh.ptr ||
        record.spNewNavmesh.ptr == arspNavmesh.ptr ||
        record.pInfo == arspNavmesh.ptr->QNavmeshInfo()) {
      index = cursor;
      break;
    }
  }

  if (index == ~0u) {
    NavmeshReplacementRecord newReplacementRecord;
    BSTSmartPointer<NavMesh> spoldNavmesh(new NavMesh);
    arspNavmesh.ptr->MakeCopy(spoldNavmesh);
    BSNavmeshObstacleCutter cutter;
    spoldNavmesh.ptr->ClearAllObstacles(false);
    spoldNavmesh.ptr->ClearAllClosedDoors();
    newReplacementRecord.spOriginalNavmesh.set(spoldNavmesh.ptr);
    newReplacementRecord.pInfo = arspNavmesh.ptr->QNavmeshInfo();
    CurrentNavmeshReplacementsA.Add(newReplacementRecord);
    index = static_cast<unsigned>(count);
  }

  NavmeshReplacementRecord *records =
      static_cast<NavmeshReplacementRecord *>(CurrentNavmeshReplacementsA.data);
  context.Restore();
  return records[index];
}
}   // namespace ns_DynamicNavmesh_BuildThread_GetOrCreateNavmeshReplacementRecord
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("QNavmeshInfo")
