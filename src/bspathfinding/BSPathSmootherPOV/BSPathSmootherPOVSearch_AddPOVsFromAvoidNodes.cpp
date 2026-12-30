#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <math.h>
#include <intrin.h>
#include <new>
#include "types/ScrapHeap.h"


class BSNavmeshMath {
public:
    static bool IsSphereContained(const NiPoint3& arSphereACenter, float aSphereARadius,
                                  const NiPoint3& arSphereBCenter, float aSphereBRadius);
};

static float fSmallVectorSqrLengthS_BSPathSmootherPOV = 0.1f * 0.1f;

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template<class T>
static __forceinline void Add(BSScrapArray<T>& array, const T& item) {
    uint32_t index;
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        index = array.AddUninitialized(allocator, array.capacity, sizeof(T));
    }
    if (index != 0xffffffff) {
        T* p = &static_cast<T*>(array.data)[index];
        if (p) *p = item;
    }
}

class BSPathingAvoidNode {
public:
    NiPoint3 Center;
    char pad0c[0xc];
    float fRadius;
    char pad1c[4];
    int eType;
};

template<class T, class Alloc>
class BSTArrayRefCounted : public BSTArray<T, Alloc> {
public:
    volatile long refCount;
    void DecRefCount();
};

typedef BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> AvoidNodeArray;

struct BSPathingRequest {
    char pad00[0x98];
    AvoidNodeArray* spAvoidNodes;
    char pada0[0x20];
    float fRadius;
};

struct NavmeshTriangle {
    uint16_t vertices[3];
    char pad06[18];
};

struct BSNavmesh {
    char pad00[0x10];
    NiPoint3* Vertices_pBuffer;
    char pad18[0x10];
    NavmeshTriangle* Triangles_pBuffer;
    char pad30[8];
    uint32_t Triangles_iSize;
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    char pad0a[6];
    NiPoint3 Location;
    char pad1c[4];
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
};

struct Sphere {
    Sphere(const NiPoint3& c, float r) : Center(c), fRadius(r) {}
    NiPoint3 Center;
    float fRadius;
};

struct BSPathSmootherPOV {
    BSPathSmootherPOV() : eType(-1), Bound(NiPoint3::ZERO, 0.0f), fCost(1.0f), pParent(0) {}
    int eType;
    Sphere Bound;
    char pad14[0x1c];
    float fCost;
    BSPathSmootherPOV* pParent;
};

struct IPathSmootherTracker {
    virtual ~IPathSmootherTracker();
    virtual void AddPoint(const NiPoint3& arPoint);
};

static __forceinline BSPathSmootherPOV* NewPOV() {
    void* p = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(BSPathSmootherPOV), 8);
    return p ? new (p) BSPathSmootherPOV : 0;
}

class BSPathSmootherPOVSearch {
public:
    char searchState[432];
    BSPathingRequest& rRequest;
    BSFastNavmeshTriLocation StartTriLocation;
    BSFastNavmeshTriLocation GoalTriLocation;
    class IPathSmootherRayCast& rPreferredRayCast;
    class ISmoothingRayValidator& rRayValidator;
    class IPathingNodeGenerator& rNodeGenerator;
    const BSScrapArray<BSFastNavmeshTriLocation>& rTriangles;
    const BSScrapArray<BSFastNavmeshEdgeHandle>& rEdges;
    BSScrapArray<BSFastNavmeshEdgeHandle>& rBadNodes;
    BSScrapArray<BSPathSmootherPOV*> LeftPOVs;
    BSScrapArray<BSPathSmootherPOV*> RightPOVs;
    BSScrapArray<BSPathSmootherPOV*> AvoidNodePOVs;
    BSScrapArray<BSPathSmootherPOV*> StartEdgeHelperPOVs;
    BSScrapArray<BSPathSmootherPOV*> GoalEdgeHelperPOVs;
    BSScrapArray<BSPathSmootherPOV*> AvoidNodeHelpers;
    BSPathSmootherPOV* pStartPov;
    BSPathSmootherPOV* pGoalPov;
    IPathSmootherTracker* pTracker;

private:
    void AddPOVsFromAvoidNodes();

