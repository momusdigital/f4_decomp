// Functions of bspathfinding/BSPathingNodeGenerator in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <math.h>
#include <float.h>
#include <locale>
#include "shared/AngleSinCos.h"
#include "shared/ArrayCount.h"
#include "shared/DispatchObject.h"
#include "shared/PathPoint.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/Extra.h"
#include "shared/FindMatchingEdgeFunctorUseHandles.h"
#include "shared/MovementMessage.h"
#include "Setting.h"
#include "types/BSFastNavmeshEdgeLocation.h"
#include "types/BSPathingNode.h"
#include "types/ScrapHeap.h"
#include "types/BSNavmesh.h"
#include "types/Sphere.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSPathSmootherPOV.h"
#include "types/GenerateNodeForArcParameters.h"

// @f4 0x142557b50  bspathfinding/BSPathingNodeGenerator.cpp:506
namespace ns_GroundPathRayValidator_ctor {
struct GroundPathRayValidator
{
	void** pVtable;
	unsigned int fGoalZDelta;
};

struct BSPathingRequest
{
	char pad00[0x88];
	unsigned int Goal_fZDelta;
};

extern void* GroundPathRayValidator_vftable[];

GroundPathRayValidator* GroundPathRayValidator_ctor(GroundPathRayValidator* apThis, const BSPathingRequest& arRequest)
{
	apThis->pVtable = GroundPathRayValidator_vftable;
	apThis->fGoalZDelta = arRequest.Goal_fZDelta;
	return apThis;
}
}   // namespace ns_GroundPathRayValidator_ctor

// @f4 0x142557b70  bspathfinding/BSPathingNodeGenerator.cpp:517
namespace ns_GroundPathRayValidator_ValidateZDelta {
extern float fSmoothingStepHeight_uValue_str;  // default maximum Z step

struct BSPathSmootherPOV
{
	uint32_t eType;  // 00
	float x;         // 04
	float y;         // 08
	float z;         // 0C
};

class GroundPathRayValidator
{
public:
	virtual bool ValidateZDelta(const BSPathSmootherPOV& arParentPOV, const BSPathSmootherPOV& arThisPOV);

	float fMaxZStep;  // 08
};

// src: PC_PDB_2019 0x142557b70
bool GroundPathRayValidator::ValidateZDelta(const BSPathSmootherPOV& arParentPOV, const BSPathSmootherPOV& arThisPOV)
{
	const float dx = arThisPOV.x - arParentPOV.x;
	const float dy = arThisPOV.y - arParentPOV.y;
	const float dz = arThisPOV.z - arParentPOV.z;
	const float horiz = dy * dy + dx * dx;
	const float dzSq = dz * dz;
	const float step = (arThisPOV.eType == ::BSPathSmootherPOV::POV_TYPE_GOAL) ? fMaxZStep : fSmoothingStepHeight_uValue_str;
	const float slope = horiz * 2.0f * 2.0f;
	const float stepSq = step * step;
	const float allowed = (stepSq > slope) ? stepSq : slope;
	return allowed >= dzSq;
}
}   // namespace ns_GroundPathRayValidator_ValidateZDelta

// @f4 0x142557c10  bspathfinding/BSPathingNodeGenerator.cpp:551
extern const char WaterPathRayValidator_vftable[];

DispatchObject* WaterPathRayValidator_ctor(DispatchObject* self)
{
    self->dispatch = WaterPathRayValidator_vftable;
    return self;
}

// @f4 0x142557c30  bspathfinding/BSPathingNodeGenerator.cpp:563
class WaterPathRayValidator;

bool WaterPathRayValidator_ValidateZDelta(const WaterPathRayValidator*)
{
    return true;
}

// @f4 0x142557c40  bspathfinding/BSPathingNodeGenerator.cpp:574
class WaterPathRayValidator;

bool WaterPathRayValidator_ValidateCastResult(const WaterPathRayValidator*)
{
    return true;
}

// @f4 0x142557e00  bspathfinding/BSPathingNodeGenerator.cpp:274
namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_GenerateLocationsAndTangents {
class ScrapHeap;
class BSPathingNode;
struct BSFastNavmeshEdgeLocation;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool Insert(uint32_t index, const T& value);
    uint32_t Add(const T& value);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

typedef BSScrapArray<BSFastNavmeshEdgeLocation> EdgeLocations;
typedef BSScrapArray<BSPathingNode> PathNodes;

// Both callees append nodes with scaled tangents. Only the first also
// consults the heights of the triangles between the endpoints.
extern "C" bool GenerateFloatingLocationsAndTangents(const EdgeLocations&, PathNodes&, const NiPoint3&, float, float);
extern "C" bool GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(const EdgeLocations&, PathNodes&, const NiPoint3&, float, float);

class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    bool GenerateLocationsAndTangents();

    EdgeLocations locations;
    const BSFastNavmeshEdgeLocation& start;
    const BSFastNavmeshEdgeLocation& end;
    const NiPoint3& tangent;
    float tangentScale;
    bool checkTriangleHeights;
    float maxDeviation;
    PathNodes& nodes;
};

// src: PC_PDB_2019 0x142557e00
bool PathSmootherAddNodeForLargeZDeltaFunctor::GenerateLocationsAndTangents()
{
    bool generated = locations.size != 0;
    if (generated) {
        locations.Insert(0, start);
        locations.Add(end);
        if (checkTriangleHeights)
            generated = GenerateFloatingLocationsAndTangents(locations, nodes, tangent, maxDeviation, tangentScale);
        else
            generated = GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(locations, nodes, tangent, maxDeviation, tangentScale);
    }
    return generated;
}
}   // namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_GenerateLocationsAndTangents

// @f4 0x142558010  bspathfinding/BSPathingNodeGenerator.cpp:346
struct NiPoint3;

struct PathSmootherAddNodeForWaterPath {
    ScrapHeap* pIntersections;                              // +0x00
    uint32_t nIntersections;                           // +0x08
    uint32_t nIntersectionsCapacity;                   // +0x0c
    void* pAllocator;                                  // +0x10
    uint32_t nCount;                                   // +0x18
    uint32_t nUnk1c;                                   // +0x1c
    const BSFastNavmeshEdgeLocation* rStart;           // +0x20
    const BSFastNavmeshEdgeLocation* rEnd;             // +0x28
    const NiPoint3* rUnitDelta;                        // +0x30
    float fActorRadius;                                // +0x38
    float fMaxDistanceFromNavmesh;                     // +0x3c
    const NiPoint3* rPointOnPlane;                     // +0x40
    const NiPoint3* rPlaneNormal;                      // +0x48
    void* rOutNodes;                                   // +0x50

    bool GenerateLocationsAndTangents();
};

bool BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert(void* array, unsigned int index, const BSFastNavmeshEdgeLocation& element);
unsigned int BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(void* array, const BSFastNavmeshEdgeLocation& element);
bool GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(PathSmootherAddNodeForWaterPath* owner, void* outNodes, const NiPoint3* unitDelta, float maxDist, float actorRadius);

