// Functions of shared/pathfinding/pathing/Pathfind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <math.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <float.h>
#include <new>
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/BSPathingLockData.h"

// @f4 0x140768f60  shared/pathfinding/pathing/Pathfind.cpp:141
namespace ns_Pathing_FindClosePointViaNavMesh {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() throw() {}
  NiPoint3(float ax, float ay, float az) throw() : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &o) throw() : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) throw() {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &o) const throw() {
    return NiPoint3(x - o.x, y - o.y, z - o.z);
  }
  NiPoint3 operator+(const NiPoint3 &o) const throw() {
    return NiPoint3(x + o.x, y + o.y, z + o.z);
  }
  NiPoint3 operator*(float s) const throw() {
    return NiPoint3(x * s, y * s, z * s);
  }
  NiPoint3 &operator+=(const NiPoint3 &o) throw() {
    x += o.x;
    y += o.y;
    z += o.z;
    return *this;
  }
  NiPoint3 &operator*=(float s) throw() {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  float SqrLength() const throw() { return x * x + y * y + z * z; }
  float Length() const throw() { return sqrtf(x * x + y * y + z * z); }
  __forceinline float Unitize() throw() {
    float length = Length();
    if (length > 1e-6f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
      length = 0.0f;
    }
    return length;
  }
};

extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const class BSNavmesh *) throw();

class BSNavmesh {
public:
  virtual ~BSNavmesh() throw();
  void DeleteThis() throw() { delete this; }
  BSNavmeshInfo *QNavmeshInfo() const throw() { return BSNavmesh_QNavmeshInfo(this); }
  volatile long refCount;
  NiPoint3 *vertices;
  char pad[0x10];
  struct Triangle {
    uint16_t vertex[3];
    char rest[18];
  } *triangles;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() throw() : ptr(0) {}
  BSTSmartPointer(T *p) throw() : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T *p = ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      p->DeleteThis();
  }
  T *operator->() const throw() { return ptr; }
  T &operator*() const throw() { return *ptr; }
  operator T *() const throw() { return ptr; }
};

struct BSFastNavmeshTriHandle {
  BSNavmesh *navmesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &rhs)
      : navmesh(rhs.navmesh), triangle(rhs.triangle) {}
  BSFastNavmeshTriHandle(BSNavmesh *m, unsigned short t)
      : navmesh(m), triangle(t) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 center;
  BSFastNavmeshTriLocation(BSNavmesh *p, unsigned short t, const NiPoint3 &pos)
      : BSFastNavmeshTriHandle(p, t), center(pos) {}
  BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation &o)
      : BSFastNavmeshTriHandle(o), center(o.center) {}
};
static_assert(sizeof(BSFastNavmeshTriLocation) == 32, "node stride");
struct BSFastNavmeshEdgeHandle {
  char edgeData[24];
};
struct FindTriangleForLocationFilter {
  virtual bool Accept() throw();
  ~FindTriangleForLocationFilter() throw() {}
  float distance;
  float height;
};

struct FindTriangleForLocationTraversableFilter;
extern void FindTriangleForLocationTraversableFilter_ctor(FindTriangleForLocationTraversableFilter *,
                          unsigned char, float, float) throw();

struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilter {
  FindTriangleForLocationTraversableFilter(unsigned char traversal, float a,
                                           float b) throw();
  unsigned char flags;
};

class BSPathingLocation {
public:
  NiPoint3 Location;
  BSNavmeshInfo* pNavMesh;
  void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;

  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
extern bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(BSPathingLocation *,
                          FindTriangleForLocationFilter &) throw();
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation *,
                          BSTSmartPointer<BSNavmesh> &,
                          unsigned short &) throw();
