// Functions of shared/pathfinding/navmesh/NavMeshArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>

// @f4 0x14074baa0  shared/pathfinding/navmesh/NavMeshArray.cpp:176
class NiPoint3 {
public:
  float x, y, z;
  void operator+=(const NiPoint3 &r) {
    x += r.x;
    y += r.y;
    z += r.z;
  }
  NiPoint3 operator+(const NiPoint3 &r) const {
    NiPoint3 out = {x + r.x, y + r.y, z + r.z};
    return out;
  }
  NiPoint3 operator*(float s) const {
    NiPoint3 out = {x * s, y * s, z * s};
    return out;
  }
  float DistanceSquared(const NiPoint3 &r) const {
    float dx = x - r.x, dy = y - r.y, dz = z - r.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct Triangle {
  unsigned short vertices[3], edges[3];
  char navigationData[12];
};
struct BSNavmesh {
  void *methods;
  long refCount;
  unsigned state;
  NiPoint3 *vertices;
  unsigned vertexCapacity, vertexAllocator, vertexCount, vertexState;
  Triangle *triangles;
  bool FindClosestTriangleForLocation(const NiPoint3 &, unsigned short &, bool &, void *);
  bool ComputeTriangleZForLocation(unsigned short, const NiPoint3 &, float &);
  NiPoint3 center(unsigned short index) const {
    const Triangle &tri = triangles[index];
    NiPoint3 center = vertices[tri.vertices[0]];
    center += vertices[tri.vertices[1]];
    center += vertices[tri.vertices[2]];
    return center * 0.333333f;
  }
};
class NavMesh {
public:
  virtual ~NavMesh();
  char formAndChildCell[0x20];
  BSNavmesh geometry;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  void assign(T *next) {
    T *old = ptr;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->geometry.refCount);
      ptr = next;
      if (old && !_InterlockedDecrement(&old->geometry.refCount))
        delete old;
    }
  }
};
typedef BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> NavMeshPtr;
struct NavMeshList : BSTArrayHeapAllocator, BSTArrayBase {
  NavMesh *at(unsigned i) const {
    return static_cast<NavMeshPtr *>(data)[i].ptr;
  }
};
struct ReferenceLock {
  void BSReadWriteLock_LockForRead();
  void BSReadWriteLock_UnlockRead();
};
extern ReferenceLock NavMeshArray_ArrayAccessLock;
class NavMeshArray {
  NavMeshList NavMeshes;

public:
  bool FindClosestNavmeshAndTriangleForPoint(const NiPoint3 &, NavMeshPtr &,
                                             unsigned short &);
};
// src: PC_PDB_2019 0x14074baa0
bool NavMeshArray::FindClosestNavmeshAndTriangleForPoint(
    const NiPoint3 &aPoint, NavMeshPtr &aReturnNavMeshPtr,
    unsigned short &aReturnTri) {
  NavMeshArray_ArrayAccessLock.BSReadWriteLock_LockForRead();
  float closest = FLT_MAX;
  unsigned best = ~0u;
  unsigned short triangle = 0xffff;
  for (unsigned i = 0; i < NavMeshes.size; ++i) {
    unsigned short usthisNavMeshClosestTriIndex = 0xffff;
    bool bpointInside = false;
    if (NavMeshes.at(i)->geometry.FindClosestTriangleForLocation(
            aPoint, usthisNavMeshClosestTriIndex, bpointInside, 0)) {
      unsigned short tri = usthisNavMeshClosestTriIndex;
      if (bpointInside) {
        float fzcoord = aPoint.z;
        NavMeshes.at(i)->geometry.ComputeTriangleZForLocation(tri, aPoint, fzcoord);
        float dz = fzcoord - aPoint.z;
        float d = dz * dz;
        if (d < closest) {
          closest = d;
          triangle = usthisNavMeshClosestTriIndex;
          best = i;
        }
      } else {
        float d = NavMeshes.at(i)->geometry.center(tri).DistanceSquared(aPoint);
        if (d < closest) {
          closest = d;
          triangle = usthisNavMeshClosestTriIndex;
          best = i;
        }
      }
    }
  }
  bool found;
  if (best != ~0u) {
    aReturnNavMeshPtr.assign(NavMeshes.at(best));
    aReturnTri = triangle;
    found = true;
  } else
    found = false;
  NavMeshArray_ArrayAccessLock.BSReadWriteLock_UnlockRead();
  return found;
}