// src: PC_PDB_2019 0x142558010
bool PathSmootherAddNodeForWaterPath::GenerateLocationsAndTangents()
{
    bool bResult = (nCount != 0);
    if (bResult) {
        BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert(this, 0, *rStart);
        BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(this, *rEnd);
        bResult = GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(this, rOutNodes, rUnitDelta, fMaxDistanceFromNavmesh, fActorRadius);
    }
    return bResult;
}

// @f4 0x142558090  bspathfinding/BSPathingNodeGenerator.cpp:675
namespace ns_IPathingNodeGenerator_AddPathingNode {
// AddPathingNode: IPathingNodeGenerator, virtual function slot 1: adds a node for the given
// position to the generator's output; always succeeds.


struct PathNodeData
{
    PathNodeData* BSPathingLocation_ctor_BSFastNavmeshEdgeLocation();

    unsigned char data[0x30];
};

struct PathNodeSink
{
    void BSTArray_Add_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3(PathNodeData* a_node, PathPoint* a_position);
};

class IPathingNodeGenerator
{
public:
    virtual void Unk_00();
    virtual bool AddPathingNode(void* a_unused, const PathPoint* a_position);

    PathNodeSink* sink;
};

bool IPathingNodeGenerator::AddPathingNode(void* arLocation, const PathPoint* arTangent)
{
    PathPoint position;
    position.x = arTangent->x;
    position.y = arTangent->y;
    position.z = arTangent->z;
    PathNodeData node;
    sink->BSTArray_Add_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3(node.BSPathingLocation_ctor_BSFastNavmeshEdgeLocation(), &position);
    return true;
}
}   // namespace ns_IPathingNodeGenerator_AddPathingNode

// @f4 0x142558110  bspathfinding/BSPathingNodeGenerator.cpp:652
namespace ns_GenerateNodeForArcParameters_ctor {
struct GenerateNodeForArcParameters;

struct GenerateNodeForArcParameters
{
	float fMinThresholdAngle;
	unsigned int fMinThresholdRadius;
	float fMaxThresholdAngle;
	float fStepAngle;
};

extern float fminThresholdAngleC;
extern float fmaxThresholdAngleC;
extern float fstepAngleC;

GenerateNodeForArcParameters* GenerateNodeForArcParameters_ctor(GenerateNodeForArcParameters* apThis)
{
	float v0 = fminThresholdAngleC;
	float v1 = fmaxThresholdAngleC;
	apThis->fMinThresholdRadius = 0x42480000;
	apThis->fMinThresholdAngle = v0;
	float v2 = fstepAngleC;
	apThis->fMaxThresholdAngle = v1;
	apThis->fStepAngle = v2;
	return apThis;
}
}   // namespace ns_GenerateNodeForArcParameters_ctor

// @f4 0x142558150  bspathfinding/BSPathingNodeGenerator.cpp:694
namespace ns_GroundPathPathingNodeGenerator_ctor {
extern "C" void* GroundPathPathingNodeGenerator_vftable;

struct GroundPathPathingNodeGenerator {
    void* vtable;
    void* rOutNodes;
    void* rArcParameters;
    uint32_t fActorRadius;
    uint32_t fActorHeight;
    uint8_t bCanFloat;
};

struct BSPathingRequest {
    uint8_t unk00[0xc0];
    uint32_t ActorAttributes_fRadius;
    uint32_t ActorAttributes_fHeight;
    uint8_t unkC8[0x14];
    uint8_t ActorAttributes_ucTraversalFlags;
};

extern "C" GroundPathPathingNodeGenerator* GroundPathPathingNodeGenerator_ctor(GroundPathPathingNodeGenerator* self, const BSPathingRequest& arRequest, void* arArcParameters, void* arOutNodes)
{
    self->rOutNodes = arOutNodes;
    self->rArcParameters = arArcParameters;
    self->vtable = &GroundPathPathingNodeGenerator_vftable;
    self->fActorRadius = arRequest.ActorAttributes_fRadius;
    self->fActorHeight = arRequest.ActorAttributes_fHeight;
    self->bCanFloat = static_cast<uint8_t>((arRequest.ActorAttributes_ucTraversalFlags >> 3) & 1);
    return self;
}
}   // namespace ns_GroundPathPathingNodeGenerator_ctor

// @f4 0x142558190  bspathfinding/BSPathingNodeGenerator.cpp:705
namespace ns_GroundPathPathingNodeGenerator_GenerateNodesForArc {
struct A;
struct B;
struct C;
struct D;
struct Inner;

// src: reasoned name
struct Tag {};

// src: reasoned name
struct GroundPathPathingNodeGenerator {
    void* unknown000;
    Inner* inner;
    Extra* rArcParameters;
};

// Captured by reference.  src: reasoned name
struct Pack {
    Inner* inner;
    Tag* tag;
};

void GenerateNodesForArc_GroundNodeAndTangentModifyFunctor(A* a, B* b, C* c, D* d, Extra* extra, Pack* pack);

// Runs the worker with the context's parts captured.
void GroundPathPathingNodeGenerator_GenerateNodesForArc(GroundPathPathingNodeGenerator* context, A* arArc, B* arPOV, C* arEntryLocation, D* arExitLocation)
{
    Tag tag;
    Pack nodeAndTangentFunctor = { context->inner, &tag };
    GenerateNodesForArc_GroundNodeAndTangentModifyFunctor(arArc, arPOV, arEntryLocation, arExitLocation, context->rArcParameters, &nodeAndTangentFunctor);
}
}   // namespace ns_GroundPathPathingNodeGenerator_GenerateNodesForArc

// @f4 0x1425583f0  bspathfinding/BSPathingNodeGenerator.cpp:746
namespace ns_WaterPathPathingNodeGenerator_ctor {
struct WaterPathPathingNodeGenerator;
struct BSPathingRequest;
struct NiPoint3;
struct Arg4;

struct WaterPathPathingNodeGenerator
{
	void** pVtable;
	unsigned __int64 rOutNodes;
	unsigned __int64 rArcParameters;
	unsigned int fActorRadius;
	unsigned int fActorHeight;
	unsigned int PlaneOrigin_x;
	unsigned int PlaneOrigin_y;
	unsigned int PlaneOrigin_z;
	unsigned int PlaneNormal_x;
	unsigned int PlaneNormal_y;
	unsigned int PlaneNormal_z;
};

struct BSPathingRequest
{
	char pad00[0xc0];
	unsigned int ActorAttributes_fRadius;
	unsigned int ActorAttributes_fHeight;
};

struct NiPoint3
{
	unsigned int x;
	unsigned int y;
	unsigned int z;
};

struct Arg4
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* WaterPathPathingNodeGenerator_vftable[];

WaterPathPathingNodeGenerator* WaterPathPathingNodeGenerator_ctor(WaterPathPathingNodeGenerator* apThis, const BSPathingRequest& arRequest, unsigned __int64 arArcParameters, const NiPoint3& arPlaneOrigin, Arg4* arPlaneNormal, unsigned __int64 arOutNodes)
{
	apThis->rArcParameters = arArcParameters;
	apThis->rOutNodes = arOutNodes;
	apThis->pVtable = WaterPathPathingNodeGenerator_vftable;
	apThis->fActorRadius = arRequest.ActorAttributes_fRadius;
	apThis->fActorHeight = arRequest.ActorAttributes_fHeight;
	apThis->PlaneOrigin_x = arPlaneOrigin.x;
	apThis->PlaneOrigin_y = arPlaneOrigin.y;
	apThis->PlaneOrigin_z = arPlaneOrigin.z;
	apThis->PlaneNormal_x = arPlaneNormal->u0;
	apThis->PlaneNormal_y = arPlaneNormal->u4;
	apThis->PlaneNormal_z = arPlaneNormal->u8;
	return apThis;
}
}   // namespace ns_WaterPathPathingNodeGenerator_ctor

