#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "shared/TESChildCell.h"
#include "shared/TESDataHandler.h"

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

extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[]; // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[]; // BSTArrayBase::IAllocatorFunctor vtable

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
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (rhs.ptr)
      rhs.ptr->IncRef();
  }
  static void Release(T *p) {
    if (p && !p->DecRef())
      delete p;
  }
  ~BSTSmartPointer() { Release(ptr); }
  bool operator==(const BSTSmartPointer &rhs) const { return ptr == rhs.ptr; }
  BSTSmartPointer &operator=(T *value) {
    if (value != ptr) {
      T *old = ptr;
      if (value)
        value->IncRef();
      ptr = value;
      Release(old);
    }
    return *this;
  }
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
  NiPoint3 &operator+=(const NiPoint3 &pt) {
    x += pt.x;
    y += pt.y;
    z += pt.z;
    return *this;
  }
  NiPoint3 &operator/=(float f) {
    float inv = 1.0f / f;
    x *= inv;
    y *= inv;
    z *= inv;
    return *this;
  }
};
extern NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

class BSCompressedNavmeshBounds {
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  void *pTriangles;
  void *pVertices;
  unsigned char uiNumTriangles, uiNumVertices;

public:
  void BSCompressedNavmeshBounds_dtor();
  ~BSCompressedNavmeshBounds() { BSCompressedNavmeshBounds_dtor(); }
  static void operator delete(void *p) {
    GetMemoryManager().Deallocate(p, false);
  }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const { return static_cast<const T *>(data)[i]; }
};

struct ScrapFunctor {
  const void *const *vtable;
  void *allocator;
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:
  void Deallocate();
  ScrapHeap* allocator;
  void *data;
  uint32_t capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *self, void *arFunctor, void *apBuffer, unsigned auiAllocSize, unsigned auiIndex, unsigned auiElemSize);

