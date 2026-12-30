// Functions of shared/pathfinding/pathing/Pathfind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "shared/BSPathingLockData.h"

// @f4 0x14076b340  shared/pathfinding/pathing/Pathfind.cpp:426
struct Point {
    float x, y, z;
    float distance(const Point& other) const {
        float dx = x-other.x, dy = y-other.y, dz = z-other.z;
        return sqrtf((dy*dy+dx*dx)+dz*dz);
    }
};
struct MeshInfo;
struct BSPathingLocation {
    Point position; MeshInfo* mesh; void* world; void* cell; unsigned short triangle, flags;
};
struct Door { char referenceData[0xd0]; Point position; };
struct NavLink;
struct ObjectHandle { unsigned value; };
struct BSPathingCell { virtual ~BSPathingCell(); volatile long references; };
struct DoorStep { Door* door; void* cell; void* context; };
template<class T> struct ScrapArray {
    void* heap; T* data; unsigned capacity, flags, count;
};
struct Route { ScrapArray<void*> steps; ScrapArray<NavLink*> links; };
struct DoorResults {
    void* visited; unsigned visitedCapacity, visitedFlags, visitedCount;
    DoorStep* doors; unsigned capacity, flags, count; void* lastLocation[3]; bool partial;
};
struct TeleportDoorSearch {
    char traversal[0x158]; void* origin[3]; BSPathingLocation destination;
    unsigned char useTarget; void* target[2]; unsigned flags; float cost;
    BSPathingLockData* context; unsigned mode;
};
class BSNavmeshInfo;
struct BSNavmeshInfoSearch {
    char traversal[0x210]; void* start; Point end;
    BSNavmeshInfo* endMesh; void* filter; unsigned mode; unsigned char flags[4];
};
struct RouteManager;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
bool BSPathingLocation_ResolveNavMeshInfo(const BSPathingLocation*);
void BSScrapNavmeshInfoPath_ctor(Route*);
void BSTArray_dtor_BSTSmartPointer_BSPathingDoor(ScrapArray<NavLink*>*);
void BSScrapArrayAllocator_Deallocate(ScrapArray<void*>*);
void BSTArrayBase_dtor(unsigned*);
bool BSPathing_BuildNavmeshInfoPathUsingPrecomputedPaths(RouteManager*, unsigned, const Point*, MeshInfo*, const Point*, MeshInfo*, Route*, unsigned);
float BSPathing_ComputeApproxPathLengthFromInfoSearchResults(RouteManager*, const BSPathingLocation*, const BSPathingLocation*, const Route*);
ObjectHandle* PathingDoor_QDoor(NavLink*, ObjectHandle*);
void TeleportDoorSearch_ctor(TeleportDoorSearch*);
void TeleportDoorSearch_dtor(TeleportDoorSearch*);
void TeleportPath_ctor(DoorResults*);
void TeleportPath_dtor(DoorResults*);
bool TeleportDoorSearch_BuildNodePath(TeleportDoorSearch*, const BSPathingLocation*, const BSPathingLocation*, DoorResults*, unsigned, float, void*, unsigned);
ObjectHandle* TESObjectREFR_GetHandle(Door*, ObjectHandle*);
void BSNavmeshInfoSearch_ctor(BSNavmeshInfoSearch*);
void BSNavmeshInfoSearch_dtor(BSNavmeshInfoSearch*);
void Pathing_GetPathingCell_TESObjectREFR(RouteManager*, Door*, BSPathingCell**);
void BSPathingLocation_ctor_BSTSmartPointer(BSPathingLocation*, const Point*, BSPathingCell**);
void BSPathingLocation_dtor(BSPathingLocation*);
bool BSNavmeshInfoSearch_Pathfind(BSNavmeshInfoSearch*, unsigned, const Point*, MeshInfo*, const Point*, MeshInfo*, Route*, unsigned, bool);
const Point* TESObjectREFR_GetLinkedDoorTeleportPosition(Door*);
void* TESObjectREFR_GetTeleport(Door*);
const Point* DoorTeleportData_GetTeleportPosition(void*);

static inline void clearRoute(Route& route) {
    BSTArray_dtor_BSTSmartPointer_BSPathingDoor(&route.links);
    if (route.steps.data) {
        BSScrapArrayAllocator_Deallocate(&route.steps);
        route.steps.count = 0;
    }
    BSTArrayBase_dtor(&route.steps.count);
}