// @f4 0x142558520  bspathfinding/BSPathingNodeGenerator.cpp:777
uint64_t GenerateNodesForArc_WaterNodeAndTangentModifyFunctor(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void WaterPathPathingNodeGenerator_GenerateNodesForArc(uint64_t self, uint64_t arArc, uint64_t arPOV, uint64_t arEntryLocation, uint64_t arExitLocation)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    localState1.value1 = self + 0x20;
    localState1.value2 = self + 0x2c;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    localState2.value1 = value3;
    localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    GenerateNodesForArc_WaterNodeAndTangentModifyFunctor(arArc, arPOV, arEntryLocation, arExitLocation, value6, reinterpret_cast<uintptr_t>(&localState2));
    return;
}

// @f4 0x142558790  bspathfinding/BSPathingNodeGenerator.cpp:50
namespace ns_FindArcMidPoint {
enum ANGLE_DIRECTION
{
    AD_NONE = -1,
    AD_CCW = 0,
    AD_CW = 1,
    AD_COUNT = 2
};


struct AngleSinCos
{
    AngleSinCos(const AngleSinCos& arSinCos) : fCos(arSinCos.fCos), fSin(arSinCos.fSin) {}
    AngleSinCos(float afCos, float afSin) : fCos(afCos), fSin(afSin) {}
    AngleSinCos(float afAngle) : fCos(cosf(afAngle)), fSin(sinf(afAngle)) {}
    AngleSinCos() : fCos(0.0f), fSin(0.0f) {}

    AngleSinCos& operator=(const AngleSinCos& arSinCos)
    {
        fCos = arSinCos.fCos;
        fSin = arSinCos.fSin;
        return *this;
    }

    AngleSinCos operator+(const AngleSinCos& arOther) const
    {
        return AngleSinCos(fCos * arOther.fCos - fSin * arOther.fSin, fCos * arOther.fSin + fSin * arOther.fCos);
    }

    float fCos;
    float fSin;
};

struct AngleSinCosArc
{
    AngleSinCosArc(const AngleSinCosArc& arRange) : Start(arRange.Start), End(arRange.End), Dir(arRange.Dir) {}
    AngleSinCosArc(const AngleSinCos& arStart, const AngleSinCos& arEnd, ANGLE_DIRECTION aeDir) : Start(arStart), End(arEnd), Dir(aeDir) {}
    AngleSinCosArc() : Start(), End(), Dir(AD_NONE) {}

    float GetAngleLength() const;

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};





namespace BSPathSmootherRayCast
{
    bool SimpleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation& arArcStartLocation, const Sphere& arSphere,
                                       const AngleSinCosArc& arArc, BSFastNavmeshEdgeLocation& arOutLocation);
}

namespace
{
    // src: PC_PDB_2019 0x142558790
    bool FindArcMidPoint(const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc,
                         const BSFastNavmeshEdgeLocation& arArcStartLocation, AngleSinCos& arOutMidPointAngle,
                         BSFastNavmeshEdgeLocation& arOutMidPointLocation)
    {
        float fAngleLength = arArc.GetAngleLength();
        arOutMidPointAngle = arArc.Start + (arArc.Dir == AD_CCW ? AngleSinCos(fAngleLength * 0.5f) : AngleSinCos(fAngleLength * -0.5f));
        AngleSinCosArc midPointArc(arArc.Start, arOutMidPointAngle, arArc.Dir);
        return BSPathSmootherRayCast::SimpleCheckArcAgainstNavMesh(arArcStartLocation, arPOV.SphereData, midPointArc, arOutMidPointLocation);
    }
}
}   // namespace ns_FindArcMidPoint

// @f4 0x142558890  bspathfinding/BSPathingNodeGenerator.cpp:133
namespace ns_GenerateLocationsAndTangents {
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
  AlignedPoint(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct BSNavmesh;
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned i) const {
    const T *entry = static_cast<T *>(data);
    return entry[i];
  }
};
struct NavLocation {
  BSNavmesh *mesh;
  unsigned short triangle;
  __declspec(align(8)) int edge;
  __declspec(align(8)) NiPoint3 position;
};
struct PathSequence {
  void *owner;
  PathArray<NavLocation> steps;
};
struct PathingLocation {
  NiPoint3 position;
  void *meshInfo, *meshes, *cell;
  unsigned short triangle, flags;
};
struct Waypoints;
extern float BSNavmeshMath_DistanceFromLine(const AlignedPoint &, const AlignedPoint &,
                           const AlignedPoint &);
extern PathingLocation *BSPathingLocation_ctor_BSFastNavmeshEdgeLocation(PathingLocation *, const NavLocation &);
extern void BSTArray_Add_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3(Waypoints *, PathingLocation *, const NiPoint3 &);

bool GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(const PathSequence &arEdgeLocations, Waypoints *arOutNodes,
                   const NiPoint3 &arUnitDelta, float afMaxDistFromSlope, float afDefaultTangentLength) {
  bool valid = arEdgeLocations.steps.size > 2;
  if (valid) {
    unsigned start = 0, end = 2;
    while (end < arEdgeLocations.steps.size) {
      bool split = false;
      const NavLocation &a = arEdgeLocations.steps[start];
      const NavLocation &b = arEdgeLocations.steps[end];
      for (unsigned i = start + 1; i < end && !split; ++i) {
        split = BSNavmeshMath_DistanceFromLine(arEdgeLocations.steps[i].position, a.position, b.position) >= afMaxDistFromSlope;
      }
      if (split) {
        PathingLocation location;
        NiPoint3 offset = arUnitDelta * afDefaultTangentLength;
        BSTArray_Add_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3(arOutNodes, BSPathingLocation_ctor_BSFastNavmeshEdgeLocation(&location, arEdgeLocations.steps[end - 1]),
                      offset);
        start = end - 1;
        end = start + 2;
      } else {
        ++end;
      }
    }
  }
  return valid;
}
}   // namespace ns_GenerateLocationsAndTangents

