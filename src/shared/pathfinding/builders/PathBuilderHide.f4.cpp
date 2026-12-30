// Functions of shared/pathfinding/builders/PathBuilderHide in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/Handler.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x1407a4810  shared/pathfinding/builders/PathBuilderHide.cpp:46
namespace ns_PathBuilderHide_BuildHidePath {
class BSPathing;

struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &o) {
    x += o.x;
    y += o.y;
    z += o.z;
    return *this;
  }
  NiPoint3 &operator*=(float s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
};

class BSNavmesh {
public:
  virtual ~BSNavmesh();
  volatile long refCount;
  NiPoint3 *vertices;
  char pad[0x10];
  struct Triangle {
    uint16_t vertex[3];
    char rest[18];
  } *triangles;
};

struct BSFastNavmeshTriLocation {
  BSNavmesh *navmesh;
  uint16_t triangle;
  char alignment[6];
  NiPoint3 Location;
  BSFastNavmeshTriLocation() {}
  BSFastNavmeshTriLocation(BSNavmesh *m, uint16_t t)
      : navmesh(m), triangle(t) {}
  const BSNavmesh::Triangle &GetTriangle() const {
    return navmesh->triangles[triangle];
  }
};

struct LinkEntry {
  char data[0x18];
};

template <class T> struct SmartPtr {
  T *ptr;
  SmartPtr() : ptr(0) {}
  ~SmartPtr() {
    T *p = ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
  ScrapHeap* allocator;
  void *data;
  uint32_t capacity;
};

extern void BSTArrayBase_ctor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *,
                          const BSTArrayBase::IAllocatorFunctor &, unsigned,
                          unsigned);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);

template <class T> struct BSScrapArray {
  BSScrapArrayAllocator allocator;
  BSTArrayBase base;
  BSScrapArray(unsigned reserve = 0) {
    allocator.allocator = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    if (reserve) {
      base.size = 0;
      BSTArrayBase_InitialReserve(&base,
                    BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&allocator),
                    reserve, sizeof(T));
    }
  }
  ~BSScrapArray() {
    if (allocator.data) {
      BSScrapArrayAllocator_Deallocate(&allocator);
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
  }
  T &Last() { return static_cast<T *>(allocator.data)[base.size - 1]; }
};

struct BSPathingLocation {
  NiPoint3 point;
};
struct FindTriangleForLocationFilter {
  void *vtable;
  float distance, height;
  unsigned char flags;
};
class PathingRequestHide {
public:
  char requestHeader[0x10];
  BSPathingLocation start;
  char pathSettings[0xdc - 0x1c];
  unsigned char traversal;
};
class BSPathingSolution {
public:
  char header[8];
  struct VirtualNodes {
    unsigned BSTArray_Add_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo(NiPoint3, const BSNavmeshInfo *) throw();
  } virtualNodes;
};
struct BSPathingLockData {
  virtual ~BSPathingLockData();
  volatile long refCount;
};

struct BSPathSmootherRayCastParams {
  float weight;
  BSPathingLockData *filter;
  unsigned char mode, policy;
  BSPathSmootherRayCastParams() : filter(0) {}
  ~BSPathSmootherRayCastParams() {
    BSPathingLockData *p = filter;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

extern void PathSmootherRayCastUseTrianglePath_ctor(class PathSmootherRayCastUseTrianglePath *, void *,
                          const BSPathSmootherRayCastParams &);
extern void PathSmootherRayCastUseTrianglePath_dtor(class PathSmootherRayCastUseTrianglePath *);
extern void ExpiredNavmeshesAutoReadLock_ctor(struct ExpiredNavmeshesAutoReadLock *);
extern void ExpiredNavmeshesAutoReadLock_dtor(struct ExpiredNavmeshesAutoReadLock *);

class PathSmootherRayCastUseTrianglePath {
public:
  PathSmootherRayCastUseTrianglePath(
      void *path, const BSPathSmootherRayCastParams &params) {
    PathSmootherRayCastUseTrianglePath_ctor(this, path, params);
  }
  ~PathSmootherRayCastUseTrianglePath() { PathSmootherRayCastUseTrianglePath_dtor(this); }
  char data[0x58];
};

class NavMeshSearchHide {
public:
  char searchState[528];
  NavMeshSearchHide(PathingRequestHide &,
                    const BSScrapArray<const BSNavmeshInfo *> &,
                    const BSScrapArray<LinkEntry> &) throw();
  ~NavMeshSearchHide() throw();
};
extern void NavMeshSearchHide_ctor(NavMeshSearchHide *, PathingRequestHide &,
                          const BSScrapArray<const BSNavmeshInfo *> &,
                          const BSScrapArray<LinkEntry> &) throw();
extern void NavMeshSearchHide_dtor(NavMeshSearchHide *) throw();
struct ExpiredNavmeshesAutoReadLock {
  ExpiredNavmeshesAutoReadLock() { ExpiredNavmeshesAutoReadLock_ctor(this); }
  ~ExpiredNavmeshesAutoReadLock() { ExpiredNavmeshesAutoReadLock_dtor(this); }
  char data;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
};

extern void FindTriangleForLocationTraversableFilter_ctor(FindTriangleForLocationFilter *, unsigned char, float,
                          float);

extern bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation *,
                          FindTriangleForLocationFilter &) throw();
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation *, SmartPtr<BSNavmesh> &,
                          uint16_t &) throw();
