// Functions of bspathfinding/BSPathingNodeGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <math.h>
#include "shared/FindMatchingEdgeFunctorUseHandles.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/AngleSinCosArc.h"
#include "types/ScrapHeap.h"
#include "types/BSNavmesh.h"
#include "types/BSPathingNode.h"
#include "types/BSPathSmootherPOV.h"
#include "types/GenerateNodeForArcParameters.h"

// @f4 0x1425581f0  bspathfinding/BSPathingNodeGenerator.cpp:717
namespace ns_GroundPathPathingNodeGenerator_GenerateNodesForSegment {
extern float real_358637bd;  // smallest length that is unitized
extern float real_3f800000;  // 1.0f
// INI setting "fMaxDistanceFromNavmeshMult:Pathfinding" (default 0.25; object not bound in the symbol map)
extern SettingT<INISettingCollection> fMaxDistanceFromNavmeshMultSC;

// BSTArray.h does not declare these BSTArrayBase members yet.
void BSTArrayBase_ctor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount, uint32_t auiItemSize);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& kPt) const { NiPoint3 kRes; kRes.x = x - kPt.x; kRes.y = y - kPt.y; kRes.z = z - kPt.z; return kRes; }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    void Unitize()  // same body as the game's out-of-line NiPoint3::Unitize (0x1400269b0)
    {
        float fLength = Length();
        if (fLength > real_358637bd) {
            float fInv = real_3f800000 / fLength;
            x *= fInv; y *= fInv; z *= fInv;
        } else {
            x = 0.0f; y = 0.0f; z = 0.0f;
        }
    }
};


// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t auiReserve)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        BSTArrayBase_InitialReserve(this, allocator, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->pData) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    bool Insert(uint32_t auiIndex, const T& arItem);
    uint32_t Add(const T& arItem);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};




struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};


// Casts a ray along the navmesh from a start edge location towards an end point.  Field names guessed.
class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : pStart(&arStart), pEnd(&arEnd) {}

    template <class EdgeFunctor, class TraversalFunctor>
    bool Cast(EdgeFunctor& arEdgeFunctor, TraversalFunctor& arTraversalFunctor, BSFastNavmeshEdgeLocation& arEdgeLocation);

    const BSFastNavmeshEdgeLocation* pStart;
    const NiPoint3* pEnd;
};

// `anonymous namespace'::GenerateLocationsAndTangents and GenerateFloatingLocationsAndTangents
bool GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(BSScrapArray<BSFastNavmeshEdgeLocation>& arLocations, BSScrapArray<BSPathingNode>& arNodes, const NiPoint3& arDirection, float afMaxNavmeshDistance, float afRadius);
bool GenerateFloatingLocationsAndTangents(BSScrapArray<BSFastNavmeshEdgeLocation>& arLocations, BSScrapArray<BSPathingNode>& arNodes, const NiPoint3& arDirection, float afMaxNavmeshDistance, float afRadius);

// Collects the edge locations a segment crosses.  Constructor and GenerateLocationsAndTangents have the bodies of
// the game's out-of-line copies (0x142557c50, 0x142557e00).  Field names guessed.
class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    PathSmootherAddNodeForLargeZDeltaFunctor(BSScrapArray<BSPathingNode>& arNodes, const BSFastNavmeshEdgeLocation& arExitLocation, const BSFastNavmeshEdgeLocation& arEntryLocation, const NiPoint3& arDirection, float afActorRadius, float afActorHeight, bool abCanFloat)
        : LocationA(32), rExitLocation(arExitLocation), rEntryLocation(arEntryLocation), rDirection(arDirection),
          fActorRadius(afActorRadius), bCanFloat(abCanFloat), fMaxNavmeshDistance(fMaxDistanceFromNavmeshMultSC.uValue.f * afActorHeight), rNodes(arNodes)
    {
    }

    bool GenerateLocationsAndTangents()
    {
        bool bResult = LocationA.size != 0;
        if (bResult) {
            LocationA.Insert(0, rExitLocation);
            LocationA.Add(rEntryLocation);
            if (bCanFloat)
                bResult = GenerateFloatingLocationsAndTangents(LocationA, rNodes, rDirection, fMaxNavmeshDistance, fActorRadius);
            else
                bResult = GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(LocationA, rNodes, rDirection, fMaxNavmeshDistance, fActorRadius);
        }
        return bResult;
    }

    BSScrapArray<BSFastNavmeshEdgeLocation> LocationA;
    const BSFastNavmeshEdgeLocation& rExitLocation;
    const BSFastNavmeshEdgeLocation& rEntryLocation;
    const NiPoint3& rDirection;
    float fActorRadius;
    bool bCanFloat;
    float fMaxNavmeshDistance;
    BSScrapArray<BSPathingNode>& rNodes;
};