// @f4 0x142558ae0  bspathfinding/BSPathingNodeGenerator.cpp:183
namespace ns_GenerateFloatingLocationsAndTangents {
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
  AlignedPoint(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct BSNavmeshTriangle {
  unsigned short vertices[3], neighbors[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
};
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned i) const {
    const T *entry = static_cast<T *>(data);
    return entry[i];
  }
};
struct BSNavmesh {
  virtual ~BSNavmesh();
  unsigned references;
  PathArray<NiPoint3> vertices;
  PathArray<BSNavmeshTriangle> triangles;
};
struct NavLocation {
  BSNavmesh *mesh;
  unsigned short triangle;
  __declspec(align(8)) int edge;
  __declspec(align(8)) NiPoint3 position;
  const BSNavmeshTriangle *face() const {
    return mesh ? &mesh->triangles[triangle] : 0;
  }
};
struct PathSequence {
  void *owner;
  PathArray<NavLocation> steps;
};
struct PathingLocation {
  NiPoint3 position;
  void *meshInfo, *meshes, *cell;
  unsigned short triangle, flags;
};
struct Waypoints;
extern float BSNavmeshMath_DistanceFromLine(const AlignedPoint &, const AlignedPoint &,
                           const AlignedPoint &);
extern PathingLocation *BSPathingLocation_ctor_BSFastNavmeshEdgeLocation(PathingLocation *, const NavLocation &);
extern void BSTArray_Add_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3(Waypoints *, PathingLocation *, const NiPoint3 &);

bool GenerateFloatingLocationsAndTangents(const PathSequence &arEdgeLocations, Waypoints *arOutNodes,
                   const NiPoint3 &arUnitDelta, float afMaxDistFromSlope, float afDefaultTangentLength) {
  bool valid = arEdgeLocations.steps.size > 2;
  if (valid) {
    unsigned start = 0, end = 2;
    while (end < arEdgeLocations.steps.size) {
      bool split = false;
      const NavLocation &a = arEdgeLocations.steps[start], &b = arEdgeLocations.steps[end];
      const BSNavmeshTriangle *first = a.face(), *last = b.face();
      float startHeight = first ? first->height : FLT_MAX;
      float endHeight = last ? last->height : FLT_MAX;
      float height = startHeight > endHeight ? startHeight : endHeight;
      for (unsigned i = start + 1; i < end && !split; ++i) {
        const NavLocation &mid = arEdgeLocations.steps[i];
        const BSNavmeshTriangle *face = mid.face();
        split =
            BSNavmeshMath_DistanceFromLine(mid.position, a.position, b.position) >= afMaxDistFromSlope ||
            (face && height > face->height);
      }
      if (split) {
        PathingLocation location;
        NiPoint3 offset = arUnitDelta * afDefaultTangentLength;
        BSTArray_Add_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3(arOutNodes, BSPathingLocation_ctor_BSFastNavmeshEdgeLocation(&location, arEdgeLocations.steps[end - 1]),
                      offset);
        start = end - 1;
        end = start + 2;
      } else {
        ++end;
      }
    }
  }
  return valid;
}
}   // namespace ns_GenerateFloatingLocationsAndTangents

// @f4 0x142558de0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3 {
struct Tag {};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" int BSTArrayBase_AddUninitialized(void*, void*, int, int);
extern "C" void* BSPathingLocation_ctor_2(void*, void*);
extern "C" void* BSPathingLocation_dtor(void*);
extern "C" void* BSPathingNode_ctor_BSPathingLocation_NiPoint3(void*, void*, void*);

int BSTArray_Add_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3(Object* apArg1, void* aP0, Object2* aP1, Tag)
{
    StackObj30 tmp;
    unsigned char tmp2[48];
    StackObj20 tmp3;
    int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m18, &tmp, value, 0x48);
    tmp.m0 = BSTArrayBase_IAllocatorFunctor_vftable;
    void* value8 = aP1;
    if (result != -1)
    {
        float value3 = aP1->m4;
        tmp3.m0 = aP1->m0;
        float value4 = aP1->m8;
        tmp3.m4 = value3;
        tmp3.m8 = value4;
        void* result2 = BSPathingLocation_ctor_2(tmp2, aP0);
        void* entry = (uint8_t*)apArg1->m8 + (uint64_t)result * 72;
        if (entry != 0)
        {
            BSPathingNode_ctor_BSPathingLocation_NiPoint3(entry, result2, &tmp3);
        }
        BSPathingLocation_dtor(result2);
        value8 = result2;
    }
    BSPathingLocation_dtor(aP0);
    return result;
}
}   // namespace ns_BSTArray_Add_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3

// @f4 0x1425598f0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator {

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& rhs)
        : pNavMesh(rhs.pNavMesh), usTriangle(rhs.usTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned, unsigned, P);
};

