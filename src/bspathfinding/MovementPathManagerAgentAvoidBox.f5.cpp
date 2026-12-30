// Functions of bspathfinding/MovementPathManagerAgentAvoidBox in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <algorithm>
#include "Setting.h"
#include "BSReadWriteLock.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/BSPathingSolution.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingDoor.h"
#include "types/MovementMessage.h"
#include "types/MovementPathManagerUpdateData.h"

// @f4 0x14254b9a0  bspathfinding/MovementPathManagerAgentAvoidBox.cpp:636
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementPathManagerAgentAvoidBox_Update {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14254b9a0 (function name, locals, class layouts); the interface slots are read from the calls

void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

// src: PC_PDB_2019 (NiPoint3A, 0x10 bytes: a NiPoint3 padded to one aligned SIMD register)
__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const NiPoint3A& operator=(const NiPoint3A& pt) { *reinterpret_cast<__m128*>(this) = pt; return *this; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }

    float pad_000c;
};

// src: PC_PDB_2019 BSIntrusiveRefCounted
struct BSIntrusiveRefCounted
{
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRef();
        return apObject;
    }
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefManager<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr) { RefManager<T>::Acquire(arRhs.pPtr); }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arRhs) : pPtr(arRhs.pPtr) { RefManager<T>::Acquire(arRhs.pPtr); }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pNew = arRhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld)
        {
            RefManager<T>::Acquire(apPtr);
            pPtr = apPtr;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsEqual();
    virtual void GetSpace();
    virtual void GetBhkWorld();
    virtual void QValid();
    virtual bool QAttached() const;
};


// src: PC_PDB_2019 (bspathfinding/bspathinglocation.h, 0x30 bytes)
class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const NiPoint3& arPoint, const BSPathingLocation& arLocation);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arRhs);
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;
    void SetLocation(const NiPoint3& arPoint);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingDoor : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingDoor();
    virtual void GetType();
    virtual void GetNumericID();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;
    virtual void GetThisSideDoorLoc();
    virtual void GetOtherSideDoorLoc();
    virtual void GetThisSideHeading();
    virtual void GetOtherSideHeading();
    virtual void GetApproachDistance();
    virtual void GetAdditionalPathingCost();
    virtual bool GetOtherSideDoor(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor) const;
};

class BSPathingLockData : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingLockData();
    virtual void GetType();
    virtual void unknown010();
    virtual void unknown018();
    virtual bool unknown020(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor) const;
};


class MovementMessage : public BSIntrusiveRefCounted
{
public:
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    virtual ~MovementMessage();
};

class MovementMessageActivateDoor : public MovementMessage
{
public:
    MovementMessageActivateDoor(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor);

    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
    void* pUnknown18;
};

class IMovementMessageInterface
{
public:
    virtual ~IMovementMessageInterface();
    virtual void PostWarpToMessage();
    virtual void PostMessageA(const BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& arspMessage);
};

class IMovementQueryPathFollowing
{
public:
    class INodeVisitor
    {
    public:
        virtual ~INodeVisitor();
        virtual bool Visit(const void* apNode) = 0;
    };

    virtual ~IMovementQueryPathFollowing();
    virtual void QLastGoalReached() const;
    virtual void QLastPathInterrupted() const;
    virtual void QCurrentPathParameter() const;
    virtual void IsPathing() const;
    virtual void IsMoving() const;
    virtual void GetCurrentRequest() const;
    virtual void GetCurrentPath() const;
    virtual void GetCurrentGoalAndRadius() const;
    virtual void GetDistanceToCurrentGoal() const;
    virtual void HasCurrentGoalAngle() const;
    virtual void CalculateAnticipatedLocation() const;
    virtual void CalculateAnticipatedLocationAndDirection() const;
    virtual void CalculateMaximumSpeedToFollowPath() const;
    virtual bool unknown070(float afDistance, NiPoint3& arPoint, NiPoint3& arTangent, const float& arfLimit) const;
    bool GetPointAtDistance(float afDistance, NiPoint3& arPoint, NiPoint3& arTangent, float afLimit = -1.0f) const
    {
        return unknown070(afDistance, arPoint, arTangent, afLimit);
    }
    virtual void unknown078() const;
    virtual void FindClosestPointOnPath() const;
    virtual void GetDistanceToParameter() const;
    virtual void GetDistanceToStoppingPoint() const;
    virtual bool GetStoppingPoint(NiPoint3A& arPoint, float& arfDistance) const;
    virtual void GetNextAction() const;
    virtual void GetNumNodesRemaining() const;
    virtual void GetNextNode() const;
    virtual void GetLastNode() const;
    virtual void GetLastNodeIndex() const;
    virtual bool IterateOverNextNodes(INodeVisitor& arVisitor) const;
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void unknown010();
    virtual void* unknown018(const void* apID);
};