    __forceinline bool StartNearBadNode() const {
        bool bStartNearBadNode = false;
        if (rBadNodes.size > 0 && static_cast<BSFastNavmeshEdgeHandle*>(rBadNodes.data)[0].pNavmesh) {
            const BSFastNavmeshEdgeHandle& bad = static_cast<BSFastNavmeshEdgeHandle*>(rBadNodes.data)[0];
            uint16_t tri = bad.usTriangle;
            BSNavmesh* mesh = bad.pNavmesh;
            bStartNearBadNode = StartTriLocation.usTriangle == tri;
            if (tri < mesh->Triangles_iSize && !bStartNearBadNode) {
                const NavmeshTriangle& t = mesh->Triangles_pBuffer[tri];
                const NiPoint3* verts = mesh->Vertices_pBuffer;
                NiPoint3 center = verts[t.vertices[0]];
                center += verts[t.vertices[1]];
                center += verts[t.vertices[2]];
                center *= 0.333333f;
                float range = rRequest.fRadius * 2.0f;
                bStartNearBadNode = fabsf(StartTriLocation.Location.x - center.x) < range &&
                                    fabsf(StartTriLocation.Location.y - center.y) < range &&
                                    fabsf(StartTriLocation.Location.z - center.z) < range;
            }
        }
        return bStartNearBadNode;
    }

    __forceinline void AddHelperAtCenter(BSPathSmootherPOV* apPOV, const NiPoint3& center,
                                         const NiPoint3& arFrom, const NiPoint3& arAlt,
                                         int aeType, bool abMark) {
        NiPoint3 d = arFrom;
        d -= center;
        float distanceSquared = d.SqrXYLength();
        if (distanceSquared < apPOV->Bound.fRadius * apPOV->Bound.fRadius) {
            if (abMark) apPOV->eType = 4;
            if (distanceSquared <= fSmallVectorSqrLengthS_BSPathSmootherPOV) {
                d = arAlt;
                d -= center;
                distanceSquared = d.SqrXYLength();
            }
            if (distanceSquared > fSmallVectorSqrLengthS_BSPathSmootherPOV) {
                d *= apPOV->Bound.fRadius / sqrtf(distanceSquared);
                BSPathSmootherPOV* helper = NewPOV();
                helper->eType = aeType;
                helper->Bound.Center = d + center;
                helper->Bound.fRadius = 1.0f;
                helper->pParent = apPOV;
                Add(AvoidNodeHelpers, helper);
            }
        }
    }
    __forceinline void AddHelper(BSPathSmootherPOV* apPOV, const NiPoint3& arFrom, const NiPoint3& arAlt, int aeType, bool abMark) {
        AddHelperAtCenter(apPOV, apPOV->Bound.Center, arFrom, arAlt, aeType, abMark);
    }
};

// src: PC_PDB_2019 0x1424cd990
void BSPathSmootherPOVSearch::AddPOVsFromAvoidNodes() {
    AvoidNodeArray* pNodes = rRequest.spAvoidNodes;
    if (!pNodes) return;
    _InterlockedIncrement(&pNodes->refCount);

    bool bStartNearBadNode = StartNearBadNode();
    uint32_t count = pNodes->size;
    for (uint32_t i = 0; i < count; ++i) {
        const BSPathingAvoidNode& node = static_cast<BSPathingAvoidNode*>(pNodes->data)[i];
        BSScrapArray<BSPathSmootherPOV*>& rPOVs = AvoidNodePOVs;
        bool contained = false;
        for (BSPathSmootherPOV** it = rPOVs.size == 0 ? 0 : static_cast<BSPathSmootherPOV**>(rPOVs.data),
             **last = rPOVs.size == 0 ? 0 : static_cast<BSPathSmootherPOV**>(rPOVs.data) + rPOVs.size; it != last; ++it) {
            BSPathSmootherPOV* other = *it;
            bool isMarked = other->eType == 5;
            if ((node.eType == 2) == isMarked &&
                BSNavmeshMath::IsSphereContained(other->Bound.Center, other->Bound.fRadius, node.Center, node.fRadius)) {
                contained = true;
                break;
            }
        }
        if (contained) continue;

        BSPathSmootherPOV* pov = NewPOV();
        pov->eType = node.eType == 2 ? 5 : 4;
        pov->Bound.Center = node.Center;
        pov->Bound.fRadius = rRequest.fRadius + node.fRadius;
        if (bStartNearBadNode &&
            fabsf(StartTriLocation.Location.x - node.Center.x) < pov->Bound.fRadius &&
            fabsf(StartTriLocation.Location.y - node.Center.y) < pov->Bound.fRadius &&
            fabsf(StartTriLocation.Location.z - node.Center.z) < pov->Bound.fRadius) {
            pov->Bound.fRadius *= 0.5f;
        }
        Add(AvoidNodePOVs, pov);
        if (pTracker) pTracker->AddPoint(pov->Bound.Center);
        AddHelper(pov, StartTriLocation.Location, GoalTriLocation.Location, 8, false);
        AddHelper(pov, GoalTriLocation.Location, StartTriLocation.Location, 9, true);
    }
    pNodes->DecRefCount();
}
