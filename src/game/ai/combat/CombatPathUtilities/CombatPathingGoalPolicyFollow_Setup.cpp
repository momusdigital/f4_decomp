#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "Setting.h"
#include "Actor.h"
#include <math.h>
#include <new>
#include <float.h>
#include "shared/HandleManager.h"

extern const float DEG_1_CombatPathUtilities;   // DEG_1
extern const float DEG_360_CombatPathUtilities;   // DEG_360

extern SettingT<GameSettingCollection> iCombatFollowTargetGoalLocationCount;
extern SettingT<GameSettingCollection> fCombatFollowTargetDesiredGoalAngle;
extern SettingT<GameSettingCollection> fCombatFollowTargetAimConeAngle;
extern SettingT<GameSettingCollection> fCombatFollowTargetAvoidAimConeAngle;
extern SettingT<GameSettingCollection> fCombatFollowTargetAvoidDistanceMult;
extern SettingT<GameSettingCollection> fCombatFollowTargetMinDistanceMult;
extern SettingT<GameSettingCollection> fCombatFollowTargetCheckNearPathDistance;


template <class Handle> class BSPointerHandleManager;
template <>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The game's body of this look-up; a stale handle is cleared.
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle(arHandle);
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
    }
    operator T*() const { return spObject; }
    T* operator->() const { return spObject; }
    NiPointer<T> spObject;
    T* pObject;
};

class BSNavmeshInfo
{
public:
    virtual ~BSNavmeshInfo();
    virtual unsigned int GetID() const;
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Accept(const BSNavmeshInfo* apNavmesh, unsigned short ausTriangle) const;

    float fMinZ;   // 0x08
    float fMaxZ;   // 0x0c
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinZ, float afMaxZ);

    unsigned char ucTraversalFlags;   // 0x10
};

struct BSFastNavmeshTriHandle
{
    const BSNavmeshInfo* pNavMesh;   // 0x00
    unsigned short usTriangle;       // 0x08
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;   // 0x10
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const BSPathingLocation& arOther);
    ~BSPathingLocation();
    bool ResolveNavMeshLocation(FindTriangleForLocationFilter& arFilter);
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& arLocation) const;

    const NiPoint3& GetLocation() const { return Location; }
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE { AVOID_NODE_COMBAT_FOLLOW = 3 };

    BSPathingAvoidNode(const NiPoint3& arLocation, float afRadius, float afCost, AVOID_NODE_TYPE aeType) : Location(arLocation), fRadius(afRadius), fCost(afCost), eType(aeType) {}

    NiPoint3 Location;          // 0x00
    NiPoint3 Extents;           // 0x0c
    float fRadius;              // 0x18
    float fCost;                // 0x1c
    AVOID_NODE_TYPE eType;      // 0x20
};

class BSPathingRequest
{
public:
    void RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_TYPE aeType);

    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation StartLocation;   // 0x10
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSPathingLocation GoalLocation;    // 0x58
    uint64_t unk88;
    uint64_t unk90;
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;
    uint64_t unkA0;
    uint32_t Restrictions_AreaRestrictions_Center_z;
    uint8_t unkAC;
    bool bUnkAD;                       // 0xad
    uint16_t unkAE;
    uint64_t unkB0;
    uint64_t unkB8;
    float fActorRadius;                // 0xc0
    uint32_t ActorAttributes_fHeight;
    uint64_t unkC8;
    uint64_t ActorAttributes_spLockData_pPtr;
    uint32_t ActorAttributes_uiData;
    unsigned char ucTraversalFlags;    // 0xdc
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    void AddAvoidNode(const BSPathingAvoidNode& arNode);
};

template<> class BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>
{
public:
    CombatPathingRequest* operator->() const { return pPtr; }
    CombatPathingRequest* pPtr;
};

class CombatPathBuilder
{
public:
    uint64_t unk00;
    uint64_t spRequest_pPtr;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x10
};

class CombatNavmeshSearch
{
public:
    enum STATE { STATE_NONE = 0, STATE_FAILED = 2 };

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160;
    CombatPathBuilder* pBuilder;                                                         // 0x168
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x170
    uint64_t unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0;
    STATE eState;                                                                        // 0x1c8
};

class BSPathingSolution
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98;
    unsigned int uiNodeCount;   // 0xa0
};

template<> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingSolution* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    BSPathingSolution* pPtr;
};

class CombatPathingSolution
{
public:
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;   // 0x00
    float fUnk08;
};

