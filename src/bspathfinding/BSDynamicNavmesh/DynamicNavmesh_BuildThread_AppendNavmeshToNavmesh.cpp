#include "f4_common.h"

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "NiTransform.h"
#include <float.h>
#include <math.h>
#include "shared/BSTArrayIterator.h"
#include "shared/TESChildCell.h"
#include "shared/BSEventFlag.h"
#include "shared/NavMeshInfo.h"
#include "types/BSNavmeshVertex.h"
#include "types/TESObjectCELL.h"
#include "types/BSThread.h"

extern const float BSNavmeshTriangle_fMinHeightS;
extern const float real_3f7f069e;
extern const float real_41200000;

extern const float real_3f800000;


class BSNavmeshTriangle
{
public:
    BSNavmeshTriangle(const unsigned short& v0, const unsigned short& v1, const unsigned short& v2)
        : fHeight(BSNavmeshTriangle_fMinHeightS), TriangleFlags(0), ucTraversalFlags(0)
    {
        const unsigned short i0 = v0;
        const unsigned short i1 = v1;
        const unsigned short i2 = v2;
        Vertices[0] = i0;
        Vertices[1] = i1;
        Vertices[2] = i2;
    }
    unsigned short GetVertex(unsigned int corner) const { return Vertices[corner]; }
    bool IsDeleted() const { return deleted != 0; }
    bool HasOpenEdgeAt(unsigned short vertex) const
    {
        const bool open0 = Triangles[0] == 0xffff;
        const bool open1 = Triangles[1] == 0xffff;
        const bool open2 = Triangles[2] == 0xffff;
        return (Vertices[0] == vertex && (open2 || open0)) ||
               (Vertices[1] == vertex && (open0 || open1)) ||
               (Vertices[2] == vertex && (open1 || open2));
    }

    void ClearEdge(int edge) {
        TriangleFlags &= ~(1u << edge);
        Triangles[edge] = 0xffff;
    }
    void SetAdjacentTriangle(unsigned int edge, unsigned short neighbor) {
        ClearEdge(edge);
        Triangles[edge] = neighbor;
    }

    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    union {
        unsigned int TriangleFlags;
        struct {
            unsigned int : 5;
            unsigned int deleted : 1;
        };
    };
    unsigned char ucTraversalFlags;
    unsigned char gap_0x0015[3];
};

class BSNavmesh;
class NavMesh;

template <class TPointerTarget, template <class> class RefManager> class BSTSmartPointer;
template <class TPointerTarget> struct BSTSmartPointerIntrusiveRefCount;

template <> class BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    NavMesh* pPtr;
};



template <class TElement> class BSTArray<TElement, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    TElement& operator[](unsigned int index) { return static_cast<TElement*>(data)[index]; }
    const TElement& operator[](unsigned int index) const { return data[index]; }

    void DestructItems(unsigned int auiStartIndex, unsigned int auiCount)
    {
        TElement* pItems = static_cast<TElement*>(QBuffer()) + auiStartIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~TElement();
    }

    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

    ~BSTArray() { Clear(true); }

    bool SetSize(unsigned int auiCount)
    {
        if (auiCount == 0)
        {
            Clear(false);
        }
        else if (auiCount != size)
        {
            if (auiCount > capacity)
            {
                if (capacity == 0)
                {
                    if (!Allocate(auiCount, sizeof(TElement)))
                        return false;
                }
                else if (!Reallocate(auiCount, size, 0, 0, sizeof(TElement)))
                    return false;
            }
        }
        size = auiCount;
        return true;
    }

    BSTArrayIterator<TElement> begin()
    {
        return BSTArrayIterator<TElement>(FirstElement());
    }

    BSTArrayIterator<TElement> end()
    {
        return BSTArrayIterator<TElement>(PastLastElement());
    }

private:
    TElement* FirstElement()
    {
        TElement* first = static_cast<TElement*>(QBuffer());
        if (!size)
            first = 0;
        return first;
    }

    TElement* PastLastElement()
    {
        TElement* last;
        if (!size)
            last = 0;
        else
            last = static_cast<TElement*>(QBuffer()) + size;
        return last;
    }
