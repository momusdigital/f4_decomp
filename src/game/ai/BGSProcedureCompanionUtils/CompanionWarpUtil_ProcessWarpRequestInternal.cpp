// Warps a companion next to the actor it follows: the goal is the target's pathing location plus an offset; it is
// fitted on the navmesh clear of nearby actors (or snapped to the closest triangle, and lifted to the water surface
// when the target swims), checked for line of sight and a straight path, and the subject is warped there.
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "OBJ_REFR.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "NiPointer.h"
#include "IMovementInterface.h"
#include "types/ActorMover.h"
#include "types/BSNavmeshTriangle.h"

class TESObjectCELL;
class BSNavmesh;
class BSNavmeshInfo;
class Actor;


// Q14: a 16-byte aligned point whose SIMD results are written with the store intrinsic
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
    // Q14: the offset is added with the other point as the first operand
    const AlignedPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    AlignedPoint3A& operator+=(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_add_ps(pt, *this)); return *this; }
};

template<> class BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle(const BSPointerHandle& kRhs) { iBits = kRhs.iBits; }
};

template<> class BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Release(pPtr); }
    static void Release(BSNavmesh* apObject);
    BSNavmesh* operator->() const { return pPtr; }
    operator BSNavmesh*() const { return pPtr; }

    BSNavmesh* pPtr;
};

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

extern const float real_3eaaaa9f;


class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    bool FindClosestTriangleForLocation(const NiPoint3& akLocation, FindTriangleForLocationFilter& arFilter,
        unsigned short& arusTriangle, bool& arbPointInside, float* apfZDiff) const;
    bool FindClosestTriangleForLocation(const NiPoint3& akLocation, unsigned short& arusTriangle, bool& arbPointInside,
        float* apfZDiff) const;

    unsigned int uiRefCount;
    BSTArrayHeapAllocator Vertices;
    unsigned int uiVertexCount;
    BSTArrayHeapAllocator Triangles;
    unsigned int uiTriangleCount;
};

inline void BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::Release(BSNavmesh* apObject)
{
    if (apObject && _InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
        delete apObject;
}

class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const NiPoint3& akLocation, const BSPathingLocation& arNavInfo);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arRhs);
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>& arspMesh) const;
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(); }
    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    template<class A1, class A2, class A3> unsigned int Add(A1 a1, A2 a2, A3 a3);
};

class BSPathingAvoidNode
{
public:
    NiPoint3 Location;
    float fRadius;
    float fCost;
};

class BSPathingAvoidNodeArray : public BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
{
public:
    BSPathingAvoidNodeArray() : uiFlags(0) {}
    ~BSPathingAvoidNodeArray() { Clear(); }

    unsigned int uiFlags;
};

class NavMeshSearchFitSphere
{
public:
    NavMeshSearchFitSphere();
    virtual ~NavMeshSearchFitSphere();
    bool FindClosestLocationForSphere(BSPathingLocation& arResult, float afSearchRadius, float afSphereRadius,
        BSPathingLocation& arStart, BSPathingAvoidNodeArray* apAvoidNodes, unsigned char aucTraversalFlags, bool abCheckLOS);

    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
    uint64_t unk070, unk078, unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0, unk0C8, unk0D0;
    uint64_t unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, spExtraList_pPtr, unk108, unk110, pPostUpdateDispelList, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1A0;
    uint64_t unk1A8;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetRelevantWaterHeight() const;

    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};

class IMovementState
{
public:
    virtual ~IMovementState();
    virtual unsigned int DoGetMovementHandle();
    virtual void DoGetUnk02();
    virtual void DoGetPosition(NiPoint3& arPos) const;
    virtual void DoGetAngle(NiPoint3& arAngle) const;
    virtual float DoGetMovementSpeed() const;
    virtual void DoGetUnk06();
    virtual float DoGetLookingHeading() const;
    virtual float DoGetMovementRotation() const;
    virtual void DoGetUnk09();
    virtual float DoGetFloatHeight() const;
    virtual float DoGetWidth() const;
};

class ActorState : public IMovementState
{
public:
    unsigned int uiFlags1;
    unsigned int uiFlags2;
};

class MovementControllerNPC;


class IMovementSetWarp : public IMovementInterface
{
public:
    virtual void RequestWarp(const BSPathingLocation& arLocation, const NiPoint3& arAngle);
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual bool RegisterInterface(const BSFixedString& name, IMovementInterface& interface);
    virtual const IMovementInterface* QInterface(const BSFixedString& name) const;
    virtual IMovementInterface* GetInterface(const BSFixedString& name);
};

