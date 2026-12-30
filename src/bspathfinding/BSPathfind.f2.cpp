// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <math.h>
#include <intrin.h>
#include "BSPathingLocation.h"
#include <float.h>
#include "BSScrapArray.h"
#include "shared/SavedContext.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmesh.h"
#include "types/IMovementParameters.h"
#include "types/MovementMessage.h"
#include "types/BSPathingNode.h"
#include "enums/BSContainer.h"

// @f4 0x14248c560  bspathfinding/BSPathfind.cpp:1945
namespace ns_FindTriangleForLocationFilterCheckDeltaZ_IsValidTri {
struct NavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    float height;
    uint32_t unk10;
    uint32_t flags;
};

struct BSNavmesh {
    void* unk00;
    void* unk08;
    void* Vertices_pBuffer;
    void* unk18;
    void* unk20;
    NavmeshTriangle* Triangles_pBuffer;
};


// src: RTTI
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float maxDeltaUp;
    float maxDeltaDown;

    bool IsValidTri(const NiPoint3& location, const BSNavmesh& navmesh, uint16_t triangle, const NiPoint3& point);
};

// Accepts the triangle when the height difference to the point is within the allowed range.
bool FindTriangleForLocationFilterCheckDeltaZ::IsValidTri(const NiPoint3& aLocation, const BSNavmesh& arNavMesh, uint16_t aiTri, const NiPoint3& aPointOnTri)
{
    float deltaZ = aLocation.z - aPointOnTri.z;
    float height = arNavMesh.Triangles_pBuffer[aiTri].height;
    float limit = maxDeltaUp > height ? maxDeltaUp : height;
    return (deltaZ >= 0.0f && deltaZ <= limit) || (deltaZ < 0.0f && -deltaZ <= maxDeltaDown);
}
}   // namespace ns_FindTriangleForLocationFilterCheckDeltaZ_IsValidTri

// @f4 0x14248c5f0  bspathfinding/BSPathfind.cpp:2010
namespace ns_FindTriangleForLocationTraversableFilter_IsValidTri {


// src: PC_PDB_2019 0x14248c5f0
struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter();
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri) = 0;
};

// src: PC_PDB_2019 0x14248c5f0
struct FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter
{
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri);

    float fMaxDistAbove;
    float fMaxDistBelow;
};

// src: PC_PDB_2019 0x14248c5f0
struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilterCheckDeltaZ
{
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri);

    unsigned char ucTraversalFlags;
};

// Matches TraversalFlagsAreCompatible (0x140789170) inlined into IsValidTri.
static inline bool AreTraversalFlagsCompatible(unsigned char aucTraversalFlags, unsigned char aucTriFlags)
{
    // Q14: triangle flags declared before traversal flags to match register allocation.
    const bool bTriSwim = (aucTriFlags & 0x04) != 0;
    const bool bTriNoLarge = (aucTriFlags & 0x01) != 0;
    const bool bNotLarge = (aucTraversalFlags & 0x10) == 0;
    const bool bWater = (aucTraversalFlags & 0x08) != 0;
    const bool bSwim = (aucTraversalFlags & 0x02) != 0;
    if (!((aucTriFlags & 0x10) && !bWater) && !(bTriNoLarge && !bNotLarge) && !(bTriSwim && !bSwim && !bWater))
        return true;
    return false;
}

// src: PC_PDB_2019 0x14248c5f0
bool FindTriangleForLocationTraversableFilter::IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri)
{
    bool bResult = false;
    const BSNavmeshTriangle* pTri = &static_cast<const BSNavmeshTriangle*>(arNavMesh.Triangles.data)[aiTri];
    if (pTri)
    {
        if (AreTraversalFlagsCompatible(ucTraversalFlags, pTri->ucTraversalFlags))
        {
            float fDeltaZ = arLocation.z - arPointOnTri.z;
            float fHeight = pTri->fHeight;
            float fMaxAbove = (fMaxDistAbove > fHeight) ? fMaxDistAbove : fHeight;
            bResult = (fDeltaZ >= 0.0f && fDeltaZ <= fMaxAbove) || (fDeltaZ < 0.0f && -fDeltaZ <= fMaxDistBelow);
        }
    }
    return bResult;
}
}   // namespace ns_FindTriangleForLocationTraversableFilter_IsValidTri

// @f4 0x14248c730  bspathfinding/BSPathfind.cpp:1972
namespace ns_FindTriangleForLocationWaterFilter_IsValidTri {
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    uint32_t fHeight;
    uint32_t TriangleFlags;
    uint32_t flags;
};

class BSNavmesh {
public:
    int64_t vtable;
    int64_t refCount;
    int64_t verticesData;
    int64_t verticesAlloc;
    int64_t verticesSize;
    BSNavmeshTriangle* pTriangles;
};

struct FindTriangleForLocationTraversableFilter {
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri);
    int64_t unk08;
    int64_t unk10;
};

struct FindTriangleForLocationWaterFilter : FindTriangleForLocationTraversableFilter {
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri);
    float fWaterHeight;
    bool bCanFloat;
};

extern float real_42800000;

