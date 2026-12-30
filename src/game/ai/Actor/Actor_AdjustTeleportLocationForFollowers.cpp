#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include "BSPathingLocation.h"
#include "Actor.h"

class TESObjectCELL;
class TESWorldSpace;
class BSNavmesh;
class BSPathingSpace;
class BSPathingSolution;

typedef BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> BSPathingCellPtr;

// src: PDB 1.10.155 (BSPathingCell vtable)
class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType();
    virtual void Write(void* apStream);
    virtual void Read(void* apStream);
    virtual void FixupNumericID(void* apVisitor);
    virtual bool IsEqual(const BSPathingCellPtr& arCell);
    virtual void GetSpace(void* arSpace);
    virtual void* GetBhkWorld();
    virtual bool QValid();
    virtual bool QAttached();
    virtual bool QLoaded();
    virtual bool IsInSameSpace(const BSPathingCellPtr& arCell);   // slot 11
};

// src: PDB 1.10.155
struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh* apNavmesh, unsigned short ausTriangle, const NiPoint3& arNormal);
};

// src: PDB 1.10.155
class FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
public:
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMaxDistBelow, float afMaxDistAbove);
    virtual ~FindTriangleForLocationTraversableFilter() {}
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh* apNavmesh, unsigned short ausTriangle, const NiPoint3& arNormal);

    unsigned char ucTraversalFlags;
    float fMaxDistBelow;
    float fMaxDistAbove;
};

// BSPathingLocation members (the shared header gives the layout only)
void BSPathingLocation_ctor(BSPathingLocation* apThis);                                         // BSPathingLocation::BSPathingLocation()
void BSPathingLocation_ctor_2(BSPathingLocation* apThis, const BSPathingLocation& arOther);       // BSPathingLocation::BSPathingLocation(const BSPathingLocation&)
void BSPathingLocation_dtor(BSPathingLocation* apThis);                                         // BSPathingLocation::~BSPathingLocation
BSPathingLocation* BSPathingLocation_operator_assign(BSPathingLocation* apThis, const BSPathingLocation& arOther);   // BSPathingLocation::operator=
const BSPathingCellPtr& BSPathingLocation_GetCell(const BSPathingLocation* apThis);               // BSPathingLocation::GetCell
bool BSPathingLocation_HasNavMeshData(const BSPathingLocation* apThis);                                   // BSPathingLocation::HasNavMeshData
bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation* apThis, FindTriangleForLocationFilter& arFilter);   // BSPathingLocation::ResolveNavMeshInfo

// Q14: ends a BSPathingLocation's lifetime at scope exit (the shared header declares no destructor)
struct PathingLocationScope
{
    BSPathingLocation* pLocation;
    ~PathingLocationScope() { BSPathingLocation_dtor(pLocation); }
};

// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

// src: PDB 1.10.155
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    bool FindClosestPointOnVirtualPath(BSPathingLocation& arLocation, BSPathingLocation& arClosest, float& arfParameter);
    bool FindPointOnVirtualPath(float afStartParameter, float afDistance, bool abForward, float& arfParameter, BSPathingLocation& arLocation) const;

    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: PDB 1.10.155
struct BSPathingSolutionPtr
{
    BSPathingSolution* pPtr;
};

// src: PDB 1.10.155
class BSPathing
{
public:
    struct CheckLineOfSightFilter;
    bool CheckLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation* apIntersection, CheckLineOfSightFilter* apFilter);
};

// src: PDB 1.10.155
class Pathing : public BSPathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorld);
    bool GetNavMeshZForLocation(const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorld, float& arfZ);
};

namespace MovementUtils
{
    void ComputeDirectionFromEulerAngles(const NiPoint3& arAngles, NiPoint3& arDirection);
}

// src: PDB 1.10.155
struct IMovementQueryPathingState : public IMovementInterface
{
    virtual bool GetCurrentRequest(void* arRequest);
    virtual bool GetCurrentPath(BSPathingSolutionPtr& arPath);
};

// src: PDB 1.10.155
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual bool RegisterInterface(const BSFixedString& arName, IMovementInterface* apInterface);
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arName) const;

    BSIntrusiveRefCounted refCounted;
};

// src: PDB 1.10.155 (IMovementState vtable; ActorState.h leaves these slots unresolved)
struct MovementStateQueries
{
    virtual ~MovementStateQueries();
    virtual unsigned int DoGetNumericID();
    virtual void DoGetPathingLocation(BSPathingLocation& arLocation);
    virtual void DoGetLocation(NiPoint3& arLocation);
    virtual void DoGetEulerAngles(NiPoint3& arAngles);
    virtual float DoGetMovementSpeed();
    virtual float DoGetAnimationSpeed();
    virtual float DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed(NiPoint3& arSpeed);
    virtual void DoGetMovementRotation(NiPoint3& arRotation);
    virtual bool DoGetCurrentMaxSpeeds(void* arSpeeds);
    virtual float DoGetMovementRadius();   // slot 11
};

float Actor_ComputeOffsetForFollowers(Actor* apActor);            // Actor::ComputeOffsetForFollowers
unsigned char Actor_GetTraversalFlags(const Actor* apActor);   // Actor::GetTraversalFlags

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;        // Pathing singleton instance
extern BSFixedString IMovementQueryPathingState_TypeString;   // IMovementQueryPathingState::TypeString
extern NiPoint3 NiPoint3_ZERO;        // NiPoint3::ZERO