template<> template<>
// src: PC_PDB_2019 0x1425598f0
void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<const BSFastNavmeshEdgeLocation&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFastNavmeshEdgeLocation& aP0) {
    BSFastNavmeshEdgeLocation* next = static_cast<BSFastNavmeshEdgeLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshEdgeLocation(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator

// @f4 0x142559a70  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3 {
struct Elem
{
    char data[0x48];
};

struct Source;

void BSPathingNode_ctor_BSPathingLocation_NiPoint3(Elem* element, Source* source, Extra* extra);
void BSPathingLocation_dtor(Source* source);

struct Container
{
    char pad[8];
    Elem* elements;   // 0x08

    void BSTArray_ConstructItems_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3(uint32_t index, uint32_t count, Source* source, Extra* extra);
};

void Container::BSTArray_ConstructItems_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3(uint32_t aiStartIndex, uint32_t aiCount, Source* aP0, Extra* aP1)
{
    Elem* p = &elements[aiStartIndex];
    if (aiCount != 0)
    {
        uint64_t i = aiCount;
        do
        {
            if (p)
                BSPathingNode_ctor_BSPathingLocation_NiPoint3(p, aP0, aP1);
            ++p;
            --i;
        } while (i != 0);
    }
    BSPathingLocation_dtor(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3

// @f4 0x142559c40  bspathfinding/BSPathingNodeGenerator.cpp:597
namespace ns_GenerateNodesForArc_WaterNodeAndTangentModifyFunctor {
// src: PC_PDB_2019 (enum key)
enum ANGLE_DIRECTION
{
};

// src: PC_PDB_2019 (layout); GetAngleLength 0x1424d5350
struct AngleSinCosArc
{
    float GetAngleLength() const;

    AngleSinCos Start;          // 00
    AngleSinCos End;            // 08
    ANGLE_DIRECTION Dir;        // 10
};





// src: PC_PDB_2019 (anonymous-namespace NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor>; its operator() is 0x14255a570)
class NodeAndTangentFunctor
{
public:
    bool NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call(const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir, const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arLocation) const;
};

// src: PC_PDB_2019 anonymous-namespace FindArcMidPoint and IterateOverArc<NodeAndTangentFunctor<...> > (addresses only: the
// anonymous namespace names cannot be spelled here)
bool FindArcMidPoint(const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc, const BSFastNavmeshEdgeLocation& arEntryLocation, AngleSinCos& arMidPointAngle, BSFastNavmeshEdgeLocation& arMidPointLocation);
bool IterateOverArc_NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor(NodeAndTangentFunctor& arFunctor, const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc, const BSFastNavmeshEdgeLocation& arEntryLocation, const BSFastNavmeshEdgeLocation& arExitLocation, float afStepAngle);

// src: PC_PDB_2019 0x142559c40 (anonymous-namespace GenerateNodesForArc<NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor> >)
bool GenerateNodesForArc_WaterNodeAndTangentModifyFunctor(const AngleSinCosArc& arArc, const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arEntryLocation,
                   const BSFastNavmeshEdgeLocation& arExitLocation, const GenerateNodeForArcParameters& arParameters,
                   NodeAndTangentFunctor& arNodeAndTangentFunctor)
{
    const float fAngleLength = arArc.GetAngleLength();
    bool bResult;
    // Q14: the radius test spelled !(threshold >= radius) gives the game's comiss threshold, radius / jb
    if ((fAngleLength > arParameters.fMinThresholdAngle && !(arParameters.fMinThresholdRadius >= arPOV.SphereData.fRadius))
        || fAngleLength > arParameters.fMaxThresholdAngle)
    {
        bResult = IterateOverArc_NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor(arNodeAndTangentFunctor, arPOV, arArc, arEntryLocation, arExitLocation, arParameters.fStepAngle);
    }
    else
    {
        AngleSinCos midPointAngle;
        BSFastNavmeshEdgeLocation midPointLocation;
        bResult = FindArcMidPoint(arPOV, arArc, arEntryLocation, midPointAngle, midPointLocation);
        if (bResult)
            arNodeAndTangentFunctor.NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call(midPointAngle, arArc.Dir, arPOV, midPointLocation);
    }
    return bResult;
}
}   // namespace ns_GenerateNodesForArc_WaterNodeAndTangentModifyFunctor

// @f4 0x142559d20  bspathfinding/BSPathingNodeGenerator.cpp:631
namespace ns_GenerateNodesForSegment_PathSmootherAddNodeForLargeZDeltaFunctor {





template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    bool Insert(uint32_t index, const T& item);
};

class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator> Intersections;
    const BSFastNavmeshEdgeLocation& rStart;
    const BSFastNavmeshEdgeLocation& rEnd;
    const NiPoint3& rUnitDelta;
    float fActorRadius;
    bool bCanFloat;
    float fMaxDistanceFromNavmesh;
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& rOutNodes;
};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& exitLoc, const NiPoint3& entryPos)
        : exitLocation(&exitLoc), entryPosition(&entryPos) {}

    template <class FindFunctor, class AddFunctor>
    bool Cast(FindFunctor& findFunctor, AddFunctor& addFunctor, BSFastNavmeshEdgeLocation& ignoreLoc);

    const BSFastNavmeshEdgeLocation* exitLocation;
    const NiPoint3* entryPosition;
};

bool GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(
    const BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>& intersections,
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& outNodes,
    const NiPoint3& unitDelta,
    float maxDistanceFromNavmesh,
    float actorRadius);

bool GenerateFloatingLocationsAndTangents(
    const BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>& intersections,
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& outNodes,
    const NiPoint3& unitDelta,
    float maxDistanceFromNavmesh,
    float actorRadius);

bool GenerateNodesForSegment_PathSmootherAddNodeForLargeZDeltaFunctor(
    const BSFastNavmeshEdgeLocation& arExitLocation,
    const BSFastNavmeshEdgeLocation& arEntryLocation,
    PathSmootherAddNodeForLargeZDeltaFunctor& arAddNodeFunctor)
{
    FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
    BSNavmeshRaycast rayCast(arExitLocation, arEntryLocation.Location);
    BSFastNavmeshEdgeLocation ignoreLoc;
    rayCast.Cast(findMatchingEdgeFunctor, arAddNodeFunctor, ignoreLoc);

    bool hasIntersections = arAddNodeFunctor.Intersections.size != 0;
    if (hasIntersections) {
        arAddNodeFunctor.Intersections.Insert(0, arAddNodeFunctor.rStart);
        arAddNodeFunctor.Intersections.Add(arAddNodeFunctor.rEnd);
        if (arAddNodeFunctor.bCanFloat) {
            hasIntersections = GenerateFloatingLocationsAndTangents(
                arAddNodeFunctor.Intersections,
                arAddNodeFunctor.rOutNodes,
                arAddNodeFunctor.rUnitDelta,
                arAddNodeFunctor.fMaxDistanceFromNavmesh,
                arAddNodeFunctor.fActorRadius);
        } else {
            hasIntersections = GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(
                arAddNodeFunctor.Intersections,
                arAddNodeFunctor.rOutNodes,
                arAddNodeFunctor.rUnitDelta,
                arAddNodeFunctor.fMaxDistanceFromNavmesh,
                arAddNodeFunctor.fActorRadius);
        }
    }
    return hasIntersections;
}
}   // namespace ns_GenerateNodesForSegment_PathSmootherAddNodeForLargeZDeltaFunctor

// @f4 0x142559db0  bspathfinding/BSPathingNodeGenerator.cpp:631
namespace ns_GenerateNodesForSegment_PathSmootherAddNodeForWaterPath {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    void* m30;
    float m38;
    float m3c;
    uint8_t pad40[0x10];
    void* m50;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern "C" void* GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(void*, void*, void*, float, float);
extern "C" void* BSNavmeshRaycast_Cast_PathSmootherAddNodeForWaterPath(void*, void*, void*, void*);
extern "C" void* BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(void*, void*);
extern "C" void* BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert(void*, int, void*);

void GenerateNodesForSegment_PathSmootherAddNodeForWaterPath(void* apArg1, Object* arEntryLocation, Object2* arAddNodeFunctor)
{
    StackObj30 rayCast;
    unsigned char ignoreLoc[48];
    __int64 tmp3;
    rayCast.m0 = apArg1;
    rayCast.m8 = &arEntryLocation->m18;
    BSNavmeshRaycast_Cast_PathSmootherAddNodeForWaterPath(&rayCast, &tmp3, arAddNodeFunctor, ignoreLoc);
    bool notEmpty = arAddNodeFunctor->m18 != 0;
    if (notEmpty & notEmpty)
    {
        BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert(arAddNodeFunctor, 0, arAddNodeFunctor->m20);
        BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(arAddNodeFunctor, arAddNodeFunctor->m28);
        GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(arAddNodeFunctor, arAddNodeFunctor->m50, arAddNodeFunctor->m30, arAddNodeFunctor->m3c, arAddNodeFunctor->m38);
    }
}
}   // namespace ns_GenerateNodesForSegment_PathSmootherAddNodeForWaterPath

// @f4 0x142559e30  bspathfinding/BSPathingNodeGenerator.cpp:71
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_IterateOverArc_NodeAndTangentFunctor_GroundNodeAndTangentModifyFunctor {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSNavmesh;

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& handle)
        : pNavmesh(handle.pNavmesh), usTriangle(handle.usTriangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& handle) {
        pNavmesh = handle.pNavmesh;
        usTriangle = handle.usTriangle;
        return *this;
    }

    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