// src: PC_PDB_2019 0x14248c730
bool FindTriangleForLocationWaterFilter::IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavMesh, unsigned short aiTri, const NiPoint3& arPointOnTri)
{
    const BSNavmeshTriangle* pTri = &arNavMesh.pTriangles[aiTri];
    if (!bCanFloat && pTri && (pTri->flags & 4)) {
        float fDeltaZ = arLocation.z - arPointOnTri.z;
        if ((fDeltaZ >= 0.0f && arLocation.z <= fWaterHeight) ||
            (fDeltaZ < 0.0f && -fDeltaZ <= real_42800000)) {
            return true;
        }
        return false;
    }
    return FindTriangleForLocationTraversableFilter::IsValidTri(arLocation, arNavMesh, aiTri, arPointOnTri);
}
}   // namespace ns_FindTriangleForLocationWaterFilter_IsValidTri

// @f4 0x14248e1a0  bspathfinding/BSPathfind.cpp:1057
namespace ns_BSPathing_CheckLineOfSightRadius_BSPathfind {
extern const NiPoint3 NiPoint3_UNIT_Z, NiPoint3_ZERO;
extern float fPseudoSweptSegmentMinObstacleWidth_uValue_str;
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x47; }
  ~MemoryContext() { etMemContextS = previous; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavmesh, *pNavmeshes, *pCell;
  unsigned short usTriangle;
  unsigned char flags, clientData;
  BSPathingLocation(const NiPoint3 &, const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
class BSPathing;
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
class BSPathing {
public:
  struct CheckLineOfSightFilter;
  bool CheckLineOfSight(BSPathingLocation &, const NiPoint3 &,
                        BSPathingLocation *, CheckLineOfSightFilter *) throw();
  static bool Check(BSPathingLocation &start, BSPathingLocation &goal,
                    BSPathingLocation *out, CheckLineOfSightFilter *filter) {
    MemoryContext scope;
    return BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckLineOfSight(start, goal.Location, out, filter);
  }
  bool CheckLineOfSightRadius(BSPathingLocation &, BSPathingLocation &, float,
                              BSPathingLocation &, CheckLineOfSightFilter *,
                              CheckLineOfSightFilter *, bool);
};
// src: PC_PDB_2019 0x14248e1a0
bool BSPathing::CheckLineOfSightRadius(BSPathingLocation &arStartLocation,
                                       BSPathingLocation &arGoalLocation,
                                       float afRadius,
                                       BSPathingLocation &arOutLocation,
                                       CheckLineOfSightFilter *apCenterFilter,
                                       CheckLineOfSightFilter *apSideFilter,
                                       bool abAllowExtraRaycasts) {
  MemoryContext scope;
  bool clear = false;
  if (Check(arStartLocation, arGoalLocation, &arOutLocation, apCenterFilter)) {
    unsigned count = 1;
    if (abAllowExtraRaycasts) {
      float rays = ceilf(afRadius / fPseudoSweptSegmentMinObstacleWidth_uValue_str);
      count = (unsigned)rays;
      afRadius /= rays;
    }

    NiPoint3 step = (arGoalLocation.Location - arStartLocation.Location)
                        .Cross(NiPoint3_UNIT_Z);
    step.Unitize();
    step = step * afRadius;
    NiPoint3 offset = NiPoint3_ZERO;

    clear = true;
    for (unsigned i = 0; i < count && clear; ++i) {
      offset += step;
      BSPathingLocation startLeft(arStartLocation.Location - offset,
                                  arStartLocation);
      BSPathingLocation goalLeft(arGoalLocation.Location - offset,
                                 arGoalLocation);
      clear = Check(startLeft, goalLeft, 0, apSideFilter);
      if (clear) {
        BSPathingLocation startRight(arStartLocation.Location + offset,
                                     arStartLocation);
        BSPathingLocation goalRight(arGoalLocation.Location + offset,
                                    arGoalLocation);
        clear = Check(startRight, goalRight, 0, apSideFilter);
      }
    }
  }
  return clear;
}
}   // namespace ns_BSPathing_CheckLineOfSightRadius_BSPathfind

// @f4 0x14248f460  bspathfinding/BSPathfind.cpp:1716
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathing_CheckCastSphere {

#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const NiPoint3 NiPoint3_UNIT_Z, NiPoint3_ZERO;
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x47; }
  ~MemoryContext() { etMemContextS = previous; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavmesh, *pNavmeshes, *pCell;
  unsigned short usTriangle;
  unsigned char flags, clientData;
  BSPathingLocation() throw();
  BSPathingLocation(const BSPathingLocation &) throw();
  BSPathingLocation(const NiPoint3 &, const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
class BSPathing {
public:
  struct CheckLineOfSightFilter;
  bool CheckLineOfSight(BSPathingLocation &, const NiPoint3 &,
                        BSPathingLocation *, CheckLineOfSightFilter *) throw();
  bool Check(BSPathingLocation &start, BSPathingLocation &goal,
             BSPathingLocation *out, CheckLineOfSightFilter *filter) {
    MemoryContext scope;
    return CheckLineOfSight(start, goal.Location, out, filter);
  }
  bool CheckCastSphere(BSPathingLocation &, float, unsigned char, const NiPoint3 &);
};
extern const char CheckSphereVisitor_vftable[];
extern bool GatherOpenEdges_BSNavmesh(void *, unsigned short, int, const void *, unsigned char);
struct CheckSphereVisitor {
  const void *vtable;
  NiPoint3 center;
  float radius;
  bool clear;
  CheckSphereVisitor(const NiPoint3 &p, float r) : vtable(CheckSphereVisitor_vftable), center(p), radius(r), clear(true) {}
};
extern void ForEachEdgeWithinRadius_BSPathingLocation(decltype(GatherOpenEdges_BSNavmesh) &, BSPathingLocation &, float, unsigned char, CheckSphereVisitor &) throw();
static inline bool CheckSphere(BSPathingLocation &location, float radius, unsigned char flags) {
  CheckSphereVisitor visitor(location.Location, radius);
  ForEachEdgeWithinRadius_BSPathingLocation(GatherOpenEdges_BSNavmesh, location, radius, flags, visitor);
  return visitor.clear;
}
// src: PC_PDB_2019 0x14248f460
bool BSPathing::CheckCastSphere(BSPathingLocation &aSphereCenter, float afRadius, unsigned char aucActorTraversalFlags, const NiPoint3 &aCastVector) {
  MemoryContext scope;
  BSPathingLocation goalLocation(aSphereCenter.Location + aCastVector, aSphereCenter);
  if (!CheckSphere(aSphereCenter, afRadius, aucActorTraversalFlags) || !Check(aSphereCenter, goalLocation, 0, 0))
    return false;
  NiPoint3 offset = (goalLocation.Location - aSphereCenter.Location).UnitCross(NiPoint3_UNIT_Z) * afRadius;
  BSPathingLocation startLeft(aSphereCenter.Location - offset, aSphereCenter);
  BSPathingLocation goalLeft(goalLocation.Location - offset, goalLocation);
  if (!Check(startLeft, goalLeft, 0, 0))
    return false;
  BSPathingLocation startRight(offset + aSphereCenter.Location, aSphereCenter);
  BSPathingLocation goalRight(NiPoint3(offset.x + goalLocation.Location.x, offset.y + goalLocation.Location.y, offset.z + goalLocation.Location.z), goalLocation);
  return Check(startRight, goalRight, 0, 0) && CheckSphere(goalLocation, afRadius, aucActorTraversalFlags);
}
}   // namespace ns_BSPathing_CheckCastSphere
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142490190  bspathfinding/BSPathfind.cpp:1761
namespace ns_BSPathing_GetNavMeshZForLocation {
extern __declspec(thread) uint32_t etMemContextS;

struct BSNavmesh {
    virtual ~BSNavmesh();

    long uiRefCount;

    bool BSNavmesh_ComputeTriangleZForLocation(uint16_t index, const NiPoint3& point, float* height);
};

struct HeightSourcePointer {
    BSNavmesh* object;
};

bool BSPathingLocation_ResolveNavMeshInfo(const NiPoint3& point);
bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const NiPoint3& point, HeightSourcePointer& source, uint16_t& index);

struct BSPathing {
    bool BSPathing_GetNavMeshZForLocation(const NiPoint3& position, float* height);
};

bool BSPathing::BSPathing_GetNavMeshZForLocation(const NiPoint3& position, float* arfRetHeight)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x47;
    NiPoint3 location = position;
    bool found = false;
    if (BSPathingLocation_ResolveNavMeshInfo(position)) {
        HeightSourcePointer spmesh;
        spmesh.object = 0;
        uint16_t index = 0;
        if (BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(position, spmesh, index) && spmesh.object->BSNavmesh_ComputeTriangleZForLocation(index, location, arfRetHeight))
            found = fabsf(*arfRetHeight - location.z) < 180.0f;
        BSNavmesh* current = spmesh.object;
        if (current && _InterlockedDecrement(&current->uiRefCount) == 0)
            delete current;
    }
    if (!found)
        *arfRetHeight = location.z;
    etMemContextS = saved.value;
    return found;
}
}   // namespace ns_BSPathing_GetNavMeshZForLocation