// src: PC_PDB_2019 (bspathfinding/imovementstate.h; slot names as in the verified 0x142544cd0)
class IMovementState
{
public:
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation& arLocation) const;
    virtual void DoGetLocation(NiPoint3& arLocation) const;
    virtual void DoGetEulerAngles(NiPoint3& arAngles) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;
    virtual void DoGetRotationSpeed(NiPoint3& arSpeed) const;
    virtual void DoGetMovementRotation(NiPoint3& arRotation) const;
    virtual void DoGetCurrentMaxSpeeds(void* apMaxSpeeds) const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetMovementHeight() const;

    void GetPathingLocation(BSPathingLocation& arLocation) const { DoGetPathingLocation(arLocation); }
    void GetEulerAngles(NiPoint3& arAngles) const { DoGetEulerAngles(arAngles); }
    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    float GetMovementWidth() const { return DoGetMovementWidth(); }
    float GetMovementLength() const { return DoGetMovementLength(); }
    float GetMovementHeight() const { return DoGetMovementHeight(); }
    float DenormalizeAcceleration(float afAcceleration) const;
};

namespace MovementUtils
{
    bool ComputeTimeAndDistanceToStop(float afSpeed, float afDeceleration, float& arfTime, float& arfDistance);
}

class BSPathing
{
public:
    bool GetNavMeshZForLocation(BSPathingLocation& arLocation, float& arfZ);
};

// src: PC_PDB_2019 (MovementAvoidBoxQuery, 0x40 bytes)
class MovementAvoidBoxQuery
{
public:
    BSPathingLocation Location;
    float fWidth;
    float fLength;
    float fHeading;
    float fUnknown3C;
};

// src: PC_PDB_2019 (MovementAvoidBoxResult, 0x10 bytes)
class Result
{
public:
    Result() : eResult(-1) {}

    int eResult;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
};

// src: PC_PDB_2019 (MovementAvoidBoxResultSignal, 0x18 bytes)
class MovementAvoidBoxResultSignal
{
public:
    bool GetResult(Result& arResult)
    {
        bool bReady = _InterlockedCompareExchange(&iSignal, -1, 1) == 1;
        if (bReady)
        {
            arResult = Result;
            _InterlockedExchange(&iSignal, 0);
        }
        return bReady;
    }

    Result Result;
    long iSignal;
};

class MovementAvoidBoxManager
{
public:
    bool AddOperation(unsigned int auiID, const MovementAvoidBoxQuery& arQuery, MovementAvoidBoxResultSignal& arSignal);
};

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern MovementAvoidBoxManager* BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;
extern const unsigned char IMovementQueryPathFollowing_TypeString[];
extern const unsigned char IMovementMessageInterface_TypeString[];
extern SettingT<INISettingCollection> bAvoidBoxTriggersFailure;
extern SettingT<INISettingCollection> fMaxDistanceToOpenDoor;

namespace MovementPathManagerAgentReturnData
{
    enum AGENT_RESULT
    {
        AGENT_CONTINUE = 0,
        AGENT_FAILED = 1,
        AGENT_WAIT = 2,
        AGENT_REPATH = 3,
        AGENT_FAILED_NO_PATH = 4
    };
}


class MovementAgent
{
public:
    virtual ~MovementAgent();

    void* pUnknown08;
    const IMovementState* pMovementState;
};

class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent
{
};

namespace
{
    class SkipJumpNode : public IMovementQueryPathFollowing::INodeVisitor
    {
    public:
        SkipJumpNode(float afDistance, BSPathingLocation& arLocation, NiPoint3& arTangent)
            : fDistance(afDistance), pLocation(&arLocation), pTangent(&arTangent), bDone(false)
        {
        }
        virtual bool Visit(const void* apNode);

        float fDistance;
        BSPathingLocation* pLocation;
        NiPoint3* pTangent;
        bool bDone;
    };