// src: PC_PDB_2019 (AngleSinCos: fCos, fSin). The copy constructor is a user one: the kept
// BSTArray<AngleSinCosArc>::Add<AngleSinCos,AngleSinCos,ANGLE_DIRECTION> (0x1424d16b0) takes its by-value AngleSinCos
// arguments by address (not trivially copyable) and copies them member by member.
struct AngleSinCos {
    AngleSinCos() {}
    AngleSinCos(float cos, float sin) : fCos(cos), fSin(sin) {}
    AngleSinCos(const AngleSinCos& o) : fCos(o.fCos), fSin(o.fSin) {}
    AngleSinCos operator+(const AngleSinCos& rhs) const {
        return AngleSinCos(fCos * rhs.fCos - fSin * rhs.fSin, fSin * rhs.fCos + fCos * rhs.fSin);
    }
    AngleSinCos& operator+=(const AngleSinCos& rhs) {
        float cos = fCos;
        float sin = fSin;
        fCos = cos * rhs.fCos - sin * rhs.fSin;
        fSin = sin * rhs.fCos + cos * rhs.fSin;
        return *this;
    }

    float fCos;
    float fSin;
};

enum ANGLE_DIRECTION {
    ANGLE_DIRECTION_LEFT = 0,
    ANGLE_DIRECTION_RIGHT = 1
};

struct Sphere {
    NiPoint3 Center;
    float fRadius;
};

struct BSPathSmootherPOV {
    uint32_t eType;
    Sphere SphereData;
};

class BSNavmeshInfo;
class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray;

class BSPathingLocation {
public:
    BSPathingLocation(const BSFastNavmeshEdgeLocation& arLocation);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};


class BSPathingNode {
public:
    ~BSPathingNode();

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spAction;
    NiPoint3 Tangent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A, class B>
    uint32_t Add(A a, B b);

    T& back() {
        T* entries = static_cast<T*>(this->data);
        return entries[size - 1];
    }
    void pop_back() {
        back().~T();
        --size;
    }
};

namespace {

struct GroundNodeAndTangentModifyFunctor {
    bool operator()(BSPathingNode&) const { return true; }
};

template <class Modify>
struct NodeAndTangentFunctor {
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& rNodes;
    Modify& rModify;

    bool operator()(const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir,
                    const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arLocation) const
    {
        BSFastNavmeshEdgeLocation newNodeLocation(arLocation);
        NiPoint3 tangent;
        tangent.z = NiPoint3::ZERO.z;
        if (aeDir == ANGLE_DIRECTION_LEFT) {
            tangent.x = -arAngle.fSin;
            tangent.y = arAngle.fCos;
        } else {
            tangent.x = arAngle.fSin;
            tangent.y = -arAngle.fCos;
        }
        tangent *= arPOV.SphereData.fRadius * 3.0f;
        rNodes.Add(BSPathingLocation(newNodeLocation), tangent);
        bool accepted = rModify(rNodes.back());
        if (!accepted)
            rNodes.pop_back();
        return accepted;
    }
};

}

// src: PC_PDB_2019 (AngleSinCosArc: Start, End, Dir); the (AngleSinCos, AngleSinCos, ANGLE_DIRECTION) constructor is the
// one the map's BSTArray<AngleSinCosArc>::Add/ConstructItems<AngleSinCos,AngleSinCos,ANGLE_DIRECTION> use
struct AngleSinCosArc {

    AngleSinCosArc(AngleSinCos aStart, AngleSinCos aEnd, ANGLE_DIRECTION aeDir) : Start(aStart), End(aEnd), Dir(aeDir) {}
    float GetAngleLength() const;

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};

namespace BSPathSmootherRayCast {
bool SimpleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation& arStartLocation, const Sphere& arSphere,
                                  const AngleSinCosArc& arArc, BSFastNavmeshEdgeLocation& arEndLocation);
}

namespace {

template <class Functor>
bool IterateOverArc(Functor& arFunctor, const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc,
                    const BSFastNavmeshEdgeLocation& arEntryLocation,
                    const BSFastNavmeshEdgeLocation& arExitLocation, float afStepAngle);

// src: PC_PDB_2019 0x142559e30
template <>
bool IterateOverArc<NodeAndTangentFunctor<GroundNodeAndTangentModifyFunctor> >(
    NodeAndTangentFunctor<GroundNodeAndTangentModifyFunctor>& arFunctor, const BSPathSmootherPOV& arPOV,
    const AngleSinCosArc& arArc, const BSFastNavmeshEdgeLocation& arEntryLocation,
    const BSFastNavmeshEdgeLocation& arExitLocation, float afStepAngle)
{
    bool bResult = true;
    arFunctor(arArc.Start, arArc.Dir, arPOV, arEntryLocation);

    float fArcLength = arArc.GetAngleLength();
    if (fArcLength > afStepAngle) {
        uint32_t uiSteps = (uint32_t)(fArcLength / afStepAngle);
        float fStep;
        if (arArc.Dir == ANGLE_DIRECTION_LEFT)
            fStep = fArcLength / (uiSteps + 1);
        else
            fStep = -(fArcLength / (uiSteps + 1));
        // Q14: the step is filled member by member and the arc start copied into a local first (the PDB lists only the
        // stack locals); built with the (cos, sin) constructor, or with arArc.Start used directly, VS2012 defines the
        // rotation products in another order (8 and 26 rows)
        AngleSinCos stepAngle;
        stepAngle.fCos = cosf(fStep);
        stepAngle.fSin = sinf(fStep);

        BSFastNavmeshEdgeLocation currentLocation(arEntryLocation);
        AngleSinCos startAngle(arArc.Start);
        AngleSinCosArc currentArc(startAngle, startAngle + stepAngle, arArc.Dir);

        for (uint32_t i = 0; i < uiSteps && bResult; ++i) {
            BSFastNavmeshEdgeLocation newNodeLocation;
            bResult = BSPathSmootherRayCast::SimpleCheckArcAgainstNavMesh(currentLocation, arPOV.SphereData,
                                                                         currentArc, newNodeLocation);
            if (bResult) {
                arFunctor(currentArc.End, arArc.Dir, arPOV, newNodeLocation);
                currentArc.Start += stepAngle;
                currentLocation = newNodeLocation;
            }
            currentArc.End += stepAngle;
        }
    }

    if (bResult)
        arFunctor(arArc.End, arArc.Dir, arPOV, arExitLocation);
    return bResult;
}

}
}   // namespace ns_IterateOverArc_NodeAndTangentFunctor_GroundNodeAndTangentModifyFunctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14255a170  bspathfinding/BSPathingNodeGenerator.cpp:71
namespace ns_IterateOverArc_NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor {
// src: PC_PDB_2019 0x14255a170
enum ANGLE_DIRECTION
{
    COUNTERCLOCKWISE,
    CLOCKWISE
};

struct AngleSinCos
{
    float cosAngle;
    float sinAngle;

    AngleSinCos(float cosine, float sine) : cosAngle(cosine), sinAngle(sine) {}

    AngleSinCos(const AngleSinCos& other) : cosAngle(other.cosAngle), sinAngle(other.sinAngle) {}