// @f4 0x1424902a0  bspathfinding/BSPathfind.cpp:1793
namespace ns_BSPathing_ComputeInitialTangentForActor {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  friend NiPoint3 operator*(float s, const NiPoint3 &p) {
    return NiPoint3(s * p.x, s * p.y, s * p.z);
  }
  NiPoint3 &operator-=(const NiPoint3 &p) {
    x -= p.x;
    y -= p.y;
    z -= p.z;
    return *this;
  }
  NiPoint3 Cross(const NiPoint3 &p) const {
    return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
  }
  float Dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  float Unitize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1.0e-6f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0;
      y = 0;
      z = 0;
      length = 0;
    }
    return length;
  }
};
extern const NiPoint3 NiPoint3_UNIT_Z, NiPoint3_ZERO;
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x47; }
  ~MemoryContext() { etMemContextS = previous; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavmesh, *pNavmeshes, *pCell;
  unsigned short usTriangle;
  unsigned char flags, clientData;
  BSPathingLocation() throw();
  BSPathingLocation(const BSPathingLocation &) throw();
  BSPathingLocation(const NiPoint3 &, const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
class BSPathing {
public:
  struct CheckLineOfSightFilter;
  bool CheckLineOfSight(BSPathingLocation &, const NiPoint3 &,
                        BSPathingLocation *, CheckLineOfSightFilter *) throw();
  bool Check(BSPathingLocation &start, BSPathingLocation &goal,
             BSPathingLocation *out, CheckLineOfSightFilter *filter) {
    MemoryContext scope;
    return CheckLineOfSight(start, goal.Location, out, filter);
  }
  NiPoint3 ComputeInitialTangentForActor(float, const BSPathingLocation &,
                                         const BSPathingLocation &, float);
};
// src: PC_PDB_2019 0x1424902a0
NiPoint3 BSPathing::ComputeInitialTangentForActor(
    float afHeading, const BSPathingLocation &aLocation,
    const BSPathingLocation &aNextLocation, float afRadius) {
  MemoryContext scope;
  NiPoint3 heading(sinf(afHeading), cosf(afHeading), 0.0f);
  BSPathingLocation startLoc(aLocation);
  NiPoint3 start = startLoc.Location;
  NiPoint3 end = start + heading * 256.0f;
  BSPathingLocation retIntersection;
  if (!CheckLineOfSight(startLoc, end, &retIntersection, 0))
    end = retIntersection.Location;

  NiPoint3 delta = end - start;
  NiPoint3 offset = delta.Cross(NiPoint3_UNIT_Z);
  offset.Unitize();
  offset = offset * afRadius;

  BSPathingLocation startLeft(start - offset, startLoc);
  BSPathingLocation goalLeft(end - offset, startLoc);
  if (!Check(startLeft, goalLeft, &retIntersection, 0)) {
    if ((retIntersection.Location - startLeft.Location).SqrLength() <
        delta.SqrLength())
      end = retIntersection.Location;
  }
  BSPathingLocation startRight(offset + start, startLoc);
  BSPathingLocation goalRight(offset + end, startLoc);
  if (!Check(startRight, goalRight, &retIntersection, 0)) {
    if ((retIntersection.Location - startRight.Location).SqrLength() <
        delta.SqrLength())
      end = retIntersection.Location;
  }
  end -= 1.2f * (afRadius * heading);

  BSPathingLocation nextLoc(aNextLocation);
  NiPoint3 next = nextLoc.Location;
  BSPathingLocation retIntersection2;
  if (!CheckLineOfSight(nextLoc, end, &retIntersection2, 0))
    return NiPoint3_ZERO;
  BSPathingLocation nextLeft(next - offset, nextLoc);
  BSPathingLocation nextGoalLeft(end - offset, nextLoc);
  if (!Check(nextLeft, nextGoalLeft, &retIntersection2, 0))
    return NiPoint3_ZERO;
  BSPathingLocation nextRight(next + offset, nextLoc);
  BSPathingLocation nextGoalRight(offset + end, nextLoc);
  if (!Check(nextRight, nextGoalRight, &retIntersection2, 0))
    return NiPoint3_ZERO;

  NiPoint3 toNext = next - start;
  float distance = toNext.Unitize();
  float dot = toNext.Dot(heading);
  if (dot < -0.7f)
    return NiPoint3_ZERO;
  if (dot < 0.0f && distance < 64.0f)
    return NiPoint3_ZERO;
  return end - start;
}
}   // namespace ns_BSPathing_ComputeInitialTangentForActor

// @f4 0x142491570  bspathfinding/BSPathfind.cpp:2419
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathing_AdjustPathStartTangent {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSPathingStart {
public:
    BSPathingLocation Location;
    float fHeading;
    bool HasHeading() const { return (Location.uiClientData & 3) == 1; }
};

class BSPathingRequest {
public:
    void* requestState[2];
    BSPathingStart Start;
    unsigned char Goal[0x50];
    unsigned char Restrictions[0x18];
    unsigned char SearchParameters[0x10];
    struct {
        float fRadius;
        unsigned char movement[0x1c];
    } ActorAttributes;
    unsigned char ActorAvoidanceParameters[0x20];
    IMovementParameters* spDefaultParameters;
    unsigned char MeanderSettings[0x18];
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;

    const BSPathingStart& GetOptionalStart(unsigned i) const {
        return static_cast<const BSPathingStart*>(OptionalStartArray.QBuffer())[i];
    }
};


class BSPathingSolution {
public:
    unsigned refCount;
    struct { unsigned capacity; union { void* heap; unsigned char nodes[0x70]; }; unsigned count; } VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;

    BSPathingNode* GetNode(unsigned i) {
        return static_cast<BSPathingNode*>(CurrentPathingNodes.QBuffer()) + i;
    }
};

class BSPathing {
public:
    NiPoint3 ComputeInitialTangentForActor(float afHeading, const BSPathingLocation& aLocation,
                                          const BSPathingLocation& aNextLocation, float afRadius);
    bool AdjustPathStartTangent(const BSPathingRequest& arRequest, BSPathingSolution& arPath);
};
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

// src: PC_PDB_2019 0x142491570
bool BSPathing::AdjustPathStartTangent(const BSPathingRequest& arRequest, BSPathingSolution& arPath) {
    bool adjusted = false;
    bool hasHeading = arRequest.Start.HasHeading();
    float heading = arRequest.Start.fHeading;
    if (!arPath.iFirstLoadedVirtualNodeIndex && arPath.CurrentPathingNodes.size >= 2) {
        for (unsigned i = 0; i < arRequest.OptionalStartArray.size; ++i) {
            const BSPathingStart& start = arRequest.GetOptionalStart(i);
            const NiPoint3& pos = arPath.GetNode(0)->Location.Location;
            if (fabsf(pos.x - start.Location.Location.x) < 1.0f &&
                fabsf(pos.y - start.Location.Location.y) < 1.0f) {
                hasHeading = arRequest.GetOptionalStart(i).HasHeading();
                heading = arRequest.GetOptionalStart(i).fHeading;
            }
        }

        if (hasHeading) {
            BSPathingNode* first = arPath.GetNode(0);
            BSPathingNode* next = arPath.GetNode(1);
            if (first && next) {
                NiPoint3 delta = next->Location.Location - first->Location.Location;
                if (delta.Dot(delta) > 4096.0f) {
                    first->Tangent = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->ComputeInitialTangentForActor(
                        heading, first->Location, next->Location, arRequest.ActorAttributes.fRadius);
                    adjusted = true;
                }
            }
        }
    }
    return adjusted;
}
}   // namespace ns_BSPathing_AdjustPathStartTangent
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142491840  bspathfinding/BSPathfind.cpp:2471
namespace ns_BSPathing_AdjustPathEndTangent {
// src: PC_PDB_2019 0x142491840


class BSPathingGoal
{
public:
    float GetZAngle(const NiPoint3& arLocation, float afDefaultAngle) const;

    unsigned char pad00[0x3b];
    unsigned char ucFlags;        // 0x3b
    unsigned char pad3c[0x0c];
    float fZAngleDelta;           // 0x48
    unsigned char pad4c[0x04];
};


class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    unsigned int pad0c;                         // 0x0c
    unsigned char pad10[0x38];                  // 0x10
    BSPathingGoal Goal;                         // 0x48
    unsigned char pad98[0x28];                  // 0x98
    BSPathingActorAttributes ActorAttributes;   // 0xc0
    unsigned char padE0[0x60];                  // 0xe0
};


class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    unsigned int pad04;                       // 0x04
    unsigned char pad08[0x78];                // 0x08
    unsigned int uiVirtualNodeCount;          // 0x80
    unsigned int pad84;                       // 0x84
    int iFirstLoadedVirtualNodeIndex;         // 0x88
    int iLastLoadedVirtualNodeIndex;          // 0x8c
    BSPathingNode* pCurrentPathingNodes;      // 0x90
    unsigned int uiCurrentPathingCapacity;    // 0x98
    unsigned int uiCurrentPathingPad;         // 0x9c
    unsigned int uiCurrentPathingCount;       // 0xa0
    unsigned char padA4[0x0c];
};