    class IsClosedDoorOnPath : public IMovementQueryPathFollowing::INodeVisitor
    {
    public:
        IsClosedDoorOnPath(float afMaxDistance, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor)
            : DoorLocation(NiPoint3::ZERO), pspDoor(&arspDoor), bFound(false)
        {
            if (fMaxDistanceToOpenDoor.Float() < afMaxDistance)
                fMaxDistance = fMaxDistanceToOpenDoor.Float();
            else
                fMaxDistance = afMaxDistance;
        }
        virtual bool Visit(const void* apNode);

        float fMaxDistance;
        NiPoint3A DoorLocation;
        BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pspDoor;
        bool bFound;
    };

    class IsTeleportDoorOnPath : public IMovementQueryPathFollowing::INodeVisitor
    {
    public:
        IsTeleportDoorOnPath(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor)
            : pspDoor(&arspDoor), bFound(false)
        {
        }
        virtual bool Visit(const void* apNode);

        BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pspDoor;
        bool bFound;
    };
}

class MovementPathManagerAgentAvoidBox : public MovementPathManagerAgent
{
public:
    enum STATE
    {
        STATE_IDLE = 0,
        STATE_WAITING_FOR_RESULT = 1,
        STATE_WAITING_FOR_DOOR = 2
    };

private:
    MovementPathManagerAgentReturnData::AGENT_RESULT Update(const MovementPathManagerUpdateData&);
    bool DoMinimalDoorUpdate();
    bool ProcessDoorOnPath(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor, const IMovementQueryPathFollowing* apPath);

    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    STATE eState;
    float fNormalizedDeceleration;
    MovementAvoidBoxQuery AvoidBoxQuery;
    MovementAvoidBoxResultSignal AvoidBoxResult;
    BSReadWriteLock Lock;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spLastDoor;
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPathingSolution;
    bool bCanOpenDoors;
};

