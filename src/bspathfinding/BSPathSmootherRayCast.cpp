// Functions of bspathfinding/BSPathSmootherRayCast in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <atomic>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <xmmintrin.h>
#include "shared/HashMap.h"
#include "shared/MapEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/Extra.h"
#include "shared/Scratch.h"
#include "MemoryManager.h"
#include "shared/ScatterTableEntry.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "types/BSNavmeshTriangle.h"
#include "types/EdgeFilterFunctor.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSFastNavmeshEdgeLocation.h"
#include "types/BSNavmesh.h"

// @f4 0x14252a0e0  bspathfinding/BSPathSmootherRayCast.cpp:21
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IPathSmootherRayCast_vftable[];
}

void IPathSmootherRayCast_dtor(void* self)
{
    *(void**)self = IPathSmootherRayCast_vftable;
}

// @f4 0x14252a100  bspathfinding/BSPathSmootherRayCast.cpp:335
namespace ns_PathSmootherRayCastUsePreferredTris_ctor {
struct BSPathingLockData
{
    uint8_t unknown000[8];
    long uiRefCount;
};

struct BSPathSmootherRayCastParams
{
    uint32_t fPreferredCostMultiplier;
    uint8_t unknown004[4];
    BSPathingLockData* spActorLockData_pPtr;
    uint8_t ucTraversalFlags;
    uint8_t IgnoreLocks;
};

struct PathSmootherRayCastUsePreferredTris
{
    virtual void unknown000();
    uint32_t Params_fPreferredCostMultiplier;
    uint8_t unknown00c[4];
    BSPathingLockData* Params_spActorLockData_pPtr;
    uint8_t Params_ucTraversalFlags;
    uint8_t Params_IgnoreLocks;

    PathSmootherRayCastUsePreferredTris(const BSPathSmootherRayCastParams* source)
    {
        Params_fPreferredCostMultiplier = source->fPreferredCostMultiplier;
        Params_spActorLockData_pPtr = source->spActorLockData_pPtr;
        if (source->spActorLockData_pPtr != nullptr)
            _InterlockedIncrement(&source->spActorLockData_pPtr->uiRefCount);
        Params_ucTraversalFlags = source->ucTraversalFlags;
        Params_IgnoreLocks = source->IgnoreLocks;
    }
};

PathSmootherRayCastUsePreferredTris* PathSmootherRayCastUsePreferredTris_ctor(PathSmootherRayCastUsePreferredTris* object, const BSPathSmootherRayCastParams& arParams)
{
    __assume(object != nullptr);
    return new (object) PathSmootherRayCastUsePreferredTris(&arParams);
}
}   // namespace ns_PathSmootherRayCastUsePreferredTris_ctor

// @f4 0x14252a140  bspathfinding/BSPathSmootherRayCast.cpp:341
namespace ns_PathSmootherRayCastUsePreferredTris_dtor {
extern "C" void* PathSmootherRayCastUsePreferredTris_vftable;
extern "C" void* IPathSmootherRayCast_vftable;

struct BSPathingLockData {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct PathSmootherRayCastUsePreferredTris {
    void* vtable;
    uint64_t unk08;
    BSPathingLockData* ref;
};

extern "C" void PathSmootherRayCastUsePreferredTris_dtor(PathSmootherRayCastUsePreferredTris* self)
{
    self->vtable = &PathSmootherRayCastUsePreferredTris_vftable;
    BSPathingLockData* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->Release(1);
        }
    }
    self->vtable = &IPathSmootherRayCast_vftable;
}
}   // namespace ns_PathSmootherRayCastUsePreferredTris_dtor

// @f4 0x14252a190  bspathfinding/BSPathSmootherRayCast.cpp:352
namespace ns_PathSmootherRayCastUsePreferredTris_CheckSegmentAgainstNavMesh {
struct PathSmootherRayCastUsePreferredTris;

bool CheckSegmentAgainstNavMesh_FlaggedPreferredTrianglesArePreferredFunctor(void* start, void* end, void* path, void* triangles, uint32_t* hit, void* options);

// src: RTTI (slot 1 of PathSmootherRayCastUsePreferredTris's vtable); the function's name is not known. Casts the ray
// with CheckSegmentAgainstNavMesh_FlaggedPreferredTrianglesArePreferredFunctor against the preferred triangles at +0x8, into a scratch hit value.
bool PathSmootherRayCastUsePreferredTris_CheckSegmentAgainstNavMesh(PathSmootherRayCastUsePreferredTris* object, void* arStartLocation, void* arEndLocation, void* arReturnLocation, void* arfRetCost)
{
    uint32_t hit;
    return CheckSegmentAgainstNavMesh_FlaggedPreferredTrianglesArePreferredFunctor(arStartLocation, arEndLocation, arReturnLocation, reinterpret_cast<char*>(object) + 8, &hit, arfRetCost);
}
}   // namespace ns_PathSmootherRayCastUsePreferredTris_CheckSegmentAgainstNavMesh