public:
};

template <class TElement> class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
};

template <> class BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSNavmeshVertex& operator[](unsigned int index) { return static_cast<BSNavmeshVertex*>(data)[index]; }
    const BSNavmeshVertex& operator[](unsigned int index) const { return static_cast<const BSNavmeshVertex*>(data)[index]; }
};

template <> class BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSNavmeshTriangle& operator[](unsigned int index) { return static_cast<BSNavmeshTriangle*>(data)[index]; }
    const BSNavmeshTriangle& operator[](unsigned int index) const { return static_cast<const BSNavmeshTriangle*>(data)[index]; }
};

template <> class BSTArray<unsigned short, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned short& operator[](unsigned int index) { return static_cast<unsigned short*>(data)[index]; }
    const unsigned short& operator[](unsigned int index) const { return static_cast<const unsigned short*>(data)[index]; }

    bool InitialReserve(unsigned int auiCount)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(this);
        size = 0;
        if (!BSTArrayBase::InitialReserve(allocatorFunctor, auiCount, sizeof(unsigned short)))
            return false;
        if (auiCount != 0)
            size = auiCount;
        return true;
    }

    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BSNavmesh
{
public:
    unsigned short AddVertex(const BSNavmeshVertex& vertex);
    void AddTriangle(BSNavmeshTriangle& triangle);

    unsigned char gap_0x0000[0x10];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};



class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* navmesh;
    unsigned short triIndex;
    unsigned char gap_0x000a[6];
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

class BSNavmeshMath
{
public:
    static float DistanceFromSegment(const NiPoint3& point, const NiPoint3& segStart, const NiPoint3& segEnd, bool* inSegment, NiPoint3* closestPoint);
    static float CalculateTriangleNormalAndArea(const NiPoint3& a, const NiPoint3& b, const NiPoint3& c, NiPoint3& normal);
};




class DynamicNavmesh
{
public:
    class BuildTask;
    class BuildThread;
};

template <> class BSTSmartPointer<DynamicNavmesh::BuildTask, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    DynamicNavmesh::BuildTask* pPtr;
};

class DynamicNavmesh::BuildThread : public BSThread
    {
    public:
        struct NavmeshReplacementRecord;
        struct InjectedNavmeshRecord;

    private:
        void AppendNavmeshToNavmesh(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspSourceNavmesh, const unsigned char aLayer, const NiTransform& arTransform, BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspDestNavmesh);
        void BreakEdgeAndUpdateOpenEdgeList(BSNavmesh* navmesh, const int openEdgeIndex, const unsigned short vertexIndex, BSScrapArray<BSFastNavmeshEdgeHandle>& openEdges);

        BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator> CurrentNavmeshReplacementsA;
        BSTArray<InjectedNavmeshRecord, BSTArrayHeapAllocator> InjectedNavmeshesA;
        BSTArray<NavMeshInfo*, BSTArrayHeapAllocator> PreviousInjectedNavmeshesA;
        BSEventFlag HasWork;
        BSEventFlag WorkComplete;
        BSTSmartPointer<BuildTask, BSTSmartPointerIntrusiveRefCount> spBuildTask;
        bool Exiting;
};

extern "C" void GatherOpenEdges_BSTSmartPointer(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& navmesh, BSScrapArray<BSFastNavmeshEdgeHandle>& openEdges, const unsigned short firstTri, const unsigned short lastTri);