// src: PC_PDB_2019 0x14254b9a0
MovementPathManagerAgentReturnData::AGENT_RESULT MovementPathManagerAgentAvoidBox::Update(const MovementPathManagerUpdateData&)
{
    MovementPathManagerAgentReturnData::AGENT_RESULT eResult = MovementPathManagerAgentReturnData::AGENT_CONTINUE;
    switch (eState)
    {
    case STATE_IDLE:
    {
        const IMovementQueryPathFollowing* pPath = static_cast<const IMovementQueryPathFollowing*>(pRegisterInterface->unknown018(IMovementQueryPathFollowing_TypeString));
        if (pPath)
        {
            BSPathingLocation currentLocation;
            pMovementState->GetPathingLocation(currentLocation);
            BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell(currentLocation.GetCell());
            if (spCell && spCell->QAttached())
            {
                float fspeed = pMovementState->GetMovementSpeed();
                float fdeceleration = pMovementState->DenormalizeAcceleration(fNormalizedDeceleration);
                float ftimeToStop = 0.0f;
                float fdistanceToStop = 0.0f;
                if (fdeceleration >= 5.0f)
                    MovementUtils::ComputeTimeAndDistanceToStop(fspeed, fdeceleration, ftimeToStop, fdistanceToStop);

                AvoidBoxQuery.fWidth = pMovementState->GetMovementWidth() * 0.5f * 0.8f;
                AvoidBoxQuery.fLength = pMovementState->GetMovementHeight() * 0.25f;
                AvoidBoxQuery.Location = currentLocation;
                NiPoint3A euler;
                pMovementState->GetEulerAngles(euler);
                AvoidBoxQuery.fHeading = euler.z;

                NiPoint3A stoppingPoint;
                float fpathDistToStop = 0.0f;
                if (pPath->GetStoppingPoint(stoppingPoint, fpathDistToStop))
                {
                    fdistanceToStop += pMovementState->GetMovementLength() * 0.5f;
                    NiPoint3A pointOnPath;
                    pointOnPath = stoppingPoint;
                    NiPoint3A tangentOnPath;
                    tangentOnPath = NiPoint3::ZERO;
                    if (fpathDistToStop < fdistanceToStop || !pPath->GetPointAtDistance(fdistanceToStop, pointOnPath, tangentOnPath, -1.0f))
                        fdistanceToStop = fpathDistToStop;

                    AvoidBoxQuery.Location = BSPathingLocation(pointOnPath, currentLocation);

                    SkipJumpNode skipJumps(fdistanceToStop, AvoidBoxQuery.Location, tangentOnPath);
                    pPath->IterateOverNextNodes(skipJumps);

                    NiPoint3 center = AvoidBoxQuery.Location.Location;
                    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spdoor;
                    IsClosedDoorOnPath isClosedDoorOnPath(fdistanceToStop, spdoor);
                    pPath->IterateOverNextNodes(isClosedDoorOnPath);
                    if (isClosedDoorOnPath.bFound && ProcessDoorOnPath(spdoor, pPath))
                    {
                        eState = STATE_WAITING_FOR_DOOR;
                        eResult = MovementPathManagerAgentReturnData::AGENT_WAIT;
                        break;
                    }

                    float fnavmeshZ = center.z;
                    BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->GetNavMeshZForLocation(AvoidBoxQuery.Location, fnavmeshZ);
                    AvoidBoxQuery.Location.SetLocation(NiPoint3(center.x, center.y, fnavmeshZ));
                    if (tangentOnPath.x != 0.0f || tangentOnPath.y != 0.0f)
                        AvoidBoxQuery.fHeading = tangentOnPath.GetZAngleFromVector();
                }
                BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager->AddOperation(MyID, AvoidBoxQuery, AvoidBoxResult);
                eState = STATE_WAITING_FOR_RESULT;
            }
        }
        else if (DoMinimalDoorUpdate())
        {
            eState = STATE_WAITING_FOR_DOOR;
            eResult = MovementPathManagerAgentReturnData::AGENT_WAIT;
        }
        break;
    }
    case STATE_WAITING_FOR_RESULT:
    {
        Result res;
        if (AvoidBoxResult.GetResult(res))
        {
            bool bClear = res.eResult == 1;
            if (!bClear)
                eResult = bAvoidBoxTriggersFailure.uValue.b ? MovementPathManagerAgentReturnData::AGENT_FAILED_NO_PATH : MovementPathManagerAgentReturnData::AGENT_FAILED;
            eState = STATE_IDLE;
            if (!bClear && res.spDoor && !res.spDoor->IsClosing() && !res.spDoor->IsOpening())
            {
                if (res.spDoor->IsClosed() && bCanOpenDoors)
                {
                    if (!spLockData || spLockData->unknown020(res.spDoor))
                    {
                        BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spdoorHit;
                        if (!res.spDoor->GetOtherSideDoor(spdoorHit))
                        {
                            if (pRegisterInterface)
                            {
                                IMovementMessageInterface* pMessages = static_cast<IMovementMessageInterface*>(pRegisterInterface->unknown018(IMovementMessageInterface_TypeString));
                                if (pMessages)
                                {
                                    BSTSmartPointer<MovementMessageActivateDoor, BSTSmartPointerIntrusiveRefCount> spMessage(new MovementMessageActivateDoor(res.spDoor));
                                    pMessages->PostMessageA(spMessage);
                                    eState = STATE_WAITING_FOR_DOOR;
                                    eResult = MovementPathManagerAgentReturnData::AGENT_WAIT;
                                    spLastDoor = res.spDoor;
                                }
                            }
                        }
                        else
                        {
                            const IMovementQueryPathFollowing* pPath = static_cast<const IMovementQueryPathFollowing*>(pRegisterInterface->unknown018(IMovementQueryPathFollowing_TypeString));
                            if (pPath)
                            {
                                IsTeleportDoorOnPath isDoorOnPath(spdoorHit);
                                pPath->IterateOverNextNodes(isDoorOnPath);
                                if (isDoorOnPath.bFound)
                                    eResult = MovementPathManagerAgentReturnData::AGENT_CONTINUE;
                            }
                        }
                    }
                }
                else if (res.spDoor->IsOpen())
                {
                    eResult = MovementPathManagerAgentReturnData::AGENT_REPATH;
                }
            }
        }
        break;
    }
    case STATE_WAITING_FOR_DOOR:
        if (spLastDoor)
        {
            if (spLastDoor->IsOpening())
                eResult = MovementPathManagerAgentReturnData::AGENT_WAIT;
            else
            {
                eState = STATE_IDLE;
                spLastDoor = 0;
            }
        }
        break;
    }
    return eResult;
}
}   // namespace ns_MovementPathManagerAgentAvoidBox_Update
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14254caa0  bspathfinding/MovementPathManagerAgentAvoidBox.cpp:393
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_IsClosedDoorOnPath_operator_call {
// src: PC_PDB_2019 0x14254caa0
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class NiPoint3A {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arPt) {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
    }

    operator NiPoint3&() { return *reinterpret_cast<NiPoint3*>(&x); }
    operator const NiPoint3&() const { return *reinterpret_cast<const NiPoint3*>(&x); }

    inline bool operator!=(const NiPoint3A& arRhs) const {
        return !(x == arRhs.x && y == arRhs.y && z == arRhs.z);
    }

    inline NiPoint3A operator-(const NiPoint3A& arRhs) const {
        NiPoint3A kRes;
        _mm_store_ps(&kRes.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arRhs.x)));
        return kRes;
    }

    inline float Dot(const NiPoint3A& arRhs) const {
        __m128 kProd = _mm_mul_ps(arRhs.m, m);
        __m128 kShuf = _mm_shuffle_ps(kProd, kProd, _MM_SHUFFLE(2, 1, 2, 1));
        kProd = _mm_add_ss(kProd, kShuf);
        kShuf = _mm_shuffle_ps(kShuf, kShuf, _MM_SHUFFLE(1, 1, 1, 1));
        kProd = _mm_add_ss(kProd, kShuf);
        return _mm_cvtss_f32(kProd);
    }

    inline NiPoint3A& operator=(const NiPoint3A& arRhs) {
        m = arRhs.m;
        return *this;
    }

    union {
        __m128 m;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };
};

