// Functions of bspathfinding/MovementPlannerAgentNavmeshBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiPoint3A.h"
#include "types/BSPathingSolution.h"

// @f4 0x1425499b0  bspathfinding/MovementPlannerAgentNavmeshBounds.cpp:368
struct PathPoint {
  float x, y, z;

  PathPoint() {}
  PathPoint(float x, float y, float z) : x(x), y(y), z(z) {}
  PathPoint(const PathPoint &other) : x(other.x), y(other.y), z(other.z) {}
  PathPoint operator+(const PathPoint &v) const {
    return PathPoint(x + v.x, y + v.y, z + v.z);
  }
  PathPoint &operator-=(const PathPoint &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }
  float normalize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1.0e-6f) {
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
  float dot(const PathPoint &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathProjection {
  float distance, lastDistance;
  unsigned index, lastEdge;
  bool firstFront, lastFront;
};
struct Outline {
  PathPoint lowerBound, upperBound;
  unsigned pointCapacity : 31, inlinePoints : 1;
  union PointStorage {
    PathPoint *heap;
    float local[30];
  } storage;
  unsigned pointCount;
  char edgeState[12];
  PathPoint *points() {
    return inlinePoints ? reinterpret_cast<PathPoint *>(&storage)
                        : storage.heap;
  }
  void VelocityObstacle_ObstaclePolygon_Invariant();
  unsigned VelocityObstacle_Polygon_CheckRay_bool(const PathPoint &, const PathPoint &, bool,
                         PathProjection &);
};
extern void BSNavmeshMath_ProjectPointOntoLine(const PathPoint &, const PathPoint &,
                          const PathPoint &, PathPoint &, float *);
struct PathBoundary {
  char pathState[0x58];
  unsigned outlineCapacity : 31, inlineOutlines : 1;
  union OutlineStorage {
    Outline *heap;
    char local[0x2a0];
  } storage;
  unsigned outlineCount;
  Outline &at(unsigned i) {
    return (inlineOutlines ? reinterpret_cast<Outline *>(&storage)
                           : storage.heap)[i];
  }
  bool MovementPlannerAgentNavmeshBounds_CheckPathAgainstPolygon(const PathPoint &, float offset, Outline &);
  bool MovementPlannerAgentNavmeshBounds_CheckVelocity(const PathPoint &, const PathPoint &, const void *, float,
                     float);
};
bool PathBoundary::MovementPlannerAgentNavmeshBounds_CheckVelocity(const PathPoint &origin,
                                 const PathPoint &direction, const void *,
                                 float offset, float reach) {
  bool clear = true;
  if (reach > 0.0f && outlineCount) {
    for (unsigned i = 0; i < outlineCount && clear; ++i) {
      at(i).VelocityObstacle_ObstaclePolygon_Invariant();
      PathProjection hit;
      PathPoint end = origin + direction;
      at(i).VelocityObstacle_Polygon_CheckRay_bool(origin, end, true, hit);
      clear = hit.distance > reach;
      if (!clear) {
        const PathPoint &a = at(i).points()[hit.index];
        const PathPoint &b = at(i).points()[hit.index + 1];
        PathPoint closest = origin;
        BSNavmeshMath_ProjectPointOntoLine(origin, a, b, closest, 0);
        closest -= origin;
        float distance = closest.normalize();
        float along = closest.dot(direction);
        if (along > 0.0f && !(distance / along > reach)) {
          float side = hit.distance > 0.0f || hit.distance == -FLT_MAX
                           ? offset
                           : -offset;
          clear = MovementPlannerAgentNavmeshBounds_CheckPathAgainstPolygon(origin, side, at(i));
        } else {
          clear = true;
        }
      }
    }
  }
  return clear;
}

// @f4 0x14254a4b0  bspathfinding/MovementPlannerAgentNavmeshBounds.cpp:432
namespace ns_CheckPathAgainstPolygonFunctor_ctor {


// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);


// A BSScrapArray<NiPoint3A>.
struct Unknown_Array {
    explicit Unknown_Array(uint32_t count)
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(NiPoint3A));
    }

    NiPoint3A& AddItem()
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(NiPoint3A));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        return static_cast<NiPoint3A*>(allocator.data)[index];
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects the points of a path, one every afIterationDistance along afMaxDist from afStartParameter, to test them
// against a polygon.  src: PC_PDB_2019 0x14254a4b0
class CheckPathAgainstPolygonFunctor {
public:
    CheckPathAgainstPolygonFunctor(const BSPathingSolution& arPath, float afStartParameter, float afMaxDist, float afIterationDistance);

    Unknown_Array points;
    const BSPathingSolution* path;
    bool bResult;
};

CheckPathAgainstPolygonFunctor::CheckPathAgainstPolygonFunctor(const BSPathingSolution& arPath, float afStartParameter, float afMaxDist, float afIterationDistance)
    : points(static_cast<uint32_t>(fabsf(afMaxDist) / afIterationDistance) + 2), path(&arPath), bResult(false)
{
    uint32_t count = static_cast<uint32_t>(fabsf(afMaxDist) / afIterationDistance);
    path->ComputeLocationFromParameter(afStartParameter, points.AddItem());
    float ft = afStartParameter;
    for (uint32_t i = 0; i < count + 1; ++i) {
        arPath.FindPointOnPath(ft, afIterationDistance, afMaxDist > 0.0f, ft,points.AddItem(), 1.0f);
    }
}
}   // namespace ns_CheckPathAgainstPolygonFunctor_ctor
