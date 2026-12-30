#include "BSTArray.h"
#include <intrin.h>

class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
  void Deallocate(void *, bool);
  void UpdateInitState(unsigned *);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer;
}
inline void *operator new[](size_t size) {
  return GetMemoryManager().Allocate(size, 0, false);
}
inline void operator delete[](void *p) {
  GetMemoryManager().Deallocate(p, false);
}

struct BSIntrusiveRefCounted {
  volatile long refCount;
  long DecRef() { return _InterlockedDecrement(&refCount); }
  void IncRef() { _InterlockedIncrement(&refCount); }
};
struct BSPathingDoor : BSIntrusiveRefCounted {
  virtual ~BSPathingDoor();
};
struct BSPathingCell : BSIntrusiveRefCounted {
  virtual ~BSPathingCell();
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  static void Release(T *p) {
    if (p && !p->DecRef())
      delete p;
  }
  ~BSTSmartPointer() { Release(ptr); }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.ptr != ptr) {
      T *old = ptr;
      T *value = rhs.ptr;
      if (value)
        value->IncRef();
      ptr = value;
      Release(old);
    }
    return *this;
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &pt) {
    x = pt.x;
    y = pt.y;
    z = pt.z;
    return *this;
  }
};
class BSCompressedNavmeshBounds {
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  void *pTriangles;
  void *pVertices;
  unsigned char uiNumTriangles, uiNumVertices;

public:
  BSCompressedNavmeshBounds *BSCompressedNavmeshBounds_ctor();
  void BSCompressedNavmeshBounds_dtor();
  void CopyTo(BSCompressedNavmeshBounds *) const;
  ~BSCompressedNavmeshBounds() { BSCompressedNavmeshBounds_dtor(); }
  static void *operator new(size_t n) {
    return GetMemoryManager().Allocate(n, 0, false);
  }
  static void operator delete(void *p) {
    GetMemoryManager().Deallocate(p, false);
  }
};
class BSNavmesh;
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
struct BSNavmeshInfo {
  unsigned NavMeshID;
  NiPoint3 ApproxLocation;
  BSTSmartPointer<BSPathingDoor> *pConnectedDoorsA;
  unsigned *pAdjacentMeshesA;
  BSTArray<unsigned> AdjacentDynamicMeshesA;
  unsigned short usConnectedDoorCount, usAdjacentMeshCount;
  float fPreferredPercent;
  BSNavmesh *pNavMesh;
  BSCompressedNavmeshBounds *pBounds;
  BSTSmartPointer<BSPathingCell> spCell;
  unsigned short usPreferredStartIndex;
  unsigned char uiFlags;
};
class NavMeshInfo : public BSNavmeshInfo {
public:
  void CopyTo(NavMeshInfo *apDestInfo) const;
};
// src: PC_PDB_2019 0x14074c1f0
void NavMeshInfo::CopyTo(NavMeshInfo *apDestInfo) const {
  apDestInfo->NavMeshID = NavMeshID;
  apDestInfo->spCell = spCell;
  apDestInfo->uiFlags = uiFlags;
  apDestInfo->ApproxLocation = ApproxLocation;
  apDestInfo->pNavMesh = pNavMesh;
  delete[] apDestInfo->pAdjacentMeshesA;
  apDestInfo->pAdjacentMeshesA = 0;
  delete[] apDestInfo->pConnectedDoorsA;
  apDestInfo->pConnectedDoorsA = 0;
  apDestInfo->usAdjacentMeshCount = usAdjacentMeshCount;
  apDestInfo->usConnectedDoorCount = usConnectedDoorCount;
  if (apDestInfo->usAdjacentMeshCount) {
    apDestInfo->pAdjacentMeshesA =
        new unsigned[apDestInfo->usAdjacentMeshCount];
    size_t bytes = apDestInfo->usAdjacentMeshCount * sizeof(unsigned);
    memcpy_s(apDestInfo->pAdjacentMeshesA, bytes, pAdjacentMeshesA, bytes);
  }
  if (apDestInfo->usConnectedDoorCount) {
    apDestInfo->pConnectedDoorsA =
        new BSTSmartPointer<BSPathingDoor>[apDestInfo->usConnectedDoorCount];
    for (unsigned short i = 0; i < apDestInfo->usConnectedDoorCount; ++i)
      apDestInfo->pConnectedDoorsA[i] = pConnectedDoorsA[i];
  }
  apDestInfo->usPreferredStartIndex = usPreferredStartIndex;
  if (pBounds) {
    if (!apDestInfo->pBounds) {
      BSCompressedNavmeshBounds *bounds = new BSCompressedNavmeshBounds;
      apDestInfo->pBounds = bounds ? bounds->BSCompressedNavmeshBounds_ctor() : 0;
    }
    pBounds->CopyTo(apDestInfo->pBounds);
  } else {
    delete apDestInfo->pBounds;
    apDestInfo->pBounds = 0;
  }
}