class BSPathing
{
public:
    bool AdjustPathEndTangent(const BSPathingRequest& arRequest, BSPathingSolution& arPath);
    NiPoint3 ComputeFinalTangentForActor(float afZAngle, const BSPathingLocation& arLocation, float afRadius);
};

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

// src: PC_PDB_2019 0x142491840
bool BSPathing::AdjustPathEndTangent(const BSPathingRequest& arRequest, BSPathingSolution& arPath)
{
    bool ok = false;

    const BSPathingGoal& goal = arRequest.Goal;
    if ((goal.ucFlags & 0x0c) != 0 &&
        arPath.iLastLoadedVirtualNodeIndex == (int)(arPath.uiVirtualNodeCount - 1) &&
        arPath.uiCurrentPathingCount >= 2)
    {
        unsigned int count = arPath.uiCurrentPathingCount;
        BSPathingNode* last = &arPath.pCurrentPathingNodes[count - 1];
        BSPathingNode* prev = &arPath.pCurrentPathingNodes[count - 2];

        if (last && prev)
        {
            float angle = goal.GetZAngle(last->Location.Location, 0.0f);
            if (angle != FLT_MAX)
            {
                float dx = last->Location.Location.x - prev->Location.Location.x;
                float dy = last->Location.Location.y - prev->Location.Location.y;
                float dz = last->Location.Location.z - prev->Location.Location.z;
                if (dy * dy + dx * dx + dz * dz > 4096.0f)
                {
                    last->Tangent = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->ComputeFinalTangentForActor(
                        angle, last->Location, arRequest.ActorAttributes.fRadius);
                    ok = (0.0f < goal.fZAngleDelta);
                }
            }
        }
    }

    return ok;
}
}   // namespace ns_BSPathing_AdjustPathEndTangent

