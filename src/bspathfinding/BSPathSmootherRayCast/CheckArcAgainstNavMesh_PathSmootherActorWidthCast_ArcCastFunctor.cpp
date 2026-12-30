#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include "shared/FindMatchingEdgeFunctorUseHandles.h"
#include "types/IPathSmootherRayCast.h"
#include "types/Sphere.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14252c410 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, T1) are ours; untouched ranges
// are gaps named by their offset)

class BSPathingLockData;
class BSNavmesh;

// src: PDB 1.10.155 (enumeration)
enum ANGLE_DIRECTION
{
    AD_NONE = -1,
    AD_CCW = 0,
    AD_CW = 1,
    AD_COUNT = 2
};

// src: PDB 1.10.155 (enumeration)
enum EDGE_EXTRA_INFO_TYPE
{
    EIT_INVALID = -1,
    EIT_PORTAL = 0,
    EIT_LEDGE_UP = 1,
    EIT_LEDGE_DOWN = 2,
    EIT_ENABLE_DISABLE_PORTAL = 3
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 0x140ba7c70 (the assignment of a pointer); src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (the constructors, the copy assignment, parameter names, members at their offsets, static members, the size, 0x8)
struct AngleSinCos
{
    AngleSinCos(const AngleSinCos& arSinCos) : fCos(arSinCos.fCos), fSin(arSinCos.fSin) {}
    AngleSinCos(float afCos, float afSin) : fCos(afCos), fSin(afSin) {}
    AngleSinCos(float afAngle) : fCos(cosf(afAngle)), fSin(sinf(afAngle)) {}
    AngleSinCos();
    AngleSinCos& operator=(const AngleSinCos& arSinCos)
    {
        fCos = arSinCos.fCos;
        fSin = arSinCos.fSin;
        return *this;
    }

    AngleSinCos operator+(const AngleSinCos& arOther) const
    {
        return AngleSinCos(fCos * arOther.fCos - fSin * arOther.fSin, fCos * arOther.fSin + fSin * arOther.fCos);
    }

    NiPoint3 ComputePoint3(float afRadius) const
    {
        return NiPoint3(fCos * afRadius, fSin * afRadius, 0.0f);
    }

    static const float fAngleSinCosDefaultToleranceC;
    static const AngleSinCos AngleSinCos0;
    static const AngleSinCos AngleSinCosPI2;
    static const AngleSinCos AngleSinCosPI;

    float fCos;
    float fSin;
};

// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, the size, 0x14)
struct AngleSinCosArc
{
    AngleSinCosArc(const AngleSinCosArc& arRange);
    AngleSinCosArc(const AngleSinCos& arStart, const AngleSinCos& arEnd, ANGLE_DIRECTION aeDir);
    AngleSinCosArc();

    bool WithinRange(const AngleSinCos& arAngle) const;

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};


// src: PDB 1.10.155 (the constructors, the copy assignment, parameter names, members at their offsets, the size, 0x10)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle) : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle) {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle) : pNavMesh(apNavMesh), usTriangle(ausTriangle) {}
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& aTriHandle)
    {
        pNavMesh = aTriHandle.pNavMesh;
        usTriangle = aTriHandle.usTriangle;
        return *this;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    unsigned char unknown00a[0x6];
};

// src: PDB 1.10.155 (base, the constructors, the copy assignment, parameter names, members at their offsets, the size, 0x18)
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& aNavMeshEdgeHandle) : BSFastNavmeshTriHandle(aNavMeshEdgeHandle), iEdgeIndex(aNavMeshEdgeHandle.iEdgeIndex) {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle& aTriangleHandle, int aiEdgeIndex) : BSFastNavmeshTriHandle(aTriangleHandle), iEdgeIndex(aiEdgeIndex) {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle, int aiEdgeIndex) : BSFastNavmeshTriHandle(apNavMesh, ausTriangle), iEdgeIndex(aiEdgeIndex) {}
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& aNavMeshEdgeHandle)
    {
        BSFastNavmeshTriHandle::operator=(aNavMeshEdgeHandle);
        iEdgeIndex = aNavMeshEdgeHandle.iEdgeIndex;
        return *this;
    }

    int iEdgeIndex;
    unsigned char unknown014[0x4];
};

struct BSFastNavmeshTriLocation;

// src: PDB 1.10.155 (base, the constructors, the copy assignment, parameter names, members at their offsets, the size, 0x28)
struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle
{
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& arLocation);
    BSFastNavmeshEdgeLocation(const BSFastNavmeshTriLocation& arTriLocation, int aiEdgeIndex);
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeHandle& aEdgeHandle, const NiPoint3& arLocation);
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavMesh, unsigned short ausTriangle, int aiEdgeIndex, const NiPoint3& arLocation) : BSFastNavmeshEdgeHandle(apNavMesh, ausTriangle, aiEdgeIndex), Location(arLocation) {}
    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation& operator=(const BSFastNavmeshEdgeLocation& arLocation)
    {
        BSFastNavmeshEdgeHandle::operator=(arLocation);
        Location = arLocation.Location;
        return *this;
    }

    NiPoint3 Location;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 1 to 6 (overload groups in descending slot order), the size, 0x10)