// Q14: Point transform inline body from the retained NiTransform operator.
NiPoint3A NiTransform::operator*(const NiPoint3& kPoint) const
{
    const float fX = kPoint.x;
    const float fY = kPoint.y;
    const float fZ = kPoint.z;
    __declspec(align(16)) NiPoint3A kTranslate(m_Translate);
    __declspec(align(16)) NiPoint3A kRotated;
    kRotated.x = m_Rotate.m_pEntry[0].v.x * fX + m_Rotate.m_pEntry[1].v.x * fY + m_Rotate.m_pEntry[2].v.x * fZ;
    kRotated.y = m_Rotate.m_pEntry[0].v.y * fX + m_Rotate.m_pEntry[1].v.y * fY + m_Rotate.m_pEntry[2].v.y * fZ;
    kRotated.z = m_Rotate.m_pEntry[0].v.z * fX + m_Rotate.m_pEntry[1].v.z * fY + m_Rotate.m_pEntry[2].v.z * fZ;
    const __m128& scaled = _mm_mul_ps(_mm_load_ps(&kRotated.x), _mm_set1_ps(m_fScale));
    return NiPoint3A(_mm_add_ps(_mm_load_ps(&kTranslate.x), scaled));
}

// Normalize the horizontal edge direction, retaining the zero-length guard.
inline void NormalizeEdge(NiPoint3& dir)
{
    const float length = dir.Length();
    if (length > 1e-06f)
    {
        const float scale = real_3f800000 / length;
        dir.x *= scale;
        dir.y *= scale;
        dir.z *= scale;
    }
    else
        {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
    }
}

static const float kMaxVertexHeight = 32.0f;

inline bool TriangleMatchesLayer(unsigned char ucTraversalFlags, unsigned char aLayer)
{
    bool result = false;
    switch (aLayer)
    {
    case 0:
        result = ucTraversalFlags == 0;
        break;
    case 1:
        if ((ucTraversalFlags & 0xef) == 0)
            result = true;
        break;
    }
    return result;
}

inline bool SplitPreservesWinding(const NiPoint3& start, const NiPoint3& end,
                                  const NiPoint3& opposite, const NiPoint3& point,
                                  const NiPoint3& closestPoint)
{
    NiPoint3 adjustedPoint(point);
    adjustedPoint.z = adjustedPoint.z > closestPoint.z ? adjustedPoint.z : closestPoint.z;
    NiPoint3 normal;
    BSNavmeshMath::CalculateTriangleNormalAndArea(start, adjustedPoint, opposite, normal);
    if (normal.z > 0.0f) {
        BSNavmeshMath::CalculateTriangleNormalAndArea(adjustedPoint, end, opposite, normal);
        if (normal.z > 0.0f)
            return true;
    }
    return false;
}

inline bool IsCloseToSegment(const NiPoint3& point, const NiPoint3& closestPoint)
{
    const float dx = closestPoint.x - point.x;
    const float dy = closestPoint.y - point.y;
    return sqrtf(dx * dx + dy * dy) <= real_41200000 && fabsf(closestPoint.z - point.z) <= kMaxVertexHeight;
}

inline float SquaredDistance(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 delta = a - b;
    return delta.SqrXYLength() + delta.z * delta.z;
}

inline bool CanSplitEdge(const NiPoint3& vertex, const NiPoint3& start, const NiPoint3& end,
                         const NiPoint3& opposite, NiPoint3& closestPoint, bool& inSegment)
{
    BSNavmeshMath::DistanceFromSegment(vertex, start, end, &inSegment, &closestPoint);
    return inSegment && SplitPreservesWinding(start, end, opposite, vertex, closestPoint);
}

