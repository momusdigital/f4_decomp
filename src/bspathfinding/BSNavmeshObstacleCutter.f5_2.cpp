// Functions of bspathfinding/BSNavmeshObstacleCutter in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <math.h>
#include <xmmintrin.h>
#include <new>
#include "types/BSNavmeshVertex.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BSNavmeshObstacleUndoData.h"

// @f4 0x14255eaa0  bspathfinding/BSNavmeshObstacleCutter.cpp:1192
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshObstacleCutter_CreateCoverEdges {
// src: PC_PDB_2019 0x14255eaa0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS

// Private stand-ins until include/ has these types; layouts from PC_PDB_2019 and the offsets this function reads.

// src: PDB 1.10.155 (bases, destructor, insertion, operator[])
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
    void InsertAt(unsigned int auiIndex, const T& aItem)
    {
        if (BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QBuffer(),
                                              Allocator::QAllocSize(), auiIndex, sizeof(T)))
        {
            new (&static_cast<T*>(Allocator::QBuffer())[auiIndex]) T(aItem);
        }
    }
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(unsigned int auiInitialSize)
    {
        this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiInitialSize, sizeof(T));
    }
};

class BSNavmeshCoverEdge
{
    friend class BSNavmeshObstacleCutter;

public:
    BSNavmeshCoverEdge(unsigned short ausVertex0, unsigned short ausVertex1);
    static unsigned char GetCoverHeight(float afHeight, bool abRoundUp, bool abClamp);
    static unsigned short GetVertexPositionIndex(float afPosition);

protected:
    void SetHeight(unsigned int auiHeight);
    void SetConnectionData(bool abLeftConnected, bool abRightConnected, unsigned int auiLeftEdge,
                           unsigned int auiRightEdge, bool abUpdateFlags);
    void SetLOSDistance(float afLeft, float afRight);

public:
    unsigned short usVertex0;   // 0x0
    unsigned short usVertex1;   // 0x2
    unsigned int uiFlags;       // 0x4
};


struct BSNavmeshTriangle
{
    unsigned short Vertices[3];   // 0x00
    unsigned short Triangles[3];  // 0x06
    unsigned int uiExtraInfo;     // 0x0c
    unsigned int uiFlags;         // 0x10
    unsigned int uiCover;         // 0x14

    bool QFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    bool QEdgeFlag(unsigned short ausEdge) const { return (uiFlags & (1 << ausEdge)) != 0; }
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    unsigned short QCoverEdgeCount() const;
    unsigned short AddCoverEdge(const BSNavmeshCoverEdge& arCoverEdge);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;            // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;  // 0x28
};

class BSNavmeshObstacleCoverData : public NiRefObject
{
public:
    const BSNavmeshCoverEdge& QCoverEdge(unsigned int auiIndex) const;

    BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverEdges;   // 0x10
    unsigned int uiEdgeFlags;                                          // 0x28
};

class BSNavmeshObstacleData : public NiRefObject
{
public:
    bhkNPCollisionObject* pColObj;                                        // 0x10
    NiPointer<BSNavmeshObstacleCoverData> spCoverData;    // 0x18
    NiPoint3A Center;                                     // 0x20
    NiPoint3A hkRot;                                      // 0x30
    NiMatrix3 OriginalOrientation;                        // 0x40
    NiMatrix3 Orientation;                                // 0x70
    NiPoint3A OriginalMin;                                // 0xa0
    NiPoint3A OriginalMax;                                // 0xb0
    NiPoint3A BoxMin;                                     // 0xc0
    NiPoint3A BoxMax;                                     // 0xd0
    NiPoint3A aabbMin;                                    // 0xe0
    NiPoint3A aabbMax;                                    // 0xf0
    NiPoint3A Rotation;                                   // 0x100
    unsigned __int64 iLastUpdateTime;                     // 0x110
    unsigned int SourceFormID;                            // 0x118
    float SourceScale;                                    // 0x11c
};


class BSNavmeshObstacleCutter
{
public:
    class Segment
    {
    public:
        float GetPosition(const NiPoint3& arPoint, float afHeight) const;
        void GetClosestPoint(const NiPoint3& arPoint, NiPoint3& arClosest) const;

        NiPoint3 kStart;   // 0x0
        NiPoint3 kEnd;     // 0xc
    };

