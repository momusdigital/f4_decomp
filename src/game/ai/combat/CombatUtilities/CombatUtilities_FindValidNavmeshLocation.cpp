#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <math.h>
#include <float.h>
#include <new>
#include "BSTArray_inst.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmeshTriangle.h"

// src: PC_PDB_2019 0x1410b32f0 (function name, parameter and local names, BSPathingLocation layout)
// Private stand-ins for the navmesh and combat maths types include/ lacks; layouts from the offsets this function reads.


template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple(const TFirst& aFirst, const TSecond& aSecond) : first(aFirst), second(aSecond) {}

    TFirst first;
    TSecond second;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}

    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }
    T* operator->() const { return pItem; }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pItem != aRhs.pItem; }

    T* pItem;
};

// src: PDB 1.10.155 (bases, destructor, Clear, InitialReserve, Add, RemoveFast, iteration)
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

    void InitialReserve(unsigned int auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T));
    }

    // the kept copies of this member (0x1410be990 and 0x1410be9d0) hold the functor and the call
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    // Q14: the moving add places the item without testing the index
    unsigned int Add(T&& arItem)
    {
        unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(static_cast<T&&>(arItem));
        return uiIndex;
    }

    template <class TFirst, class TSecond>
    unsigned int Add(TFirst aFirst, TSecond aSecond)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(aFirst, aSecond);
        return uiIndex;
    }

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiTailCount = size - auiIndex - auiCount;
        unsigned int uiMoveCount = (uiTailCount < auiCount) ? uiTailCount : auiCount;
        MoveItems(QBuffer(), auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
    // Q14: the read-only subscript the searches use takes a signed index
    const T& operator[](int aiIndex) const { return static_cast<const T*>(data)[aiIndex]; }
    unsigned int QSize() const { return size; }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QSize() == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QSize() == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(unsigned int auiReserveSize) { this->InitialReserve(auiReserveSize); }
};

// Q14: stand-in body for the search the unit keeps out of line at 0x1410bcdd0: the index of the first element the functor accepts
template <class T, class TKey, class TAllocator, class TFunctor>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TKey& arKey, unsigned int auiStart, const TFunctor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFF;
    for (unsigned int i = auiStart; i < arArray.size && uiFound == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[static_cast<int>(i)], arKey))
            uiFound = i;
    }
    return uiFound;
}

// Q14: stand-in body; the unit's kept copy is at 0x1410bb790
template <class T, class TFunctor, class TAllocator>
unsigned int AddUnique(BSTArray<T, TAllocator>& arArray, const T& arItem, const TFunctor& arFunctor)
{
    unsigned int uiIndex = Find(arArray, arItem, 0, arFunctor);
    if (uiIndex == 0xFFFFFFFF)
        uiIndex = arArray.Add(arItem);
    return uiIndex;
}


struct BSNavmeshEdgeVertices
{
    const NiPoint3* pVertex0;   // 0x0
    const NiPoint3* pVertex1;   // 0x8
};

class BSNavmesh;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arOther) : pNavmesh(arOther.pNavmesh), usTriangle(arOther.usTriangle) {}

    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arOther)
    {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }

    BSNavmesh* pNavmesh;          // 0x00
    unsigned short usTriangle;    // 0x08
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle& arTriangle, int aiEdgeIndex) : BSFastNavmeshTriHandle(arTriangle), iEdgeIndex(aiEdgeIndex) {}

    int iEdgeIndex;               // 0x10
};

// Q14: stand-in for the unit's search functor: two edges are the same when they lead to the same triangle of the same navmesh
struct FindEdgeFunctor
{
    bool operator()(const BSFastNavmeshEdgeHandle& arEdge0, const BSFastNavmeshEdgeHandle& arEdge1) const
    {
        return arEdge0.pNavmesh == arEdge1.pNavmesh && arEdge0.usTriangle == arEdge1.usTriangle;
    }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;            // 0x10
};

enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_TYPE_NONE = 0,
    EDGE_EXTRA_INFO_TYPE_PORTAL = 1,
    EDGE_EXTRA_INFO_TYPE_LEDGE_UP = 2,
    EDGE_EXTRA_INFO_TYPE_LEDGE_DOWN = 3
};

class BSNavmesh
{
public:
    BSNavmeshEdgeVertices GetEdgeVertices(unsigned short ausTriangle, int aiEdge);
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatchingEdge);

    void* pVTable;                // 0x00
    unsigned int uiRefCount;      // 0x08
    uint64_t Vertices_pBuffer;               // 0x10
    uint64_t unk18;               // 0x18
    uint64_t unk20;               // 0x20
    BSNavmeshTriangle* pTriangles;   // 0x28
};


struct FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter
{
    float fMinDeltaZ;   // 0x08
    float fMaxDeltaZ;   // 0x0c
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilterCheckDeltaZ
{
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinDeltaZ, float afMaxDeltaZ);

    unsigned char ucTraversalFlags;   // 0x10
};

// src: PC_PDB_2019 (BSPathingLocation, 0x30)
class BSPathingLocation
{
public:
    BSPathingLocation(const NiPoint3& arLocation, const BSPathingLocation& arOther);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool ResolveNavMeshLocation(FindTriangleForLocationFilter& arFilter);
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& arLocation) const;

    NiPoint3 Location;                                                          // 0x00
    const BSNavmeshInfo* pNavMesh;                                              // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;    // 0x18
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;    // 0x20
    unsigned short usTriangle;                                                  // 0x28
    unsigned char uiFlags;                                                      // 0x2a
    unsigned char uiClientData;                                                 // 0x2b
};

// the type id the sphere shape is stamped with; it is set at startup (no name in the shared map)
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
// the unit's two game settings: 0.01 (the edge offset) and 16.0 (the probe reach)
extern SettingT<GameSettingCollection> fCombatPathingFindValidNavmeshLocationOffset;
extern SettingT<GameSettingCollection> fCombatPathingFindValidNavmeshLocationBuffer;
// src: PDB 1.10.155 DEG_180 and TWOPI; the shared map lacks both, so they bind by address
extern const float DEG_180_CombatUtilities;
extern const float TWOPI_CombatUtilities;

namespace CombatMathUtilities
{
    class LineSegment
    {
    public:
        LineSegment() {}
        LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd) : Start(arStart), Vector(arEnd - arStart), fSquaredLength(Vector.Dot(Vector)) {}

        NiPoint3 Start;           // 0x00
        NiPoint3 Vector;          // 0x0c
        float fSquaredLength;     // 0x18
    };

    class Shape
    {
    public:
        Shape(unsigned char aucType) : usID(0), ucType(aucType), ucFlags(0) {}

        unsigned short usID;      // 0x00
        unsigned char ucType;     // 0x02
        unsigned char ucFlags;    // 0x03
    };

    class Sphere : public Shape
    {
    public:
        Sphere(const NiPoint3& arCenter, float afRadius) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), Center(arCenter), fRadius(afRadius) {}

        NiPoint3 Center;          // 0x04
        float fRadius;            // 0x10
    };

    float CalculateXYDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);
    float CalculateClosestPosition2D(const LineSegment& arSegment, const NiPoint3& arPoint);
    bool Calculate2DIntersection(const LineSegment& arSegment0, const LineSegment& arSegment1, float& arfIntersection);
    bool Calculate2DIntersection(const LineSegment& arSegment, const Sphere& arSphere, float& arfIntersection0, float& arfIntersection1);
}

// Q14: stand-in for a flag test by bit number
inline bool IsTraversalBitSet(unsigned char aucFlags, unsigned int auiBit)
{
    return ((aucFlags >> auiBit) & 1) != 0;
}