// @f4 0x14252a1e0  bspathfinding/BSPathSmootherRayCast.cpp:372
namespace ns_PathSmootherRayCastUseTrianglePath_ctor {
struct NavTriangle;
extern void BSCRC32_GenerateCRC_uint64(unsigned *, NavTriangle *, unsigned);
template <class T> struct TriangleMap {
  void BSTScatterTableBase_ctor_BSNavmeshTriangle(unsigned);
  explicit TriangleMap(unsigned count) { BSTScatterTableBase_ctor_BSNavmeshTriangle(count); }
  struct Entry {
    NavTriangle *key;
    T value;
    Entry *next;
    Entry(NavTriangle *source, T data, Entry *link)
        : key(source), value(data), next(link) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, NavTriangle *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};

struct NavTriangle {
  unsigned short vertices[3], neighbors[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
};
struct NavPoint {
  float x, y, z;
};
struct NavMesh {
  char meshState[0x28];
  NavTriangle *triangles;
};
struct PathStep {
  NavMesh *mesh;
  unsigned short index;
  __declspec(align(8)) NavPoint point;
};
struct TrianglePath {
  void *state;
  PathStep *steps;
  unsigned capacity, allocation, count;
};
struct BSPathingLockData {
  virtual ~BSPathingLockData();
  volatile long references;
};
struct BSPathSmootherRayCastParams {
  float weight;
  BSPathingLockData *filter;
  unsigned char mode, policy;
  BSPathSmootherRayCastParams(const BSPathSmootherRayCastParams &other)
      : weight(other.weight), filter(other.filter) {
    if (other.filter)
      _InterlockedIncrement(&other.filter->references);
    mode = other.mode;
    policy = other.policy;
  }
};

extern void BSTScatterTableBase_Rehash_BSNavmeshTriangle(TriangleMap<unsigned> *);
struct NavLocation;
class PathSmootherRayCastUseTrianglePath {
  virtual ~PathSmootherRayCastUseTrianglePath();
  virtual bool PathSmootherRayCastUseTrianglePath_CheckSegmentAgainstNavMesh(const NavLocation &, const NavPoint &,
                             NavLocation &, float &);
  TrianglePath *path;
  void *indexOwner;
  TriangleMap<unsigned> table;
  BSPathSmootherRayCastParams options;

public:
  PathSmootherRayCastUseTrianglePath(TrianglePath *, const BSPathSmootherRayCastParams &);
};
// src: RTTI PathSmootherRayCastUseTrianglePath and its triangle index.
PathSmootherRayCastUseTrianglePath::PathSmootherRayCastUseTrianglePath(
    TrianglePath *source, const BSPathSmootherRayCastParams &arParams)
    : path(source), table(source->count * 2), options(arParams) {
  for (unsigned value = 0; value < path->count; ++value) {
    NavTriangle *key =
        path->steps[value].mesh->triangles + path->steps[value].index;
    if (!key)
      continue;
    TriangleMap<unsigned> &map = table;
    unsigned firstHash;
    BSCRC32_GenerateCRC_uint64(&firstHash, key, 0);
    const unsigned hash = firstHash;
    typedef TriangleMap<unsigned>::Entry Entry;
    for (;;) {
      Entry *cells = map.entries;
      if (cells) {
        const unsigned mask = map.capacity - 1;
        Entry *entry = cells + (size_t(hash) & mask);
        if (!entry->next) {
          new (entry) Entry(key, value, map.sentinel);
          --map.freeCount;
          break;
        }
        if (map.updateExisting(entry, key, value))
          break;
        Entry *slot = map.getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32_GenerateCRC_uint64(&homeHash, entry->key, 0);
          Entry *home = cells + (size_t(homeHash) & (map.capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            entry->next = map.sentinel;
            entry->key = key;
            entry->value = value;
          }

          break;
        }
      }
      BSTScatterTableBase_Rehash_BSNavmeshTriangle(&map);
    }
  }
}
}   // namespace ns_PathSmootherRayCastUseTrianglePath_ctor

// @f4 0x14252a410  bspathfinding/BSPathSmootherRayCast.cpp:385
namespace ns_PathSmootherRayCastUseTrianglePath_dtor {
uint64_t BSTScatterTableBase_dtor_BSNavmeshTriangle(uint64_t);
class BSPathingLockData {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char PathSmootherRayCastUseTrianglePath_vftable[];
extern unsigned char IPathSmootherRayCast_vftable[];

uint64_t PathSmootherRayCastUseTrianglePath_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(PathSmootherRayCastUseTrianglePath_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x48);
    if (value2 == 0) {
        const uint64_t callResult1 = BSTScatterTableBase_dtor_BSNavmeshTriangle(self + 0x18);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IPathSmootherRayCast_vftable);
        return reinterpret_cast<uintptr_t>(IPathSmootherRayCast_vftable);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        const uint64_t callResult1 = BSTScatterTableBase_dtor_BSNavmeshTriangle(self + 0x18);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IPathSmootherRayCast_vftable);
        return reinterpret_cast<uintptr_t>(IPathSmootherRayCast_vftable);
    }
    const uint64_t callResult1 = reinterpret_cast<BSPathingLockData*>(value2)->Invoke(1);
    BSTScatterTableBase_dtor_BSNavmeshTriangle(self + 0x18);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IPathSmootherRayCast_vftable);
    return reinterpret_cast<uintptr_t>(IPathSmootherRayCast_vftable);
}
}   // namespace ns_PathSmootherRayCastUseTrianglePath_dtor

// @f4 0x14252a460  bspathfinding/BSPathSmootherRayCast.cpp:396
namespace ns_PathSmootherRayCastUseTrianglePath_CheckSegmentAgainstNavMesh {
// The record the array element describes.  src: reasoned name
struct ElementRecord {
    void* first;    // +0x00
    void* second;   // +0x08
    uint32_t index; // +0x10
    uint32_t pad14;
};

// The owner of the element and the shared array.  src: reasoned name
struct PathSmootherRayCastUseTrianglePath {
    char pad00[8];
    void* second;   // +0x08
    void* first;    // +0x10
    char pad18[0x28];
    void* array;    // +0x40
};

// Adds the record to the shared list.  src: reasoned name
extern "C" void CheckSegmentAgainstNavMesh_PathTriangleArePreferredFunctor(void* first, void* second, void* third, void* array,
                              ElementRecord* record, void* last);

// Adds an element built from the owner's two values.  src: reasoned name
void PathSmootherRayCastUseTrianglePath_CheckSegmentAgainstNavMesh(PathSmootherRayCastUseTrianglePath* self, void* arStartLocation, void* arEndLocation, void* arReturnLocation,
                   void* arfRetCost)
{
    ElementRecord pathTriFunctor;
    pathTriFunctor.first = &self->first;
    pathTriFunctor.second = self->second;
    pathTriFunctor.index = 0xFFFFFFFF;

    CheckSegmentAgainstNavMesh_PathTriangleArePreferredFunctor(arStartLocation, arEndLocation, arReturnLocation, &self->array, &pathTriFunctor, arfRetCost);
}
}   // namespace ns_PathSmootherRayCastUseTrianglePath_CheckSegmentAgainstNavMesh