// Finds the next door on a route and optionally measures the distance to the destination.
bool Pathing_FindFirstDoorToGoal(RouteManager* manager, BSPathingLocation& arStartLoc, BSPathingLocation& arGoalLoc, void* arLockData,
                   ObjectHandle* outHandle, unsigned aeDoorLockDisp, float* apfApproxDistOut) {
    outHandle->value = BSUntypedPointerHandle_21_5_hNull;
    bool found = false, searchDoors = true;
    if (BSPathingLocation_ResolveNavMeshInfo(&arStartLoc) && BSPathingLocation_ResolveNavMeshInfo(&arGoalLoc)) {
        Route infoPath;
        BSScrapNavmeshInfoPath_ctor(&infoPath);
        MeshInfo* goalMesh = arGoalLoc.mesh;
        MeshInfo* startMesh = arStartLoc.mesh;
        if (BSPathing_BuildNavmeshInfoPathUsingPrecomputedPaths(manager, 0, &arStartLoc.position, startMesh, &arGoalLoc.position, goalMesh, &infoPath, aeDoorLockDisp)) {
            searchDoors = false;
            if (apfApproxDistOut) *apfApproxDistOut = BSPathing_ComputeApproxPathLengthFromInfoSearchResults(manager, &arStartLoc, &arGoalLoc, &infoPath);
            if (infoPath.links.count) {
                for (unsigned i = 0; i < infoPath.links.count; ++i) {
                    if (infoPath.links.data[i]) {
                        ObjectHandle handle;
                        *outHandle = *PathingDoor_QDoor(infoPath.links.data[i], &handle);
                        found = true;
                    }
                }
            }
        }
        clearRoute(infoPath);
    }
    if (searchDoors) {
        TeleportDoorSearch teleSearch;
        TeleportDoorSearch_ctor(&teleSearch);
        DoorResults telePath;
        TeleportPath_ctor(&telePath);
        if (TeleportDoorSearch_BuildNodePath(&teleSearch, &arStartLoc, &arGoalLoc, &telePath, 0, 0.0f, arLockData, aeDoorLockDisp)) {
            if (telePath.count) {
                Door* first = telePath.doors[0].door;
                ObjectHandle handle;
                *outHandle = *TESObjectREFR_GetHandle(first, &handle);
                found = true;
                if (apfApproxDistOut) {
                    Point position = arStartLoc.position;
                    float total = 0;
                    unsigned index = 0;
                    BSNavmeshInfoSearch infoSearch;
                    BSNavmeshInfoSearch_ctor(&infoSearch);
                    Route infoPath;
                    BSScrapNavmeshInfoPath_ctor(&infoPath);
                    BSPathingCell* attached = 0;
                    Pathing_GetPathingCell_TESObjectREFR(manager, first, &attached);
                    BSPathingLocation doorLoc;
                    BSPathingLocation_ctor_BSTSmartPointer(&doorLoc, &first->position, &attached);
                    BSPathingCell* held = attached;
                    if (held && !_InterlockedDecrement(&held->references))
                        delete held;
                    if (BSPathingLocation_ResolveNavMeshInfo(&doorLoc) &&
                       BSNavmeshInfoSearch_Pathfind(&infoSearch, 0, &arStartLoc.position, arStartLoc.mesh, &doorLoc.position, doorLoc.mesh, &infoPath, aeDoorLockDisp, false)) {
                        total = BSPathing_ComputeApproxPathLengthFromInfoSearchResults(manager, &arStartLoc, &doorLoc, &infoPath);
                        position = *TESObjectREFR_GetLinkedDoorTeleportPosition(first);
                        index = 1;
                    }
                    for (; index < telePath.count; ++index) {
                        Door* door = telePath.doors[index].door;
                        total += door->position.distance(position);
                        position = *DoorTeleportData_GetTeleportPosition(TESObjectREFR_GetTeleport(door));
                    }
                    *apfApproxDistOut = arGoalLoc.position.distance(position)+total;
                    BSPathingLocation_dtor(&doorLoc);
                    clearRoute(infoPath);
                    BSNavmeshInfoSearch_dtor(&infoSearch);
                }
            } else if (apfApproxDistOut) *apfApproxDistOut = arStartLoc.position.distance(arGoalLoc.position);
        }
        TeleportPath_dtor(&telePath);
        TeleportDoorSearch_dtor(&teleSearch);
    }
    return found;
}