class BSPathingRequest {
public:
  virtual ~BSPathingRequest() throw();
  long refCount;
  unsigned alignment;
  BSPathingLocation Start;
  char startSettings[24];
  BSPathingLocation Goal;
  char pathSettings[0xdc - 0x88];
  unsigned char traversal;
  char searchParameters[0x140 - 0xdd];
  void DeleteThis() throw() { delete this; }
};
class PathingRequestClosePoint : public BSPathingRequest {
public:
  char parameters[0x42];
  bool bUseGoal;
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:
  ScrapHeap* heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate();
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned);
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned reserve) {
    BSTArrayBase_ctor(this);
    size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);
    BSTArrayBase_InitialReserve(this, f, reserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &back() { return static_cast<T *>(data)[size - 1]; }
};
class NavMeshSearchClosePoint;
extern void NavMeshSearchClosePoint_ctor(NavMeshSearchClosePoint *);
extern void NavMeshSearchClosePoint_dtor(NavMeshSearchClosePoint *);
class NavMeshSearchClosePoint {
public:
  void *searchState[58];
  NavMeshSearchClosePoint() { NavMeshSearchClosePoint_ctor(this); }
  ~NavMeshSearchClosePoint() { NavMeshSearchClosePoint_dtor(this); }
  bool BuildNodePath(const BSTSmartPointer<PathingRequestClosePoint> &,
                     const BSFastNavmeshTriLocation &,
                     BSScrapArray<BSFastNavmeshTriLocation> &,
                     BSScrapArray<BSFastNavmeshEdgeHandle> &);
};
extern void BSNavmeshMath_RandomPointOnTriangle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          NiPoint3 &);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};
class Pathing {
public:
  bool
  FindClosePointViaNavMesh(const BSTSmartPointer<PathingRequestClosePoint> &,
                           NiPoint3 *);
};
// src: PC_PDB_2019 0x140768f60
bool Pathing::FindClosePointViaNavMesh(
    const BSTSmartPointer<PathingRequestClosePoint> &aspRequest,
    NiPoint3 *apRetPt) {
  MemoryContext ctx(71);
  FindTriangleForLocationTraversableFilter filter(aspRequest->traversal, 0.0f,
                                                  64.0f);
  if (!BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(&aspRequest->Start, filter))
    return false;
  BSTSmartPointer<BSNavmesh> spNavMesh;
  unsigned short stri = 0xffff;
  if (!BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&aspRequest->Start, spNavMesh, stri))
    return false;
  BSFastNavmeshTriLocation startNode(spNavMesh.ptr, stri,
                                     aspRequest->Start.Location);
  NavMeshSearchClosePoint closePointSearch;
  BSScrapArray<BSFastNavmeshTriLocation> nodes(32);
  BSScrapArray<BSFastNavmeshEdgeHandle> links(32);
  if (!closePointSearch.BuildNodePath(aspRequest, startNode, nodes, links))
    return false;
  if (aspRequest->bUseGoal) {
    if ((aspRequest->Goal.uiFlags & 2u) <= 0)
      *apRetPt = aspRequest->Goal.Location;
  } else {
    BSFastNavmeshTriLocation endNode = nodes.back();
    BSNavmesh::Triangle &tri = endNode.navmesh->triangles[endNode.triangle];
    NiPoint3 verts[3] = {endNode.navmesh->vertices[tri.vertex[0]],
                         endNode.navmesh->vertices[tri.vertex[1]],
                         endNode.navmesh->vertices[tri.vertex[2]]};
    BSNavmeshMath_RandomPointOnTriangle(verts[0], verts[1], verts[2], *apRetPt);
  }
  return true;
}
}   // namespace ns_Pathing_FindClosePointViaNavMesh

// @f4 0x14076aea0  shared/pathfinding/pathing/Pathfind.cpp:556
namespace ns_Pathing_BuildLowPath {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    void Delete() throw() { DeleteThis(); }
    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            Delete();
    }
};

class NiAVObject;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};


class TESForm { public: virtual ~TESForm(); char record[0x18]; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    NiPointer(const NiPointer& o) throw() : ptr(o.ptr)
    {
        if (ptr)
            ptr->IncRefCount();
    }
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    void Set(T* value) throw()
    {
        T* old = ptr;
        if (old != value) {
            if (value)
                value->IncRefCount();
            ptr = value;
            if (old)
                old->DecRefCount();
        }
    }
};