    AngleSinCos& operator=(const AngleSinCos& other)
    {
        cosAngle = other.cosAngle;
        sinAngle = other.sinAngle;
        return *this;
    }

    AngleSinCos() {}

    AngleSinCos operator+(const AngleSinCos& step) const
    {
        AngleSinCos result;
        result.cosAngle = cosAngle * step.cosAngle - sinAngle * step.sinAngle;
        result.sinAngle = cosAngle * step.sinAngle + sinAngle * step.cosAngle;
        return result;
    }

    void Advance(const AngleSinCos& step)
    {
        const float oldCosine = cosAngle;
        cosAngle = cosAngle * step.cosAngle - sinAngle * step.sinAngle;
        sinAngle = oldCosine * step.sinAngle + sinAngle * step.cosAngle;
    }

    void Rotate(const AngleSinCos& step)
    {
        const float originalCosine = cosAngle;
        cosAngle = cosAngle * step.cosAngle - sinAngle * step.sinAngle;
        sinAngle *= step.cosAngle;
        sinAngle += originalCosine * step.sinAngle;
    }
};

struct AngleSinCosArc
{
    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;


    AngleSinCosArc(const AngleSinCos& start, const AngleSinCos& end, ANGLE_DIRECTION direction)
        : Start(start), End(end), Dir(direction)
    {
    }

    float GetAngleLength() const;
};


struct BSFastNavmeshEdgeHandle
{
    const BSNavmesh* navmesh;
    unsigned short triangleIndex;
    __declspec(align(8)) unsigned int edgeIndex;

    BSFastNavmeshEdgeHandle() {}

    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other)
        : navmesh(other.navmesh), triangleIndex(other.triangleIndex), edgeIndex(other.edgeIndex)
    {
    }

    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& other)
    {
        navmesh = other.navmesh;
        triangleIndex = other.triangleIndex;
        edgeIndex = other.edgeIndex;
        return *this;
    }
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;
};



namespace BSPathSmootherRayCast
{
bool SimpleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation& location,
                                 const Sphere& sphere, const AngleSinCosArc& arc,
                                 BSFastNavmeshEdgeLocation& result);
}

namespace
{
struct WaterNodeAndTangentModifyFunctor;

template <class ModifyFunctor>
struct NodeAndTangentFunctor;
}

typedef NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor> WaterNodeAndTangentFunctor;
void NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call(WaterNodeAndTangentFunctor& functor, const AngleSinCos& angle,
                   ANGLE_DIRECTION direction, const BSPathSmootherPOV& pov,
                   const BSFastNavmeshEdgeLocation& location);

namespace
{
// src: PC_PDB_2019 0x14255a170
template <class Functor>
bool IterateOverArc(Functor& arFunctor, const BSPathSmootherPOV& arPOV,
                    const AngleSinCosArc& arArc,
                    const BSFastNavmeshEdgeLocation& arEntryLocation,
                    const BSFastNavmeshEdgeLocation& arExitLocation, float afStepAngle)
{
    bool success = true;
    NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call(arFunctor, arArc.Start, arArc.Dir, arPOV, arEntryLocation);
    float angleLength = arArc.GetAngleLength();
    if (angleLength > afStepAngle)
    {
        unsigned int stepCount = static_cast<unsigned int>(angleLength / afStepAngle);
        float stepAngle = arArc.Dir == COUNTERCLOCKWISE
                              ? angleLength / static_cast<float>(stepCount + 1)
                              : -(angleLength / static_cast<float>(stepCount + 1));
        float cosine = cosf(stepAngle);
        AngleSinCos step(cosine, sinf(stepAngle));
        BSFastNavmeshEdgeLocation currentLocation = arEntryLocation;
        AngleSinCosArc currentArc(arArc.Start, arArc.Start + step, arArc.Dir);
        for (unsigned int index = 0; index < stepCount && success; ++index)
        {
            BSFastNavmeshEdgeLocation newNodeLocation;
            success = BSPathSmootherRayCast::SimpleCheckArcAgainstNavMesh(
                currentLocation, arPOV.SphereData, currentArc, newNodeLocation);
            if (success)
            {
                NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call(arFunctor, currentArc.End, arArc.Dir, arPOV, newNodeLocation);
                currentArc.Start.Rotate(step);
                currentLocation = newNodeLocation;
            }
            currentArc.End.Advance(step);
        }
    }
    if (success)
        NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call(arFunctor, arArc.End, arArc.Dir, arPOV, arExitLocation);
    return success;
}

template bool IterateOverArc(WaterNodeAndTangentFunctor&, const BSPathSmootherPOV&,
                             const AngleSinCosArc&, const BSFastNavmeshEdgeLocation&,
                             const BSFastNavmeshEdgeLocation&, float);
}
}   // namespace ns_IterateOverArc_NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor

// @f4 0x14255a450
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void PathSmootherAddNodeForWaterPath_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::PathSmootherAddNodeForWaterPath_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}

// @f4 0x14255a7c0
namespace ns_GroundPathPathingNodeGenerator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathingNodeGenerator, vtable slot 0 is its scalar deleting destructor)
class IPathingNodeGenerator
{
public:
	virtual ~IPathingNodeGenerator() {}

	void* GroundPathPathingNodeGenerator_scalar_deleting_dtor(unsigned int flags);
};

void* IPathingNodeGenerator::GroundPathPathingNodeGenerator_scalar_deleting_dtor(unsigned int flags)
{
	this->IPathingNodeGenerator::~IPathingNodeGenerator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_GroundPathPathingNodeGenerator_scalar_deleting_dtor

// @f4 0x14255a810
namespace ns_GroundPathRayValidator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISmoothingRayValidator, vtable slot 0 is its scalar deleting destructor)
class ISmoothingRayValidator
{
public:
	virtual ~ISmoothingRayValidator() {}

	void* GroundPathRayValidator_scalar_deleting_dtor(unsigned int flags);
};

void* ISmoothingRayValidator::GroundPathRayValidator_scalar_deleting_dtor(unsigned int flags)
{
	this->ISmoothingRayValidator::~ISmoothingRayValidator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_GroundPathRayValidator_scalar_deleting_dtor

// @f4 0x14255a860
namespace ns_IPathingNodeGenerator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathingNodeGenerator, vtable slot 0 is its scalar deleting destructor)
class IPathingNodeGenerator
{
public:
	virtual ~IPathingNodeGenerator() {}

	void* IPathingNodeGenerator_scalar_deleting_dtor(unsigned int flags);
};

void* IPathingNodeGenerator::IPathingNodeGenerator_scalar_deleting_dtor(unsigned int flags)
{
	this->IPathingNodeGenerator::~IPathingNodeGenerator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IPathingNodeGenerator_scalar_deleting_dtor

// @f4 0x14255a8b0
namespace ns_ISmoothingRayValidator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISmoothingRayValidator, vtable slot 0 is its scalar deleting destructor)
class ISmoothingRayValidator
{
public:
	virtual ~ISmoothingRayValidator() {}

	void* ISmoothingRayValidator_scalar_deleting_dtor(unsigned int flags);
};