// @f4 0x14076cb60  shared/pathfinding/pathing/Pathfind.cpp:2477
// src: PC_PDB_2019 0x14076cb60
//
// One step of "add the avoid nodes of every nearby actor": resolve the handle, skip the actor the
// search is for, and when another actor is close enough, append the avoid node for its position
// to the caller's array.

class Actor;

class __declspec(align(16)) NiPoint3
{
public:
    NiPoint3 operator-(const NiPoint3& arOther) const
    {
        NiPoint3 kResult;
        kResult.x = x - arOther.x;
        kResult.y = y - arOther.y;
        kResult.z = z - arOther.z;
        return kResult;
    }

    float SqrLength() const
    {
        __m128 kSquares = _mm_mul_ps(_mm_load_ps(&x), _mm_load_ps(&x));
        __m128 kLanes = _mm_shuffle_ps(kSquares, kSquares, _MM_SHUFFLE(2, 1, 2, 1));
        kSquares = _mm_add_ss(kSquares, kLanes);
        kLanes = _mm_shuffle_ps(kLanes, kLanes, _MM_SHUFFLE(1, 1, 1, 1));
        kSquares = _mm_add_ss(kSquares, kLanes);
        return _mm_cvtss_f32(kSquares);
    }

    float x;
    float y;
    float z;
};

// The handle type: a bare index into the handle manager's table.
template <int Size, int Bits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};


// The counted pointer the handle manager hands out.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;       // 0x00
};


// The polymorphic sub-object of an actor that reports the radius used for avoid nodes.  Only the
// slot this function calls is modelled; the preceding slots keep it at 0x58.
class IMovementState
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual float GetRadius();
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    uint8_t aucUnk30[0xa0];             // 0x30
    NiPoint3 kLocation;                 // 0xd0
    uint8_t aucUnkDC[0x48];             // 0xe0
    IMovementState kRadiusSource;  // 0x128
};

// The handle manager of actors and the way to turn a handle into a pointer.
class HandleManager
{
public:
    typedef BSUntypedPointerHandle<21, 5> HandleType;
};

template <class T, class H>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, typename H::HandleType>& arHandle,
                                NiPointer<T>& arSmartPointer);
};

class BSPathingAvoidNode
{
public:
    NiPoint3 kLocation;     // 0x00
    float fRadius;          // 0x0c
};

// The engine's dynamic array, kept as the allocator followed by the element count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B, class C>
    uint32_t Add(A aItem, B aArg1, C aArg2);
};

typedef BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator> BSPathingAvoidNodeArray;

namespace Pathing
{
    struct AddAvoidNodesForActorFunctor
    {
        AddAvoidNodesForActorFunctor(BSPathingAvoidNodeArray& arOutArray, const Actor& arThisActor, float afRadius);

        bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);

        NiPoint3 ThisActorLocation;             // 0x00
        BSPathingAvoidNodeArray& rOutArray;     // 0x10
        const Actor& rThisActor;                // 0x18
        float fThisActorRadius;                 // 0x20
        float fMaxDistance;                     // 0x24
    };
}

bool Pathing::AddAvoidNodesForActorFunctor::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);

    Actor* pActor = spactor.m_pObject;
    if (pActor)
    {
        if (pActor != &rThisActor)
        {
            NiPoint3 kDelta;
            kDelta.x = ThisActorLocation.x - pActor->kLocation.x;
            kDelta.y = ThisActorLocation.y - pActor->kLocation.y;
            kDelta.z = ThisActorLocation.z - pActor->kLocation.z;
            const float fDistance = kDelta.SqrLength();
            const float fRadius = pActor->kRadiusSource.GetRadius();

            if (fDistance < (fRadius + fMaxDistance) * (fRadius + fMaxDistance))
                rOutArray.Add<const NiPoint3&, float, float>(pActor->kLocation, fRadius + fThisActorRadius, fRadius);
        }

        pActor->DecRefCount();
    }

    return true;
}
