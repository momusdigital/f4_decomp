#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <intrin.h>
#include <new>
#include "types/BSNavmeshTriangle.h"

class BSNavmesh;
class BSNavmeshInfo;

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&) = 0;
};

struct FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter
{
    FindTriangleForLocationFilterCheckDeltaZ(float afMaxDistAbove, float afMaxDistBelow)
        : fMaxDistAbove(afMaxDistAbove), fMaxDistBelow(afMaxDistBelow) {}
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&);

    float fMaxDistAbove;
    float fMaxDistBelow;
};

namespace BSNavMeshInternal
{
    enum FIE_RESULT_TYPE
    {
        FIE_NONE = 0
    };

    struct FIEResult
    {
        FIE_RESULT_TYPE eType;
        int iEdge;
        NiPoint3 Intersection;
    };
}


class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    bool FindClosestTriangleForLocation(const NiPoint3& akLocation, FindTriangleForLocationFilter& arFilter,
        unsigned short& arusTriangle, bool& arbPointInside, float* apfZDiff) const;
    bool IsPointInsideTriangle(unsigned short ausTriangle, const NiPoint3& akLocation,
        FindTriangleForLocationFilter& arFilter, float& arfZDiff) const;
    bool ComputeTriangleZForLocation(unsigned short ausTriangle, const NiPoint3& akLocation, float& arfZ) const;
    void FindInterectingEdge2(BSNavMeshInternal::FIEResult& arResult, unsigned short ausTriangle, int aiIgnoreEdge,
        const NiPoint3& akStart, NiPoint3& akEnd);

    // Q14: the centre of a triangle, the mean of its three vertices
    void GetTriangleCenter(unsigned short ausTriangle, NiPoint3& arCenter) const
    {
        const BSNavmeshTriangle& tri = static_cast<const BSNavmeshTriangle*>(Triangles.data)[ausTriangle];
        arCenter = static_cast<const NiPoint3*>((&Vertices.data)[0])[tri.Vertices[0]];
        arCenter += static_cast<const NiPoint3*>(Vertices.data)[tri.Vertices[1]];
        arCenter += static_cast<const NiPoint3*>(Vertices.data)[tri.Vertices[2]];
        arCenter *= 0.333333f;
    }

    unsigned int uiRefCount;
    BSTArrayHeapAllocator Vertices;
    unsigned int uiVertexCount;
    BSTArrayHeapAllocator Triangles;
    unsigned int uiTriangleCount;
};

template<> class BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    // Q14: the release reads the pointer once into the parameter
    ~BSTSmartPointer() { Release(pPtr); }
    static void Release(BSNavmesh* apObject)
    {
        if (apObject && _InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            delete apObject;
    }
    BSNavmesh* operator->() const { return pPtr; }

    BSNavmesh* __restrict pPtr;
};

class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>& arspMesh) const;
};

template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
    // Q14: append one item through the scrap allocator's functor
    unsigned int PushBack(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
    unsigned int QSize() const { return size; }
};

#include "BSPathingLocation.h"
#include <stddef.h>
typedef BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> BSNavmeshInfoArray;
// src: PC_PDB_2019 BSPathingLocation::SetupData and array CopyTo
extern "C" void BSPathingLocation_SetupData_NiPoint3(BSPathingLocation*, const NiPoint3&, const BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>&);
extern "C" void* BSTArray_CopyTo_BSNavmeshInfo_BSPathingLocation(const BSNavmeshInfoArray* apSource, BSScrapArray<const BSNavmeshInfo*>& arDest);

static_assert(sizeof(BSPathingLocation) == 0x30, "path location");
static_assert(offsetof(BSPathingLocation, pNavMesh) == 0x10, "navmesh");
static_assert(offsetof(BSPathingLocation, pNavMeshes) == 0x18, "navmesh list");
static_assert(offsetof(BSPathingLocation, spCell) == 0x20, "cell");
static_assert(offsetof(BSPathingLocation, usTriangle) == 0x28, "triangle");
static_assert(offsetof(BSNavmesh, uiRefCount) == 8, "references");
static_assert(offsetof(BSNavmesh, Vertices) == 0x10, "vertex buffer");
static_assert(offsetof(BSNavmesh, Triangles) == 0x28, "triangle buffer");
static_assert(sizeof(BSNavmeshTriangle) == 24, "triangle stride");
static_assert(sizeof(NiPoint3) == 12, "vertex stride");
// Vertical distance weights of the closest-triangle search: a triangle below the location costs twice as much.
// Q14: named constants (not literals) keep the compiler from holding them in registers across the loop.
static const float fZDistAboveScale = 5.0f;
static const float fZDistBelowScale = 10.0f;