// @f4 0x142492330  bspathfinding/BSPathfind.cpp:3085
namespace ns_BSPathing_BuildStraightPath {
extern const NiPoint3 NiPoint3_ZERO;
class BSNavmesh {
public:
  virtual void Destroy(unsigned) throw();
  long refCount;
};
struct MeshPtr {
  BSNavmesh *ptr;
  MeshPtr() : ptr(0) {}
  MeshPtr(const MeshPtr &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~MeshPtr() throw() {
    BSNavmesh *mesh = ptr;
    if (mesh && !_InterlockedDecrement(&mesh->refCount))
      mesh->Destroy(1);
  }
};
struct BSFastNavmeshEdgeLocation {
  BSNavmesh *mesh;
  unsigned short triangle;
  unsigned link;
  int edge;
  unsigned edgeData;
  NiPoint3 position;
  BSFastNavmeshEdgeLocation() {}
  BSFastNavmeshEdgeLocation(BSNavmesh *m, unsigned short t, const NiPoint3 &pt)
      : mesh(m), triangle(t), edge(-1), position(pt) {}
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const BSFastNavmeshEdgeLocation &) throw();
  BSPathingLocation(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation *, MeshPtr *,
                          unsigned short &) throw();
class BSPathingNode {
public:
  BSPathingLocation Location;
  MovementMessage* spActionAtNode;
  NiPoint3 Tangent;
  ~BSPathingNode() throw();
};
class BSScrapArrayAllocator {
public:
  void *pScrapHeap, *pBuffer;
  unsigned uiAllocSize;
  void Deallocate() throw();
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
struct NodeArray : BSScrapArrayAllocator, BSTArrayBase {
  NodeArray() {
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(this);
    struct {
      const void **table;
      BSScrapArrayAllocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &functor, 32, sizeof(BSPathingNode));
  }
  ~NodeArray() throw() {
    BSPathingNode *node = static_cast<BSPathingNode *>(pBuffer);
    if (node) {
      if (size) {
        size_t count = size;
        do {
          node->~BSPathingNode();
          ++node;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct BSPathSmootherRayCastParams {
  float cost;
  MeshPtr filter;
  bool checkHeight, useCost;
};
class BSPathingRequest {
public:
  char requestData[192];
  struct {
    float radius, height;
    char movement[20];
    unsigned char flags;
  } ActorAttributes;
  void GetSmoothingParameters(BSPathSmootherRayCastParams &) const throw();
  bool GetLargeCreature() const throw();
};
extern unsigned BSTArray_Add_BSPathingNode(void *, BSPathingLocation, NiPoint3) throw();
class BSPathingSolution {
public:
  char pathData[144];
  struct CurrentNodes : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Add(const BSPathingLocation &location) {
      BSTArray_Add_BSPathingNode(this, location, NiPoint3_ZERO);
    }
  } CurrentPathingNodes;
};
class BSPathing {
public:
  struct CheckLineOfSightFilter;
  bool BuildStraightPath(BSPathingLocation &, BSPathingLocation &,
                         const BSPathingRequest &, CheckLineOfSightFilter &,
                         BSPathingSolution *) const;
};
struct RayState : BSScrapArrayAllocator, BSTArrayBase {
  char castData[48];
  BSPathing::CheckLineOfSightFilter *filter;
};
extern void PathSmootherAddNodeForLargeZDeltaFunctor_ctor(RayState *, NodeArray *, BSFastNavmeshEdgeLocation *,
                          BSFastNavmeshEdgeLocation *, NiPoint3 *, float, float,
                          bool) throw();
extern void IPathSmootherRayCast_dtor(void *) throw();
extern const void *PathSmootherRayCastBuildNodesForLargeZDelta_vftable[];
struct PathSmootherRayCastBuildNodesForLargeZDelta {
  const void **vtable;
  char status;
  bool checkHeight;
  RayState state;
  ~PathSmootherRayCastBuildNodesForLargeZDelta() throw() {
    vtable = PathSmootherRayCastBuildNodesForLargeZDelta_vftable;
    if (state.pBuffer) {
      state.Deallocate();
      state.size = 0;
    }
    BSTArrayBase_dtor(&state);
    IPathSmootherRayCast_dtor(this);
  }
};
class PathSmootherActorWidthCast {
public:
  BSPathSmootherRayCastParams SmoothingParams;
  PathSmootherRayCastBuildNodesForLargeZDelta &rCostComputingRaycast;
  float fRadius;
  PathSmootherActorWidthCast(const BSPathSmootherRayCastParams &p,
                             PathSmootherRayCastBuildNodesForLargeZDelta &cast,
                             float radius)
      : SmoothingParams(p), rCostComputingRaycast(cast), fRadius(radius) {}
  bool TripleCheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation &,
                                        const NiPoint3 &,
                                        BSFastNavmeshEdgeLocation &, bool, bool,
                                        bool, bool, bool, float &) const
      throw();
};
extern bool BSTArray_AppendTo_BSPathingNode(void *, void *) throw();

// src: PC_PDB_2019 0x142492330
bool BSPathing::BuildStraightPath(BSPathingLocation &arStart,
                                  BSPathingLocation &arGoal,
                                  const BSPathingRequest &arRequest,
                                  CheckLineOfSightFilter &arFilter,
                                  BSPathingSolution *apOutPath) const {
  MeshPtr spstartMesh;
  unsigned short usstartTri = 0xffff;
  MeshPtr spgoalMesh;
  unsigned short usgoalTri = 0xffff;
  if (!BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&arStart, &spstartMesh, usstartTri) ||
      !BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&arGoal, &spgoalMesh, usgoalTri))
    return false;
  BSPathSmootherRayCastParams rayCastParams;
  arRequest.GetSmoothingParameters(rayCastParams);
  BSFastNavmeshEdgeLocation startEdge(spstartMesh.ptr, usstartTri,
                                      arStart.Location);
  NiPoint3 goalLoc(arGoal.Location);
  BSFastNavmeshEdgeLocation endEdge(spgoalMesh.ptr, usgoalTri, goalLoc);
  NiPoint3 unitDelta(goalLoc.x - startEdge.position.x,
                     goalLoc.y - startEdge.position.y,
                     goalLoc.z - startEdge.position.z);
  unitDelta.Unitize();
  NodeArray nodes;
  PathSmootherRayCastBuildNodesForLargeZDelta rayCastFunctor;
  rayCastFunctor.vtable = PathSmootherRayCastBuildNodesForLargeZDelta_vftable;
  rayCastFunctor.checkHeight = rayCastParams.checkHeight;
  PathSmootherAddNodeForLargeZDeltaFunctor_ctor(&rayCastFunctor.state, &nodes, &startEdge, &endEdge, &unitDelta,
                arRequest.ActorAttributes.radius,
                arRequest.ActorAttributes.height,
                (arRequest.ActorAttributes.flags & 8) != 0);
  rayCastFunctor.state.filter = &arFilter;
  PathSmootherActorWidthCast actorCast(rayCastParams, rayCastFunctor,
                                       arRequest.ActorAttributes.radius);
  float fignoreCost = 0;
  BSFastNavmeshEdgeLocation outLocation;
  bool success = actorCast.TripleCheckSegmentAgainstNavMesh(
                     startEdge, goalLoc, outLocation, true, true, false, false,
                     arRequest.GetLargeCreature(), fignoreCost) &&
                 outLocation.mesh == endEdge.mesh &&
                 outLocation.triangle == endEdge.triangle;
  if (success && apOutPath) {
    apOutPath->CurrentPathingNodes.Add(BSPathingLocation(startEdge));
    BSTArray_AppendTo_BSPathingNode(&nodes, &apOutPath->CurrentPathingNodes);
    apOutPath->CurrentPathingNodes.Add(BSPathingLocation(endEdge));
  }
  return success;
}
}   // namespace ns_BSPathing_BuildStraightPath

// @f4 0x142494d50  bspathfinding/BSPathfind.cpp:114
// a navmesh edge near a location, sorted by BSPathing's search for the closest edges
struct ClosestEdge
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
    float distance;           // +0x28
    float heightDifference;   // +0x2C