    struct CoverEdgeSegment
    {
        unsigned short usTriangle;      // 0x0
        unsigned short usEdge;          // 0x2
        unsigned short usStartVertex;   // 0x4
        unsigned short usEndVertex;     // 0x6
        float fStart;                   // 0x8
        float fEnd;                     // 0xc
    };

private:
    void AddCoverToEdge(BSNavmesh& arNavmesh, unsigned short ausTriangle, int aiEdge, unsigned short ausCoverEdge);
    void CreateCoverEdges(BSNavmesh& arNavmesh);

    NiPointer<BSNavmeshObstacleData> spObstacle;                        // 0x0
    BSNavmeshObstacleUndoData* pUndoData;                               // 0x8
    BSTArray<unsigned short, BSTArrayHeapAllocator> OverlappedTriangles;  // 0x10
};


// @f4-second-body 0x14255cbd0
// src: PC_PDB_2019 0x14255cbd0
void BSNavmeshObstacleCutter::Segment::GetClosestPoint(const NiPoint3& arPoint, NiPoint3& arClosest) const
{
    NiPoint3 kOffset = arPoint - kStart;
    NiPoint2 kDir(kEnd.x - kStart.x, kEnd.y - kStart.y);
    float fDot = kOffset.x * kDir.x + kOffset.y * kDir.y;
    if (fDot > 0.0f)
    {
        float fLengthSqr = kDir.SqrLength();
        if (fDot < fLengthSqr)
        {
            arClosest = kStart + (kEnd - kStart) * fDot / fLengthSqr;
            return;
        }
    }
    arClosest = fDot <= 0.0f ? kStart : kEnd;
}

// @f4-second-body 0x14255ccd0
// src: PC_PDB_2019 0x14255ccd0
float BSNavmeshObstacleCutter::Segment::GetPosition(const NiPoint3& arPoint, float afHeight) const
{
    NiPoint3 kOffset = arPoint - kStart;
    NiPoint3 kDir = kEnd - kStart;
    float fLengthSqr = kDir * kDir;
    float fDot = kOffset * kDir;
    float fT;
    if (fDot > 0.0f && fDot < fLengthSqr)
        fT = fDot / fLengthSqr;
    else if (fDot <= 0.0f)
        fT = 0.0f;
    else
        fT = 1.0f;
    NiPoint3 kDelta = arPoint - (kStart + kDir * fT);
    if (kDelta.z > afHeight)
        kDelta.z -= afHeight;
    else if (kDelta.z > 0.0f)
        kDelta.z = 0.0f;
    if (kDelta.x * kDelta.x + kDelta.y * kDelta.y < 25.0f && fabsf(kDelta.z) < 64.0f)
        return 1.0f - fT;
    return -3.402823466e+38F;
}

extern const float DEG_45_BSNavmeshObstacleCutter;
extern const float real_38d1b717;
extern const float BSNavmeshCoverEdgeBase_MIN_WIDTH;
extern const float BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT;
extern const unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MIN;
extern const unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MAX;
extern const unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MASK;
extern const unsigned int BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;
extern const unsigned int BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;

// Q14: pack a 3D box corner into a 16-byte SIMD vector for matrix multiplication.
inline __m128 MakePt4(float afX, float afY, float afZ)
{
    NiPoint4 kPt;
    kPt.v.x = afX;
    kPt.v.y = afY;
    kPt.v.z = afZ;
    return _mm_load_ps(kPt.m_pt);
}

// Q14: a point written with one aligned 16-byte store, as the game moves the box corners
struct AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A(const NiPoint3A& arPoint) { _mm_store_ps(&x, arPoint); }
    AlignedPoint3A(const __m128& arV) { _mm_store_ps(&x, arV); }
};

// Q14: a point turned by the three matrix entries as columns (row 1 first, the order of the game's sums)
inline NiPoint3A Rotate(const NiMatrix3& arRotation, __m128 kPoint)
{
    __m128 kResult = _mm_mul_ps(_mm_shuffle_ps(kPoint, kPoint, 0x55), _mm_load_ps(arRotation.m_pEntry[1].m_pt));
    kResult = _mm_add_ps(kResult, _mm_mul_ps(_mm_shuffle_ps(kPoint, kPoint, 0x00), _mm_load_ps(arRotation.m_pEntry[0].m_pt)));
    kResult = _mm_add_ps(kResult, _mm_mul_ps(_mm_shuffle_ps(kPoint, kPoint, 0xaa), _mm_load_ps(arRotation.m_pEntry[2].m_pt)));
    return NiPoint3A(kResult);
}