// src: PC_PDB_2019 0x142489fb0
bool BSPathingLocation::ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter)
{
    BSPathingLocation_SetupData_NiPoint3(this, Location, spCell);
    bool bRet = false;
    if (pNavMesh || pNavMeshes)
    {
        if (pNavMesh && usTriangle != 0xFFFF)
        {
            bRet = true;
        }
        else
        {
            bool bResolved = false;
            BSScrapArray<const BSNavmeshInfo*> meshesToSearch;
            if (pNavMesh)
                meshesToSearch.PushBack(pNavMesh);
            else
                BSTArray_CopyTo_BSNavmeshInfo_BSPathingLocation(pNavMeshes, meshesToSearch);

            {
              float fClosestDist = 3.402823466e+38f;
              unsigned int uiClosestMesh = 0xFFFFFFFF;
              {
                unsigned short usClosestTriangle = 0xFFFF;
                const unsigned int& uiCount = meshesToSearch.QSize();
                for (unsigned int i = 0; i < uiCount && !bResolved; ++i)
                {
                    unsigned short usthisNavMeshClosestTriIndex = 0xFFFF;
                    bool bpointInside = false;
                    BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> spmesh;
                    const BSNavmeshInfo* pInfo = meshesToSearch[i];
                    if (pInfo->GetNavMesh(spmesh))
                    {
                        float fzdiff;
                        fzdiff = 3.402823466e+38f;
                        bool callRes1 = spmesh->FindClosestTriangleForLocation(Location, arFilter, usthisNavMeshClosestTriIndex, bpointInside, &fzdiff);
                        if (callRes1)
                        {
                            if (bpointInside && fzdiff < 1.0f)
                            {
                                usTriangle = usthisNavMeshClosestTriIndex;
                                pNavMesh = pInfo;
                                pNavMeshes = 0;
                                spmesh->ComputeTriangleZForLocation(usTriangle, Location, Location.z);
                                bResolved = true;
                            }
                            else
                            {
                                NiPoint3 center;
                                spmesh->GetTriangleCenter(usthisNavMeshClosestTriIndex, center);
                                float fdx = Location.x - center.x;
                                auto t1 = center.y;
                                float fdy = Location.y - t1;
                                float fdz = Location.z - center.z;
                                float fDist = fdy * fdy + fdx * fdx;
                                float fzScaled;
                                if (fdz >= 0.0f)
                                    fzScaled = fdz * fZDistAboveScale;
                                else
                                    fzScaled = fdz * fZDistBelowScale;
                                fDist += fzScaled * fdz;
                                if (fDist < fClosestDist)
                                {
                                    fClosestDist = fDist;
                                    usClosestTriangle = usthisNavMeshClosestTriIndex;
                                    uiClosestMesh = i;
                                }
                            }
                        }
                    }
                }

                if (uiClosestMesh != 0xFFFFFFFF && !bResolved)
                {
                    const BSNavmeshInfo* pInfo = meshesToSearch[uiClosestMesh];
                    usTriangle = usClosestTriangle;
                    pNavMeshes = 0;
                    pNavMesh = pInfo;
                    BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> spmesh;
                    if (pInfo->GetNavMesh(spmesh))
                    {
                        NiPoint3 center;
                        spmesh->GetTriangleCenter(usClosestTriangle, center);
                        BSNavMeshInternal::FIEResult res;
                        spmesh->FindInterectingEdge2(res, usClosestTriangle, -1, center, Location);
                        if (res.eType != BSNavMeshInternal::FIE_NONE)
                        {
                            Location = center * 0.1f + res.Intersection * 0.9f;
                        }
                        else
                        {
                            FindTriangleForLocationFilterCheckDeltaZ allowAnyZFilter(3.402823466e+38f, 3.402823466e+38f);
                            float fignore = 0.0f;
                            if (spmesh->IsPointInsideTriangle(usTriangle, Location, allowAnyZFilter, fignore))
                                spmesh->ComputeTriangleZForLocation(usTriangle, Location, Location.z);
                            else
                                Location = center;
                        }
                        bResolved = true;
                    }
                }
              }
            }
            bRet = bResolved;
        }
    }
    return bRet;
}