// @f4 0x14252a4c0  bspathfinding/BSPathSmootherRayCast.cpp:410
void CheckArcAgainstNavMesh_PathSmootherActorWidthCast_ArcCastFunctor(void** object, void* first, void* second, void* third, void* fourth);

// Calls CheckArcAgainstNavMesh_PathSmootherActorWidthCast_ArcCastFunctor with the address of a local copy of the object pointer, passing the other four arguments through.
void PathSmootherActorWidthCast_CheckArcAgainstNavMesh(void* object, void* first, void* second, void* third, void* fourth)
{
    void* target = object;
    CheckArcAgainstNavMesh_PathSmootherActorWidthCast_ArcCastFunctor(&target, first, second, third, fourth);
}

// @f4 0x14252af20  bspathfinding/BSPathSmootherRayCast.cpp:605
namespace ns_PathSmootherActorWidthCast_CheckSegmentAgainstNavMesh {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~NiPointer() throw()
    {
        T* old = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }

    T* object;
};

struct SharedObjectFlags {
    SharedObjectFlags(const NiPointer<NiRefObject>& a_object, uint8_t a_flagA, uint8_t a_flagB)
        : object(a_object), flagA(a_flagA), flagB(a_flagB)
    {
    }

    NiPointer<NiRefObject> object;
    uint8_t flagA;
    uint8_t flagB;
};

struct SearchRange {
    void* first;
    void* second;
};

class PathSmootherActorWidthCast
{
public:
    bool PathSmootherActorWidthCast_CheckSegmentAgainstNavMesh(void* first, void* second);

    void* vtable;
    SharedObjectFlags shared;
};

bool BSNavmeshRaycast_Cast_EdgeFilterFunctor(SearchRange* range, void* result, SharedObjectFlags* shared) throw();

// src: reasoned name
bool PathSmootherActorWidthCast::PathSmootherActorWidthCast_CheckSegmentAgainstNavMesh(void* arStartLocation, void* arEndLocation)
{
    SearchRange rayCast = {arStartLocation, arEndLocation};
    SharedObjectFlags edgeFunctor(shared.object, shared.flagA, shared.flagB);
    void* findMatchingEdgeFunctor;
    return BSNavmeshRaycast_Cast_EdgeFilterFunctor(&rayCast, &findMatchingEdgeFunctor, &edgeFunctor);
}
}   // namespace ns_PathSmootherActorWidthCast_CheckSegmentAgainstNavMesh

// @f4 0x14252b030  bspathfinding/BSPathSmootherRayCast.cpp:669
namespace ns_BSPathSmootherRayCast_SimpleCheckArcAgainstNavMesh {
typedef int (*ElementCallback)(void* context, void* element);

int BSPathSmootherRayCast_SimpleStraightLineRayCast(void* context, void* element);
int CheckArcAgainstNavMesh(ElementCallback callback, void* first, void* second, void* third, void* fourth);

// Runs the walk with the default element callback.
int BSPathSmootherRayCast_SimpleCheckArcAgainstNavMesh(void* arEntryLocation, void* arSphere, void* arArc, void* arReturnLocation)
{
    return CheckArcAgainstNavMesh(BSPathSmootherRayCast_SimpleStraightLineRayCast, arEntryLocation, arSphere, arArc, arReturnLocation);
}
}   // namespace ns_BSPathSmootherRayCast_SimpleCheckArcAgainstNavMesh

// @f4 0x14252b060  bspathfinding/BSPathSmootherRayCast.cpp:655
namespace ns_BSPathSmootherRayCast_SimpleStraightLineRayCast {
struct Object;
struct Arg;

// src: reasoned name
struct Pack {
    Object* object;
    Arg* arg;
};


void BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor(Pack* pack, Scratch* first, Scratch* second, Extra* extra);

// Runs the worker on the pair with one scratch slot.
void BSPathSmootherRayCast_SimpleStraightLineRayCast(Object* object, Arg* arEndLocation, Extra* arReturnLocation)
{
    Pack raycast = { object, arEndLocation };
    Scratch scratch;
    BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor(&raycast, &scratch, &scratch, arReturnLocation);
}
}   // namespace ns_BSPathSmootherRayCast_SimpleStraightLineRayCast

// @f4 0x14252b090  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSNavmeshTriangle_BSPathSmootherRayCast: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSNavmeshTriangle_BSPathSmootherRayCast(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x14252b0b0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSNavmeshTriangle_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSNavmeshTriangle_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSNavmeshTriangle_BSIntToType

// @f4 0x14252bb70  bspathfinding/BSNavmeshRaycast.h:78
namespace ns_BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorUseHandles_EdgeFilterFunctor {

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

// Decides edge by edge whether a path may cross.  src: modding community (Buffout 4 PDB)
struct EdgeFilterFunctor {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return EdgeFilterFunctor_operator_call(from, to, edgeType);
    }