// One slot of the handle manager's table.
struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.handle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.ptr != 0;
    }
};

class DoorPointer : public NiPointer<TESObjectREFR> {
public:
    DoorPointer(const RefHandle& door) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(door, *this);
    }
};
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& location) : x(location.x), y(location.y), z(location.z) {}
};
class TESWorldSpace;
class TESObjectCELL;
class BSPathingCell {};
class PathingCell : public BSPathingCell {
public:
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetInteriorCell() const;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> CellPtr;
class BSNavmeshInfo {
public:
    char connectivity[0x50];
    CellPtr spCell;
};
struct FindTriangleForLocationFilter {
    void* table;
    float minDelta, maxDelta;
};
extern char FindTriangleForLocationFilterCheckDeltaZ_vftable[], FindTriangleForLocationFilter_vftable[];
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    CellPtr spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation(const NiPoint3&, const CellPtr&);
    ~BSPathingLocation();
    const BSNavmeshInfo* GetNavmesh() const { return pNavMesh; }
    const CellPtr& GetCell() const;
    bool ResolveNavMeshInfo();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter&);
    const BSNavmeshInfo* GetBestNavMeshInfo() const;
    void SetNavMeshInfo(const BSNavmeshInfo*);
    void SetTriangleIndex(unsigned short);
};
class PathingDoor {
public:
    RefHandle QDoor() const;
};
class DoorTeleportData;
extern DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR*);
extern const NiPoint3& DoorTeleportData_GetTeleportPosition(DoorTeleportData*);
struct ParentSpaceNode {
    bool bIsWorldSpace;
    TESWorldSpace* pWorldSpace;
    TESObjectCELL* pCell;
    ParentSpaceNode(bool worldSpace, TESObjectCELL* cell, TESWorldSpace* world)
        : bIsWorldSpace(worldSpace), pWorldSpace(world), pCell(cell) {}
};
struct TeleportLink {
    TESObjectREFR* pPathNodeDoor;
    NiPoint3 m_kDestinationPosition;
    TeleportLink(TESObjectREFR* door, const NiPoint3& position)
        : pPathNodeDoor(door), m_kDestinationPosition(position) {}
};
extern char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T> class PathArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline void append(const T& value) {
        struct Functor { void* table; BSTArrayHeapAllocator* heap; };
        Functor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
        unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.table = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(value);
    }
};
class TeleportPath {
public:
    PathArray<ParentSpaceNode> Spaces;
    PathArray<TeleportLink> Doors;
    NiPoint3 Start, End;
    bool bWorldMapOnly;
};
template <class T> struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    T& operator[](unsigned i) const { return static_cast<T*>(data)[i]; }
};
extern void BSTArray_dtor_BSTSmartPointer_BSPathingDoor(ScrapArray<PathingDoor*>*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
struct BSScrapNavmeshInfoPath {
    ScrapArray<const BSNavmeshInfo*> meshes;
    ScrapArray<PathingDoor*> doors;
    BSScrapNavmeshInfoPath();
    ~BSScrapNavmeshInfoPath() {
        BSTArray_dtor_BSTSmartPointer_BSPathingDoor(&doors);
        if (meshes.data) {
            meshes.Deallocate();
            meshes.size = 0;
        }
        BSTArrayBase_dtor(&meshes);
    }
};
class BSPathing {
public:
    enum DOOR_LOCK_DISPOSITION { kDefaultLockDisposition };
    bool BuildNavmeshInfoPathUsingPrecomputedPaths(BSPathingLockData* apActorLockData, const NiPoint3& arStartLocation,
    const BSNavmeshInfo* apStartMesh, const NiPoint3& arGoalLocation, const BSNavmeshInfo* apGoalMesh,
    BSScrapNavmeshInfoPath& arOutNavmeshInfoPath, BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition);
};

class TeleportDoorSearch {
public:
    unsigned __int64 searchState[(0x1d0-8)/8];
    TeleportDoorSearch();
    virtual ~TeleportDoorSearch();
};
extern bool TeleportDoorSearch_BuildNodePath(TeleportDoorSearch*, const BSPathingLocation&, const BSPathingLocation&,
    TeleportPath*, int, float, BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION);
class Pathing : public BSPathing {
public:
    bool BuildLowPath(BSPathingLocation& aOrigin, BSPathingLocation& aDestination, TeleportPath* apRetPath,
        BSPathingLockData* apActorLockData, DOOR_LOCK_DISPOSITION aeDoorLockDisp, bool abRunTeleportSearchIfNoNavmeshPath);
};

// src: PC_PDB_2019 0x14076aea0
bool Pathing::BuildLowPath(BSPathingLocation& aOrigin, BSPathingLocation& aDestination, TeleportPath* apRetPath,
    BSPathingLockData* apActorLockData, DOOR_LOCK_DISPOSITION aeDoorLockDisp, bool abRunTeleportSearchIfNoNavmeshPath) {
    bool found = false;
    if (aOrigin.ResolveNavMeshInfo() && aDestination.ResolveNavMeshInfo()) {
        if (aDestination.usTriangle == 0xffff) {
            BSPathingLocation scraplocation(aDestination.Location, aDestination.GetCell());
            FindTriangleForLocationFilter filter = {FindTriangleForLocationFilterCheckDeltaZ_vftable, FLT_MAX, FLT_MAX};
            if (scraplocation.ResolveToClosestNavmeshAndTriangle(filter)) {
                aDestination.SetNavMeshInfo(scraplocation.GetBestNavMeshInfo());
                aDestination.SetTriangleIndex(scraplocation.usTriangle);
                aDestination.Location.x = scraplocation.Location.x;
                aDestination.Location.y = scraplocation.Location.y;
                aDestination.Location.z = scraplocation.Location.z;
            }
            filter.table = FindTriangleForLocationFilter_vftable;
        }
        BSScrapNavmeshInfoPath infoPath;
        found = BuildNavmeshInfoPathUsingPrecomputedPaths(apActorLockData, aOrigin.Location, aOrigin.GetNavmesh(),
            aDestination.Location, aDestination.GetNavmesh(), infoPath, aeDoorLockDisp);
        if (found) {
            PathingCell* cell = static_cast<PathingCell*>(infoPath.meshes[0]->spCell.ptr);
            ParentSpaceNode space(cell->GetWorldSpace() != 0, cell->GetInteriorCell(), cell->GetWorldSpace());
            apRetPath->Spaces.append(space);
            for (unsigned i = 0; i < infoPath.doors.size; ++i) {
                if (infoPath.doors[i]) {
                    DoorPointer spdoor(infoPath.doors[i]->QDoor());
                    TeleportLink link(spdoor.ptr, DoorTeleportData_GetTeleportPosition(TESObjectREFR_GetTeleport(spdoor.ptr)));
                    apRetPath->Doors.append(link);
                    PathingCell* cell = static_cast<PathingCell*>(infoPath.meshes[i + 1]->spCell.ptr);
                    ParentSpaceNode nextSpace(cell->GetWorldSpace() != 0, cell->GetInteriorCell(), cell->GetWorldSpace());
                    apRetPath->Spaces.append(nextSpace);
                }
            }
            apRetPath->Start = aOrigin.Location;
            apRetPath->End = aDestination.Location;
        }
    }
    if (!found && abRunTeleportSearchIfNoNavmeshPath) {
        TeleportDoorSearch teleSearch;
        found = TeleportDoorSearch_BuildNodePath(&teleSearch, aOrigin, aDestination, apRetPath, 0, 0.0f, apActorLockData, aeDoorLockDisp);
    }
    return found;
}
}   // namespace ns_Pathing_BuildLowPath