class BSPathingLockData : public BSIntrusiveRefCounted
{
public:
    BSPathingLockData();

    virtual ~BSPathingLockData();
    virtual unsigned int GetType() const = 0;
    virtual bool CanTraverse(const BSTSmartPointer<class BSPathingDoor, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool CanTraverse(const BSTSmartPointer<class BSPathingDoor, BSTSmartPointerIntrusiveRefCount>&, float&) const = 0;
    virtual bool CanTraverse(const BSTSmartPointer<class BSPathingDoor, BSTSmartPointerIntrusiveRefCount>&, float&, bool&) const = 0;
    virtual void Write(class BSPathingStreamWrite&) const = 0;
    virtual void Read(class BSPathingStreamRead&) = 0;
};

// src: PDB 1.10.155 (the constructors, copy assignment, parameter names, members at their offsets, the size, 0x10)
class EdgeFilterFunctor
{
public:
    EdgeFilterFunctor(const EdgeFilterFunctor&);
    EdgeFilterFunctor(const unsigned char aucTraversalFlags, const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& arspActorLockData, bool aIgnoreLocks)
        : spActorLockData(arspActorLockData), ucTraversalFlags(aucTraversalFlags), IgnoreLocks(aIgnoreLocks)
    {
    }
    const EdgeFilterFunctor& operator=(const EdgeFilterFunctor&);

    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, const EDGE_EXTRA_INFO_TYPE aEdgeType);

    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;
    unsigned char ucTraversalFlags;
    bool IgnoreLocks;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x18)
struct BSPathSmootherRayCastParams
{
    float fPreferredCostMultiplier;
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;
    unsigned char ucTraversalFlags;
    bool IgnoreLocks;
};

// src: PC_PDB_2019 0x14001f320 (the constructor with its parameters); src: PDB 1.10.155 (class, static member, members, the member template Cast with its parameters)
class BSNavmeshRaycast
{
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStartLocation, const NiPoint3& arGoalLocation) : rStartLocation(arStartLocation), rGoalLocation(arGoalLocation) {}

    template <class T0, class T1>
    bool Cast(T0& arFindMatchingEdgeFunctor, T1& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation);

    static const float fEpsilonSC;

    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;
};


// src: PDB 1.10.155 (class, members at their offsets, the size, 0x28)
class PathSmootherActorWidthCast
{
public:
    struct ArcCastFunctor
    {
        ArcCastFunctor(const PathSmootherActorWidthCast& arActorWidthCast);

        const PathSmootherActorWidthCast& rActorWidthCast;
    };

    PathSmootherActorWidthCast(const PathSmootherActorWidthCast&);
    PathSmootherActorWidthCast(const BSPathSmootherRayCastParams& arParams, float afRadius, IPathSmootherRayCast& arCostComputingRaycast);

    BSPathSmootherRayCastParams SmoothingParams;
    IPathSmootherRayCast& rCostComputingRaycast;
    float fRadius;
};

// fArccastAngleIncC, read through its placeholder
extern float fArccastAngleIncC;
// BSNavmeshRaycast::fEpsilonSC, read through its placeholder
extern float BSNavmeshRaycast_fEpsilonSC;
// uiArccastAngleCountC, read through its placeholder; Q14: internal linkage, as the unit's own constant has, so the
// count stays in a register across the arc test
static unsigned int uiArccastAngleCountC;

// Q14: the arc test's body, defined in the unit so the caller knows it only reads its arguments
inline int GetAngleQuadrant(float afCross, float afDot)
{
    int iQuadrant = afCross < 0.0f ? 3 : 0;
    if (afDot < 0.0f)
        iQuadrant ^= 1;
    return iQuadrant;
}

bool AngleSinCosArc::WithinRange(const AngleSinCos& arAngle) const
{
    const AngleSinCos& rFrom = Dir == AD_CCW ? Start : End;
    const AngleSinCos& rTo = Dir == AD_CCW ? End : Start;
    float fToDot = rFrom.fCos * rTo.fCos + rFrom.fSin * rTo.fSin;
    float fAngleDot = rFrom.fCos * arAngle.fCos + rFrom.fSin * arAngle.fSin;
    float fToCross = rFrom.fCos * rTo.fSin - rTo.fCos * rFrom.fSin;
    float fAngleCross = rFrom.fCos * arAngle.fSin - rFrom.fSin * arAngle.fCos;
    int iAngleQuadrant = GetAngleQuadrant(fAngleCross, fAngleDot);
    int iToQuadrant = GetAngleQuadrant(fToCross, fToDot);
    if (iAngleQuadrant < iToQuadrant)
        return true;
    if (iAngleQuadrant != iToQuadrant)
        return false;
    if (iAngleQuadrant == 0 || iAngleQuadrant == 3)
        return fAngleCross <= fToCross;
    return fAngleCross >= fToCross;
}

