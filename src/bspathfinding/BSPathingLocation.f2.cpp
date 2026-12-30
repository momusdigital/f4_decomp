// Functions of bspathfinding/BSPathingLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "types/BSPathingCell.h"

// @f4 0x142489490  bspathfinding/BSPathingLocation.cpp:1375
namespace ns_BSPathingLocation_GetNavMeshZRange {
extern const float BSNavmeshTriangle_fMinHeightS;
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
struct BSNavmeshTriangle {
    unsigned short vertices[3], neighbors[3];
    float height;
    unsigned triangleFlags;
    signed char traversalFlags;
};
template<class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};
struct BSNavmesh {
    virtual ~BSNavmesh();
    unsigned refCount;
    NavArray<NiPoint3> vertices;
    NavArray<BSNavmeshTriangle> triangles;
};
struct NavMeshInfo {
    unsigned char infoData[64];
    const BSNavmesh* mesh;
};
struct BSPathingLocation {
    NiPoint3 Location;
    const NavMeshInfo* pNavMesh;
    const void* pNavMeshes;
    const BSPathingCell* spCell;
    unsigned short usTriangle;
};
bool BSPathingLocation_GetNavMeshZRange(const BSPathingLocation& location, float* arOutTriangleRange) {
    arOutTriangleRange[0] = location.Location.z;
    arOutTriangleRange[1] = location.Location.z;
    if (!location.pNavMesh || !location.pNavMesh->mesh)
        return false;
    const BSNavmesh* mesh = location.pNavMesh->mesh;
    const unsigned short index = location.usTriangle;
    const BSNavmeshTriangle* triangle = index < mesh->triangles.size ? &mesh->triangles[index] : 0;
    if (!triangle)
        return false;

    const float height = triangle->height > BSNavmeshTriangle_fMinHeightS ? triangle->height : BSNavmeshTriangle_fMinHeightS;
    arOutTriangleRange[1] = height < FLT_MAX ? location.Location.z + height : FLT_MAX;
    const NiPoint3 a = mesh->vertices[triangle->vertices[0]];
    const NiPoint3 b = mesh->vertices[triangle->vertices[1]];
    const NiPoint3 c = mesh->vertices[triangle->vertices[2]];
    const float area = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (fabsf(area) > 1.0e-4f) {
        const float bx = b.x - location.Location.x;
        const float cx = c.x - location.Location.x;
        const float by = b.y - location.Location.y;
        const float cy = c.y - location.Location.y;
        const float ax = a.x - location.Location.x;
        const float ay = a.y - location.Location.y;

        const auto clampWeight = [](float w) {
            const float value = w < 0.0f ? 0.0f : w;
            if (value > 1.0f) return 1.0f;
            return value;
        };
        float wa = (bx * cy - by * cx) / area;
        wa = clampWeight(wa);
        float wb = (cx * ay - cy * ax) / area;
        wb = clampWeight(wb);
        float wc = (ax * by - ay * bx) / area;
        wc = clampWeight(wc);

        arOutTriangleRange[0] = (a.z * wa + b.z * wb + c.z * wc) / (wa + wb + wc);
        arOutTriangleRange[1] = height < FLT_MAX ? arOutTriangleRange[0] + height : FLT_MAX;
        return true;
    }
    return false;
}
}   // namespace ns_BSPathingLocation_GetNavMeshZRange