// Q14: a box corner turned by the box matrix and moved to the box centre, used for both boxes
inline AlignedPoint3A MovePoint(const NiMatrix3& arRotation, const NiPoint3A& arOffset, const NiPoint3A& arPoint)
{
    return AlignedPoint3A(_mm_add_ps(Rotate(arRotation, arPoint), arOffset));
}

// Q14: the squared 3D length of a box-side segment.
inline float GetSegmentLengthSqr(const BSNavmeshObstacleCutter::Segment& arSegment)
{
    float fDX = arSegment.kEnd.x - arSegment.kStart.x;
    float fDY = arSegment.kEnd.y - arSegment.kStart.y;
    float fDZ = arSegment.kEnd.z - arSegment.kStart.z;
    return fDY * fDY + fDX * fDX + fDZ * fDZ;
}

// Q14: the point at a fraction afT of the way from arA to arB
inline void RunPoint(const NiPoint3& arA, const NiPoint3& arB, float afT, NiPoint3& arResult)
{
    NiPoint3 kDir = arB - arA;
    arResult.x = arA.x + kDir.x * afT;
    arResult.y = arA.y + kDir.y * afT;
    arResult.z = arA.z + kDir.z * afT;
}

// True when arPoint lies more than 8 units from the line through arLineStart and arLineEnd.
inline bool IsOffLine(const NiPoint3& arLineStart, const NiPoint3& arLineEnd, const NiPoint3& arPoint)
{
    NiPoint3 kDir = arLineEnd - arLineStart;
    float fDot = (arPoint - arLineStart) * kDir;
    NiPoint3 kOffset = arLineStart + (1.0f / (kDir * kDir)) * (kDir * fDot) - arPoint;
    return kOffset * kOffset > 64.0f;
}

// Clamp an encoded cover height byte to [aucMin, aucMax].
inline unsigned char ClampCoverHeight(unsigned char aucValue, unsigned char aucMin, unsigned char aucMax)
{
    if (aucValue > aucMax)
        return aucMax;
    if (aucValue < aucMin)
        return aucMin;
    return aucValue;
}

// Convert a world-space height into a clamped navmesh cover height (0 below the minimum cover height).
inline unsigned char GetClampedCoverHeight(float afHeight)
{
    if (afHeight >= BSNavmeshCoverEdgeBase_HEIGHT_MIN)
        return ClampCoverHeight(BSNavmeshCoverEdge::GetCoverHeight(afHeight, false, true), BSNavmeshCoverEdgeBase_HEIGHT_MIN, BSNavmeshCoverEdgeBase_HEIGHT_MAX);
    return 0;
}

// Binary search for the sorted insertion position of a cover edge segment ordered by fStart.
template <class T, class Allocator>
inline int FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    // Q14: result preset before the empty test, empty array answered by an early return (the game's block order)
    int iIndex = -1;
    if (arArray.GetSize() == 0)
        return 0;
    int iLow = 0;
    int iHigh = static_cast<int>(arArray.GetSize()) - 1;
    {
        while (iLow <= iHigh && iIndex == -1)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            if (arItem.fStart <= arArray[iMid].fStart)
            {
                if (arArray[iMid].fStart > arItem.fStart)
                    iHigh = iMid - 1;
                else
                    iIndex = iMid;
            }
            else
            {
                iLow = iMid + 1;
            }
        }
        if (iIndex == -1)
            iIndex = iLow;
    }
    return iIndex;
}

template <class T, class Allocator>
inline unsigned int InsertSorted(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    int uiIndex = FindFirstGreaterEqualSorted(arArray, arItem);
    if (uiIndex != -1)
        arArray.InsertAt(uiIndex, arItem);
    return uiIndex;
}