namespace
{
    // src: PC_PDB_2019 0x14252c410 (the function template with its parameters)
    template <class T0>
    bool CheckArcAgainstNavMesh(T0& arRayCheckFunctor, const BSFastNavmeshEdgeLocation& arEntryLocation, const Sphere& arSphere, const AngleSinCosArc& arArc, BSFastNavmeshEdgeLocation& arReturnLocation);

    template <>
    bool CheckArcAgainstNavMesh<PathSmootherActorWidthCast::ArcCastFunctor>(PathSmootherActorWidthCast::ArcCastFunctor& arRayCheckFunctor, const BSFastNavmeshEdgeLocation& arEntryLocation, const Sphere& arSphere, const AngleSinCosArc& arArc, BSFastNavmeshEdgeLocation& arReturnLocation)
    {
        AngleSinCos arcAngleIncrement(arArc.Dir == AD_CCW ? fArccastAngleIncC : -fArccastAngleIncC);
        AngleSinCos currentGoalAngle = arArc.Start + arcAngleIncrement;
        NiPoint3 currentCenter = arSphere.Center;
        float fRadius = arSphere.fRadius;
        // Q14: the goal is built before the start location (store order)
        NiPoint3 currentGoalLoc = currentCenter + currentGoalAngle.ComputePoint3(fRadius);
        BSFastNavmeshEdgeLocation currentStartLocation(arEntryLocation.pNavMesh, arEntryLocation.usTriangle, -1, arEntryLocation.Location);
        BSFastNavmeshEdgeLocation currentEndLocation;
        unsigned int uiAngleCount = 0;
        float fEpsilonSqr = BSNavmeshRaycast_fEpsilonSC * BSNavmeshRaycast_fEpsilonSC;

        while (arArc.WithinRange(currentGoalAngle) && uiAngleCount < uiArccastAngleCountC)
        {
            // Q14: the functor's owner is read before the edge index is reset
            const PathSmootherActorWidthCast& rActorWidthCast = arRayCheckFunctor.rActorWidthCast;
            currentStartLocation.iEdgeIndex = -1;
            bool bCastResult;
            {
                BSNavmeshRaycast rayCast(currentStartLocation, currentGoalLoc);
                FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
                EdgeFilterFunctor edgeFilterFunctor(rActorWidthCast.SmoothingParams.ucTraversalFlags, rActorWidthCast.SmoothingParams.spActorLockData, rActorWidthCast.SmoothingParams.IgnoreLocks);
                bCastResult = rayCast.Cast(findMatchingEdgeFunctor, edgeFilterFunctor, currentEndLocation);
            }

            if (!bCastResult)
            {
                arReturnLocation = currentEndLocation;
                uiAngleCount = uiArccastAngleCountC;
            }
            else
            {
                NiPoint3 goalDiff = currentGoalLoc - currentEndLocation.Location;
                if (goalDiff.SqrXYLength() > fEpsilonSqr)
                    currentCenter += goalDiff;

                currentStartLocation = currentEndLocation;
                ++uiAngleCount;
                currentGoalAngle = currentGoalAngle + arcAngleIncrement;
                // Q14: copy then add (register order of the goal update)
                currentGoalLoc = currentCenter;
                currentGoalLoc += currentGoalAngle.ComputePoint3(fRadius);
            }
        }

        // Q14: one result for both exits, each copying the end location
        bool bCastResult;
        if (uiAngleCount == uiArccastAngleCountC)
        {
            bCastResult = false;
            arReturnLocation = currentEndLocation;
        }
        else
        {
            const PathSmootherActorWidthCast& rActorWidthCast = arRayCheckFunctor.rActorWidthCast;
            NiPoint3 lastGoalLoc = currentCenter + arArc.End.ComputePoint3(fRadius);
            currentStartLocation.iEdgeIndex = -1;
            // Q14: the last cast's result is taken over after the filter is released
            bool bLastCastResult;
            {
                BSNavmeshRaycast rayCast(currentStartLocation, lastGoalLoc);
                FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
                EdgeFilterFunctor edgeFilterFunctor(rActorWidthCast.SmoothingParams.ucTraversalFlags, rActorWidthCast.SmoothingParams.spActorLockData, rActorWidthCast.SmoothingParams.IgnoreLocks);
                bLastCastResult = rayCast.Cast(findMatchingEdgeFunctor, edgeFilterFunctor, currentEndLocation);
            }
            bCastResult = bLastCastResult;
            arReturnLocation = currentEndLocation;
        }
        return bCastResult;
    }
}