class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    bool GetCachedPathingLocation(BSPathingLocation& arLocation) const;
    float GetFloatHeight() const;
    bool IsOnMount() const;
    bool GetMount(NiPointer<Actor>& arspMount) const;
    unsigned char GetTraversalFlags() const;
    float GetRadius() const;
    ActorMover* GetCurrentActorMover() const;

    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    ActorState MovementState;
};


class IPathingWaterHeight
{
public:
    virtual ~IPathingWaterHeight();
    virtual void GetPotentialNavMeshInfoForLocation();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void GetSelectedDebugRef();
    virtual void GetPathingDoorFromCollision();
    virtual float GetWaterHeight(const BSPathingLocation& arLocation) const;
};

class Pathing
{
public:
    class AddAvoidNodesForActorFunctor
    {
    public:
        AddAvoidNodesForActorFunctor(BSPathingAvoidNodeArray& arNodes, const Actor& arActor, float afRadius);
        bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);

        BSPathingAvoidNodeArray* pNodes;
        const Actor* pActor;
        float fRadius;
        unsigned int unk14;
        uint64_t ExpiredNavmeshArray_pBuffer;
        uint64_t unk20;
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    IPathingWaterHeight WaterHeight;
};

class ProcessLists
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t MovementSyncSema_hSemaphore;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> highActorHandles;
};