    // EdgeFilterFunctor::operator()  // src: modding community (Buffout 4 PDB)
    bool EdgeFilterFunctor_operator_call(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& arFindMatchingEdgeFunctor, TraversalFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 rayStart = start->location;
        NiPoint3 rayEnd = *end;
        BSFastNavmeshEdgeLocation hcurrentEdge = *start;
        uint32_t steps = 0;
        do {
            hcurrentEdge.edge = hcurrentEdge.navmesh->FindExitEdge(hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            success = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                success = hmatchingEdge.navmesh->GetEdgeVertices(hmatchingEdge.triangle, hmatchingEdge.edge, &edgeVert0, &edgeVert1);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                rayStart = edgeVert0 + (edgeVert1 - edgeVert0) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(hmatchingEdge.navmesh->triangles.data)[hmatchingEdge.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(hmatchingEdge.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                rayStart += (centre - rayStart) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeVert1 - edgeVert0;
                NiPoint3 toTarget = rayEnd - rayStart;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    rayEnd = rayStart;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.edge != -1);

        arOutLocation = hcurrentEdge;
        if (success) {
            arOutLocation.edge = -1;
            float z = rayEnd.z;
            hcurrentEdge.navmesh->ComputeTriangleZForLocation(hcurrentEdge.triangle, rayEnd, z);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, EdgeFilterFunctor>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, EdgeFilterFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorUseHandles_EdgeFilterFunctor

// @f4 0x14252bff0  bspathfinding/BSPathSmootherRayCast.cpp:208
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CheckArcAgainstNavMesh {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct AngleSinCos {
    float cosVal;
    float sinVal;
    AngleSinCos() {}
    AngleSinCos(float c, float s) : cosVal(c), sinVal(s) {}
    AngleSinCos(const AngleSinCos& o) : cosVal(o.cosVal), sinVal(o.sinVal) {}
    AngleSinCos& operator=(const AngleSinCos& o) { cosVal = o.cosVal; sinVal = o.sinVal; return *this; }
    AngleSinCos Rotate(float cosine, float sine) const {
        return AngleSinCos(cosVal * cosine - sinVal * sine, cosVal * sine + sinVal * cosine);
    }
};

struct Sphere {
    NiPoint3 center;
    float radius;
};

struct AngleSinCosArc {
    AngleSinCos start;
    AngleSinCos end;
    int dir;
    inline bool WithinRange(const AngleSinCos& arAngle) const {
        float c1 = start.cosVal, s1 = start.sinVal;
        float c2 = end.cosVal, s2 = end.sinVal;
        float a1 = c1 * arAngle.sinVal - s1 * arAngle.cosVal;
        float a2 = arAngle.cosVal * s2 - arAngle.sinVal * c2;
        float b1 = c1 * s2 - s1 * c2;
        float d1 = c1 * arAngle.cosVal + s1 * arAngle.sinVal;
        float d2 = c2 * arAngle.cosVal + s2 * arAngle.sinVal;
        if (dir == 0) {
            if (b1 >= 0.0f) return (a1 >= 0.0f && a2 >= 0.0f && d1 > -2.0f);
            return (a1 >= 0.0f || a2 >= 0.0f || d2 > 2.0f);
        } else {
            if (b1 <= 0.0f) return (a1 <= 0.0f && a2 <= 0.0f && d1 > -2.0f);
            return (a1 <= 0.0f || a2 <= 0.0f || d2 > 2.0f);
        }
    }
};

struct BSFastNavmeshTriangle {
    void* navmesh;
    unsigned short tri;
    BSFastNavmeshTriangle() {}
    BSFastNavmeshTriangle(const BSFastNavmeshTriangle& o) : navmesh(o.navmesh), tri(o.tri) {}
    BSFastNavmeshTriangle& operator=(const BSFastNavmeshTriangle& o) { navmesh = o.navmesh; tri = o.tri; return *this; }
};

struct BSFastNavmeshEdge {
    BSFastNavmeshTriangle tri;
    int edge;
};

struct BSFastNavmeshEdgeLocation {
    BSFastNavmeshEdge edge;
    NiPoint3 pos;
    BSFastNavmeshEdgeLocation& operator=(const BSFastNavmeshEdgeLocation& o) {
        edge.tri.navmesh = o.edge.tri.navmesh;
        edge.tri.tri = o.edge.tri.tri;
        edge.edge = o.edge.edge;
        pos = o.pos;
        return *this;
    }
};

extern float fArccastAngleIncC;
extern float BSNavmeshRaycast_fEpsilonSC;
static unsigned uiArccastAngleCountC = 0;

static inline NiPoint3 PointOnCircle(const NiPoint3& center, float radius, const AngleSinCos& direction) {
    NiPoint3 pt;
    pt.x = direction.cosVal * radius + center.x;
    pt.y = direction.sinVal * radius + center.y;
    pt.z = center.z;
    return pt;
}

// src: PC_PDB_2019 0x14252bff0
typedef bool (__cdecl *TraceFn)(const BSFastNavmeshEdgeLocation&, const NiPoint3&, BSFastNavmeshEdgeLocation&);
bool CheckArcAgainstNavMesh(TraceFn arRayCheckFunctor, const BSFastNavmeshEdgeLocation& arEntryLocation,
                   const Sphere& arSphere, const AngleSinCosArc& arArc, BSFastNavmeshEdgeLocation& arReturnLocation) {
    float angle = fArccastAngleIncC;
    if (arArc.dir)
        angle = -angle;
    float cosine = cosf(angle);
    float sine = sinf(angle);
    const float& startCos = arArc.start.cosVal;
    AngleSinCos currentGoalAngle(cosine * startCos - sine * arArc.start.sinVal, sine * startCos + cosine * arArc.start.sinVal);
    NiPoint3 center = arSphere.center;
    float radius = arSphere.radius;
    NiPoint3 currentGoalLoc = PointOnCircle(center, radius, currentGoalAngle);
    BSFastNavmeshEdgeLocation currentStartLocation;
    currentStartLocation = arEntryLocation;
    currentStartLocation.edge.edge = -1;
    BSFastNavmeshEdgeLocation currentEndLocation;
    unsigned steps = 0;
    float toleranceSquared = BSNavmeshRaycast_fEpsilonSC * BSNavmeshRaycast_fEpsilonSC;
    while (arArc.WithinRange(currentGoalAngle) && steps < uiArccastAngleCountC) {
        currentStartLocation.edge.edge = -1;
        if (!arRayCheckFunctor(currentStartLocation, currentGoalLoc, currentEndLocation)) {
            arReturnLocation = currentEndLocation;
            steps = uiArccastAngleCountC;
        } else {
            NiPoint3 err = currentGoalLoc - currentEndLocation.pos;
            if (err.SqrXYLength() > toleranceSquared) {
                center.x += err.x;
                center.y += err.y;
                center.z += err.z;
            }
            currentStartLocation = currentEndLocation;
            currentGoalLoc.z = center.z;
            float nc = currentGoalAngle.cosVal * cosine - currentGoalAngle.sinVal * sine;
            float ns = currentGoalAngle.cosVal * sine + currentGoalAngle.sinVal * cosine;
            currentGoalAngle.cosVal = nc;
            currentGoalAngle.sinVal = ns;
            currentGoalLoc.x = nc * radius + center.x;
            currentGoalLoc.y = ns * radius + center.y;
            ++steps;
        }
    }
    bool result;
    if (steps == uiArccastAngleCountC) {
        result = false;
        arReturnLocation = currentEndLocation;
    } else {
        NiPoint3 lastGoalLoc = PointOnCircle(center, radius, arArc.end);
        currentStartLocation.edge.edge = -1;
        result = arRayCheckFunctor(currentStartLocation, lastGoalLoc, currentEndLocation);
        arReturnLocation = currentEndLocation;
    }
    return result;
}
}   // namespace ns_CheckArcAgainstNavMesh
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14252ccd0  bscore/BSTScatterTable.h:342

struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BSPathSmootherRayCast(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}

// @f4 0x14252cd40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSNavmeshTriangle {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

typedef void (*EntryDestructor)(uint64_t* key, uint64_t* value);

struct HashMap
{
    uint32_t pad00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t freeOffset;  // 0x0c
    uint8_t pad10[0x10];
    MapEntry* entries;    // 0x20

    void BSTScatterTableBase_KillTable_BSNavmeshTriangle(EntryDestructor destroy, bool release);
};

// Destroys every used slot; optionally frees the table, then resets the free counters.
void HashMap::BSTScatterTableBase_KillTable_BSNavmeshTriangle(EntryDestructor aFunctor, bool abFreeMemory)
{
    if (entries)
    {
        MapEntry* entry = entries;
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                aFunctor(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            GameHeapFree(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSNavmeshTriangle

// @f4 0x14252ce00  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSNavmeshTriangle(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSNavmeshTriangle(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor

// @f4 0x14252cf70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSNavmeshTriangle(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSNavmeshTriangle(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_uint_BSTScatterTableKernel

// @f4 0x14252d000  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_BSNavmeshTriangle_unsigned_int_ctor {
void BSTScatterTableBase_ctor_BSNavmeshTriangle(void*);

void* BSTDefaultScatterTable_BSNavmeshTriangle_unsigned_int_ctor(void* apArg1)
{
    BSTScatterTableBase_ctor_BSNavmeshTriangle(apArg1);
    return apArg1;
}
}   // namespace ns_BSTDefaultScatterTable_BSNavmeshTriangle_unsigned_int_ctor

// @f4 0x14252d020  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_BSNavmeshTriangle_unsigned_int_BSTDefaultScatterTable_ctor {
struct SpatialHash {
    uint32_t entryCount;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t freeBucket;
    const void* emptyBucket;
    void* allocator;
    void* buckets;
};

extern SpatialHash* BSTScatterTableBase_ctor_BSNavmeshTriangle(SpatialHash* table, uint32_t capacity);

struct SpatialHashOwner {
    void* allocator;
    SpatialHash table;
    SpatialHashOwner* BSTHashMap_BSNavmeshTriangle_unsigned_int_BSTDefaultScatterTable_ctor(uint32_t capacity);
};

SpatialHashOwner* SpatialHashOwner::BSTHashMap_BSNavmeshTriangle_unsigned_int_BSTDefaultScatterTable_ctor(uint32_t auiBaseSize) {
    BSTScatterTableBase_ctor_BSNavmeshTriangle(&table, auiBaseSize);
    return this;
}
}   // namespace ns_BSTHashMap_BSNavmeshTriangle_unsigned_int_BSTDefaultScatterTable_ctor

// @f4 0x14252d040  bscore/bsthashmap.h:153
void BSTScatterTableBase_ctor_BSNavmeshTriangle(void*);

void* BSTHashMapBase_ctor_BSNavmeshTriangle(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSNavmeshTriangle(ptr);
    return apArg1;
}

// @f4 0x14252d060  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_BSNavmeshTriangle {
void BSTScatterTableBase_ctor_BSNavmeshTriangle(void*);

void* BSTScatterTable_ctor_BSNavmeshTriangle(void* apArg1)
{
    BSTScatterTableBase_ctor_BSNavmeshTriangle(apArg1);
    return apArg1;
}
}   // namespace ns_BSTScatterTable_ctor_BSNavmeshTriangle

// @f4 0x14252d080  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSNavmeshTriangle {

// A chained scatter table with a fixed initial bucket count.  src: modding community
// (CommonLib's BSTScatterTable; the sentinel bytes 0xDEADBEEF at 0x1438a6de0)
struct BSTScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t goodIndex;
    const void* sentinel;
    uint64_t unk18;
    ScatterTableEntry* entries;

    BSTScatterTable(uint32_t count);
};

// The four-byte marker every chain ends at.
extern uint8_t BSTScatterTableKernel_deadbeef_BSNavmeshTriangle[];

// Heap used by the table and the one-time heap initialiser.
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void* MemoryManager_Allocate(void* heap, size_t bytes, uint32_t alignment, bool aligned);

BSTScatterTable::BSTScatterTable(uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t shifts = 31;
        while (capacity < auiSize) {
            if (shifts-- == 0)
                break;
            capacity *= 2;
        }
    } else {
        capacity = 0;
    }

    this->capacity = capacity;
    this->freeCount = capacity;
    this->goodIndex = capacity;
    this->sentinel = BSTScatterTableKernel_deadbeef_BSNavmeshTriangle;

    ScatterTableEntry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = (ScatterTableEntry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer,
            (size_t)capacity * sizeof(ScatterTableEntry), 0, false);
    } else {
        entries = 0;
    }
    this->entries = entries;

    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = this->capacity;
        ScatterTableEntry* slot = entries;
        while (remaining--) {
            slot->next = 0;
            ++slot;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSNavmeshTriangle

// @f4 0x14252d270  bspathfinding/BSPathSmootherRayCast.cpp:122
namespace ns_PathSmootherCountPreferredPercentFunctor_ctor {


struct BSNavmesh
{
    char pad00[0x28];
    BSNavmeshTriangle* pTriangles;  // 0x28
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;  // 0x00
    uint16_t usTriangle;            // 0x08
    char pad0a[6];

    const BSNavmeshTriangle* GetTriangle() const { return &pNavmesh->pTriangles[usTriangle]; }
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;              // 0x10
};


struct PathTriangleArePreferredFunctor
{
    bool PathTriangleArePreferredFunctor_IsPreferred(const BSFastNavmeshTriHandle& arTri, const BSNavmeshTriangle* apTriangle);
};

struct PathSmootherCountPreferredPercentFunctor
{
    PathSmootherCountPreferredPercentFunctor(EdgeFilterFunctor& arBaseFunctor, const BSFastNavmeshTriLocation& arStartTri, PathTriangleArePreferredFunctor& arDetectionFunctor, float afPreferredCostFactor);

    EdgeFilterFunctor& rBaseFunctor;                        // 0x00
    PathTriangleArePreferredFunctor& rDetection;  // 0x08
    NiPoint3 LastLocation;                                  // 0x10
    uint32_t uiCount;                                       // 0x1c
    float fPreferredCostFactor;                             // 0x20
    bool bLastPreferred;                                    // 0x24
};

// src: PC_PDB_2019 0x14252d270
PathSmootherCountPreferredPercentFunctor::PathSmootherCountPreferredPercentFunctor(EdgeFilterFunctor& arBaseFunctor, const BSFastNavmeshTriLocation& arStartTri, PathTriangleArePreferredFunctor& arDetectionFunctor, float afPreferredCostFactor)
    : rBaseFunctor(arBaseFunctor), rDetection(arDetectionFunctor), LastLocation(arStartTri.Location), uiCount(0), fPreferredCostFactor(afPreferredCostFactor), bLastPreferred(false)
{
    const BSNavmeshTriangle* pTri = arStartTri.GetTriangle();
    if (pTri)
        bLastPreferred = rDetection.PathTriangleArePreferredFunctor_IsPreferred(arStartTri, pTri);
    else
        bLastPreferred = false;
}
}   // namespace ns_PathSmootherCountPreferredPercentFunctor_ctor

// @f4 0x14252d370  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSNavmeshTriangle {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSNavmeshTriangle(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSNavmeshTriangle(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSNavmeshTriangle(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSNavmeshTriangle

// @f4 0x14252d6b0  bspathfinding/BSPathSmootherRayCast.h:140
namespace ns_EdgeFilterFunctor_operator_call {
enum EDGE_EXTRA_INFO_TYPE : int
{
    kUnknown1 = 1  // meaning unknown
};

template<> class BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingLockData* pPtr;
};



// Field names follow BSPathingLocation (pNavMesh, usTriangle) in the PC PDB.
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
};

class EdgeFilterFunctor
{
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource,
                    const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;
    unsigned char ucTraversalFlags;
    bool IgnoreLocks;
};

namespace BSPathingLockDataUtils
{
    bool CanActorOpenClosedDoorsOnNavmeshTriangle(
        BSNavmesh& navmesh, unsigned short triangle,
        const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& lockData,
        float& cost);
}

// src: PC_PDB_2019 0x14252d6b0
bool EdgeFilterFunctor::operator()(const BSFastNavmeshEdgeLocation& arSource,
                                   const BSFastNavmeshEdgeHandle& arDest,
                                   EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    BSNavmesh* navmesh = arDest.pNavMesh;
    const BSNavmeshTriangle* triangle = navmesh
        ? &static_cast<const BSNavmeshTriangle*>(navmesh->Triangles.data)[arDest.usTriangle]
        : nullptr;
    bool allowed = false;  // Q14: Keep a common result for both outcomes of the triangle lookup.
    if (triangle)
    {
        const unsigned char triangleFlags = triangle->ucTraversalFlags;
        const unsigned char traversalFlags = ucTraversalFlags;

        const bool triangleBit2 = (triangleFlags >> 2) & 1;
        const bool triangleBit0 = triangleFlags & 1;
        const bool triangleBits2And4Clear = (triangleFlags & 0x14) == 0;
        const bool triangleBit4 = (triangleFlags >> 4) & 1;

        const bool traversalBit4Clear = !((traversalFlags >> 4) & 1);
        const bool traversalBit1Or3 = (traversalFlags & 2) || (traversalFlags & 8);
        const bool traversalBit0 = traversalFlags & 1;
        const bool traversalBit3 = (traversalFlags >> 3) & 1;

        float fcost;
        allowed = aEdgeType != kUnknown1
            && (traversalBit4Clear || !triangleBit0)
            && (traversalBit1Or3 || !triangleBit2)
            && (traversalBit0 || !triangleBits2And4Clear)
            && (traversalBit3 || !triangleBit4)
            && (!(triangleFlags & 8)
                || BSPathingLockDataUtils::CanActorOpenClosedDoorsOnNavmeshTriangle(
                    *navmesh, arDest.usTriangle, spActorLockData, fcost)
                || IgnoreLocks);
    }
    return allowed;
}
}   // namespace ns_EdgeFilterFunctor_operator_call

// @f4 0x14252d7d0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshTriangle(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x14252d820
namespace ns_PathSmootherRayCastUsePreferredTris_scalar_deleting_dtor {
struct PathSmootherRayCastUsePreferredTris;
struct BSPathingLockData;

struct PathSmootherRayCastUsePreferredTris
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    BSPathingLockData* Params_spActorLockData; // +0x10
};

struct BSPathingLockData
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IPathSmootherRayCast_vftable[];
extern unsigned char PathSmootherRayCastUsePreferredTris_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PathSmootherRayCastUsePreferredTris_scalar_deleting_dtor(PathSmootherRayCastUsePreferredTris* apArg1, int apArg2)
{
    apArg1->m0 = PathSmootherRayCastUsePreferredTris_vftable;
    if (apArg1->Params_spActorLockData != 0)
    {
        BSPathingLockData* value = apArg1->Params_spActorLockData;
        if (_InterlockedDecrement((long*)&apArg1->Params_spActorLockData->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = IPathSmootherRayCast_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PathSmootherRayCastUsePreferredTris_scalar_deleting_dtor

// @f4 0x14252d8a0
namespace ns_PathSmootherRayCastUseTrianglePath_scalar_deleting_dtor {
struct PathSmootherRayCastUseTrianglePath;
struct BSPathingLockData;

struct PathSmootherRayCastUseTrianglePath
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x2f];
    BSPathingLockData* Params_spActorLockData; // +0x48
};

struct BSPathingLockData
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IPathSmootherRayCast_vftable[];
extern unsigned char PathSmootherRayCastUseTrianglePath_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTScatterTableBase_dtor_BSNavmeshTriangle(void*);

void* PathSmootherRayCastUseTrianglePath_scalar_deleting_dtor(PathSmootherRayCastUseTrianglePath* apArg1, int apArg2)
{
    apArg1->m0 = PathSmootherRayCastUseTrianglePath_vftable;
    if (apArg1->Params_spActorLockData != 0)
    {
        BSPathingLockData* value = apArg1->Params_spActorLockData;
        if (_InterlockedDecrement((long*)&apArg1->Params_spActorLockData->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    BSTScatterTableBase_dtor_BSNavmeshTriangle(&apArg1->m18);
    apArg1->m0 = IPathSmootherRayCast_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PathSmootherRayCastUseTrianglePath_scalar_deleting_dtor

// @f4 0x14252d930  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSNavmeshTriangle {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSNavmeshTriangle(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSNavmeshTriangle

// @f4 0x14252d9a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSNavmeshTriangle {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSNavmeshTriangle(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSNavmeshTriangle

// @f4 0x14252da00  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSPathSmootherRayCast_2 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t freeCount;
    uint32_t capacity;
    Entry* entries;
    const Entry* chainEnd;

    Entry* BSTScatterTableKernel_GetAt_BSPathSmootherRayCast_2(Entry* buckets, uint32_t hash, const void* const& key) const;
};

Entry* LookupTable::BSTScatterTableKernel_GetAt_BSPathSmootherRayCast_2(Entry* apTable, uint32_t aHashValue, const void* const& aKey) const
{
    Entry* found = 0;
    if (apTable)
    {
        const size_t index = size_t(capacity - 1) & size_t(aHashValue);
        Entry* entry = apTable + index;
        if (entry && entry->next)
        {
            const void* searchKey = aKey;
            do
            {
                if (entry->key == searchKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPathSmootherRayCast_2

// @f4 0x14252da60  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BSNavmeshTriangle(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x14252db00  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSNavmeshTriangle*, uint>: one slot of the hash table.
struct BSNavmeshTriangleUintEntry {
    void* key;
    uint32_t value;
    BSNavmeshTriangleUintEntry* next;
};

// BSTScatterTableKernel for keys BSNavmeshTriangle* and values uint: the counts of a hash table.
struct BSNavmeshTriangleUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSNavmeshTriangleUintEntry* GetNewEntry(BSNavmeshTriangleUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSNavmeshTriangleUintEntry* BSNavmeshTriangleUintEntryKernel::GetNewEntry(BSNavmeshTriangleUintEntry* entries)
{
    BSNavmeshTriangleUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x14252dc80  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSNavmeshTriangle_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BSNavmeshTriangle_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSNavmeshTriangle_Hash

// @f4 0x14252dd20  bspathfinding/BSPathSmootherRayCast.cpp:73
namespace ns_PathTriangleArePreferredFunctor_IsPreferred {

// src: PC_PDB_2019 (the scatter table templates behind BSTHashMap)
template <class K, class V>
struct BSTScatterTableDefaultKVStorage;

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class K>
struct BSTScatterTableDefaultHashPolicy;


template <class K, class V, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
};

template <class Traits>
class BSTScatterTableBase
{
protected:
    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const;
};

// src: PC_PDB_2019 (BSTHashMap over the default scatter table)
template <class K, class V>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    bool GetAt(const K& arKey, V& arValue) const { return this->GetAtImpl(arKey, arValue); }

    char cData[0x30];
};


// src: PC_PDB_2019 (a path node: its triangle first, 32 bytes)
struct PathTriangleNode
{
    BSFastNavmeshTriHandle kTriangle;   // 0x00
    char cData10[0x10];
};

// src: PC_PDB_2019 (the path: its nodes at 0x08)
struct PathTriangles
{
    char cData00[0x8];
    PathTriangleNode* pNodes;   // 0x08
    char cData10[0x8];
    unsigned int uiNodeCount;   // 0x18
};

// src: PC_PDB_2019 (the preferred triangles: a map at 0x08 from triangle to path index)
struct PreferredTriangles
{
    char cData00[0x8];
    BSTHashMap<const BSNavmeshTriangle*, unsigned int> kIndexMap;   // 0x08
};

namespace
{
    // Prefers the triangles of a path, following it one triangle at a time.
    // src: PC_PDB_2019 (PathTriangleArePreferredFunctor; member names assumed)
    class PathTriangleArePreferredFunctor
    {
    public:
        bool IsPreferred(const BSFastNavmeshTriHandle& arTriHandle, const BSNavmeshTriangle& arTriangle);

        const PreferredTriangles* pPreferred;   // 0x00
        const PathTriangles* pPath;             // 0x08
        unsigned int uiIndex;                   // 0x10 (0xffffffff: not on the path)
    };

    // Whether the triangle is preferred: the next one on the path when following it, otherwise any triangle of the path.
    // src: PC_PDB_2019 0x14252dd20
    bool PathTriangleArePreferredFunctor::IsPreferred(const BSFastNavmeshTriHandle& arTriHandle, const BSNavmeshTriangle& arTriangle)
    {
        unsigned int& ruiIndex = uiIndex;
        unsigned int uiCurrent = ruiIndex;
        if (uiCurrent != 0xffffffff)
        {
            bool bPreferred;
            if (uiCurrent < pPath->uiNodeCount - 1 && arTriHandle == pPath->pNodes[uiCurrent + 1].kTriangle)
            {
                ++uiCurrent;
                bPreferred = true;
            }
            else
            {
                bPreferred = false;
                uiCurrent = 0xffffffff;
            }
            ruiIndex = uiCurrent;
            return bPreferred;
        }
        return pPreferred->kIndexMap.GetAt(&arTriangle, ruiIndex);
    }
}
}   // namespace ns_PathTriangleArePreferredFunctor_IsPreferred

// @f4 0x14252dda0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSNavmeshTriangle {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSNavmeshTriangle()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSNavmeshTriangle

// @f4 0x14252ddb0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_BSNavmeshTriangle_unsigned_int_QKey(void* value)
{
    return value;
}

// @f4 0x14252ddc0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BSNavmeshTriangle(void* value)
{
    return value;
}

// @f4 0x14252ddd0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSNavmeshTriangle {
extern char BSTScatterTableKernel_deadbeef_BSNavmeshTriangle;

char *BSTScatterTableKernel_QTerminatorAddr_BSNavmeshTriangle() { return &BSTScatterTableKernel_deadbeef_BSNavmeshTriangle; }
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSNavmeshTriangle

// @f4 0x14252dde0  bscore/BSTScatterTable.h:1616
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSNavmeshTriangle_unsigned_int_QValue(UnkObject* self) {
    return &self->unk08;
}

// @f4 0x14252ddf0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSNavmeshTriangle {
struct Object
{
    void *field00;
    void *value;
};

void **BSTScatterTableEntry_QValue_BSNavmeshTriangle(Object *object)
{
    return &object->value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSNavmeshTriangle

// @f4 0x14252de00  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSNavmeshTriangle {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSNavmeshTriangle_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSNavmeshTriangle(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSNavmeshTriangle_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSNavmeshTriangle

// @f4 0x14252df50  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshTriangle_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSNavmeshTriangle(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSNavmeshTriangle_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSNavmeshTriangle(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshTriangle_BSTScatterTableHeapAllocator

// @f4 0x14252e0a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSNavmeshTriangle(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSNavmeshTriangle(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_uint_BSTScatterTableHeapAllocator

// @f4 0x142b3bb90  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSPathSmootherRayCast {
extern float DEG_TO_RAD_BSPathSmootherRayCast;
extern float DEG_1_BSPathSmootherRayCast;

void init_DEG_1_BSPathSmootherRayCast()
{
    DEG_1_BSPathSmootherRayCast = DEG_TO_RAD_BSPathSmootherRayCast;
}
}   // namespace ns_init_DEG_1_BSPathSmootherRayCast

// @f4 0x142b3bbb0  bspathfinding/BSPathSmootherRayCast.cpp:31
namespace ns_init_fArccastAngleIncC {
extern float DEG_1_BSPathSmootherRayCast;
extern float real_41700000;
extern float fArccastAngleIncC;

void init_fArccastAngleIncC()
{
	fArccastAngleIncC = real_41700000 * DEG_1_BSPathSmootherRayCast;
}
}   // namespace ns_init_fArccastAngleIncC

// @f4 0x142b3bbd0  bspathfinding/BSPathSmootherRayCast.cpp:34
namespace ns_init_uiArccastAngleCountC {
extern float TWOPI_BSPathSmootherRayCast;
extern float fArccastAngleIncC;
extern unsigned int uiArccastAngleCountC;

void init_uiArccastAngleCountC()
{
	unsigned __int64 v0 = (__int64)(TWOPI_BSPathSmootherRayCast / fArccastAngleIncC);
	float v1 = TWOPI_BSPathSmootherRayCast / fArccastAngleIncC;
	uiArccastAngleCountC = (unsigned int)(v0);
}
}   // namespace ns_init_uiArccastAngleCountC