struct ActorFollowers : Actor
{
    bool AdjustTeleportLocationForFollowers(TESObjectCELL* apCell, TESWorldSpace* apWorld, float afHeading, NiPoint3& arInOutLocation);
};

// src: PC_PDB_2019 0x140d85f40
bool ActorFollowers::AdjustTeleportLocationForFollowers(TESObjectCELL* apCell, TESWorldSpace* apWorld, float afHeading, NiPoint3& arInOutLocation)
{
    float fOffset = Actor_ComputeOffsetForFollowers(this);
    bool bResult = fOffset > 0.0f;
    if (bResult)
    {
        MovementControllerNPC* pController = spMovementController.pPtr;
        if (pController)
            _InterlockedIncrement(&pController->refCounted.uiRefCount);
        bResult = pController != 0;
        if (bResult)
        {
            IMovementQueryPathingState* pPathingState = static_cast<IMovementQueryPathingState*>(pController->GetInterface(IMovementQueryPathingState_TypeString));
            bResult = pPathingState != 0;
            if (bResult)
            {
                BSPathingSolutionPtr sppath;
                sppath.pPtr = 0;
                bResult = pPathingState->GetCurrentPath(sppath);
                if (bResult)
                {
                    BSPathingLocation startingPathingLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(arInOutLocation, apCell, apWorld);
                    BSPathingLocation ignoreLoc;
                    BSPathingLocation_ctor(&ignoreLoc);
                    float fclosestPathLocParameter = 0.0f;
                    bResult = sppath.pPtr->FindClosestPointOnVirtualPath(startingPathingLoc, ignoreLoc, fclosestPathLocParameter);
                    if (bResult)
                    {
                        BSPathingLocation teleportPathLoc;
                        BSPathingLocation_ctor(&teleportPathLoc);
                        float fignore;
                        bResult = sppath.pPtr->FindPointOnVirtualPath(fclosestPathLocParameter, fOffset, true, fignore, teleportPathLoc);
                        if (bResult && BSPathingLocation_GetCell(&teleportPathLoc).pPtr && BSPathingLocation_GetCell(&startingPathingLoc).pPtr
                            && BSPathingLocation_GetCell(&teleportPathLoc).pPtr->IsInSameSpace(BSPathingLocation_GetCell(&startingPathingLoc)))
                        {
                            arInOutLocation = teleportPathLoc.Location;
                        }
                        BSPathingLocation_dtor(&teleportPathLoc);
                    }
                    BSPathingLocation_dtor(&ignoreLoc);
                    BSPathingLocation_dtor(&startingPathingLoc);
                }
                BSPathingSolution* pPath = sppath.pPtr;
                if (pPath && _InterlockedDecrement(&pPath->uiRefCount) == 0)
                    delete pPath;
            }
        }

        if (!bResult)
        {
            float fRadius = reinterpret_cast<MovementStateQueries*>(static_cast<ActorState*>(this))->DoGetMovementRadius();
            NiPoint3 directionVector = NiPoint3_ZERO;
            MovementUtils::ComputeDirectionFromEulerAngles(NiPoint3(0.0f, 0.0f, afHeading), directionVector);

            BSPathingLocation teleportLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(arInOutLocation, apCell, apWorld);
            PathingLocationScope teleportLocScope = { &teleportLoc };
            FindTriangleForLocationTraversableFilter filter(Actor_GetTraversalFlags(this), 0.0f, 64.0f);
            if (BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&teleportLoc, filter) && BSPathingLocation_HasNavMeshData(&teleportLoc))
            {
                NiPoint3 targetPoint = arInOutLocation;
                targetPoint += directionVector * fOffset;
                NiPoint3 checkRayCastPoint = targetPoint + directionVector * fRadius;
                BSPathingLocation targetLoc;
                BSPathingLocation_ctor_2(&targetLoc, teleportLoc);
                BSPathingLocation intersectionLoc;
                BSPathingLocation_ctor(&intersectionLoc);
                if (BSTSingletonSDMBase_pinstanceS_Pathing->CheckLineOfSight(teleportLoc, targetPoint, &intersectionLoc, 0)
                    && (BSPathingLocation_operator_assign(&targetLoc, intersectionLoc), BSTSingletonSDMBase_pinstanceS_Pathing->CheckLineOfSight(targetLoc, checkRayCastPoint, &intersectionLoc, 0)))
                {
                    arInOutLocation = targetLoc.Location;
                }
                else
                {
                    NiPoint3 toIntersection = intersectionLoc.Location - arInOutLocation;
                    if (toIntersection.x * toIntersection.x + toIntersection.y * toIntersection.y + toIntersection.z * toIntersection.z > fRadius * fRadius)
                    {
                        arInOutLocation.x = (directionVector.x * fRadius - intersectionLoc.Location.x) * -1.0f;
                        arInOutLocation.y = (directionVector.y * fRadius - intersectionLoc.Location.y) * -1.0f;
                        arInOutLocation.z = (directionVector.z * fRadius - intersectionLoc.Location.z) * -1.0f;
                        BSTSingletonSDMBase_pinstanceS_Pathing->GetNavMeshZForLocation(arInOutLocation, apCell, apWorld, arInOutLocation.z);
                    }
                }
                BSPathingLocation_dtor(&intersectionLoc);
                BSPathingLocation_dtor(&targetLoc);
            }
        }

        if (pController && _InterlockedDecrement(&pController->refCounted.uiRefCount) == 0)
            delete pController;
    }
    return bResult;
}