extern const NiPoint3A NiPoint3_ZERO;

struct BSTSmartPointerIntrusiveRefCount {};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    volatile long uiRefCount;
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* pObj = pObject;
        if (pObj) {
            if (_InterlockedDecrement(&pObj->uiRefCount) == 0) {
                delete pObj;
            }
        }
    }

    T* operator->() const { return pObject; }

    T* pObject;
};


class BSNavmesh : public BSIntrusiveRefCounted {
public:
    bool GetClosedDoorClosestToPoint(const NiPoint3A& arPoint, float afMaxDist, BSTSmartPointer<BSPathingDoor>& arDoor, NiPoint3& arDoorLocation);
};

class BSPathingLocation {
public:
    NiPoint3 kPosition;  // 0x00
    uint8_t kPad[0x24];  // 0x0c

    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& arNavMesh) const;
};

class BSPathingNode {
public:
    BSPathingLocation Location; // 0x00
    MovementMessage* spActionAtNode;       // 0x30
    NiPoint3 Tangent;           // 0x38

    bool IsTeleportDoorNode() const;
};

namespace {
class IsClosedDoorOnPath {
public:
    virtual ~IsClosedDoorOnPath();
    virtual BSContainer::ForEachResult operator()(const BSPathingNode& arNode, float, float afDistance);

    static bool ValidateDoorBetweenPoints(const BSTSmartPointer<BSPathingDoor>& arDoor, const NiPoint3A& arPoint1, const NiPoint3A& arPoint2);

    float fMaxDistance;                      // 0x08
    NiPoint3A kPrevPoint;                    // 0x10
    BSTSmartPointer<BSPathingDoor>* pDoor;   // 0x20
    bool bFoundDoor;                         // 0x28
};

// src: PC_PDB_2019 0x14254caa0
BSContainer::ForEachResult IsClosedDoorOnPath::operator()(const BSPathingNode& arNode, float, float afDistance) {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (bFoundDoor) {
        bFoundDoor = ValidateDoorBetweenPoints(*pDoor, kPrevPoint, NiPoint3A(arNode.Location.kPosition));
    }
    if (bFoundDoor || afDistance > fMaxDistance || arNode.IsTeleportDoorNode()) {
        eResult = BSContainer::kStop;
    } else {
        BSTSmartPointer<BSNavmesh> spnavMesh;
        if (arNode.Location.GetNavMesh(spnavMesh)) {
            NiPoint3A kCurrPos(arNode.Location.kPosition);
            NiPoint3A doorLocation;
            if (spnavMesh->GetClosedDoorClosestToPoint(kCurrPos, fMaxDistance, *pDoor, doorLocation)) {
                bFoundDoor = true;
                if (NiPoint3_ZERO != kPrevPoint) {
                    NiPoint3A prevNodeToDoorVec = doorLocation - kPrevPoint;
                    NiPoint3A currNodeToDoorVec = doorLocation - kCurrPos;
                    if (prevNodeToDoorVec.Dot(currNodeToDoorVec) < 0.0f) {
                        bFoundDoor = ValidateDoorBetweenPoints(*pDoor, kPrevPoint, NiPoint3A(arNode.Location.kPosition));
                        if (bFoundDoor) {
                            eResult = BSContainer::kStop;
                        }
                    }
                }
            }
            kPrevPoint = kCurrPos;
        }
    }
    return eResult;
}
}
}   // namespace ns_IsClosedDoorOnPath_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