// Q14: stand-in body for the traversal test (kept copy 0x140789170): an edge flagged for a capability may only be crossed
// with the matching traversal flags.
inline bool TraversalFlagsAreCompatible(unsigned char aucTraversalFlags, unsigned char aucTriangleFlags)
{
    bool bCanJump = IsTraversalBitSet(aucTraversalFlags, 3);
    bool bWater = IsTraversalBitSet(aucTriangleFlags, 0);
    bool bNoSwim = !IsTraversalBitSet(aucTraversalFlags, 4);
    bool bCanClimb = IsTraversalBitSet(aucTraversalFlags, 1);
    bool bLedge = IsTraversalBitSet(aucTriangleFlags, 2);
    return !((aucTriangleFlags & 0x10) && !bCanJump) && !(bWater && !bNoSwim) && !(bLedge && !bCanClimb && !bCanJump);
}

// Q14: stand-in level of the turn helper that returns the size and the direction separately
inline void GetAngleDelta(float afFromAngle, float afToAngle, float& arfDifference, float& arfDirection)
{
    arfDirection = 0.0f;
    arfDifference = afToAngle - afFromAngle;
    if (arfDifference != 0.0f)
    {
        arfDirection = 1.0f;
        if (arfDifference < 0.0f)
        {
            if (arfDifference > -3.1415927f)
            {
                arfDifference = -arfDifference;
                arfDirection = -1.0f;
            }
            else
            {
                arfDifference += TWOPI_CombatUtilities;
            }
        }
        else if (arfDifference > 3.1415927f)
        {
            arfDifference = TWOPI_CombatUtilities - arfDifference;
            arfDirection = -1.0f;
        }
    }
}

// Q14: stand-in body for GetAngleDelta (kept copy 0x1406c7d90): the shortest turn from one heading to another, its size
// times its direction
inline float GetAngleDelta(float afFromAngle, float afToAngle)
{
    float fDifference;
    float fDirection;
    GetAngleDelta(afFromAngle, afToAngle, fDifference, fDirection);
    return fDifference * fDirection;
}

// Q14: stand-in for the test of a vector without horizontal extent
inline bool IsZeroXY(const NiPoint3& arVector)
{
    return arVector.x == 0.0f && arVector.y == 0.0f;
}

class CombatUtilities
{
public:
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& arEdge, unsigned char aucTraversalFlags, BSFastNavmeshEdgeHandle& arMatchingEdge);
    static bool FindValidNavmeshLocation(BSPathingLocation& arLocation, float afRadius, unsigned char aucTraversalFlags, BSPathingLocation& arValidLocation);
};

// src: PC_PDB_2019 0x1410b2d80
// An edge leads on when it is neither a portal nor a ledge up, has a matching edge, and that edge's triangle can be
// traversed with the given flags.
// @f4-second-body 0x1410b2d80
bool CombatUtilities::GetMatchingEdge(const BSFastNavmeshEdgeHandle& arEdge, unsigned char aucTraversalFlags, BSFastNavmeshEdgeHandle& arMatchingEdge)
{
    bool bResult = false;
    EDGE_EXTRA_INFO_TYPE eType = BSNavmesh::GetEdgeType(arEdge);
    if (eType != EDGE_EXTRA_INFO_TYPE_PORTAL && eType != EDGE_EXTRA_INFO_TYPE_LEDGE_UP)
    {
        BSFastNavmeshEdgeHandle matchingEdge;
        if (BSNavmesh::GetMatchingEdge(arEdge, matchingEdge))
        {
            const BSNavmeshTriangle& triangle = matchingEdge.pNavmesh->pTriangles[matchingEdge.usTriangle];
            if (TraversalFlagsAreCompatible(aucTraversalFlags, triangle.ucTraversalFlags))
            {
                arMatchingEdge = matchingEdge;
                bResult = true;
            }
        }
    }
    return bResult;
}

// the game keeps this instantiation out of line (0x1410bb5f0)
template <>
template <>
unsigned int BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::Add<CombatMathUtilities::LineSegment, float>(CombatMathUtilities::LineSegment aFirst, float aSecond);