struct IPathingNodeGenerator {
    virtual ~IPathingNodeGenerator();
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent);  // slot 1 (0x142558090), not used here
    virtual bool GenerateNodesForArc(const AngleSinCosArc& arArc, const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arExitLocation, const BSFastNavmeshEdgeLocation& arEntryLocation) = 0;
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation& arExitLocation, const BSFastNavmeshEdgeLocation& arEntryLocation) = 0;

    BSScrapArray<BSPathingNode>& rNodes;  // name guessed
};

struct GroundPathPathingNodeGenerator : IPathingNodeGenerator {
    virtual bool GenerateNodesForArc(const AngleSinCosArc& arArc, const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arExitLocation, const BSFastNavmeshEdgeLocation& arEntryLocation);
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation& arExitLocation, const BSFastNavmeshEdgeLocation& arEntryLocation);

    const GenerateNodeForArcParameters& rArcParameters;
    float fActorRadius;
    float fActorHeight;
    bool bCanFloat;
};

// src: PC_PDB_2019 0x1425581f0
bool GroundPathPathingNodeGenerator::GenerateNodesForSegment(const BSFastNavmeshEdgeLocation& arExitLocation, const BSFastNavmeshEdgeLocation& arEntryLocation)
{
    NiPoint3 delta = arEntryLocation.Location - arExitLocation.Location;
    delta.Unitize();
    PathSmootherAddNodeForLargeZDeltaFunctor addNodeFunctor(rNodes, arExitLocation, arEntryLocation, delta, fActorRadius, fActorHeight, bCanFloat);
    FindMatchingEdgeFunctorUseHandles findEdgeFunctor;
    BSFastNavmeshEdgeLocation edgeLocation;
    BSNavmeshRaycast(arExitLocation, arEntryLocation.Location).Cast(findEdgeFunctor, addNodeFunctor, edgeLocation);
    return addNodeFunctor.GenerateLocationsAndTangents();
}
}   // namespace ns_GroundPathPathingNodeGenerator_GenerateNodesForSegment

// @f4 0x142558590  bspathfinding/BSPathingNodeGenerator.cpp:789
namespace ns_WaterPathPathingNodeGenerator_GenerateNodesForSegment {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& arPoint) const
    {
        return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z);
    }

    float Length() const { return sqrtf(x * x + y * y + z * z); }
    void Unitize()
    {
        float fLength = Length();
        if (fLength > 1e-06f) {
            float fRecip = 1.0f / fLength;
            x *= fRecip;
            y *= fRecip;
            z *= fRecip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};

class ScrapHeap;

// INI setting "fMaxDistanceFromNavmeshMult:Pathfinding" (key string and atexit destructor in the exe; object not bound)
extern SettingT<INISettingCollection> fMaxDistanceFromNavmeshMultSC;

void BSTArrayBase_ctor(BSTArrayBase* apArray);     // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apArray);     // BSTArrayBase::~BSTArrayBase
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity, uint32_t auiItemSize);   // BSTArrayBase::InitialReserve