template <class T0, class T1, class T2>
struct BSTTuple3
{
    BSTTuple3() {}
    BSTTuple3(const T0& aFirst, const T1& aSecond, const T2& aThird) : first(aFirst), second(aSecond), third(aThird) {}
    BSTTuple3& operator=(const BSTTuple3& arRhs)
    {
        if (&arRhs != this)
        {
            first = arRhs.first;
            second = arRhs.second;
            third = arRhs.third;
        }
        return *this;
    }

    T0 first;
    T1 second;
    T2 third;
};

typedef BSTTuple3<unsigned int, float, NiPoint3> GoalLocation;

template<> class BSTArray<GoalLocation, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // @f4-second-body 0x1411fcec0
    template <class A0, class A1, class A2> unsigned int Add(A0 a0, A1 a1, A2 a2)
    {
        unsigned int iIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(GoalLocation));
        if (iIndex != (unsigned int)-1)
        {
            GoalLocation* pGoal = &(*this)[iIndex];
            if (pGoal)
                new (pGoal) GoalLocation(a0, a1, a2);
        }
        return iIndex;
    }

    GoalLocation& operator[](unsigned int auiIndex) { return static_cast<GoalLocation*>(data)[auiIndex]; }
    const GoalLocation& operator[](unsigned int auiIndex) const { return static_cast<const GoalLocation*>(data)[auiIndex]; }

};

struct GoalLocationCompare
{
    int operator()(unsigned int auiKey, const GoalLocation& arGoal) const
    {
        return (auiKey > arGoal.first) ? 1 : ((auiKey < arGoal.first) ? -1 : 0);
    }
    int operator()(const GoalLocation& arA, const GoalLocation& arB) const
    {
        return (arA.first > arB.first) ? 1 : ((arA.first < arB.first) ? -1 : 0);
    }
};
template <class T, class TCompare, class TAlloc, class TKey>
inline unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, TAlloc>& arArray, const TKey& arKey, const TCompare& arCompare, bool& abFound)
{
    abFound = false;
    unsigned int uiResult = (unsigned int)-1;
    if (arArray.size == 0)
    {
        uiResult = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh && uiResult == (unsigned int)-1)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arCompare(arKey, arArray[iMid]);
            if (iCmp > 0)
                iLow = iMid + 1;
            else if (iCmp < 0)
                iHigh = iMid - 1;
            else
            {
                uiResult = iMid;
                abFound = true;
            }
        }
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}

// @f4-second-body 0x1406c7d90
float GetAngleDelta(float afAngle1, float afAngle2)
{
    float fDelta = afAngle2 - afAngle1;
    float fSign = 0.0f;
    if (fDelta != 0.0f)
    {
        fSign = 1.0f;
        if (fDelta >= 0.0f)
        {
            if (fDelta > 3.14159274f)
            {
                fDelta = 6.28318548f - fDelta;
                fSign = -1.0f;
            }
        }
        else if (fDelta > -3.14159274f)
        {
            fDelta = -fDelta;
            fSign = -1.0f;
        }
        else
        {
            fDelta += 6.28318548f;
        }
    }
    return fDelta * fSign;
}

class CombatUtilities
{
public:
    static bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arResult);
    static NiPoint3& CalculateHeadingVector(float afHeading, NiPoint3& arVector);
    static bool CheckLocationSide(const NiPoint3& arLocation, const NiPoint3& arDirection, const NiPoint3& arTest);
};

class CombatPathUtilities
{
public:
    static bool CheckLocationNearPath(const CombatPathingSolution& arSolution, BSPathingLocation& arLocation, float afDistance, NiPoint3& arIntersection);
};

class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;   // 0x00
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy
{
public:
    BSFastNavmeshTriLocation Goal;   // 0x08
};

class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation
{
public:
    void Setup(CombatNavmeshSearch* apSearch);
};

class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicyStandard
{
public:
    void Setup(CombatNavmeshSearch* apSearch);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;              // 0x28
    float fTargetAimHeading;                                                     // 0x2c
    float fTargetRadius;                                                         // 0x30
    float fDistance;                                                             // 0x34
    BSTArray<GoalLocation, BSTArrayHeapAllocator> GoalLocationArray;             // 0x38
    unsigned int uiDesiredGoalIndex;                                             // 0x50
    unsigned int uiCurrentGoalIndex;                                             // 0x54
    CombatPathingSolution TargetPath;                                            // 0x58
};

static const float kfMaxValue = FLT_MAX;