// After the obstacle is cut into the navmesh: for each long enough side of the obstacle's box, the open edges of the cut
// triangles that lie along it are sorted by their position on the side and joined into runs; each run becomes a cover
// edge of the navmesh (split at the obstacle's own cover edges when it has them), with its height over the edges.
// src: PC_PDB_2019 0x14255eaa0
void BSNavmeshObstacleCutter::CreateCoverEdges(BSNavmesh& arNavmesh)
{
    if (spObstacle->spCoverData && spObstacle->spCoverData->CoverEdges.GetSize() <= 0)
        return;

    const float fMinSegmentLengthSqr = BSNavmeshCoverEdgeBase_MIN_WIDTH * BSNavmeshCoverEdgeBase_MIN_WIDTH;

    NiPoint3A boxVerts[4];
    {
        boxVerts[0] = spObstacle->BoxMin;
        boxVerts[1] = MakePt4(spObstacle->BoxMax.x, spObstacle->BoxMin.y, spObstacle->BoxMin.z);
        boxVerts[2] = MakePt4(spObstacle->BoxMax.x, spObstacle->BoxMax.y, spObstacle->BoxMin.z);
        boxVerts[3] = MakePt4(spObstacle->BoxMin.x, spObstacle->BoxMax.y, spObstacle->BoxMin.z);
        boxVerts[0] = MovePoint(spObstacle->Orientation, spObstacle->Center, AlignedPoint3A(boxVerts[0]));
        boxVerts[1] = MovePoint(spObstacle->Orientation, spObstacle->Center, AlignedPoint3A(boxVerts[1]));
        boxVerts[2] = MovePoint(spObstacle->Orientation, spObstacle->Center, AlignedPoint3A(boxVerts[2]));
        boxVerts[3] = MovePoint(spObstacle->Orientation, spObstacle->Center, AlignedPoint3A(boxVerts[3]));
    }

    NiPoint3A orientedBoxVerts[4];
    {
        orientedBoxVerts[0] = spObstacle->OriginalMin;
        orientedBoxVerts[1] = MakePt4(spObstacle->OriginalMax.x, spObstacle->OriginalMin.y, spObstacle->OriginalMin.z);
        orientedBoxVerts[2] = MakePt4(spObstacle->OriginalMax.x, spObstacle->OriginalMax.y, spObstacle->OriginalMin.z);
        orientedBoxVerts[3] = MakePt4(spObstacle->OriginalMin.x, spObstacle->OriginalMax.y, spObstacle->OriginalMin.z);
        orientedBoxVerts[0] = MovePoint(spObstacle->OriginalOrientation, spObstacle->Center, AlignedPoint3A(orientedBoxVerts[0]));
        orientedBoxVerts[1] = MovePoint(spObstacle->OriginalOrientation, spObstacle->Center, AlignedPoint3A(orientedBoxVerts[1]));
        orientedBoxVerts[2] = MovePoint(spObstacle->OriginalOrientation, spObstacle->Center, AlignedPoint3A(orientedBoxVerts[2]));
        orientedBoxVerts[3] = MovePoint(spObstacle->OriginalOrientation, spObstacle->Center, AlignedPoint3A(orientedBoxVerts[3]));
    }

    unsigned short usObstacleCoverEdges =
        (spObstacle->spCoverData && fabsf(spObstacle->Rotation.x) < DEG_45_BSNavmeshObstacleCutter * 0.5f &&
         fabsf(spObstacle->Rotation.y) < DEG_45_BSNavmeshObstacleCutter * 0.5f)
            ? static_cast<unsigned short>(spObstacle->spCoverData->CoverEdges.GetSize())
            : 0;

    Segment boxSegments[4];
    Segment orientedBoxSegments[4];
    bool bboxSegmentValid[4];
    for (int i = 0; i < 4; ++i)
    {
        boxSegments[i].kStart = boxVerts[i];
        boxSegments[i].kEnd = boxVerts[(i + 1) % 4];
    }
    for (int i = 0; i < 4; ++i)
    {
        orientedBoxSegments[i].kStart = orientedBoxVerts[i];
        orientedBoxSegments[i].kEnd = orientedBoxVerts[(i + 1) % 4];
    }
    for (int i = 0; i < 4; ++i)
        bboxSegmentValid[i] = GetSegmentLengthSqr(boxSegments[i]) >= fMinSegmentLengthSqr;

    float fObstacleHeight = spObstacle->BoxMax.z - spObstacle->BoxMin.z;
    unsigned int uiTriangleCount = arNavmesh.Triangles.GetSize() - pUndoData->iFirstAddedTriangleIndex + OverlappedTriangles.GetSize();
    unsigned short usCoverEdgeIndex = 0;

    for (int i = 0; i < 4; ++i)
    {
        if (!bboxSegmentValid[i])
            continue;

        BSScrapArray<CoverEdgeSegment> coverEdgeSegmentArray(64);
        for (unsigned int j = 0; j < uiTriangleCount; ++j)
        {
            unsigned short usTriangle = j < OverlappedTriangles.GetSize()
                                            ? OverlappedTriangles[j]
                                            : static_cast<unsigned short>(pUndoData->iFirstAddedTriangleIndex - OverlappedTriangles.GetSize() + j);
            const BSNavmeshTriangle* pTriangle = &arNavmesh.Triangles[usTriangle];
            if (!pTriangle || pTriangle->QFlag(5))
                continue;

            for (unsigned short usEdge = 0; usEdge < 3; ++usEdge)
            {
                if (pTriangle->QEdgeFlag(usEdge))
                    continue;
                if (pTriangle->Triangles[usEdge] != 0xFFFF)
                    continue;

                // Q14: start vertex read before the end vertex (the game keeps the start vertex in a saved register)
                unsigned short usStartVertex = pTriangle->Vertices[static_cast<unsigned int>((usEdge + 1) % 3)];
                unsigned short usEndVertex = pTriangle->Vertices[usEdge];
                const Segment& segment = boxSegments[i];
                float fStart = segment.GetPosition(arNavmesh.Vertices[usStartVertex].Location, fObstacleHeight);
                float fEnd = segment.GetPosition(arNavmesh.Vertices[usEndVertex].Location, fObstacleHeight);
                if (fStart >= 0.0f && fEnd > fStart)
                {
                    CoverEdgeSegment coverEdgeSegment = { usTriangle, usEdge, usStartVertex, usEndVertex, fStart, fEnd };
                    InsertSorted(coverEdgeSegmentArray, coverEdgeSegment);
                    break;
                }
            }
        }

        if (coverEdgeSegmentArray.GetSize() != 0 &&
            (!usObstacleCoverEdges || (spObstacle->spCoverData->uiEdgeFlags & (1 << i)) > 0))
        {
            unsigned short usLastCoverEdge = 0xFFFF;
            for (unsigned short usCoverEdge = usCoverEdgeIndex; usCoverEdge < usObstacleCoverEdges && usLastCoverEdge == 0xFFFF;
                 ++usCoverEdge)
            {
                usLastCoverEdge = spObstacle->spCoverData->QCoverEdge(usCoverEdge).usVertex1 == 0xFFFF ? usCoverEdge : static_cast<unsigned short>(0xFFFF);
            }

            unsigned int uiGroupStart = 0;
            float fSegmentLength = sqrtf(GetSegmentLengthSqr(boxSegments[i]));
            NiPoint3 obstacleLeftVertex = arNavmesh.Vertices[coverEdgeSegmentArray[uiGroupStart].usStartVertex].Location;
            for (unsigned int uiSegment = 0; uiSegment < coverEdgeSegmentArray.GetSize(); ++uiSegment)
            {
                CoverEdgeSegment& current = coverEdgeSegmentArray[uiSegment];
                bool bEndRun = true;
                if (uiSegment < coverEdgeSegmentArray.GetSize() - 1)
                {
                    CoverEdgeSegment& next = coverEdgeSegmentArray[uiSegment + 1];
                    if (fabsf(current.fEnd - next.fStart) <= real_38d1b717)
                    {
                        bEndRun = false;
                        if (uiSegment > uiGroupStart)
                            bEndRun = IsOffLine(obstacleLeftVertex, arNavmesh.Vertices[next.usEndVertex].Location,
                                                arNavmesh.Vertices[current.usEndVertex].Location);
                    }
                }
                if (!bEndRun)
                    continue;

                CoverEdgeSegment& first = coverEdgeSegmentArray[uiGroupStart];
                float fRunLength = (current.fEnd - first.fStart) * fSegmentLength;
                if (fSegmentLength > 0.0f)
                {
                    float fRunStart = fSegmentLength * first.fStart;
                    const NiPoint3& obstacleRightVertex = arNavmesh.Vertices[current.usEndVertex].Location;
                    unsigned short usNewCoverEdge = arNavmesh.QCoverEdgeCount();
                    if (usObstacleCoverEdges > 0)
                    {
                        bool bStartSet = false;
                        bool bDone = false;
                        for (unsigned int uiCoverEdge = usCoverEdgeIndex; uiCoverEdge <= usLastCoverEdge && !bDone; ++uiCoverEdge)
                        {
                            BSNavmeshCoverEdge coverEdge = spObstacle->spCoverData->QCoverEdge(uiCoverEdge);
                            float fEdgeStart = coverEdge.usVertex0 * BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT;
                            float fT0 = (fEdgeStart * fSegmentLength - fRunStart) / fRunLength;
                            if (!(fT0 > 0.0f))
                                fT0 = 0.0f;
                            float fT1 = (fSegmentLength * (coverEdge.usVertex1 * BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT) - fRunStart) / fRunLength;
                            if (fT1 >= 1.0f)
                                fT1 = 1.0f;
                            if (coverEdge.usVertex1 * BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT < first.fStart)
                                continue;

                            bool bFirst = false;
                            if (!bStartSet)
                            {
                                coverEdge.usVertex0 = first.usStartVertex;
                                bStartSet = true;
                                bFirst = true;
                            }
                            else
                            {
                                coverEdge.usVertex0 = BSNavmeshCoverEdge::GetVertexPositionIndex(fT0);
                            }
                            if (coverEdge.usVertex1 * BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT >= current.fEnd)
                            {
                                coverEdge.usVertex1 = current.usEndVertex;
                                bDone = true;
                            }
                            else
                            {
                                coverEdge.usVertex1 = BSNavmeshCoverEdge::GetVertexPositionIndex(fT1);
                            }

                            NiPoint3 kEdgeStart;
                            RunPoint(obstacleLeftVertex, obstacleRightVertex, fT0, kEdgeStart);
                            NiPoint3 kEdgeEnd;
                            RunPoint(obstacleLeftVertex, obstacleRightVertex, fT1, kEdgeEnd);
                            NiPoint3 kStartClosest;
                            NiPoint3 kEndClosest;
                            orientedBoxSegments[i].GetClosestPoint(kEdgeStart, kStartClosest);
                            orientedBoxSegments[i].GetClosestPoint(kEdgeEnd, kEndClosest);
                            float fStartZ = kStartClosest.z;
                            float fEndZ = kEndClosest.z;
                            float fEndHeight = fEndZ - kEdgeEnd.z;
                            float fStartHeight = fStartZ - kEdgeStart.z;
                            float fHeight = (static_cast<unsigned char>(coverEdge.uiFlags) & BSNavmeshCoverEdgeBase_HEIGHT_MASK) * spObstacle->SourceScale +
                                            (fStartHeight < fEndHeight ? fStartHeight : fEndHeight);
                            coverEdge.SetHeight(GetClampedCoverHeight(fHeight));
                            coverEdge.SetConnectionData((coverEdge.uiFlags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) > 0 && !bFirst,
                                                        (coverEdge.uiFlags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) > 0 && !bDone, 0, 0, true);
                            arNavmesh.AddCoverEdge(coverEdge);
                        }
                    }
                    else
                    {
                        const NiPoint3& kLeft = arNavmesh.Vertices[first.usStartVertex].Location;
                        const NiPoint3& kRight = arNavmesh.Vertices[current.usEndVertex].Location;
                        NiPoint3 kLeftClosest;
                        NiPoint3 kRightClosest;
                        boxSegments[i].GetClosestPoint(kLeft, kLeftClosest);
                        boxSegments[i].GetClosestPoint(kRight, kRightClosest);
                        float fRightZ = kRight.z;
                        float fLeftZ = kLeft.z;
                        float fMaxZ = fLeftZ > fRightZ ? fLeftZ : fRightZ;
                        float fRightHeight = kRightClosest.z - kRight.z;
                        float fLeftHeight = kLeftClosest.z - kLeft.z;
                        float fHeight = spObstacle->aabbMax.z - spObstacle->aabbMin.z - fMaxZ +
                                        (fLeftHeight < fRightHeight ? fLeftHeight : fRightHeight);
                        BSNavmeshCoverEdge coverEdge(first.usStartVertex, current.usEndVertex);
                        coverEdge.SetHeight(GetClampedCoverHeight(fHeight));
                        coverEdge.SetConnectionData(false, false, 0, 0, true);
                        coverEdge.SetLOSDistance(fabsf(first.fStart) <= real_38d1b717 ? 1.0f : 0.0f,
                                                 fabsf(current.fEnd - 1.0f) <= real_38d1b717 ? 1.0f : 0.0f);
                        usNewCoverEdge = arNavmesh.AddCoverEdge(coverEdge);
                    }
                    for (unsigned int uiMember = uiGroupStart; uiMember <= uiSegment; ++uiMember)
                        AddCoverToEdge(arNavmesh, coverEdgeSegmentArray[uiMember].usTriangle,
                                       coverEdgeSegmentArray[uiMember].usEdge, usNewCoverEdge);
                }
                uiGroupStart = uiSegment + 1;
                obstacleLeftVertex = uiGroupStart < coverEdgeSegmentArray.GetSize()
                                         ? arNavmesh.Vertices[coverEdgeSegmentArray[uiGroupStart].usStartVertex].Location
                                         : NiPoint3::ZERO;
            }
            usCoverEdgeIndex = usLastCoverEdge + 1;
        }
    }
}
}   // namespace ns_BSNavmeshObstacleCutter_CreateCoverEdges
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