extern bool NavMeshSearchHide_BuildNodePath(NavMeshSearchHide *, const BSFastNavmeshTriLocation &,
                          BSScrapArray<BSFastNavmeshTriLocation> &,
                          BSScrapArray<LinkEntry> &) throw();
extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const BSNavmesh *) throw();
extern void BSPathingSolution_SetLoadedVirtualNodeIndices(BSPathingSolution *, int, int) throw();
extern void BSPathingRequest_GetSmoothingParameters(PathingRequestHide *,
                          BSPathSmootherRayCastParams &) throw();
extern bool BSPathing_PiecewiseSmoothPath_IPathSmootherRayCast_BSPathfind(BSPathing *, PathingRequestHide &,
                          BSPathingSolution &,
                          PathSmootherRayCastUseTrianglePath &,
                          const NiPoint3 &, const NiPoint3 &,
                          const BSScrapArray<BSFastNavmeshTriLocation> &,
                          const BSScrapArray<LinkEntry> &) throw();
class BSPathing {
public:
  virtual ~BSPathing();
  virtual void Initialize();
  virtual void Shutdown();
  virtual void GetLoadedMeshes(BSScrapArray<const BSNavmeshInfo *> &);
};
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
inline NavMeshSearchHide::NavMeshSearchHide(
    PathingRequestHide &r, const BSScrapArray<const BSNavmeshInfo *> &m,
    const BSScrapArray<LinkEntry> &bad) throw() {
  NavMeshSearchHide_ctor(this, r, m, bad);
}
inline NavMeshSearchHide::~NavMeshSearchHide() throw() { NavMeshSearchHide_dtor(this); }
namespace PathBuilderHide {
// src: PC_PDB_2019 0x1407a4810
bool BuildHidePath(const BSTSmartPointer<PathingRequestHide> &aspRequest,
                   const BSTSmartPointer<BSPathingSolution> &aspSolution) {
  bool result = false;
  FindTriangleForLocationFilter filter;
  FindTriangleForLocationTraversableFilter_ctor(&filter, aspRequest->traversal, 0.0f, 64.0f);
  if (BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&aspRequest->start, filter)) {
    uint16_t stri = 0xffff;
    SmartPtr<BSNavmesh> spNavMesh;
    if (BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&aspRequest->start, spNavMesh, stri)) {
      BSFastNavmeshTriLocation startNode(spNavMesh.ptr, stri);
      NiPoint3 startLocation = aspRequest->start.point;
      ExpiredNavmeshesAutoReadLock lockNavmeshes;
      BSScrapArray<const BSNavmeshInfo *> loadedMeshes;
      BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->GetLoadedMeshes(loadedMeshes);
      BSScrapArray<LinkEntry> ignoreBadNodes;
      NavMeshSearchHide hideSearch(*aspRequest.ptr, loadedMeshes,
                                   ignoreBadNodes);
      BSScrapArray<BSFastNavmeshTriLocation> nodes(32);
      BSScrapArray<LinkEntry> links(32);
      if (NavMeshSearchHide_BuildNodePath(&hideSearch, startNode, nodes, links)) {
        const BSFastNavmeshTriLocation &last = nodes.Last();
        BSFastNavmeshTriLocation endNode(last.navmesh, last.triangle);
        BSNavmesh *mesh = endNode.navmesh;
        const BSNavmesh::Triangle &tri = endNode.GetTriangle();
        NiPoint3 endLocation = mesh->vertices[tri.vertex[0]];
        endLocation += mesh->vertices[tri.vertex[1]];
        endLocation += mesh->vertices[tri.vertex[2]];
        endLocation *= 0.333333f;
        BSPathingSolution *solution = aspSolution.ptr;
        const BSNavmeshInfo *startInfo = BSNavmesh_QNavmeshInfo(startNode.navmesh);
        solution->virtualNodes.BSTArray_Add_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo(startLocation, startInfo);
        solution = aspSolution.ptr;
        const BSNavmeshInfo *endInfo = BSNavmesh_QNavmeshInfo(mesh);
        solution->virtualNodes.BSTArray_Add_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo(endLocation, endInfo);
        BSPathingSolution_SetLoadedVirtualNodeIndices(aspSolution.ptr, 0, 1);
        BSPathSmootherRayCastParams smoothingParams;
        BSPathingRequest_GetSmoothingParameters(aspRequest.ptr, smoothingParams);
        PathSmootherRayCastUseTrianglePath useTrianglePathFunctor(
            &nodes, smoothingParams);
        result = BSPathing_PiecewiseSmoothPath_IPathSmootherRayCast_BSPathfind(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, *aspRequest.ptr, *aspSolution.ptr,
                               useTrianglePathFunctor, startLocation,
                               endLocation, nodes, links);
      }
    }
  }
  return result;
}
} // namespace PathBuilderHide
}   // namespace ns_PathBuilderHide_BuildHidePath

// @f4 0x1407a4e60  bspathfinding/BSPathfind.h:563
struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};


uint32_t PathingRequestHide_GetClassType();
bool PathBuilderHide_BuildHidePath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestHide(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestHide_GetClassType()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = PathBuilderHide_BuildHidePath(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}