class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;   // name guessed
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem);
    bool Insert(uint32_t auiIndex, const T& arItem);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiReserve)
    {
        pScrapHeap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayBase_InitialReserve(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct GenerateNodeForArcParameters;




struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

// `anonymous namespace'::GenerateLocationsAndTangents (not bound in the symbol map)
bool GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(BSScrapArray<BSFastNavmeshEdgeLocation>& arLocations, BSScrapArray<BSPathingNode>& arNodes, const NiPoint3& arDelta, float afHeight, float afRadius);


class PathSmootherAddNodeForWaterPath {
public:
    PathSmootherAddNodeForWaterPath(const NiPoint3& arPlaneOrigin, const NiPoint3& arPlaneNormal, BSScrapArray<BSPathingNode>& arNodes,
        const BSFastNavmeshEdgeLocation& arExitLocation, const BSFastNavmeshEdgeLocation& arEntryLocation, const NiPoint3& arDelta,
        float afRadius, float afHeight) :
        Locations(32),
        rExitLocation(arExitLocation),
        rEntryLocation(arEntryLocation),
        rDelta(arDelta),
        fRadius(afRadius),
        fHeight(afHeight * fMaxDistanceFromNavmeshMultSC.uValue.f),
        rPlaneOrigin(arPlaneOrigin),
        rPlaneNormal(arPlaneNormal),
        rNodes(arNodes)
    {
    }

    bool GenerateLocationsAndTangents()
    {
        bool bResult = Locations.size != 0;
        if (bResult) {
            Locations.Insert(0, rExitLocation);
            Locations.Add(rEntryLocation);
            bResult = GenerateLocationsAndTangents_BSScrapArray_BSFastNavmeshEdgeLocation(Locations, rNodes, rDelta, fHeight, fRadius);
        }
        return bResult;
    }

    // Field names guessed from the constructor's parameters.
    BSScrapArray<BSFastNavmeshEdgeLocation> Locations;
    const BSFastNavmeshEdgeLocation& rExitLocation;
    const BSFastNavmeshEdgeLocation& rEntryLocation;
    const NiPoint3& rDelta;
    float fRadius;
    float fHeight;
    const NiPoint3& rPlaneOrigin;
    const NiPoint3& rPlaneNormal;
    BSScrapArray<BSPathingNode>& rNodes;
};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : pStart(&arStart), pEnd(&arEnd) {}

    template <class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation* pStart;
    const NiPoint3* pEnd;
};

struct IPathingNodeGenerator {
    virtual ~IPathingNodeGenerator();
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent);
    virtual void UnknownVirtual10() = 0;   // slot 2, not used here
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation& arExitLocation, const BSFastNavmeshEdgeLocation& arEntryLocation) = 0;

    BSScrapArray<BSPathingNode>& rNodes;   // name guessed
};

struct WaterPathPathingNodeGenerator : IPathingNodeGenerator {
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation& arExitLocation, const BSFastNavmeshEdgeLocation& arEntryLocation);

    const GenerateNodeForArcParameters& rArcParameters;
    float fActorRadius;
    float fActorHeight;
    NiPoint3 PlaneOrigin;
    NiPoint3 PlaneNormal;
};

// src: PC_PDB_2019 0x142558590
bool WaterPathPathingNodeGenerator::GenerateNodesForSegment(const BSFastNavmeshEdgeLocation& arExitLocation, const BSFastNavmeshEdgeLocation& arEntryLocation)
{
    NiPoint3 delta = arEntryLocation.Location - arExitLocation.Location;
    delta.Unitize();

    PathSmootherAddNodeForWaterPath addNodeFunctor(PlaneOrigin, PlaneNormal, rNodes, arExitLocation, arEntryLocation, delta, fActorRadius, fActorHeight);
    FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
    BSNavmeshRaycast(arExitLocation, arEntryLocation.Location).Cast(findMatchingEdgeFunctor, addNodeFunctor, BSFastNavmeshEdgeLocation());
    return addNodeFunctor.GenerateLocationsAndTangents();
}
}   // namespace ns_WaterPathPathingNodeGenerator_GenerateNodesForSegment