class CombatUtilities
{
public:
    static bool CheckStraightPathNavmeshFast(TESObjectREFR* apRef, const NiPoint3& akStart, NiPoint3& akEnd, float afRadius);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern BSFixedString IMovementMessageInterface_TypeString;
extern const float real_41200000;
extern const float real_43c80000;
extern const float real_43480000;
extern const float real_bf800000;

class CompanionWarpUtil
{
private:
    bool IsInAirCheck(const Actor& aWarpSubject, const Actor& aWarpToTarget) const;
    bool CheckTargetCellForFollowerWarping(const Actor& aWarpSubject, const Actor& aWarpToTarget);
    bool CheckIsOutOfLos(const Actor& aWarpSubject);
    bool CheckSphereOutOfLos(const NiPoint3A& akPoint, float afRadius);
    bool ProcessWarpRequestInternal(const Actor& aWarpSubject, const Actor& aWarpToTarget, NiPoint3A& aOffsetVector, bool aCheckLOS);

public:
    float PathToStraightLineFailRatio;
    unsigned short FailCount;
    unsigned short FailThreshold;
    unsigned short FramesToSkip;
    unsigned short FramesToWaitAfterWarp;
};

// src: PC_PDB_2019 0x140837c90
bool CompanionWarpUtil::ProcessWarpRequestInternal(const Actor& aWarpSubject, const Actor& aWarpToTarget, NiPoint3A& aOffsetVector, bool aCheckLOS)
{
    bool bSuccess = false;
    IMovementSetWarp* pWarpInterface = 0;
    if (aWarpSubject.QMovementControllerNPC().pPtr
        && (pWarpInterface = static_cast<IMovementSetWarp*>(aWarpSubject.QMovementControllerNPC().pPtr->GetInterface(IMovementMessageInterface_TypeString))) != 0
        && !IsInAirCheck(aWarpSubject, aWarpToTarget)
        && CheckTargetCellForFollowerWarping(aWarpSubject, aWarpToTarget)
        && (!aCheckLOS || CheckIsOutOfLos(aWarpSubject)))
    {
        BSPathingLocation targetLocation;
        aWarpToTarget.GetCachedPathingLocation(targetLocation);
        BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> navmeshPtr;
        targetLocation.GetNavMesh(navmeshPtr);
        if (navmeshPtr)
        {
            FramesToSkip = FramesToWaitAfterWarp;
            FailCount = 0;

            AlignedPoint3A goalPosition(targetLocation.Location);
            goalPosition += aOffsetVector;

            bool bInWater = aWarpToTarget.GetRelevantWaterHeight() > aWarpToTarget.data.Location.z;
            if (bInWater)
            {
                float fWaterHeight = BSTSingletonSDMBase_pinstanceS_Pathing->WaterHeight.GetWaterHeight(targetLocation);
                float fSurface = targetLocation.Location.z > fWaterHeight ? targetLocation.Location.z : fWaterHeight;
                goalPosition.z = aWarpSubject.GetFloatHeight() + fSurface + real_41200000;
            }

            BSPathingLocation goalLocation;
            if (!bInWater)
            {
                BSPathingAvoidNodeArray avoidNodeArray;
                Pathing::AddAvoidNodesForActorFunctor addAvoidNodes(avoidNodeArray, aWarpSubject, real_43c80000);
                ProcessLists* pProcessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
                bool bContinue = true;
                for (unsigned int i = 0; i < pProcessLists->highActorHandles.size && bContinue; ++i)
                    bContinue = addAvoidNodes(pProcessLists->highActorHandles[i]);

                float fSubjectWidth = aWarpSubject.MovementState.DoGetWidth();
                if (aWarpToTarget.pParentCell)
                {
                    float fTargetWidth = aWarpToTarget.MovementState.DoGetWidth();
                    if (aWarpToTarget.IsOnMount())
                    {
                        NiPointer<Actor> spmount;
                        if (aWarpToTarget.GetMount(spmount) && spmount)
                            fTargetWidth = spmount->MovementState.DoGetWidth();
                    }
                    avoidNodeArray.Add<const NiPoint3&, float, float>(aWarpToTarget.data.Location, fTargetWidth + fSubjectWidth, fTargetWidth);
                }

                BSPathingLocation testLocation(goalPosition, targetLocation);
                NavMeshSearchFitSphere fitSphere;
                bSuccess = fitSphere.FindClosestLocationForSphere(testLocation, real_43480000, fSubjectWidth, goalLocation,
                    &avoidNodeArray, aWarpToTarget.GetTraversalFlags(), true);
            }

            if (!bSuccess)
            {
                // Q14: the closest-triangle outputs are declared ahead of the filter (store order)
                unsigned short triIndex = 0xFFFF;
                bool pointOnNavMesh = false;
                FindTriangleForLocationFilterCheckDeltaZ filter(3.402823466e+38f, 3.402823466e+38f);
                if (bInWater)
                    bSuccess = navmeshPtr->FindClosestTriangleForLocation(goalPosition, filter, triIndex, pointOnNavMesh, 0);
                else
                    bSuccess = navmeshPtr->FindClosestTriangleForLocation(goalPosition, triIndex, pointOnNavMesh, 0);

                if (bSuccess)
                {
                    if (!pointOnNavMesh && triIndex != 0xFFFF)
                    {
                        const BSNavmeshTriangle& tri = static_cast<const BSNavmeshTriangle*>(navmeshPtr->Triangles.data)[triIndex];
                        NiPoint3 center;
                        center = static_cast<const NiPoint3*>(navmeshPtr->Vertices.data)[tri.Vertices[0]];
                        center += static_cast<const NiPoint3*>(navmeshPtr->Vertices.data)[tri.Vertices[1]];
                        center += static_cast<const NiPoint3*>(navmeshPtr->Vertices.data)[tri.Vertices[2]];
                        center *= real_3eaaaa9f;
                        goalPosition = center;
                    }

                    goalLocation = BSPathingLocation(goalPosition, targetLocation);
                    if (bInWater)
                    {
                        goalPosition.z = BSTSingletonSDMBase_pinstanceS_Pathing->WaterHeight.GetWaterHeight(goalLocation) + aWarpSubject.GetFloatHeight() + real_41200000;
                        goalLocation = BSPathingLocation(goalPosition, targetLocation);
                        goalLocation.ResolveNavMeshInfo(filter);
                    }

                    AlignedPoint3A endLoc(goalLocation.Location);
                    bSuccess = CheckSphereOutOfLos(endLoc, aWarpSubject.GetRadius());
                }
            }

            if (bSuccess)
            {
                if (goalLocation.usTriangle != 0xFFFF)
                {
                    NiPoint3 startPoint(targetLocation.Location);
                    bSuccess = CombatUtilities::CheckStraightPathNavmeshFast(const_cast<Actor*>(&aWarpToTarget), goalLocation.Location, startPoint, real_bf800000);
                }
                if (bSuccess && goalLocation.usTriangle != 0xFFFF)
                {
                    NiPoint3 actorEuler;
                    aWarpSubject.MovementState.DoGetAngle(actorEuler);
                    if (aWarpSubject.GetCurrentActorMover())
                        aWarpSubject.GetCurrentActorMover()->ClearPath();
                    pWarpInterface->RequestWarp(goalLocation, actorEuler);
                }
            }
        }
    }

    if (!bSuccess)
        ++FramesToSkip;
    return bSuccess;
}