static inline void InsertGoal(BSTArray<GoalLocation, BSTArrayHeapAllocator>* pArr, unsigned int iInsert, const GoalLocation& goal)
{
    if (pArr->InsertUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(pArr), pArr->data, pArr->capacity, iInsert, sizeof(GoalLocation)))
    {
        GoalLocation* pGoal = &(*pArr)[iInsert];
        if (pGoal)
            new (pGoal) GoalLocation(goal);
    }
}
static float Max(float afA, float afB)
{
    return (afA > afB) ? afA : afB;
}

static float NormalizeAngle(float afAngle)
{
    float fAngle = fmodf(afAngle, DEG_360_CombatPathUtilities);
    if (fAngle < 0.0f)
        fAngle += DEG_360_CombatPathUtilities;
    return fAngle;
}

// src: PC_PDB_2019 0x1411faed0
void CombatPathingGoalPolicyFollow::Setup(CombatNavmeshSearch* apSearch)
{
    CombatPathingGoalPolicyStandard::Setup(apSearch);

    CombatHandlePtr<Actor> sptarget(hTarget);

    BSPathingLocation targetPathingLocation(pSearch->spRequest->GoalLocation);
    FindTriangleForLocationTraversableFilter filter(pSearch->spRequest->ucTraversalFlags, 0.0f, 64.0f);

    if (sptarget && targetPathingLocation.ResolveNavMeshLocation(filter))
    {
        float fActorRadius = pSearch->spRequest->fActorRadius;
        float fMinDistance = Max(fDistance - fActorRadius - fTargetRadius, 0.0f) * fCombatFollowTargetMinDistanceMult.uValue.f + fActorRadius + fTargetRadius;

        pSearch->pBuilder->spRequest->bUnkAD = true;

        if (TargetPath.spSolution && TargetPath.spSolution->uiNodeCount >= 2)
        {
            BSPathingLocation currentLocation(pSearch->spRequest->StartLocation);
            NiPoint3 closestPathLocation;
            if (CombatPathUtilities::CheckLocationNearPath(TargetPath, currentLocation, fCombatFollowTargetCheckNearPathDistance.uValue.f + fDistance, closestPathLocation))
            {
                BSPathingLocation desiredLocation(currentLocation);
                NiPoint3 movementVector = currentLocation.GetLocation() - closestPathLocation;
                float fDistanceSquared = movementVector * movementVector;
                if (fDistanceSquared < fMinDistance * fMinDistance || fDistanceSquared > fDistance * fDistance)
                {
                    float fDesiredDistance = (fDistanceSquared < fMinDistance * fMinDistance) ? fMinDistance : fDistance;
                    movementVector = movementVector * (1.0f / sqrtf(fDistanceSquared));
                    NiPoint3 location = closestPathLocation + movementVector * fDesiredDistance;
                    CombatUtilities::CheckNavmeshLineOfSight(currentLocation, location, desiredLocation);
                }

                BSFastNavmeshTriLocation triangleLocation;
                if (desiredLocation.GetFastNavMeshTriLocation(triangleLocation))
                {
                    uiDesiredGoalIndex = GoalLocationArray.Add((triangleLocation.pNavMesh->GetID() << 16) | triangleLocation.usTriangle, kfMaxValue, triangleLocation.Location);
                }
            }
        }

        if (GoalLocationArray.size == 0)
        {
            NiPoint3 movementVector;
            movementVector = targetPathingLocation.GetLocation() - sptarget->data.Location;
            float fTargetHeading = (movementVector.SqrXYLength() > 0.0001f) ? movementVector.GetZAngleFromVector() : -FLT_MAX;

            NiPoint3 aimVector;
            CombatUtilities::CalculateHeadingVector(fTargetAimHeading, aimVector);

            float fActorAngle = pSearch->spRequest->fActorRadius * 2.0f / fDistance;
            float fTargetAngle = fTargetRadius * 2.0f / fDistance;
            float fSearchDistance = pSearch->spRequest->fActorRadius + fDistance;

            float fStartAngle = NormalizeAngle((CombatUtilities::CheckLocationSide(targetPathingLocation.GetLocation(), aimVector, pSearch->spRequest->StartLocation.Location) ? fCombatFollowTargetDesiredGoalAngle.uValue.f * DEG_1_CombatPathUtilities : -(fCombatFollowTargetDesiredGoalAngle.uValue.f * DEG_1_CombatPathUtilities)) + fTargetAimHeading);

            float fBestDelta = kfMaxValue;
            unsigned int uiBestKey = 0;
            float fAngleStep = DEG_360_CombatPathUtilities / (float)iCombatFollowTargetGoalLocationCount.uValue.u;
            for (unsigned int i = 0; i < iCombatFollowTargetGoalLocationCount.uValue.u; ++i)
            {
                float fAngle = NormalizeAngle((float)i * fAngleStep + fStartAngle);
                float fAimDelta = fabsf(GetAngleDelta(fAngle, fTargetAimHeading));
                float fTargetDelta = (fTargetHeading > -FLT_MAX) ? fabsf(GetAngleDelta(fAngle, fTargetHeading)) : kfMaxValue;
                if (fAimDelta > fCombatFollowTargetAimConeAngle.uValue.f * 0.5f * DEG_1_CombatPathUtilities + fActorAngle * 0.5f && fTargetDelta > fActorAngle * 0.5f + fTargetAngle)
                {
                    BSPathingLocation intersection;
                    NiPoint3 vec;
                    NiPoint3 location = targetPathingLocation.GetLocation() + fSearchDistance * CombatUtilities::CalculateHeadingVector(fAngle, vec);
                    float fLocationDistance;
                    if (CombatUtilities::CheckNavmeshLineOfSight(targetPathingLocation, location, intersection))
                        fLocationDistance = fDistance;
                    else
                        fLocationDistance = (targetPathingLocation.GetLocation() - intersection.GetLocation()).Length() - pSearch->spRequest->fActorRadius;

                    if (fLocationDistance > fMinDistance)
                    {
                        NiPoint3 closestPathLocation = targetPathingLocation.GetLocation() + vec * fLocationDistance;
                        CombatUtilities::CheckNavmeshLineOfSight(targetPathingLocation, closestPathLocation, intersection);
                        BSFastNavmeshTriLocation triangleLocation;
                        if (intersection.GetFastNavMeshTriLocation(triangleLocation))
                        {
                            float fDelta = fabsf(GetAngleDelta(fStartAngle, fAngle));
                            unsigned int uiKey = (triangleLocation.pNavMesh->GetID() << 16) | triangleLocation.usTriangle;
                            bool bFound;
                            unsigned int iFound = FindFirstGreaterEqualSorted(GoalLocationArray, uiKey, GoalLocationCompare(), bFound);
                            unsigned int iIndex = bFound ? iFound : (unsigned int)-1;
                            if (iIndex == (unsigned int)-1)
                            {
                                GoalLocation goal(uiKey, fAngle, triangleLocation.Location);
                                bool bInsertFound;
                                unsigned int iInsert = FindFirstGreaterEqualSorted(GoalLocationArray, goal, GoalLocationCompare(), bInsertFound);
                                if (iInsert != (unsigned int)-1)
                                {
                                    InsertGoal(&GoalLocationArray, iInsert, goal);
                                }
                            }
                            else
                            {
                                GoalLocation& rGoal = GoalLocationArray[iIndex];
                                if (fDelta < fabsf(GetAngleDelta(rGoal.second, fStartAngle)))
                                    rGoal = GoalLocation(uiKey, fAngle, triangleLocation.Location);
                            }
                            if (fDelta < fBestDelta)
                            {
                                fBestDelta = fDelta;
                                uiBestKey = uiKey;
                            }
                        }
                    }
                }
            }

            if (GoalLocationArray.size != 0)
            {
                bool bFound;
                unsigned int iFound = FindFirstGreaterEqualSorted(GoalLocationArray, uiBestKey, GoalLocationCompare(), bFound);
                uiDesiredGoalIndex = bFound ? iFound : (unsigned int)-1;
                pSearch->spRequest->RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_COMBAT_FOLLOW);

                float fSin = sinf(fCombatFollowTargetAvoidAimConeAngle.uValue.f * 0.5f * DEG_1_CombatPathUtilities);
                float fAvoidRadius = fCombatFollowTargetAvoidDistanceMult.uValue.f * pSearch->spRequest->fActorRadius * fSin / (1.0f - fSin);

                pSearch->spRequest->AddAvoidNode(BSPathingAvoidNode(targetPathingLocation.GetLocation(), fTargetRadius, kfMaxValue, BSPathingAvoidNode::AVOID_NODE_COMBAT_FOLLOW));
                pSearch->spRequest->AddAvoidNode(BSPathingAvoidNode(targetPathingLocation.GetLocation() + aimVector * (fCombatFollowTargetAvoidDistanceMult.uValue.f * pSearch->spRequest->fActorRadius + fAvoidRadius), fAvoidRadius, kfMaxValue, BSPathingAvoidNode::AVOID_NODE_COMBAT_FOLLOW));
            }
            else
            {
                apSearch->eState = CombatNavmeshSearch::STATE_FAILED;
            }
        }
    }
    else
    {
        apSearch->eState = CombatNavmeshSearch::STATE_FAILED;
    }
}