    bool IsWithinStepHeight() const { return heightDifference > -64.0f && heightDifference < 180.0f; }
};

// edges within the usable height range come first, then the closer edge
int EdgeSortFunction(const void* left, const void* right)
{
    const ClosestEdge* a = static_cast<const ClosestEdge*>(left);
    const ClosestEdge* b = static_cast<const ClosestEdge*>(right);
    bool aInRange = a->IsWithinStepHeight();
    bool bInRange = b->IsWithinStepHeight();
    if (aInRange && !bInRange)
        return -1;
    if (!aInRange && bInRange)
        return 1;
    if (a->distance < b->distance)
        return -1;
    return a->distance > b->distance ? 1 : 0;
}

// @f4 0x14249a060  bspathfinding/BSPathfind.cpp:325
namespace ns_FindClosestOpenEdgeFunctor_operator_call {
struct Vec3 {
    float x, y, z;
};

struct Functor {
    void* vptr;
    Vec3 point;
    void* node;
    uint16_t index;
    uint16_t pad22;
    uint32_t pad24;
    uint32_t extra;
    uint32_t pad2c;
    Vec3 closest;
    uint32_t pad3c;
    float distance;

    int FindClosestOpenEdgeFunctor_operator_call(void* obj, uint16_t idx, uint32_t extraValue);
};

bool BSNavmesh_GetEdgeVertices_NiPoint3(void* obj, uint16_t idx, uint32_t extra, Vec3* a, Vec3* b);
void BSNavmeshMath_ProjectPointOntoSegment(Vec3* point, Vec3* a, Vec3* b, Vec3* out);
void* BSNavmesh_QNavmeshInfo(void* obj);

int Functor::FindClosestOpenEdgeFunctor_operator_call(void* apMesh, uint16_t ausTriangle, uint32_t aiEdge)
{
    Vec3 edgeVert0;
    Vec3 edgeVert1;
    Vec3 projectedPoint;
    if (BSNavmesh_GetEdgeVertices_NiPoint3(apMesh, ausTriangle, aiEdge, &edgeVert0, &edgeVert1)) {
        BSNavmeshMath_ProjectPointOntoSegment(&point, &edgeVert0, &edgeVert1, &projectedPoint);
        float dx = projectedPoint.x - point.x;
        float dy = projectedPoint.y - point.y;
        float dz = projectedPoint.z - point.z;
        float d = dy * dy + dx * dx + dz * dz;
        if (d < distance) {
            distance = d;
            node = BSNavmesh_QNavmeshInfo(apMesh);
            index = ausTriangle;
            extra = aiEdge;
            closest = projectedPoint;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_FindClosestOpenEdgeFunctor_operator_call

// @f4 0x14249a280  bspathfinding/BSPathfind.cpp:405
namespace ns_SortIntersectingEdgesFunctor_operator_call {
class ScrapHeap;   // src: PDB 1.10.155
class BSNavmesh;   // src: PDB 1.10.155

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArray<float,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct FloatScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct EdgeLocationScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// FindFirstGreaterEqualSorted<float,BSScrapArrayAllocator>  // src: PDB 1.10.155
uint32_t FindFirstGreaterEqualSorted_float_BSScrapArrayAllocator(FloatScrapArray* apArray, const float* apValue);

// BSTArray<float,BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155
void BSTArray_float_BSScrapArrayAllocator_Insert(FloatScrapArray* apArray, uint32_t auiIndex, const float* apValue);

// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
void BSTArray_Add_BSFastNavmeshEdgeLocation_BSNavmesh(EdgeLocationScrapArray* apArray, BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdge, const NiPoint3* apPoint);

// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155
void BSTArray_Insert_BSFastNavmeshEdgeLocation(EdgeLocationScrapArray* apArray, uint32_t auiIndex, BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdge, const NiPoint3* apPoint);

// BSNavmesh::GetEdgeVertices  // src: PDB 1.10.155
bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdge, NiPoint3* apEdgeVert0, NiPoint3* apEdgeVert1);

// BSNavmeshMath::ProjectPointOntoSegment  // src: PDB 1.10.155
void BSNavmeshMath_ProjectPointOntoSegment(const NiPoint3* apCenter, const NiPoint3* apEdgeVert0, const NiPoint3* apEdgeVert1, NiPoint3* apProjectedPoint);

// `anonymous namespace'::SortIntersectingEdgesFunctor  // src: PDB 1.10.155
struct SortIntersectingEdgesFunctor
{
    void* vtable;
    FloatScrapArray squareDistances;
    EdgeLocationScrapArray* outEdges;
    NiPoint3* center;
    float radiusSqr;
    float heightBelow;
    float heightAbove;
};

// `anonymous namespace'::SortIntersectingEdgesFunctor::operator()  // src: PDB 1.10.155
__int64 SortIntersectingEdgesFunctor_operator_call(SortIntersectingEdgesFunctor* apThis, BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdge)
{
    NiPoint3 edgeVert0;
    NiPoint3 edgeVert1;
    if (!BSNavmesh_GetEdgeVertices_NiPoint3(apMesh, ausTriangle, aiEdge, &edgeVert0, &edgeVert1))
        return BSContainer::Continue;

    NiPoint3 projectedPoint;
    BSNavmeshMath_ProjectPointOntoSegment(apThis->center, &edgeVert0, &edgeVert1, &projectedPoint);

    const NiPoint3* center = apThis->center;
    float deltaX = projectedPoint.x - center->x;
    float deltaY = projectedPoint.y - center->y;
    float deltaZ = projectedPoint.z - center->z;
    float dySquared = deltaY * deltaY;
    const float fxyDistSqrValue = dySquared + deltaX * deltaX;
    float fxyDistSqr = fxyDistSqrValue;
    if (fxyDistSqrValue > apThis->radiusSqr)
        return BSContainer::Continue;
    if (deltaZ <= -apThis->heightBelow || deltaZ >= apThis->heightAbove)
        return BSContainer::Continue;

    FloatScrapArray* distances = &apThis->squareDistances;
    uint32_t index = FindFirstGreaterEqualSorted_float_BSScrapArrayAllocator(distances, &fxyDistSqr);
    if (index != 0xFFFFFFFFu)
    {
        BSTArray_float_BSScrapArrayAllocator_Insert(distances, index, &fxyDistSqr);
        NiPoint3 point;
        point.x = projectedPoint.x;
        point.y = projectedPoint.y;
        point.z = projectedPoint.z;
        BSTArray_Insert_BSFastNavmeshEdgeLocation(apThis->outEdges, index, apMesh, ausTriangle, aiEdge, &point);
    }
    else
    {
        NiPoint3 scratch;
        ScrapAllocatorFunctor* functor = (ScrapAllocatorFunctor*)&scratch;
        functor->vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor->pAllocator = &distances->allocator;
        uint32_t newIndex = distances->base.AddUninitialized((BSTArrayBase::IAllocatorFunctor&)*functor, distances->allocator.capacity, 4u);
        if (newIndex != 0xFFFFFFFFu)
        {
            float* dest = (float*)distances->allocator.data + newIndex;
            if (dest != nullptr)
                *dest = fxyDistSqrValue;
        }
        scratch.x = projectedPoint.x;
        scratch.y = projectedPoint.y;
        scratch.z = projectedPoint.z;
        BSTArray_Add_BSFastNavmeshEdgeLocation_BSNavmesh(apThis->outEdges, apMesh, ausTriangle, aiEdge, &scratch);
    }
    return BSContainer::Continue;
}
}   // namespace ns_SortIntersectingEdgesFunctor_operator_call

// @f4 0x14249c1c0  bspathfinding/AngleSinCos.h:438
// AngleSinCosArc::WithinRange: whether arAngle lies on the arc from Start to End (going in Dir).

// src: PC_PDB_2019 (layout)
struct AngleSinCos
{
    float fCos;     // 00
    float fSin;     // 04

    float GetAngle() const { return atan2f(fSin, fCos); }
    int GetQuadrant() const
    {
        int iQuadrant = fSin < 0.0f ? 3 : 0;
        if (fCos < 0.0f)
            iQuadrant ^= 1;
        return iQuadrant;
    }
    AngleSinCos operator-(const AngleSinCos& arOther) const
    {
        AngleSinCos kResult;
        kResult.fCos = fCos * arOther.fCos + fSin * arOther.fSin;
        kResult.fSin = fSin * arOther.fCos - fCos * arOther.fSin;
        return kResult;
    }
};

// src: PC_PDB_2019 (layout)
enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_INCREASING = 0,
    ANGLE_DIRECTION_DECREASING = 1
};

// src: PC_PDB_2019 (layout)
struct AngleSinCosArc
{
    AngleSinCos Start;          // 00
    AngleSinCos End;            // 08
    ANGLE_DIRECTION Dir;        // 10

    bool WithinRange(const AngleSinCos& arAngle) const;
};

// src: PC_PDB_2019 0x14249c1c0
bool AngleSinCosArc::WithinRange(const AngleSinCos& arAngle) const
{
    const AngleSinCos& kFrom = Dir == ANGLE_DIRECTION_INCREASING ? Start : End;
    const AngleSinCos& kTo = Dir == ANGLE_DIRECTION_INCREASING ? End : Start;
    const AngleSinCos kArc = kTo - kFrom;
    const AngleSinCos kAngle = arAngle - kFrom;
    const int iAngleQuadrant = kAngle.GetQuadrant();
    const int iArcQuadrant = kArc.GetQuadrant();
    return iAngleQuadrant < iArcQuadrant
        || (iAngleQuadrant == iArcQuadrant
            && (((iAngleQuadrant == 0 || iAngleQuadrant == 3) && kAngle.fSin <= kArc.fSin)
                || ((iAngleQuadrant == 1 || iAngleQuadrant == 2) && kAngle.fSin >= kArc.fSin)));
}
