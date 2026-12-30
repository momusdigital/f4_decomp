// Functions of bspathfinding/BSPathBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <float.h>
#include "shared/IPathBuilderTracker.h"
#include "shared/BSPathingActorAttributes.h"
#include "BSScrapArray.h"
#include "types/BSPathingRequest.h"

// @f4 0x142525910  bspathfinding/BSPathBuilder.cpp:2495
namespace ns_BSPathBuilder_FindEntryPoint {
class NiPoint3 {
  public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator+=(const NiPoint3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3 &operator*=(float k) {
        x *= k;
        y *= k;
        z *= k;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3 &p) const {
        return NiPoint3(x + p.x, y + p.y, z + p.z);
    }
    NiPoint3 operator-(const NiPoint3 &p) const {
        return NiPoint3(x - p.x, y - p.y, z - p.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};
class BSNavmeshInfo {
  public:
    unsigned NavMeshID;
    NiPoint3 ApproxLocation;
};
class BSPathingLocation {
  public:
    NiPoint3 Location;
    const BSNavmeshInfo *pNavMesh;
    void *pNavMeshes, *spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *,
                      unsigned short) throw();
    BSPathingLocation &operator=(const BSPathingLocation &) throw();
    ~BSPathingLocation() throw();
};
class BSVirtualPathingNode {
  public:
    BSPathingLocation Location;
};
struct BSNavmeshTriangle {
    unsigned short vertices[3], triangles[3];
    float height;
    unsigned triangleFlags;
    unsigned char traversalFlags;
};
template <class T> struct NavmeshArray : BSTArrayHeapAllocator, BSTArrayBase {
    const T &operator[](unsigned i) const {
        return static_cast<const T *>(data)[i];
    }
};
class BSNavmesh {
  public:
    void *vtable;
    unsigned long long refCount;
    NavmeshArray<NiPoint3> Vertices;
    NavmeshArray<BSNavmeshTriangle> Triangles;
    NiPoint3 GetCenter(unsigned short index) const {
        const BSNavmeshTriangle &triangle = Triangles[index];
        NiPoint3 center(Vertices[triangle.vertices[0]]);
        center += Vertices[triangle.vertices[1]];
        center += Vertices[triangle.vertices[2]];
        center *= 0.333333f;
        return center;
    }
};
class NullPathBuilderTracker : public IPathBuilderTracker {};
class ScrapHeap;
class BSScrapArrayAllocator {
  public:
    ScrapHeap* pScrapHeap;
    void *pBuffer;
    unsigned uiAllocSize;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSPathingLocation_ResolveNavMeshInfoOnly(BSPathingLocation *self) throw();
extern class BSNavmeshInfo const *
BSPathingLocation_GetBestNavMeshInfo(BSPathingLocation const *self) throw();
extern bool BSNavmeshInfo_GetNavMesh(BSNavmeshInfo const *self,
                          class BSNavmesh *&aReturnNavMeshPtr) throw();
extern bool BSNavmesh_FindClosestOpenEdgeForLocation(BSNavmesh *self, class NiPoint3 const &aLocation,
                          float afRadius, unsigned short *apRetTriIndex,
                          int *apRetEdgeIndex, bool abFlipForStartNode) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *self, unsigned short ausTriIndex,
                          int aiEdgeIndex, class NiPoint3 *apRetVert1,
                          class NiPoint3 *apRetVert2) throw();
extern class BSNavmeshInfo *BSNavmesh_QNavmeshInfo(BSNavmesh const *self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, void *arFunctor,
                          unsigned int auiReserveSize,
                          unsigned int auiElemSize) throw();
extern bool BSNavmesh_FindPortalTriangles(BSNavmesh *self,
                          class BSNavmeshInfo const *apNavMeshInfo,
                          void *arOUTPortalTriangleIndicesA) throw();
extern class IPathBuilderTracker &
BSPathingRequest_GetPathBuilderTracker(BSPathingRequest const *self) throw();
extern class NullPathBuilderTracker &BSTSingletonImplicit_NullPathBuilderTracker_QInstance() throw();
extern void IPathBuilderTracker_Message(IPathBuilderTracker *self, char const *apFormatString,
                          ...) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self) throw();
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray() {
        pScrapHeap = 0;
        pBuffer = 0;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        size = 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, &functor, 0, sizeof(T));
    }
    ~BSScrapArray() {
        if (pBuffer) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T &operator[](unsigned i) { return static_cast<T *>(pBuffer)[i]; }
};
class BSPathBuilder {
    void *vtable;
    BSPathingLocation StartLocation;
    BSPathingRequest *spRequest;
    bool FindEntryPoint(BSVirtualPathingNode *, BSVirtualPathingNode *,
                        BSPathingLocation &);
};

// src: PC_PDB_2019 0x142525910
bool BSPathBuilder::FindEntryPoint(BSVirtualPathingNode *apPrevNode,
                                   BSVirtualPathingNode *apCurrentNode,
                                   BSPathingLocation &aRetLocation) {
    BSPathingLocation_ResolveNavMeshInfoOnly(&apCurrentNode->Location);
    BSNavmesh *pcurrentMesh = 0;
    if (!BSNavmeshInfo_GetNavMesh(BSPathingLocation_GetBestNavMeshInfo(&apCurrentNode->Location), pcurrentMesh))
        return false;
    if (apCurrentNode->Location.uiClientData & 2) {
        const NiPoint3 &previous = apPrevNode->Location.Location;
        const NiPoint3 &origin =
            BSPathingLocation_GetBestNavMeshInfo(&apCurrentNode->Location)->ApproxLocation;
        float dx = previous.x - origin.x;
        float dy = previous.y - origin.y;
        float dz = previous.z - origin.z;
        float distance = sqrtf(dx * dx + dy * dy + dz * dz);
        int iedge = -1;
        unsigned short usTriIndex = 0xffff;
        if (BSNavmesh_FindClosestOpenEdgeForLocation(pcurrentMesh, apPrevNode->Location.Location,
                          distance * 2, &usTriIndex, &iedge, true)) {
            NiPoint3 point1, point2;
            BSNavmesh_GetEdgeVertices_NiPoint3(pcurrentMesh, usTriIndex, iedge, &point1, &point2);
            NiPoint3 center = pcurrentMesh->GetCenter(usTriIndex);
            aRetLocation =
                BSPathingLocation((point1 + point2) * 0.45f + center * 0.1f,
                                  BSNavmesh_QNavmeshInfo(pcurrentMesh), usTriIndex);
            return true;
        }
    } else {
        BSScrapArray<int> portalTriangles;
        BSNavmesh_FindPortalTriangles(pcurrentMesh, BSPathingLocation_GetBestNavMeshInfo(&apPrevNode->Location),
                      &portalTriangles);
        int bestTriangle = 0xffff;
        const unsigned count = portalTriangles.size;
        for (unsigned i = 0; i < count; ++i) {
            if (spRequest->ActorAttributes.fRadius > 150 &&
                (pcurrentMesh
                     ->Triangles[static_cast<unsigned short>(
                         portalTriangles[i])]
                     .traversalFlags &
                 1))
                continue;
            if ((pcurrentMesh->GetCenter(
                     static_cast<unsigned short>(portalTriangles[i])) -
                 StartLocation.Location)
                    .Length() < FLT_MAX)
                bestTriangle = portalTriangles[i];
        }
        if (bestTriangle != 0xffff) {
            IPathBuilderTracker &tracker =
                spRequest ? BSPathingRequest_GetPathBuilderTracker(spRequest) : BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
            IPathBuilderTracker_Message(&tracker, "Found valid portal");
            unsigned short index = static_cast<unsigned short>(bestTriangle);
            NiPoint3 center = pcurrentMesh->GetCenter(index);
            aRetLocation = BSPathingLocation(
                center, BSPathingLocation_GetBestNavMeshInfo(&apCurrentNode->Location), index);
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSPathBuilder_FindEntryPoint

// @f4 0x142526b10  bspathfinding/BSPathBuilder.cpp:2435
namespace ns_BSPathBuilder_FindClosestOpenEdge_BSVirtualPathingNode {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator+=(const NiPoint3 &k) {
    x += k.x;
    y += k.y;
    z += k.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &k) {
    x -= k.x;
    y -= k.y;
    z -= k.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 NiPoint3_ZERO, NiPoint3_INFINITY_POINT3;
class BSNavmesh;
class BSNavmeshInfo {
public:
  bool GetNavMesh(BSNavmesh *&) const throw();
};
class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer {
  T *ptr;
};
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>
    CellPtr;
class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *,
                    unsigned short) throw();
  BSPathingLocation(const BSPathingLocation &) throw();
  const CellPtr &GetCell() const throw();
  BSPathingLocation(const NiPoint3 &, const CellPtr &) throw();
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
struct BSNavmeshEdgeVertices {
  const NiPoint3 *start, *end;
};
class BSNavmesh {
public:
  BSNavmeshEdgeVertices GetEdgeVertices(unsigned short, int) throw();
  void *methods;
  size_t references;
  NiPoint3 *Vertices;
  size_t vertexCapacity, vertexCount;
  BSNavmeshTriangle *Triangles;
};
class MovementMessage;
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  MovementMessage* spActionAtNode;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw(),
    BSTArrayBase_dtor(BSTArrayBase *) throw();
struct InfoList : BSScrapArrayAllocator, BSTArrayBase {
  InfoList() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  ~InfoList() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  const BSNavmeshInfo *const &operator[](unsigned i) const {
    return static_cast<const BSNavmeshInfo **>(data)[i];
  }
};
class BSPathingRequest {
public:
  char settings[140];
  float fRadius;
  IPathBuilderTracker &GetPathBuilderTracker() const throw();
};
extern IPathBuilderTracker &BSTSingletonImplicit_NullPathBuilderTracker_QInstance() throw();
extern void IPathBuilderTracker_Error(IPathBuilderTracker *, const char *, ...) throw();
extern bool BSPathingLocation_GetNavMeshInfos(const BSPathingLocation *, InfoList &) throw();
extern bool BSNavmesh_FindClosestOpenEdgeForLocation(BSNavmesh *, const NiPoint3 &, float,
                          unsigned short *, int *, bool) throw();
extern bool BSNavmeshMath_Find2DIntersection_NiPoint3(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          const NiPoint3 &, NiPoint3 *) throw();
class BSPathBuilder {
  void *methods;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  bool FindClosestOpenEdge(BSVirtualPathingNode *, const NiPoint3 &,
                           BSPathingLocation *, bool);
};
// src: PC_PDB_2019 0x142526b10
bool BSPathBuilder::FindClosestOpenEdge(BSVirtualPathingNode *apCurrentNode,
                                        const NiPoint3 &apDestLocation,
                                        BSPathingLocation *apRetPathingLocation,
                                        bool abStartingLocation) {
  NiPoint3 bestLoc(NiPoint3_ZERO);
  float bestDist = FLT_MAX;
  unsigned bestIndex = ~0u;
  unsigned short bestTri = 0xffff;
  BSPathingLocation tempLoc(apDestLocation, apCurrentNode->Location.GetCell());
  InfoList infos;
  BSPathingLocation_GetNavMeshInfos(&tempLoc, infos);
  for (unsigned i = 0, n = infos.size; i < n; ++i) {
    BSNavmesh *pmesh = 0;
    unsigned short usTriIndex;
    int iedge;
    if (!infos[i]->GetNavMesh(pmesh) ||
        !BSNavmesh_FindClosestOpenEdgeForLocation(pmesh, apDestLocation, spRequest->fRadius, &usTriIndex,
                       &iedge, abStartingLocation))
      continue;
    BSNavmeshEdgeVertices verts = pmesh->GetEdgeVertices(usTriIndex, iedge);
    const BSNavmeshTriangle &tri = pmesh->Triangles[usTriIndex];
    NiPoint3 center(pmesh->Vertices[tri.Vertices[0]]);
    center += pmesh->Vertices[tri.Vertices[1]];
    center += pmesh->Vertices[tri.Vertices[2]];
    center *= 0.333333f;
    NiPoint3 loc(center);
    if (BSNavmeshMath_Find2DIntersection_NiPoint3(apDestLocation, center, *verts.start, *verts.end, &loc)) {
      NiPoint3 delta(center);
      delta -= loc;
      delta *= 0.1f;
      loc += delta;
    }
    float x = loc.x - apDestLocation.x, y = loc.y - apDestLocation.y,
          z = loc.z - apDestLocation.z;
    float dist = x * x + y * y + z * z;
    if (dist < bestDist) {
      bestLoc = loc;
      bestDist = dist;
      bestIndex = i;
      bestTri = usTriIndex;
    }
  }
  if (bestIndex != ~0u) {
    *apRetPathingLocation =
        BSPathingLocation(bestLoc, infos[bestIndex], bestTri);
    return true;
  }
  IPathBuilderTracker &tracker =
      spRequest ? spRequest->GetPathBuilderTracker() : BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
  IPathBuilderTracker_Error(&tracker, "Could not find any open edges nearby");
  return false;
}
}   // namespace ns_BSPathBuilder_FindClosestOpenEdge_BSVirtualPathingNode