template <class T>
struct BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  __forceinline BSScrapArray() {
    allocator = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  __forceinline ~BSScrapArray() {
    if (data) {
      DestroyRange(static_cast<T *>(data), size);
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  static __forceinline void DestroyRange(T *p, unsigned n) {
    for (unsigned i = 0; i < n; ++i)
      p[i].~T();
  }
  __forceinline unsigned Find(const T &value) const {
    unsigned index = 0xffffffff;
    for (int i = 0; static_cast<unsigned>(i) < size && index == 0xffffffff; ++i) {
      if (static_cast<const T *>(data)[i] == value)
        index = i;
    }
    return index;
  }
  static void Swap(T &a, T &b) {
    T temp = b;
    b = a;
    a = temp;
  }
  __forceinline void Add(const T &value) {
    ScrapFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff)
      new (&static_cast<T *>(data)[index]) T(value);
  }
  __forceinline void Insert(unsigned index, const T &value) {
    ScrapFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    bool ok = BSTArrayBase_InsertUninitialized(this, &functor, data, capacity, index, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (ok)
      new (&static_cast<T *>(data)[index]) T(value);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class TESObjectCELL;
class TESFileArray;
struct TESForm {
  virtual ~TESForm();
  TESFileArray* pad08;
  unsigned formFlags;
  unsigned formID;
  char pad18[8];
  bool IsDeleted() const { return (formFlags >> 5) & 1; }
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char bFlag0 : 1;
  unsigned char bPreferred : 1;
};
struct BSNavmeshTriangleEdgePortal {
  unsigned OtherMeshID;
  unsigned short Triangle;
  char EdgeIndex;
};
struct BSNavmeshEdgeExtraInfo {
  int Type;
  BSNavmeshTriangleEdgePortal Portal;
};
struct BSNavmeshTriangleDoorPortal {
  BSTSmartPointer<BSPathingDoor> spDoor;
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  BSTArray<NiPoint3> Vertices;
  BSTArray<BSNavmeshTriangle> Triangles;
  BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
  BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;

  const NiPoint3 &GetVertex(unsigned short i) const { return Vertices[i]; }
  const BSNavmeshTriangle &GetTriangle(unsigned short i) const { return Triangles[i]; }
  const BSNavmeshEdgeExtraInfo *GetEdgeExtraInfo(const BSNavmeshTriangle &tri, int edge) const {
    if (tri.TriangleFlags & (1 << edge))
      return &ExtraEdgeInfo[tri.Triangles[edge]];
    return 0;
  }
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};

extern TESObjectCELL *NavMesh_GetParentCell(const NavMesh *self);
class Pathing;
extern bool Pathing_GetPathingCell_TESObjectCELL(Pathing *self, TESObjectCELL *apCell, void *aspRetCell);
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern bool BSNavmeshTriangleEdgePortal_IsValid(const BSNavmeshTriangleEdgePortal *self);
extern const BSNavmeshTriangleDoorPortal *BSNavmesh_GetDoorPortalFromArray_2(const BSNavmesh *self, unsigned short aiDoorPortalIndex);
extern bool TESDataHandler_IsFormIDCreated(TESDataHandler *self, unsigned aiFormID);
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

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
  void SetFlag(unsigned char flag, bool set) {
    if (set)
      uiFlags |= flag;
    else
      uiFlags &= ~flag;
  }
};
class BSNavmeshInfoMap {
public:
  virtual void Unknown00();
  virtual void GetNavMeshInfoFixID();
  virtual BSNavmeshInfo *GetNavMeshInfo(unsigned id);
};
extern BSNavmeshInfoMap *BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

class NavMeshInfo : public BSNavmeshInfo {
public:
  void CreateFromNavMesh(const NavMesh &arNavmesh);
};
// src: PC_PDB_2019 0x14074c540
void NavMeshInfo::CreateFromNavMesh(const NavMesh &arNavmesh) {
  NavMeshID = arNavmesh.formID;
  Pathing *pathing = BSTSingletonSDMBase_pinstanceS_Pathing;
  Pathing_GetPathingCell_TESObjectCELL(pathing, NavMesh_GetParentCell(&arNavmesh), &spCell);
  if (!spCell.ptr)
    return;
  delete[] pAdjacentMeshesA;
  pAdjacentMeshesA = 0;
  delete[] pConnectedDoorsA;
  pConnectedDoorsA = 0;
  usConnectedDoorCount = 0;
  usAdjacentMeshCount = 0;
  usPreferredStartIndex = 0;
  BSScrapArray<unsigned> adjacentMeshes;
  uiFlags = 0;
  if (pBounds) {
    delete pBounds;
    pBounds = 0;
  }
  unsigned triangleCount = arNavmesh.Triangles.size;
  for (unsigned i = 0; i < triangleCount; ++i) {
    const BSNavmeshTriangle &triangle = arNavmesh.GetTriangle(i);
    if (triangle.TriangleFlags & 7) {
      bool preferred = triangle.bPreferred;
      for (int edge = 0; edge < 3; ++edge) {
        const BSNavmeshEdgeExtraInfo *info = arNavmesh.GetEdgeExtraInfo(triangle, edge);
        if (info && info->Type != 1) {
          const BSNavmeshTriangleEdgePortal *portal = &info->Portal;
          if (BSNavmeshTriangleEdgePortal_IsValid(portal) && portal->OtherMeshID != NavMeshID) {
            BSTSmartPointer<NavMesh> spOtherMesh;
            BSNavmeshInfo *otherInfo = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavMeshInfo(portal->OtherMeshID);
            if (otherInfo) {
              spOtherMesh = static_cast<NavMesh *>(otherInfo->pNavMesh);
              if (otherInfo->pNavMesh && !spOtherMesh.ptr->IsDeleted()) {
                unsigned index = adjacentMeshes.Find(portal->OtherMeshID);
                bool notFound = index == 0xffffffff;
                if (preferred && index != 0xffffffff && index < usPreferredStartIndex) {
                  unsigned last = usPreferredStartIndex - 1;
                  if (index < last) {
                    adjacentMeshes.Swap(adjacentMeshes[index], adjacentMeshes[last]);
                  }
                  --usPreferredStartIndex;
                }
                if (notFound) {
                  if (preferred) {
                    adjacentMeshes.Add(portal->OtherMeshID);
                  } else {
                    adjacentMeshes.Insert(0, portal->OtherMeshID);
                    ++usPreferredStartIndex;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  SetFlag(8, triangleCount == 0);
  unsigned doorCount = arNavmesh.DoorPortals.size;
  BSScrapArray<BSTSmartPointer<BSPathingDoor> > newConnectedDoorsA;
  for (unsigned i = 0; i < doorCount; ++i) {
    const BSNavmeshTriangleDoorPortal *doorPortal = BSNavmesh_GetDoorPortalFromArray_2(&arNavmesh, i);
    if (doorPortal && doorPortal->spDoor.ptr) {
      if (newConnectedDoorsA.Find(doorPortal->spDoor) == 0xffffffff)
        newConnectedDoorsA.Add(doorPortal->spDoor);
    }
  }
  usConnectedDoorCount = newConnectedDoorsA.size;
  if (usConnectedDoorCount) {
    pConnectedDoorsA = new BSTSmartPointer<BSPathingDoor>[usConnectedDoorCount];
    for (unsigned i = 0; i < usConnectedDoorCount; ++i)
      pConnectedDoorsA[i] = newConnectedDoorsA[i];
  }
  usAdjacentMeshCount = adjacentMeshes.size;
  if (adjacentMeshes.size) {
    pAdjacentMeshesA = new unsigned[usAdjacentMeshCount];
    memcpy_s(pAdjacentMeshesA, usAdjacentMeshCount * sizeof(unsigned), adjacentMeshes.data, adjacentMeshes.size * sizeof(unsigned));
  }
  ApproxLocation = NiPoint3_ZERO;
  unsigned vertexCount = arNavmesh.Vertices.size;
  if (vertexCount) {
    for (unsigned i = 0; i < vertexCount; ++i)
      ApproxLocation += arNavmesh.GetVertex(i);
    ApproxLocation /= (float)vertexCount;
  }
  unsigned count = arNavmesh.Triangles.size;
  unsigned preferredCount = 0;
  for (unsigned i = 0; i < count; ++i) {
    if (arNavmesh.GetTriangle(i).bPreferred)
      ++preferredCount;
  }
  if (count)
    fPreferredPercent = (float)preferredCount / (float)count;
  SetFlag(0x80, TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, NavMeshID));
}