// src: PC_PDB_2019 0x1424dd210
void DynamicNavmesh::BuildThread::AppendNavmeshToNavmesh(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspSourceNavmesh, const unsigned char aLayer, const NiTransform& arTransform, BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspDestNavmesh)
{
    const unsigned short destVertexCount = (unsigned short)arspDestNavmesh.pPtr->Vertices.size;
    BSScrapArray<unsigned short> vertIndexRemapA;
    const int srcVertexCount = (unsigned short)arspSourceNavmesh.pPtr->Vertices.size;

    vertIndexRemapA.SetSize(srcVertexCount);

    for (unsigned short v = 0; v < srcVertexCount; ++v)
    {
        const NavMesh& source = *arspSourceNavmesh.pPtr;
        bool isOpenEdgeVertex = false;
        for (unsigned short t = 0; t < source.Triangles.size; ++t)
        {
            const BSNavmeshTriangle& tri = source.Triangles[t];
            if (!TriangleMatchesLayer(tri.ucTraversalFlags, aLayer))
                continue;

            if (tri.HasOpenEdgeAt(v))
            {
                isOpenEdgeVertex = true;
                break;
            }
        }

        unsigned short bestVertex = 0xffff;
        __declspec(align(16)) const NiPoint3A transformed = arTransform * source.Vertices[v].Location;
        if (isOpenEdgeVertex)
        {
            float bestDistSq = FLT_MAX;
            const int vertexLimit = destVertexCount;
            for (unsigned short d = 0; d < vertexLimit && bestVertex == 0xffff; ++d)
            {
                const NavMesh& dest = *arspDestNavmesh.pPtr;
                const NiPoint3& destVert = dest.Vertices[d].Location;
                NiPoint3 delta = destVert - transformed;
                const float distXY = delta.SqrXYLength();
                const float distSq = distXY + delta.z * delta.z;
                if (distSq >= bestDistSq)
                    continue;
                if (distXY > 100.0f)
                    continue;
                if (fabsf(delta.z) > kMaxVertexHeight)
                    continue;

                const unsigned int numDestTriangles = dest.Triangles.size;
                for (unsigned short dt = 0; dt < numDestTriangles && bestVertex == 0xffff; ++dt)
                {
                    const BSNavmeshTriangle& tri = dest.Triangles[dt];
                    if (tri.IsDeleted())
                        continue;
                    if (tri.HasOpenEdgeAt(d))
                    {
                        bestDistSq = distSq;
                        bestVertex = d;
                    }
                }
            }
        }

        if (bestVertex == 0xffff)
        {
            BSNavmeshVertex newVert;
            newVert.Location = transformed;
            vertIndexRemapA[v] = arspDestNavmesh.pPtr->AddVertex(newVert);
        }
        else
        {
            NiPoint3& destVert = arspDestNavmesh.pPtr->Vertices[bestVertex].Location;
            destVert.z = destVert.z > transformed.z ? destVert.z : transformed.z;
            vertIndexRemapA[v] = bestVertex;
        }
    }

    unsigned short oldDestTriCount = (unsigned short)arspDestNavmesh.pPtr->Triangles.size;
    const int srcTriCount = (unsigned short)arspSourceNavmesh.pPtr->Triangles.size;

    BSTArray<unsigned short, BSTArrayHeapAllocator> triIndexRemap;
    triIndexRemap.InitialReserve(srcTriCount);

    for (unsigned short iTri = 0; iTri < srcTriCount; ++iTri)
    {
        const BSNavmeshTriangle& srcTri = arspSourceNavmesh.pPtr->Triangles[iTri];
        if (TriangleMatchesLayer(srcTri.ucTraversalFlags, aLayer))
        {
            BSNavmeshTriangle rnewTri(vertIndexRemapA[srcTri.Vertices[0]], vertIndexRemapA[srcTri.Vertices[1]], vertIndexRemapA[srcTri.Vertices[2]]);
            for (int e = 0; e < 3; ++e)
            {
                rnewTri.SetAdjacentTriangle(e, srcTri.Triangles[e]);
            }

            triIndexRemap[iTri] = (unsigned short)arspDestNavmesh.pPtr->Triangles.size;
            arspDestNavmesh.pPtr->AddTriangle(rnewTri);
        }
        else
        {
            triIndexRemap[iTri] = 0xffff;
        }
    }

    const int destTriCount = (unsigned short)arspDestNavmesh.pPtr->Triangles.size;
    for (unsigned short i = oldDestTriCount; i < destTriCount; ++i)
    {
        BSNavmeshTriangle& tri = arspDestNavmesh.pPtr->Triangles[i];
        for (int e = 0; e < 3; ++e)
        {
            const unsigned short old = tri.Triangles[e];
            if (old != 0xffff)
            {
                unsigned short updated = triIndexRemap[old];
                tri.SetAdjacentTriangle(e, updated);
            }
        }
    }

    BSScrapArray<BSFastNavmeshEdgeHandle> openEdgesA;
    NiPoint3 closestPoint;
    BSScrapArray<BSFastNavmeshEdgeHandle> openEdgesB;

    GatherOpenEdges_BSTSmartPointer(arspDestNavmesh, openEdgesA, oldDestTriCount, 0xffff);
    GatherOpenEdges_BSTSmartPointer(arspDestNavmesh, openEdgesB, 0, (unsigned short)(oldDestTriCount - 1));

    closestPoint.x = FLT_MAX;
    closestPoint.y = FLT_MAX;
    closestPoint.z = FLT_MAX;

    for (int i = 0; i < (unsigned short)openEdgesA.size; ++i)
    {
        BSFastNavmeshEdgeHandle& handleA = openEdgesA[i];
        BSNavmeshTriangle& triA = arspDestNavmesh.pPtr->Triangles[handleA.triIndex];
        if (triA.IsDeleted())
            continue;

        const int edgeIndexA = handleA.iEdgeIndex;
        unsigned short vA0 = triA.GetVertex(edgeIndexA);
        unsigned short vA1 = triA.GetVertex((edgeIndexA + 1) % 3);
        unsigned short vAOpp = triA.GetVertex((edgeIndexA + 2) % 3);

        NiPoint3 posA0 = arspDestNavmesh.pPtr->Vertices[vA0].Location;
        NiPoint3 posA1 = arspDestNavmesh.pPtr->Vertices[vA1].Location;
        NiPoint3 posAOpp = arspDestNavmesh.pPtr->Vertices[vAOpp].Location;

        NiPoint3 dirA = posA1 - posA0;
        dirA.z = 0.0f;
        NormalizeEdge(dirA);

        for (int j = 0; j < (unsigned short)openEdgesB.size; ++j)
        {
            BSFastNavmeshEdgeHandle& handleB = openEdgesB[j];
            if (handleA.triIndex == handleB.triIndex)
                continue;

            BSNavmeshTriangle& triB = arspDestNavmesh.pPtr->Triangles[handleB.triIndex];
            if (triB.IsDeleted())
                continue;

            const int edgeIndexB = handleB.iEdgeIndex;
            unsigned short vB0 = triB.GetVertex(edgeIndexB);
            unsigned short vB1 = triB.GetVertex((edgeIndexB + 1) % 3);
            unsigned short vBOpp = triB.GetVertex((edgeIndexB + 2) % 3);

            const NiPoint3& posB0 = arspDestNavmesh.pPtr->Vertices[vB0].Location;
            const NiPoint3& posB1 = arspDestNavmesh.pPtr->Vertices[vB1].Location;
            const NiPoint3& posBOpp = arspDestNavmesh.pPtr->Vertices[vBOpp].Location;

            NiPoint3 dirB = posB1 - posB0;
            dirB.z = 0.0f;
            NormalizeEdge(dirB);

            const NiPoint3 reverse = -dirA;
            float opposingDot = reverse.Dot(dirB);
            if (!(opposingDot >= real_3f7f069e))
                continue;

            if (vB0 != vA0 && vB0 != vA1 && vB0 != vAOpp)
            {
                bool inSegment = false;
                if (CanSplitEdge(posB0, posA0, posA1, posAOpp, closestPoint, inSegment) &&
                    IsCloseToSegment(posB0, closestPoint) &&
                    SquaredDistance(closestPoint, posA0) >= real_3f800000 && SquaredDistance(closestPoint, posA1) >= real_3f800000)
                {
                    NiPoint3& destVert = arspDestNavmesh.pPtr->Vertices[vB0].Location;
                    destVert.z = destVert.z > closestPoint.z ? destVert.z : closestPoint.z;
                    BreakEdgeAndUpdateOpenEdgeList(handleA.navmesh, i, vB0, openEdgesA);
                    break;
                }
            }

            if (vB1 != vA0 && vB1 != vA1 && vB1 != vAOpp)
            {
                bool inSegment = false;
                if (CanSplitEdge(posB1, posA0, posA1, posAOpp, closestPoint, inSegment))
                {
                    // Q14: the distance test is written out here so its offsets are computed before inSegment is tested
                    const float dx = closestPoint.x - posB1.x;
                    const float dy = closestPoint.y - posB1.y;
                    if (inSegment && sqrtf(dx * dx + dy * dy) <= real_41200000 && fabsf(closestPoint.z - posB1.z) <= kMaxVertexHeight &&
                        SquaredDistance(closestPoint, posA0) >= real_3f800000 && SquaredDistance(closestPoint, posA1) >= real_3f800000)
                    {
                        NiPoint3& destVert = arspDestNavmesh.pPtr->Vertices[vB1].Location;
                        destVert.z = destVert.z > closestPoint.z ? destVert.z : closestPoint.z;
                        BreakEdgeAndUpdateOpenEdgeList(handleA.navmesh, i, vB1, openEdgesA);
                        break;
                    }
                }
            }

            if (vA0 != vB0 && vA0 != vB1 && vA0 != vBOpp)
            {
                bool inSegment = false;
                if (CanSplitEdge(posA0, posB0, posB1, posBOpp, closestPoint, inSegment) &&
                    IsCloseToSegment(posA0, closestPoint) &&
                    SquaredDistance(closestPoint, posB0) >= real_3f800000 && SquaredDistance(closestPoint, posB1) >= real_3f800000)
                {
                    NiPoint3& destVert = arspDestNavmesh.pPtr->Vertices[vA0].Location;
                    destVert.z = destVert.z > closestPoint.z ? destVert.z : closestPoint.z;
                    BreakEdgeAndUpdateOpenEdgeList(handleB.navmesh, j, vA0, openEdgesB);
                    continue;
                }
            }

            if (vA1 != vB0 && vA1 != vB1 && vA1 != vBOpp)
            {
                bool inSegment = false;
                if (CanSplitEdge(posA1, posB0, posB1, posBOpp, closestPoint, inSegment) &&
                    IsCloseToSegment(posA1, closestPoint) &&
                    SquaredDistance(closestPoint, posB0) >= real_3f800000 && SquaredDistance(closestPoint, posB1) >= real_3f800000)
                {
                    NiPoint3& destVert = arspDestNavmesh.pPtr->Vertices[vA1].Location;
                    destVert.z = destVert.z > closestPoint.z ? destVert.z : closestPoint.z;
                    BreakEdgeAndUpdateOpenEdgeList(handleB.navmesh, j, vA1, openEdgesB);
                }
            }
        }
    }

    for (const BSFastNavmeshEdgeHandle& edgeA : openEdgesA)
    {
        unsigned short triIndexA = edgeA.triIndex;
        if (triIndexA < oldDestTriCount)
            continue;

        BSNavmeshTriangle& triA = edgeA.navmesh->Triangles[triIndexA];
        if (triA.IsDeleted())
            continue;

        int edgeIndexA = edgeA.iEdgeIndex;
        unsigned short vA0 = triA.GetVertex(edgeIndexA);
        unsigned short vA1 = triA.GetVertex((edgeIndexA + 1) % 3);

        for (const BSFastNavmeshEdgeHandle& edgeB : openEdgesB)
        {
            unsigned short triIndexB = edgeB.triIndex;
            if (triIndexA == triIndexB)
                continue;

            BSNavmeshTriangle& triB = edgeB.navmesh->Triangles[triIndexB];
            if (triB.IsDeleted())
                continue;

            int edgeIndexB = edgeB.iEdgeIndex;
            unsigned short vB0 = triB.GetVertex(edgeIndexB);
            unsigned short vB1 = triB.GetVertex((edgeIndexB + 1) % 3);

            if ((vA0 == vB0 && vA1 == vB1) || (vA1 == vB0 && vA0 == vB1))
            {
                triA.SetAdjacentTriangle(edgeIndexA, triIndexB);
                triB.SetAdjacentTriangle(edgeIndexB, triIndexA);
            }
        }
    }
}