void* ISmoothingRayValidator::ISmoothingRayValidator_scalar_deleting_dtor(unsigned int flags)
{
	this->ISmoothingRayValidator::~ISmoothingRayValidator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ISmoothingRayValidator_scalar_deleting_dtor

// @f4 0x14255a900
namespace ns_WaterPathPathingNodeGenerator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathingNodeGenerator, vtable slot 0 is its scalar deleting destructor)
class IPathingNodeGenerator
{
public:
	virtual ~IPathingNodeGenerator() {}

	void* WaterPathPathingNodeGenerator_scalar_deleting_dtor(unsigned int flags);
};

void* IPathingNodeGenerator::WaterPathPathingNodeGenerator_scalar_deleting_dtor(unsigned int flags)
{
	this->IPathingNodeGenerator::~IPathingNodeGenerator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_WaterPathPathingNodeGenerator_scalar_deleting_dtor

// @f4 0x14255a950
namespace ns_WaterPathRayValidator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISmoothingRayValidator, vtable slot 0 is its scalar deleting destructor)
class ISmoothingRayValidator
{
public:
	virtual ~ISmoothingRayValidator() {}

	void* WaterPathRayValidator_scalar_deleting_dtor(unsigned int flags);
};

void* ISmoothingRayValidator::WaterPathRayValidator_scalar_deleting_dtor(unsigned int flags)
{
	this->ISmoothingRayValidator::~ISmoothingRayValidator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_WaterPathRayValidator_scalar_deleting_dtor

// @f4 0x14255aa30  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert {
struct Object;
struct BSFastNavmeshEdgeLocation;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct BSFastNavmeshEdgeLocation
{
    BSNavmesh* pNavMesh; // +0x0
    unsigned short usTriangle; // +0x8
    uint8_t pada[0x6];
    int iEdgeIndex; // +0x10
    uint8_t pad14[0x4];
    int Location_x; // +0x18
    int Location_y; // +0x1c
    int Location_z; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
unsigned char BSTArrayBase_InsertUninitialized(void*, void*, void*, int, int, int);

int BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert(Object* apArg1, int aiIndex, BSFastNavmeshEdgeLocation* aValue)
{
    StackObj30 tmp;
    int value = apArg1->m10;
    void* value2 = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    unsigned char result = BSTArrayBase_InsertUninitialized(&apArg1->m18, &tmp, value2, value, aiIndex, 0x28);
    if (result != 0 && ((uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)aiIndex) * 5) * 8) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)aiIndex) * 5) * 8);
        sub->m0 = aValue->pNavMesh;
        sub->m8 = aValue->usTriangle;
        sub->m10 = aValue->iEdgeIndex;
        sub->m18 = aValue->Location_x;
        sub->m1c = aValue->Location_y;
        sub->m20 = aValue->Location_z;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Insert

// @f4 0x14255aae0  bscore/BSTArray.inl:1173
void BSPathingNode_dtor(void* item);  // destroys one 0x48-byte item

struct Item {
    char bytes[0x48];
};

struct Array {
    void* unused0;
    Item* data;
    void* unused10;
    uint32_t count;
};

// Removes the last 0x48-byte item of the array: destroys it with BSPathingNode_dtor, then lowers the count.
void BSTArray_BSPathingNode_BSScrapArrayAllocator_RemoveLast(Array* array)
{
    BSPathingNode_dtor(&array->data[array->count - 1]);
    --array->count;
}

// @f4 0x142b3fff0  bscore/bscoremath.h:47
extern float DEG_1_BSPathingNodeGenerator;
extern float real_41700000;
extern float DEG_15_BSPathingNodeGenerator;

void init_DEG_15_BSPathingNodeGenerator()
{
	DEG_15_BSPathingNodeGenerator = real_41700000 * DEG_1_BSPathingNodeGenerator;
}

// @f4 0x142b40010  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSPathingNodeGenerator;
extern float DEG_1_BSPathingNodeGenerator;

void init_DEG_1_BSPathingNodeGenerator()
{
    DEG_1_BSPathingNodeGenerator = DEG_TO_RAD_BSPathingNodeGenerator;
}

// @f4 0x142b40030  bspathfinding/MovementDefines.h:247
extern float DEG_15_BSPathingNodeGenerator;
extern float fMaxAngleToConsiderForwardC_BSPathingNodeGenerator;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingNodeGenerator()
{
    fMaxAngleToConsiderForwardC_BSPathingNodeGenerator = DEG_15_BSPathingNodeGenerator;
}

// @f4 0x142b400c0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BSPathingNodeGenerator;
extern float fSmallAngleS_BSPathingNodeGenerator;

void init_Movement_Constants_fSmallAngleS_BSPathingNodeGenerator()
{
    fSmallAngleS_BSPathingNodeGenerator = DEG_1_BSPathingNodeGenerator;
}

// @f4 0x142b400e0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BSPathingNodeGenerator;
extern float fSmallAngleSpeedS_BSPathingNodeGenerator;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathingNodeGenerator()
{
    fSmallAngleSpeedS_BSPathingNodeGenerator = DEG_1_BSPathingNodeGenerator;
}

// @f4 0x142b40170  bspathfinding/BSPathingNodeGenerator.cpp:37
extern float DEG_TO_RAD_BSPathingNodeGenerator;
extern float fmaxThresholdAngleC;

// Derives one global setting from another at startup.
void init_fmaxThresholdAngleC()
{
    fmaxThresholdAngleC = DEG_TO_RAD_BSPathingNodeGenerator * 120.0f;
}

// @f4 0x142b40190  bspathfinding/BSPathingNodeGenerator.cpp:36
extern float DEG_TO_RAD_BSPathingNodeGenerator;
extern float fminThresholdAngleC;

// Derives one global setting from another at startup.
void init_fminThresholdAngleC()
{
    fminThresholdAngleC = DEG_TO_RAD_BSPathingNodeGenerator * 20.0f;
}

// @f4 0x142b401b0  bspathfinding/BSPathingNodeGenerator.cpp:38
extern float DEG_TO_RAD_BSPathingNodeGenerator;
extern float fstepAngleC;

// Derives one global setting from another at startup.
void init_fstepAngleC()
{
    fstepAngleC = DEG_TO_RAD_BSPathingNodeGenerator * 60.0f;
}

// @f4 0x142c03f00


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxDistanceFromNavmeshMultSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxDistanceFromNavmeshMult:Pathfinding" (the key of the setting at fMaxDistanceFromNavmeshMultSC)
void DestroyINISetting_fMaxDistanceFromNavmeshMult_Pathfinding()
{
	fMaxDistanceFromNavmeshMultSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxDistanceFromNavmeshMultSC));
	Setting_dtor(&fMaxDistanceFromNavmeshMultSC);
}

// @f4 0x142c03f40


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSmoothingStepHeight;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSmoothingStepHeight:Pathfinding" (the key of the setting at fSmoothingStepHeight)
void DestroyINISetting_fSmoothingStepHeight_Pathfinding()
{
	fSmoothingStepHeight = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSmoothingStepHeight));
	Setting_dtor(&fSmoothingStepHeight);
}