// src: PC_PDB_2019 0x1410b32f0
bool CombatUtilities::FindValidNavmeshLocation(BSPathingLocation& arLocation, float afRadius, unsigned char aucTraversalFlags, BSPathingLocation& arValidLocation)
{
    BSFastNavmeshTriLocation location;
    FindTriangleForLocationTraversableFilter filter(aucTraversalFlags, 0.0f, 64.0f);
    if (!arLocation.ResolveNavMeshInfo(filter) || !arLocation.GetFastNavMeshTriLocation(location))
        return false;

    float fExpandedRadiusSquared = afRadius * 2.0f;
    fExpandedRadiusSquared *= fExpandedRadiusSquared;
    float fRadiusSquared = afRadius * afRadius;

    BSScrapArray<BSFastNavmeshEdgeHandle> edgeArray(32);
    BSScrapArray<BSTTuple<BSFastNavmeshEdgeHandle, float> > expandedEdgeArray(32);
    BSScrapArray<BSTTuple<CombatMathUtilities::LineSegment, float> > edgeDistanceArray(32);

    edgeArray.Add(BSFastNavmeshEdgeHandle(location, -1));

    for (unsigned int i = 0; i < edgeArray.size; ++i)
    {
        // Q14: the buffer named once per element; the vertex look-up indexes it again beside the reference
        BSFastNavmeshEdgeHandle* pEdges = static_cast<BSFastNavmeshEdgeHandle*>(edgeArray.QBuffer());
        BSFastNavmeshEdgeHandle& edge = pEdges[i];
        for (int iEdge = 0; iEdge < 3; ++iEdge)
        {
            if (iEdge != edge.iEdgeIndex)
            {
                BSNavmeshEdgeVertices edgeVertices = pEdges[i].pNavmesh->GetEdgeVertices(pEdges[i].usTriangle, iEdge);
                CombatMathUtilities::LineSegment edgeSegment(*edgeVertices.pVertex0, *edgeVertices.pVertex1);
                float fDistanceSquared = CombatMathUtilities::CalculateXYDistanceSquared(edgeSegment, location.Location);
                if (fDistanceSquared < fRadiusSquared)
                {
                    BSFastNavmeshEdgeHandle matchingEdge;
                    if (!GetMatchingEdge(BSFastNavmeshEdgeHandle(edge, iEdge), aucTraversalFlags, matchingEdge))
                    {
                        edgeDistanceArray.Add(edgeSegment, fDistanceSquared);
                    }
                    else
                    {
                        AddUnique(edgeArray, matchingEdge, FindEdgeFunctor());
                    }
                }
                else if (fDistanceSquared < fExpandedRadiusSquared)
                {
                    expandedEdgeArray.Add(BSFastNavmeshEdgeHandle(edge, iEdge), fDistanceSquared);
                }
            }
        }
    }

    if (edgeDistanceArray.size == 0)
    {
        arValidLocation = arLocation;
        return true;
    }

    edgeArray.Clear(false);
    for (BSTArrayIterator<BSTTuple<BSFastNavmeshEdgeHandle, float> > it = expandedEdgeArray.begin(), itEnd = expandedEdgeArray.end(); it != itEnd; ++it)
    {
        BSFastNavmeshEdgeHandle matchingEdge;
        if (GetMatchingEdge(it->first, aucTraversalFlags, matchingEdge))
        {
            edgeArray.Add(matchingEdge);
        }
        else
        {
            BSNavmeshEdgeVertices edgeVertices = it->first.pNavmesh->GetEdgeVertices(it->first.usTriangle, it->first.iEdgeIndex);
            // Q14: the pair named before it is added, here and in the last search
            BSTTuple<CombatMathUtilities::LineSegment, float> edgeDistance(CombatMathUtilities::LineSegment(*edgeVertices.pVertex0, *edgeVertices.pVertex1), it->second);
            edgeDistanceArray.Add(edgeDistance);
        }
    }

    for (unsigned int i = 0; i < edgeArray.size; ++i)
    {
        // Q14: the buffer named once per element; the vertex look-up indexes it again beside the reference
        BSFastNavmeshEdgeHandle* pEdges = static_cast<BSFastNavmeshEdgeHandle*>(edgeArray.QBuffer());
        BSFastNavmeshEdgeHandle& edge = pEdges[i];
        for (int iEdge = 0; iEdge < 3; ++iEdge)
        {
            if (iEdge != edge.iEdgeIndex)
            {
                BSNavmeshEdgeVertices edgeVertices = pEdges[i].pNavmesh->GetEdgeVertices(pEdges[i].usTriangle, iEdge);
                CombatMathUtilities::LineSegment edgeSegment(*edgeVertices.pVertex0, *edgeVertices.pVertex1);
                float fDistanceSquared = CombatMathUtilities::CalculateXYDistanceSquared(edgeSegment, location.Location);
                if (fDistanceSquared < fExpandedRadiusSquared)
                {
                    BSFastNavmeshEdgeHandle matchingEdge;
                    if (GetMatchingEdge(BSFastNavmeshEdgeHandle(edge, iEdge), aucTraversalFlags, matchingEdge))
                    {
                        AddUnique(edgeArray, matchingEdge, FindEdgeFunctor());
                    }
                    else
                    {
                        BSTTuple<CombatMathUtilities::LineSegment, float> edgeDistance(edgeSegment, fDistanceSquared);
                        edgeDistanceArray.Add(edgeDistance);
                    }
                }
            }
        }
    }

    float fPreviousAngle = -FLT_MAX;
    float fAngleLimit = DEG_180_CombatUtilities;
    bool bResult = true;
    NiPoint3 currentLocation = arLocation.Location;
    while (bResult && edgeDistanceArray.size != 0)
    {
        unsigned int uiClosest = 0;
        float fClosestDistanceSquared = FLT_MAX;
        // Q14: the count read once for the search
        unsigned int uiCount = edgeDistanceArray.size;
        for (unsigned int j = 0; j < uiCount; ++j)
        {
            if (edgeDistanceArray[j].second < fClosestDistanceSquared)
            {
                fClosestDistanceSquared = edgeDistanceArray[j].second;
                uiClosest = j;
            }
        }

        const CombatMathUtilities::LineSegment& closestSegment = edgeDistanceArray[uiClosest].first;
        float fOffsetDistance = afRadius - sqrtf(edgeDistanceArray[uiClosest].second) + fCombatPathingFindValidNavmeshLocationOffset.Float();
        float fClosestPosition = CombatMathUtilities::CalculateClosestPosition2D(closestSegment, currentLocation);
        NiPoint3 edgeVector = currentLocation - (closestSegment.Start + closestSegment.Vector * fClosestPosition);
        edgeVector = !IsZeroXY(edgeVector) ? NiPoint3(edgeVector.x / edgeVector.XYLength(), edgeVector.y / edgeVector.XYLength(), 0.0f / edgeVector.XYLength()) : closestSegment.Vector.UnitCross(-NiPoint3::UNIT_Z);
        float fAngle = edgeVector.GetZAngleFromVector();

        float fOffsetAngle = (fPreviousAngle >= 0.0f) ? GetAngleDelta(fPreviousAngle, fAngle) : 0.0f;

        float fHalfAngleLimit = fAngleLimit * 0.5f;
        if (fabsf(fOffsetAngle) <= fHalfAngleLimit)
        {
            currentLocation += edgeVector * fOffsetDistance;
        }
        else
        {
            float fintersection = 0.0f;
            float fignore = 0.0f;
            float fTargetAngle = (fOffsetAngle > 0.0f) ? fHalfAngleLimit + fPreviousAngle : fPreviousAngle - fHalfAngleLimit;
            CombatMathUtilities::LineSegment offsetAngleSegment(currentLocation, currentLocation + NiPoint3(sinf(fTargetAngle), cosf(fTargetAngle), 0.0f) * (fCombatPathingFindValidNavmeshLocationBuffer.Float() + afRadius));
            CombatMathUtilities::LineSegment offsetEdgeSegment;
            offsetEdgeSegment.Start = closestSegment.Start + ((fClosestPosition > 0.0f && fClosestPosition < 1.0f) ? edgeVector : closestSegment.Vector.UnitCross(-NiPoint3::UNIT_Z)) * (fCombatPathingFindValidNavmeshLocationOffset.Float() + afRadius);
            offsetEdgeSegment.Vector = closestSegment.Vector;
            offsetEdgeSegment.fSquaredLength = closestSegment.fSquaredLength;
            bool bIntersects = CombatMathUtilities::Calculate2DIntersection(offsetAngleSegment, offsetEdgeSegment, fintersection);
            if (!bIntersects)
            {
                // Q14: the edge vector copied and its x taken from the copy, y and z read from the segment; the far end is
                // built by component
                NiPoint3 closestVector = closestSegment.Vector;
                float fDirection = offsetAngleSegment.Vector.x * closestVector.x + offsetAngleSegment.Vector.y * closestSegment.Vector.y + offsetAngleSegment.Vector.z * closestSegment.Vector.z;
                bIntersects = CombatMathUtilities::Calculate2DIntersection(offsetAngleSegment, CombatMathUtilities::Sphere((fDirection > 0.0f) ? NiPoint3(closestSegment.Start.x + closestSegment.Vector.x, closestSegment.Start.y + closestSegment.Vector.y, closestSegment.Start.z + closestSegment.Vector.z) : closestSegment.Start, fCombatPathingFindValidNavmeshLocationOffset.Float() + afRadius), fignore, fintersection);
            }
            if (bIntersects)
            {
                fAngle = fPreviousAngle;
                // Q14: the intersection built from the start and the step in separate statements
                NiPoint3 startLocation = offsetAngleSegment.Start;
                NiPoint3 step = offsetAngleSegment.Vector * fintersection;
                startLocation.x += step.x;
                startLocation.y += step.y;
                startLocation.z += step.z;
                currentLocation = startLocation;
                // the way moved so far, as a segment, for its squared length
                CombatMathUtilities::LineSegment offsetSegment(arLocation.Location, currentLocation);
                float fMaxDistance = fCombatPathingFindValidNavmeshLocationBuffer.Float() + afRadius;
                bResult = offsetSegment.fSquaredLength <= fMaxDistance * fMaxDistance;
            }
            else
            {
                bResult = false;
            }
        }
        edgeDistanceArray.RemoveFast(uiClosest, 1);
        if (bResult && edgeDistanceArray.size != 0)
        {
            float fNearestDistanceSquared = FLT_MAX;
            for (BSTArrayIterator<BSTTuple<CombatMathUtilities::LineSegment, float> > it = edgeDistanceArray.begin(), itEnd = edgeDistanceArray.end(); it != itEnd; ++it)
            {
                float fDistanceSquared = CombatMathUtilities::CalculateXYDistanceSquared(it->first, currentLocation);
                it->second = fDistanceSquared;
                fNearestDistanceSquared = (fNearestDistanceSquared < fDistanceSquared) ? fNearestDistanceSquared : fDistanceSquared;
            }

            if (fNearestDistanceSquared >= fRadiusSquared)
            {
                edgeDistanceArray.Clear(true);
            }
            else if (fPreviousAngle != fAngle)
            {
                fAngleLimit = (fPreviousAngle >= 0.0f) ? fAngleLimit - fabsf(fOffsetAngle) - 0.0001f : DEG_180_CombatUtilities;
                fPreviousAngle = (fPreviousAngle >= 0.0f) ? fPreviousAngle + fOffsetAngle * 0.5f : fAngle;
                bResult = fAngleLimit > 0.0f;
            }
        }
    }

    if (bResult)
    {
        arValidLocation = BSPathingLocation(currentLocation, arLocation);
        bResult = arValidLocation.ResolveNavMeshLocation(filter);
    }
    return bResult;
}
