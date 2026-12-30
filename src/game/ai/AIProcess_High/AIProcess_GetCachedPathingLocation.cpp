#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include "AIProcess.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "NiPoint2.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "types/BSNavmeshVertex.h"
class BSNavmesh;
class Pathing;
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
};
struct BSNavmeshTriangle
{
    unsigned __int16 Vertices[3];
    unsigned __int16 Triangles[3];
    float fHeight;
    unsigned int uiFlags;
    bool IsFlagSet(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    unsigned __int8 ucTraversalFlags;
};
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};
class BSNavmeshInfo
{
public:
    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    void* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned __int16 usConnectedDoorCount;
    unsigned __int16 usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
};
struct FindTriangleForLocationCheckDeltaZ : FindTriangleForLocationFilter
{
    FindTriangleForLocationCheckDeltaZ(float afMaxDistAbove, float afMaxDistBelow);
    float fMaxDistAbove;
    float fMaxDistBelow;
};
struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationCheckDeltaZ
{
    FindTriangleForLocationTraversableFilter(unsigned __int8 aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow);
    unsigned __int8 ucTraversalFlags;
};
struct FindTriangleForLocationWaterFilter : FindTriangleForLocationTraversableFilter
{
    FindTriangleForLocationWaterFilter(float afWaterHeight, unsigned __int8 aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow);
    float fWaterHeight;
    bool bCanFloat;
};
// Only the cached pathing location block at the end of the high process data is known here.
struct HighProcessData
{
    char pad0000[0x278];
    BSPathingLocation CachedPathingLocation;
    BSNavmesh* pCachedPathingLocationNavmesh;
    BSSpinLock CachedPathingLocationLock;
};
template<> class BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSNavmesh* pPtr;
};
bool BSPathingLocation_GetNavMeshZRange(const BSPathingLocation* apThis, NiPoint2* arOutTriangleRange);
bool BSPathingLocation_GetNavMesh_BSTSmartPointer(const BSPathingLocation* apThis, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>* arRetNavMesh);
bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation* apThis, FindTriangleForLocationFilter* arFilter);
BSPathingLocation* BSPathingLocation_ctor_BSTSmartPointer(BSPathingLocation* apThis, const NiPoint3* arLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>* aspCell);
void BSPathingLocation_dtor(BSPathingLocation* apThis);
BSPathingLocation* BSPathingLocation_operator_assign(BSPathingLocation* apThis, const BSPathingLocation* arLocation);
bool BSNavmesh_IsPointInsideTriangle(const BSNavmesh* apThis, unsigned __int16 asTriangleIndex, const NiPoint3* arLocation, float* arfRetZDiff);
bool Pathing_GetPathingCell_TESObjectREFR(void* apThis, const TESObjectREFR* apRef, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>* aspRetCell);
float TESObjectREFR_GetRelevantWaterHeight(const TESObjectREFR* apThis);
unsigned __int8 Actor_GetTraversalFlags(const Actor* apThis);
void FindTriangleForLocationTraversableFilter_ctor(FindTriangleForLocationTraversableFilter* apThis, unsigned __int8 aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow);
void FindTriangleForLocationWaterFilter_ctor(FindTriangleForLocationWaterFilter* apThis, float afWaterHeight, unsigned __int8 aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow);
extern void* BSTSingletonSDMBase_pinstanceS_Pathing;
// src: PC_PDB_2019 0x140e48eb0
// AIProcess::GetCachedPathingLocation: returns the actor's pathing location from the high-process cache,
// refreshing the cache first when the actor has moved off the cached triangle or the navmesh changed.
bool AIProcess::GetCachedPathingLocation(const Actor& arActor, BSPathingLocation& arPathingLocation)
{
    bool bResult = false;
    if (pHigh != nullptr)
    {
        BSAutoLock<BSSpinLock> lock(pHigh->CachedPathingLocationLock);
        BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spcell;
        NiPoint2 triangleRange;
        float fzdiff;
        const NiPoint3& rLocation = arActor.data.Location;
        const NiPoint3& rCachedLocation = pHigh->CachedPathingLocation.Location;
        // The cache is stale when the actor moved in x/y, moved more than 8 units in z, or the navmesh was replaced.
        bool bStale = rCachedLocation.x != rLocation.x
            || rCachedLocation.y != rLocation.y
            || fabsf(rCachedLocation.z - rLocation.z) > 8.0f
            || pHigh->CachedPathingLocation.pNavMesh == nullptr
            || pHigh->CachedPathingLocation.pNavMesh->pNavMesh != pHigh->pCachedPathingLocationNavmesh;
        bool bZRangeFailed = false;
        if (!bStale)
        {
            if (!BSPathingLocation_GetNavMeshZRange(&pHigh->CachedPathingLocation, &triangleRange)
                || rLocation.z < triangleRange.x - 64.0f
                || rLocation.z > triangleRange.y)
            {
                bStale = true;
                bZRangeFailed = true;
            }
            else
            {
                goto CachedLocationValid;
            }
        }
        {
            BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spMesh;
            spMesh.pPtr = nullptr;
            // Still above the cached triangle: only the stored position needs updating.
            if (!bZRangeFailed
                && BSPathingLocation_GetNavMesh_BSTSmartPointer(&pHigh->CachedPathingLocation, &spMesh))
            {
                fzdiff = 0.0f;
                unsigned __int16 usTriangle = pHigh->CachedPathingLocation.usTriangle;
                if (usTriangle < spMesh.pPtr->Triangles.size
                    && !static_cast<const BSNavmeshTriangle*>(spMesh.pPtr->Triangles.data)[usTriangle].IsFlagSet(5)
                    && BSNavmesh_IsPointInsideTriangle(spMesh.pPtr, usTriangle, &rLocation, &fzdiff))
                {
                    if (fzdiff <= 0.0f && fzdiff >= -64.0f)
                    {
                        pHigh->CachedPathingLocation.Location = rLocation;
                        goto ReleaseMesh;
                    }
                }
            }
            if (bStale)
            {
                // Rebuild the cached location from the actor's pathing cell and resolve its triangle.
                spcell.pPtr = nullptr;
                Pathing_GetPathingCell_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_Pathing, &arActor, &spcell);
                BSPathingLocation newLocation;
                const BSPathingLocation* pNewLocation = BSPathingLocation_ctor_BSTSmartPointer(&newLocation, &rLocation, &spcell);
                BSPathingLocation_operator_assign(&pHigh->CachedPathingLocation, pNewLocation);
                BSPathingLocation_dtor(&newLocation);
                if (TESObjectREFR_GetRelevantWaterHeight(&arActor) > arActor.data.Location.z)
                {
                    FindTriangleForLocationWaterFilter filter(TESObjectREFR_GetRelevantWaterHeight(&arActor), Actor_GetTraversalFlags(&arActor), 0.0f, 64.0f);
                    BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&pHigh->CachedPathingLocation, &filter);
                }
                else
                {
                    FindTriangleForLocationTraversableFilter filter(Actor_GetTraversalFlags(&arActor), 0.0f, 64.0f);
                    BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&pHigh->CachedPathingLocation, &filter);
                }
                const BSNavmeshInfo* pCachedNavMeshInfo = pHigh->CachedPathingLocation.pNavMesh;
                BSNavmesh* pCachedNavmesh;
                if (pCachedNavMeshInfo != nullptr)
                    pCachedNavmesh = pCachedNavMeshInfo->pNavMesh;
                else
                    pCachedNavmesh = nullptr;
                pHigh->pCachedPathingLocationNavmesh = pCachedNavmesh;
                BSPathingCell* pCell = spcell.pPtr;
                if (pCell != nullptr)
                {
                    if (_InterlockedDecrement(&pCell->uiRefCount) == 0)
                        delete pCell;
                }
            }
        ReleaseMesh:
            {
                BSNavmesh* pMesh = spMesh.pPtr;
                if (pMesh != nullptr && _InterlockedDecrement(&pMesh->uiRefCount) == 0)
                    delete pMesh;
            }
        }
    CachedLocationValid:
        BSPathingLocation_operator_assign(&arPathingLocation, &pHigh->CachedPathingLocation);
        bResult = true;
    }
    return bResult;
}