// @f4 0x142489ab0  bspathfinding/BSPathingLocation.cpp:606
namespace ns_BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float SqrLength() const { return x * x + y * y + z * z; }
};
class BSNavmesh {
public:
  virtual void Destroy(unsigned) throw();
  long refCount;
  unsigned short FindTriangleForLocation(const NiPoint3 &,
                                         FindTriangleForLocationFilter &) const
      throw();
  unsigned short FindTriangleForLocation(const NiPoint3 &,
                                         FindTriangleForLocationFilter &,
                                         float &) const throw();
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      p->Destroy(1);
  }
  T *operator->() const { return ptr; }
};
class BSNavmeshBounds {
public:
  struct NavMeshBoundsTriangle {
    unsigned short indices[3];
  };
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  NavMeshBoundsTriangle *pTriangles;
  NiPoint3 *pVertices;
  unsigned short uiNumTriangles, uiNumVertices;
  BSNavmeshBounds() throw();
  ~BSNavmeshBounds() throw();
  bool IsPointInBounds(const NiPoint3 &) const throw();
  NiPoint3 DistanceFromPointToBounds(const NiPoint3 &) const throw();
};
struct MeshArray : BSTArrayHeapAllocator, BSTArrayBase {
  const class BSNavmeshInfo *operator[](unsigned i) const {
    return static_cast<const BSNavmeshInfo **>(data)[i];
  }
};
class BSNavmeshInfo {
public:
  unsigned NavMeshID;
  NiPoint3 ApproxLocation;
  void *pConnectedDoorsA;
  unsigned *pAdjacentMeshesA;
  MeshArray AdjacentDynamicMeshesA;
  unsigned short usConnectedDoorCount, usAdjacentMeshCount;
  float fPreferredPercent;
  BSNavmesh *pNavMesh;
  void *pBounds, *spCell;
  unsigned short usPreferredStartIndex;
  unsigned char uiFlags;
  unsigned short GetAdjacentMeshCount() const {
    return static_cast<unsigned short>(usAdjacentMeshCount +
                                       AdjacentDynamicMeshesA.size);
  }
  bool GetNavMesh(BSTSmartPointer<BSNavmesh> &) const throw();
  bool GetBounds(BSNavmeshBounds &) const throw();
};
class BSPathingCell;
struct PathingCellMethods {
  void *queries[10];
  bool (*IsAttached)(const BSPathingCell *);
};
class BSPathingCell {
public:
  PathingCellMethods *methods;
};
class BSPathingLocation {
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const MeshArray *pNavMeshes;
  BSPathingCell *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void Select(unsigned index) {
    pNavMesh = (*pNavMeshes)[index];
    pNavMeshes = 0;
  }
  void SetReachable(unsigned value) { uiFlags = (uiFlags & ~1u) | value; }
  bool AreAllMeshesReachable() const throw();

public:
  bool
  ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter &) throw();
  bool ResolveNavMeshInfo(FindTriangleForLocationFilter &);
};
// src: PC_PDB_2019 0x142489ab0
bool BSPathingLocation::ResolveNavMeshInfo(
    FindTriangleForLocationFilter &arFilter) {
  bool resolved = false;
  if ((uiFlags & 2u) <= 0u) {
    if (pNavMesh) {
      if (usTriangle == 0xffff) {
        BSTSmartPointer<BSNavmesh> spmesh;
        if (pNavMesh->GetNavMesh(spmesh))
          usTriangle = spmesh->FindTriangleForLocation(Location, arFilter);
      }
      resolved = true;
    } else if (pNavMeshes) {
      if (spCell && spCell->methods->IsAttached(spCell)) {
        const unsigned count = pNavMeshes->size;
        unsigned best = ~0u;
        unsigned short bestTriangle = 0xffff;
        float bestDiff = FLT_MAX;
        for (unsigned i = 0; i < count && !resolved; ++i) {
          BSTSmartPointer<BSNavmesh> spmesh;
          if ((*pNavMeshes)[i]->GetNavMesh(spmesh)) {
            float fzdiff = FLT_MAX;
            unsigned short triangle =
                spmesh->FindTriangleForLocation(Location, arFilter, fzdiff);
            if (triangle != 0xffff) {
              if (fzdiff < 1.0f) {
                Select(i);
                usTriangle = triangle;
                SetReachable(true);
                resolved = true;
              } else if (fzdiff < bestDiff) {
                best = i;
                bestTriangle = triangle;
                bestDiff = fzdiff;
              }
            }
          }
        }
        if (!resolved) {
          if (best != ~0u) {
            Select(best);
            usTriangle = bestTriangle;
            SetReachable(true);
            resolved = true;
          } else {
            NiPoint3 saved = Location;
            resolved = ResolveToClosestNavmeshAndTriangle(arFilter);
            usTriangle = 0xffff;
            Location = saved;
            if (resolved)
              SetReachable(resolved);
          }
        }
      } else {
        const unsigned count = pNavMeshes->size;
        for (unsigned i = 0; i < count && !resolved; ++i) {
          const BSNavmeshInfo *info = (*pNavMeshes)[i];
          BSNavmeshBounds bounds;
          if (info->GetBounds(bounds) && bounds.IsPointInBounds(Location)) {
            Select(i);
            BSTSmartPointer<BSNavmesh> spmesh;
            if (pNavMesh->GetNavMesh(spmesh))
              usTriangle = spmesh->FindTriangleForLocation(Location, arFilter);
            SetReachable(true);
            resolved = true;
          }
        }
        if (!resolved) {
          unsigned fallback = ~0u, closest = ~0u;
          float distance = FLT_MAX;
          for (unsigned i = 0; i < pNavMeshes->size; ++i) {
            const BSNavmeshInfo *info = (*pNavMeshes)[i];
            BSNavmeshBounds bounds;
            if (info->GetBounds(bounds)) {
              NiPoint3 delta = bounds.DistanceFromPointToBounds(Location);
              float d = delta.SqrLength();
              if (d < distance) {
                distance = d;
                closest = i;
              }
            } else if ((info->usConnectedDoorCount ||
                        info->GetAdjacentMeshCount()) &&
                       !(info->uiFlags & 0x80)) {
              fallback = i;
            }
          }
          if (distance < 16384.0f) {
            Select(closest);
            usTriangle = 0xffff;
            SetReachable(true);
            resolved = true;
          } else if (fallback != ~0u) {
            Select(fallback);
            SetReachable(AreAllMeshesReachable());
            resolved = (uiFlags & 1u) != 0;
          }
        }
      }
    }
  }
  return resolved;
}
}   // namespace ns_BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter

// @f4 0x14248b3f0  bspathfinding/BSPathingLocation.cpp:285
namespace ns_BSPathingLocation_SetupData_FindTriangleForLocationFilter {
// src: PC_PDB_2019 0x14248b3f0

struct BSTSmartPointerIntrusiveRefCount {};

class BSNavmesh;
class BSPathingCell;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* m_pObject;
    BSTSmartPointer() throw() : m_pObject(0) {}
};


class BSNavmesh {
public:
    volatile long m_refCount;
    char pad[0x2c];
    uint32_t numTriangles;

    bool IsPointInsideTriangle(unsigned short, NiPoint3 const&, FindTriangleForLocationFilter&, float&) const;
    unsigned short FindTriangleForLocation(NiPoint3 const&, FindTriangleForLocationFilter&, float&) const;
    virtual void ReleaseRef(int);
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>&) const;
};

class BSPathingLocation {
private:
    void SetupData(BSPathingLocation const& arHintLoc, FindTriangleForLocationFilter& arFilter);
    void SetupData(NiPoint3 const& arLocation, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> const& spCell);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingCellManager {
public:
    virtual void Unused() = 0;
    virtual bool FindCell(BSPathingLocation&, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> const&, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class BSPathing {
public:
    virtual void Unused() = 0;
    virtual const void* GetNavMeshes(BSPathingCell*) = 0;
};

extern "C" {
    extern BSPathingCellManager* BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
    extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
    extern float real_c2800000;
    void BSTSmartPointer_operator_assign_BSPathingCell_NavMesh(void* dst, void* src);
}

void BSPathingLocation::SetupData(BSPathingLocation const& arHintLoc, FindTriangleForLocationFilter& arFilter)
{
    const unsigned short invalidTriangle = 0xffff;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spMesh;

    const BSNavmeshInfo* pInfo = arHintLoc.pNavMesh;
    if (pInfo) {
        pInfo->GetNavMesh(spMesh);
        if (spMesh.m_pObject) {
            usTriangle = invalidTriangle;
            unsigned short hintTriangle = arHintLoc.usTriangle;
            float fzdiff = 0.0f;

            if (hintTriangle < spMesh.m_pObject->numTriangles) {
                if (spMesh.m_pObject->IsPointInsideTriangle(hintTriangle, Location, arFilter, fzdiff)
                    && !(fzdiff > 0.0f) && fzdiff >= real_c2800000) {
                    usTriangle = hintTriangle;
                    pNavMesh = arHintLoc.pNavMesh;
                    pNavMeshes = 0;
                    BSTSmartPointer_operator_assign_BSPathingCell_NavMesh(&spCell, (void*)&arHintLoc.spCell);
                }
            }

            if (usTriangle == invalidTriangle) {
                fzdiff = 0.0f;
                unsigned short triangle = spMesh.m_pObject->FindTriangleForLocation(Location, arFilter, fzdiff);
                if (triangle != invalidTriangle && 0.0f == fzdiff) {
                    usTriangle = triangle;
                    pNavMesh = arHintLoc.pNavMesh;
                    pNavMeshes = 0;
                    BSTSmartPointer_operator_assign_BSPathingCell_NavMesh(&spCell, (void*)&arHintLoc.spCell);
                }
            }
        }
    }

    if (usTriangle == invalidTriangle) {
        if (arHintLoc.spCell.m_pObject) {
            if (BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->FindCell(*this, arHintLoc.spCell, spCell)) {
                pNavMeshes = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->GetNavMeshes(spCell.m_pObject);
                SetupData(Location, spCell);
            }
        }
    }

    BSNavmesh* const lastMesh = spMesh.m_pObject;
    if (lastMesh) {
        long r = _InterlockedDecrement(&lastMesh->m_refCount);
        if (!r)
            lastMesh->ReleaseRef(1);
    }
}
}   // namespace ns_BSPathingLocation_SetupData_FindTriangleForLocationFilter
