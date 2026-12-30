#define NDEBUG   // release build: no DirectXMath alignment asserts
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "Setting.h"
#include <intrin.h>
#include <float.h>
#include <math.h>
#include <DirectXMath.h>
#include <xmmintrin.h>
#include "shared/HandleManager.h"

class Actor;
class AIProcess;
class BGSDialogueBranch;
class BGSKeyword;
class BSPathingAvoidNodeArray;
class TESObjectCELL;
class TESObjectREFR;
class TESTopic;
class TESWorldSpace;

// The game's own operator new: the memory manager's default alignment
// @f4-second-body 0x1400030d0
inline void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

// The infinity of every lane
extern const __m128 DirectX_g_XMInfinity;

// A point that is also a SIMD value
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    NiPoint3A(const NiPoint3& pt) : NiPoint3(pt) {}
    NiPoint3A(const NiPoint3A& pt) { _mm_store_ps(&x, pt); }
    NiPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const NiPoint3A& operator=(const NiPoint3A& pt) { _mm_store_ps(&x, pt); return *this; }
    operator __m128() const { return DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A*>(this)); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(DirectX::XMVectorAdd(*this, pt)); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(DirectX::XMVectorSubtract(*this, pt)); }
    NiPoint3A operator*(float fScalar) const { return NiPoint3A(DirectX::XMVectorScale(*this, fScalar)); }
    NiPoint3A operator-() const { return NiPoint3A(DirectX::XMVectorNegate(*this)); }
    const NiPoint3A& operator+=(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_add_ps(*this, pt)); return *this; }
    const NiPoint3A& operator*=(float fScalar) { _mm_store_ps(&x, _mm_mul_ps(*this, _mm_set_ps1(fScalar))); return *this; }
    float Dot(const NiPoint3A& pt) const
    {
        const __m128 vProduct = _mm_mul_ps(*this, pt);
        const __m128 vYZ = _mm_shuffle_ps(vProduct, vProduct, _MM_SHUFFLE(2, 1, 2, 1));
        const __m128 vSum = _mm_add_ss(_mm_add_ss(vProduct, vYZ), _mm_shuffle_ps(vYZ, vYZ, _MM_SHUFFLE(1, 1, 1, 1)));
        return DirectX::XMVectorGetX(DirectX::XMVectorSplatX(vSum));
    }
    float SqrLength() const { return Dot(*this); }
    // Makes the length one; a zero or infinite length gives zero
    void Unitize()
    {
        __m128 vValue = *this;
        __m128 vLengthSq = _mm_mul_ps(vValue, vValue);
        __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 vLength = _mm_sqrt_ps(vLengthSq);
        vValue = _mm_div_ps(vValue, vLength);
        __m128 vZeroMask = _mm_setzero_ps();
        vZeroMask = _mm_cmpneq_ps(vZeroMask, vLength);
        vLengthSq = _mm_cmpneq_ps(vLength, DirectX_g_XMInfinity);
        vValue = _mm_and_ps(vValue, vZeroMask);
        vValue = _mm_and_ps(vValue, vLengthSq);
        _mm_store_ps(&x, vValue);
    }

    unsigned char pad_000c[0x4];
};

// Atomic counters, returning the new value
inline long AtomicInc(long* aplValue) { return _InterlockedIncrement(aplValue); }
inline unsigned int AtomicInc(unsigned int& aruiValue) { return AtomicInc(reinterpret_cast<long*>(&aruiValue)); }
inline long AtomicDec(long* aplValue) { return _InterlockedDecrement(aplValue); }
inline unsigned int AtomicDec(unsigned int& aruiValue) { return AtomicDec(reinterpret_cast<long*>(&aruiValue)); }

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int IncRef() { return AtomicInc(uiRefCount); }
    unsigned int DecRef() { return AtomicDec(uiRefCount); }

    unsigned int uiRefCount;
};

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
        if (apObject && apObject->DecRef() == 0)
            delete apObject;
    }
};

// The function a smart pointer converts to when it is not null (never called)
class BSTSmartPointerBase
{
public:
    typedef void (*UnspecifiedBoolType)();
    static void UnspecifiedBool();
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer : public BSTSmartPointerBase
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject) { RefCount<T>::Acquire(apObject); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCount<T>::Acquire(arOther.pPtr); }   // 0x1406dff00
    BSTSmartPointer(BSTSmartPointer&& arOther) : pPtr(arOther.pPtr) { arOther.pPtr = 0; }                        // 0x1406dff20
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefCount>& arOther) : pPtr(arOther.pPtr) { RefCount<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCount<T>::Release(pPtr); }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = RefCount<T>::Acquire(arOther.pPtr);
            RefCount<T>::Release(pOld);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (apObject != pOld)
        {
            pPtr = RefCount<T>::Acquire(apObject);
            RefCount<T>::Release(pOld);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(BSTSmartPointer&& arOther)
    {
        if (pPtr != arOther.pPtr)
        {
            T* pOld = pPtr;
            pPtr = arOther.pPtr;
            arOther.pPtr = pOld;
        }
        return *this;
    }
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            RefCount<T>::Release(pOld);
        }
    }
    bool operator==(const BSTSmartPointer& arOther) const { return GetPtr() == arOther.GetPtr(); }
    bool operator!=(const BSTSmartPointer& arOther) const { return GetPtr() != arOther.GetPtr(); }
    bool operator==(T* apObject) const { return GetPtr() == apObject; }
    bool operator!=(T* apObject) const { return GetPtr() != apObject; }
    bool operator!() const { return !GetPtr(); }
    operator UnspecifiedBoolType() const { return !*this ? 0 : &UnspecifiedBool; }
    T* operator->() const { return GetPtr(); }
    T& operator*() const { return *GetPtr(); }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

// Exchanges two smart pointers by moving their objects (for two path requests: 0x1406dfbd0)
template <class T> inline void Swap(BSTSmartPointer<T>& arFirst, BSTSmartPointer<T>& arSecond)
{
    BSTSmartPointer<T> spTemp(static_cast<BSTSmartPointer<T>&&>(arSecond));
    arSecond = static_cast<BSTSmartPointer<T>&&>(arFirst);
    arFirst = static_cast<BSTSmartPointer<T>&&>(spTemp);
}

class PathObject
{
public:
    virtual ~PathObject();
};
class RefCountedPathObject : public PathObject, public BSIntrusiveRefCounted
{
};

template <int iIndexBits, int iAgeBits> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    BSPointerHandle(const Handle& arOther) : Handle(arOther) {}
};
typedef BSPointerHandle<Actor> ActorHandle;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class BSPathingCell : public RefCountedPathObject
{
};
class BSNavmeshInfo;

class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const NiPoint3& arLocation, const BSPathingLocation& arNearby);
    BSPathingLocation(const BSPathingLocation& arOther);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    const BSTSmartPointer<BSPathingCell>& GetCell() const;
    bool IsCloseTo(const BSPathingLocation& arLocation, float afTolerance) const;
    // What a request keeps in the client data of its start and its goal
    enum CLIENT_DATA
    {
        CD_EXACT = 1,             // start: leave in the start heading; goal: go all the way to the point
        CD_LOOSE = 2,             // start: any heading; goal: stop within the goal radius
        CD_PRECISION_MASK = 3,
        CD_GOAL_ANGLE = 4,        // goal: arrive at a given angle
        CD_GOAL_FACE_POINT = 8,   // goal: arrive facing a point
        CD_GOAL_ANGLE_MASK = 0xc,
        CD_KEEP_HEADING = 8       // start: keep the start heading however sharply the path curves there
    };
    const NiPoint3& GetLocation() const { return Location; }
    void SetClientData(unsigned char aucValue, unsigned char aucMask) { uiClientData = (uiClientData & ~aucMask) | aucValue; }
    unsigned char QClientData() const { return uiClientData; }
    void SetClientData(unsigned char aucClientData) { uiClientData = aucClientData; }
    // Moves to another location and keeps the client data
    void SetKeepClientData(const BSPathingLocation& arOther)
    {
        const unsigned char ucClientData = QClientData();
        *this = arOther;
        SetClientData(ucClientData);
    }
    void SetPrecision(unsigned char aucPrecision) { SetClientData(aucPrecision, CD_PRECISION_MASK); }
    void SetKeepHeading(bool abKeep) { SetClientData(abKeep ? CD_KEEP_HEADING : 0, CD_KEEP_HEADING); }

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class MovementMessage;
class BSPathingNode
{
public:
    const BSPathingLocation& GetLocation() const { return kLocation; }
    const NiPoint3& GetTangent() const { return kTangent; }
    bool HasTangent() const { const NiPoint3& rTangent = GetTangent(); return rTangent.x != 0.0f || rTangent.y != 0.0f; }

    BSPathingLocation kLocation;
    MovementMessage* pAction;
    NiPoint3 kTangent;
};

// The goal of a path: where to go, and which way to face there
class BSPathingGoal
{
public:
    float GetZAngle(const NiPoint3& arLocation, float afDefault) const;
    void ComputeTargetAngle(const NiPoint3& arLocation, const NiPoint3& arAngles, float afTime, NiPoint3& arTargetAngles) const;
    void SetPointToFace(const NiPoint3& arPoint, float afTolerance);
    unsigned int GetPrecision() const { return kLocation.uiClientData & BSPathingLocation::CD_PRECISION_MASK; }
    unsigned int GetAngleType() const { return kLocation.uiClientData & BSPathingLocation::CD_GOAL_ANGLE_MASK; }
    bool HasAngle() const { return GetAngleType() != 0; }
    bool HasFixedAngle() const { return GetAngleType() == BSPathingLocation::CD_GOAL_ANGLE; }
    float GetAngle(float afDefault) const { return GetZAngle(kLocation.Location, afDefault); }
    void SetAngle(float afAngle, float afTolerance)
    {
        kLocation.uiClientData &= ~BSPathingLocation::CD_GOAL_FACE_POINT;
        kLocation.uiClientData |= BSPathingLocation::CD_GOAL_ANGLE;
        fAngle = afAngle;
        if (afTolerance != FLT_MIN)
            fAngleTolerance = afTolerance;
    }

    float fAngle;                                    // 0x00
    unsigned char ucPad04[8];
    float fAngleTolerance;                           // 0x0c
    BSPathingLocation kLocation;                     // 0x10
};

class IMovementParameters : public BSIntrusiveRefCounted
{
public:
    virtual ~IMovementParameters();
    virtual float GetNormalizedSpeed() const;
    virtual void GetAcceleration();
    virtual void GetDeceleration();
    virtual void GetAngleAcceleration();
    virtual void GetRotationSpeedMult();
    virtual unsigned int QClassType() const;
};

// The speeds and accelerations of a movement, as shares of the actor's own
class MovementParameters : public IMovementParameters
{
public:
    MovementParameters(float afSpeed, float afAcceleration, float afDeceleration, const NiPoint3& arRotationSpeedMult, float afAngleAcceleration)
        : kRotationSpeedMult(arRotationSpeedMult), fNormalizedSpeed(afSpeed), fNormalizedAcceleration(afAcceleration), fNormalizedDeceleration(afDeceleration), fNormalizedAngleAcceleration(afAngleAcceleration)
    {
    }
    virtual ~MovementParameters();
    static unsigned int GetClassType();
    // Writes all shares again (0x1406e0bc0)
    void Set(float afSpeed, float afAcceleration, float afDeceleration, const NiPoint3& arRotationSpeedMult, float afAngleAcceleration)
    {
        fNormalizedSpeed = afSpeed;
        fNormalizedAcceleration = afAcceleration;
        fNormalizedDeceleration = afDeceleration;
        kRotationSpeedMult = arRotationSpeedMult;
        fNormalizedAngleAcceleration = afAngleAcceleration;
    }

    NiPoint3 kRotationSpeedMult;
    float fNormalizedSpeed;
    float fNormalizedAcceleration;
    float fNormalizedDeceleration;
    float fNormalizedAngleAcceleration;
};
extern NiPoint3 DefaultRotationSpeedMultS_BGSProcedureFollow;                       // DefaultRotationSpeedMultS

class BSPathingRequest : public RefCountedPathObject
{
public:
    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int auiActorID);
    void SetGoalAngleToFace(float afAngle, float afTolerance);
    void SetStart(const BSPathingLocation& arStart) { kStart.SetKeepClientData(arStart); }
    void SetSpeedAtGoal(float afNormalizedSpeed) { fNormalizedSpeedAtGoal = afNormalizedSpeed; }
    float GetSpeedAtGoal() const { return fNormalizedSpeedAtGoal; }
    void SetStartPrecision(unsigned char aucPrecision) { kStart.SetPrecision(aucPrecision); }
    void SetGoalExact(bool abExact) { kGoal.kLocation.SetPrecision(abExact ? BSPathingLocation::CD_EXACT : BSPathingLocation::CD_LOOSE); }
    void SetKeepStartHeading(bool abKeep) { kStart.SetKeepHeading(abKeep); }
    void SetStartHeading(float afHeading)
    {
        fStartHeading = afHeading;
        SetStartPrecision(BSPathingLocation::CD_EXACT);
    }
    const BSPathingLocation& QGoalLocation() const { return kGoal.kLocation; }
    bool HasGoalAngle() const { return kGoal.HasAngle(); }                 // 0x1406e08b0
    bool HasFixedGoalAngle() const { return kGoal.HasFixedAngle(); }       // 0x1406e0a10
    bool IsGoalExact() const { return kGoal.GetPrecision() == BSPathingLocation::CD_EXACT; }   // 0x1406e0960
    float GetGoalAngle(float afDefault) const { return kGoal.GetAngle(afDefault); }            // 0x1406e08d0
    bool HasMovementParameters() const { return spMovementParameters.pPtr != 0; }
    const BSTSmartPointer<IMovementParameters>& GetMovementParameters() const { return spMovementParameters; }
    void SetMovementParameters(const BSTSmartPointer<IMovementParameters>& arspParameters) { spMovementParameters = arspParameters; }

    BSPathingLocation kStart;                        // 0x10
    float fStartHeading;                             // 0x40
    BSPathingGoal kGoal;                             // 0x48
    unsigned char ucPad88[8];
    float fNormalizedSpeedAtGoal;                    // 0x90
    unsigned char ucPad94[0x6c];
    BSTSmartPointer<IMovementParameters> spMovementParameters;   // 0x100
    unsigned char ucPad108[0x32];
    bool bMaintainSpeedAtGoal;                       // 0x13a

    void SetMaintainSpeedAtGoal(bool abMaintain) { bMaintainSpeedAtGoal = abMaintain; }
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
};

// The array header the engine's arrays share: buffer, capacity, size
template <class T> class BSTItems
{
public:
    unsigned int QSize() const { return uiSize; }
    T& operator[](unsigned int auiIndex) const { return pItems[auiIndex]; }

    T* pItems;
    unsigned int uiCapacity;
    unsigned int uiUnused;
    unsigned int uiSize;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    bool IsValid() const;
    bool FindPointOnPath(float afParameter, float afDistance, bool abForward, float& arfParameter, NiPoint3A& arPoint, float afStep) const;
    float FindMaximumSpeedAtParameter(float afAngle, float afParameter, float afDistance, float afRotationSpeed, float afAngleAcceleration, float afMaxRotationSpeed);
    void SpliceStart(float afParameter, const BSTSmartPointer<BSPathingSolution>& arspSolution, bool abSmooth);
    unsigned int GetNodeCount() const { return kNodes.QSize(); }
    // The last node, or null for a path without nodes. The game's own copy (0x1424a3740) reads the count a second time for the index.
    const BSPathingNode* GetLastNode() const { return kNodes.QSize() == 0 ? 0 : &kNodes[kNodes.QSize() - 1]; }

    unsigned char ucPad04[0x8c];
    BSTItems<BSPathingNode> kNodes;                  // 0x90
};

class BSActorPathingMessageQueue;
typedef BSTSmartPointer<BSPathingRequest> BSPathingRequestPtr;
typedef BSTSmartPointer<PathingRequest> PathingRequestPtr;
typedef BSTSmartPointer<BSPathingSolution> BSPathingSolutionPtr;
typedef BSTSmartPointer<BSActorPathingMessageQueue> BSActorPathingMessageQueuePtr;
typedef BSTSmartPointer<MovementParameters> MovementParametersPtr;

class BSActorPathingMessage
{
public:
    BSActorPathingMessage();
    ~BSActorPathingMessage();

    int eResult;
    BSPathingRequestPtr spRequest;
    BSPathingSolutionPtr spSolution;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    void* QBuffer() { return (uiLocalCapacity & 0x80000000) ? LocalBuffer : pHeapBuffer; }

    unsigned int uiLocalCapacity;
    union
    {
        void* pHeapBuffer;
        unsigned char LocalBuffer[24];
    };
};
class BSActorPathingMessageArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase   // BSTSmallArray<BSActorPathingMessage, 1>
{
public:
    ~BSActorPathingMessageArray()
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    BSActorPathingMessageQueue();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    bool TryPop(BSActorPathingMessage& arMessage);

    BSActorPathingMessageArray kMessages;
    unsigned int uiLockingThread;                    // 0x30
    unsigned int uiLockCount;
};

// Not inline: the game calls it (0x14000d540)
template <> BSPathingSolutionPtr::~BSTSmartPointer();

class BSPathManager
{
public:
    static BSPathManager* QInstance();
    bool BuildPath(const BSPathingRequestPtr& arspRequest, const BSActorPathingMessageQueuePtr& arspQueue, bool abHighPriority);
};

class Pathing;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;                       // Pathing::pInstanceS
class Pathing
{
public:
    static Pathing* QInstance() { return BSTSingletonSDMBase_pinstanceS_Pathing; }
    BSPathingLocation MakePathingLocation(const Actor* apActor);
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectREFR* apReference);
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);
};

class BSNavmeshMath
{
public:
    static float SqrDistanceFromLine(const NiPoint3A& arPoint, const NiPoint3A& arLinePoint, const NiPoint3A& arLineDirection);
    static unsigned int RaySphereIntersection(const NiPoint3& arStart, const NiPoint3& arDirection, const NiPoint3& arCenter, float afRadius, float& arfFirst, float& arfSecond);
};

// The parts of an actor's movement that can be asked for
class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual void QLastGoalReached();
    virtual void QLastPathInterrupted();
    virtual float GetPathParameter() const;          // 0x18
    virtual void IsPathing();
    virtual void IsMoving();
    virtual void GetCurrentRequest();
    virtual void GetPathingSolution(BSPathingSolutionPtr& arspSolution) const;   // 0x38
    virtual bool GetGoal(NiPoint3A& arGoal, float& arfRadius) const;             // 0x40
    virtual bool GetDistanceToGoal(float& arfDistance) const;                    // 0x48
    virtual void HasCurrentGoalAngle();
    virtual void CalculateAnticipatedLocation();
    virtual void CalculateAnticipatedLocationAndDirection();
    virtual void CalculateMaximumSpeedToFollowPath();
    virtual void PredictLocation(float afTime, NiPoint3A& arLocation, NiPoint3A& arDirection, float& arfUnused) const;   // 0x70
    virtual void V078();
    virtual bool GetClosestPointOnPath(const NiPoint3A& arPoint, float& arfParameter, NiPoint3A& arClosest, NiPoint3A& arTangent) const;   // 0x80
};
extern const BSFixedString IMovementQueryPathFollowing_TypeString;            // IMovementQueryPathFollower::TypeString

class IMovementSetGoal
{
public:
    virtual ~IMovementSetGoal();
    virtual void SetGoal();
    virtual void SetRequestRestrictions();
    virtual void SetPathingSolution(const BSPathingSolutionPtr& arspSolution, const BSPathingRequestPtr& arspRequest);

    static const BSFixedString TypeString;
};

class MovementControllerNPC : public RefCountedPathObject
{
public:
    virtual void RegisterInterface();
    virtual void V010();
    virtual void* QueryInterface(const BSFixedString& arType);
    IMovementQueryPathFollowing* QPathFollower() { return static_cast<IMovementQueryPathFollowing*>(QueryInterface(IMovementQueryPathFollowing_TypeString)); }   // 0x1406dfca0
    IMovementSetGoal* QSetGoal() { return static_cast<IMovementSetGoal*>(QueryInterface(IMovementSetGoal::TypeString)); }
    void SetSprinting(bool abSprinting);
};
typedef BSTSmartPointer<MovementControllerNPC> MovementControllerNPCPtr;

namespace Movement
{
    // the directions and speeds read here; the names are ours
    enum { DIRECTION_FORWARD = 2, DIRECTION_YAW = 6, DIRECTION_COUNT = 7 };
    enum { SPEED_SPRINT = 3, SPEED_COUNT = 4 };

    // src: PC_PDB_2019 Movement::MaxSpeeds
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < DIRECTION_COUNT; ++i)
                for (int j = 0; j < SPEED_COUNT; ++j)
                    Speeds[i][j] = 0.0f;
        }

        float Speeds[DIRECTION_COUNT][SPEED_COUNT];
    };
}

struct IMovementState
{
    virtual ~IMovementState();
    virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation();
    virtual void GetEulerAngles(NiPoint3& arAngles) const;
    virtual float GetCurrentSpeed() const;
    virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed();
    virtual void GetCurrentRotationSpeed(NiPoint3& arRotationSpeed) const;
    virtual void DoGetMovementRotation();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds& arMaxSpeeds) const;
    virtual void DoGetMovementRadius(); virtual void DoGetMovementWidth(); virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch(); virtual void DoGetLookingHeight(); virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters(); virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter(); virtual void DoCanRotate(); virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll(); virtual void DoShouldDecelerateToStop(); virtual void DoGetMaxAngles(); virtual void DoGetLookingLocation();
    virtual bool DoGetSprinting() const;

    void GetDirectionAngles(NiPoint3& arAngles, bool abForward) const;
    float NormalizeSpeed(float afSpeed) const;
    float DenormalizeSpeed(float afSpeed) const;
    float DenormalizeAcceleration(float afAcceleration) const;
    float DenormalizeAngleAcceleration(float afAcceleration) const;
    bool RequestedMoving() const;                      // CurrentlyMoving
    bool CurrentlyMoving() const { return RequestedMoving(); }
};

namespace MovementUtils
{
    float ComputeAngleBetweenVectors(const NiPoint3& arFirst, const NiPoint3& arSecond);
    void ComputeDirectionFromEulerAngles(const NiPoint3& arAngles, NiPoint3& arDirection);
    bool ComputeTimeAndDistanceToStop(float afSpeed, float afDeceleration, float& arfTime, float& arfDistance);
}
namespace BSRandom
{
    int Int(int aiMin, int aiMax);
    float Float0To1();
}
float GetAngleDelta(float afAngle1, float afAngle2);

class ActorState : public IMovementState
{
public:
    enum { MOVE_MODE_RUN = 0x80, MOVE_MODE_SWIMMING = 0x400 };
    unsigned short GetMoveMode() const { return DoGetMoveMode(); }         // 0x1406e0900
    bool SetMoveMode(unsigned short ausMode) { return DoSetMoveMode(ausMode); }
    bool GetMoveModeBits(unsigned short ausBits) const { return DoGetMoveModeBits(ausBits); }
    bool IsSwimming() const { return GetMoveModeBits(MOVE_MODE_SWIMMING); }
    bool IsSprinting() const { return DoGetSprinting(); }

protected:
    unsigned short DoGetMoveMode() const;
    bool DoSetMoveMode(unsigned short ausMode);
    bool DoGetMoveModeBits(unsigned short ausBits) const;
};

class TESFileArray;
class TESForm
{
public:
    enum { FORM_ACTOR = 0x41 };
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void V028(); virtual void V030(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater(); virtual void V190();
    virtual void V198(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent();
    virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void V260(); virtual void V268(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause();
    virtual float GetSoftCollisionRadius() const;   // Q14: slot 0x338, the radius the follow distance uses; the name is ours
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void V380(); virtual void V388();
    virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok();
    virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void V458(); virtual void V460(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData(); virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation(); virtual void CollectPickNodes(); virtual void V508(); virtual void V510(); virtual void GetCurrentBiped();
    virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList(); virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok(); virtual void GetLinearVelocity(); virtual void ApplyMovementDelta();
    virtual void SetActionComplete(); virtual void SetMovementComplete(); virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void V598(); virtual void V5A0(); virtual void V5A8(); virtual void V5B0(); virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry(); virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell();
    virtual bool IsDead(bool abNotEssential) const;
    virtual void ProcessInWater(); virtual void ApplyCurrent(); virtual void GetDecalGroup(); virtual void InitDefaultWornImpl(); virtual void HasKeywordHelper(); virtual void PlayPickUpSound();
    virtual float GetHeading() const;   // Q14: slot 0x638, the heading the path request starts with
    virtual void SetAvoidanceDisabled(); virtual void DrawWeaponMagicHands(); virtual void SetPosition(); virtual void KillDying(); virtual void Resurrect(); virtual void PutActorInChairBedQuick(); virtual void PutActorOnMountQuick(); virtual void Update(); virtual void UpdateNoAI(); virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings(); virtual void PotentiallyFixRagdollState(); virtual void UpdateNonRenderSafe(); virtual void ShouldHandleEquipNow(); virtual void SetCrimeGoldValue(); virtual void ModCrimeGoldValue(); virtual void RemoveCrimeGoldValue(); virtual void GetCrimeGoldValue(); virtual void GoToPrison(); virtual void ServePrisonTime();
    virtual void PayFine(); virtual void GetCurrentEyeLevel(); virtual void SetInDialoguewithPlayer(); virtual void GetCannibal(); virtual void SetCannibal(); virtual void GetVampireFeed(); virtual void SetVampireFeed(); virtual void InitiateVampireFeedPackage(); virtual void InitiateCannibalPackage(); virtual void GetEyeHeading();
    virtual void GetEyeAngles(); virtual void GetEyeVector(); virtual void SetRefraction(); virtual void GetAcrobatics(); virtual void Get3DUpdateFlag(); virtual void DropObject(); virtual void PickUpObject(); virtual void AttachArrow(); virtual void DetachArrow(); virtual void ReloadWeapon();
    virtual void UseAmmo(); virtual void CalculateCachedOwnerIsInCombatantFaction(); virtual void GetCombatGroup(); virtual void SetCombatGroup(); virtual void CheckValidTarget(); virtual void InitiateDialogue(); virtual void EndDialogue(); virtual void SetUpTalkingActivatorActor(); virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage(); virtual void UpdateAlpha(); virtual void SetAlpha(); virtual void GetAlpha();
    virtual bool IsPlayerRef() const;   // Q14: slot 0x7f0, asked of the leader before it is compared with the player; the name is ours

    unsigned int GetFormID() const { return uiFormID; }
    unsigned char GetFormType() const { return cFormType; }
    bool IsDeleted() const { return ((uiFormFlags >> 5) & 1) != 0; }
    bool IsInitiallyDisabled() const { return ((uiFormFlags >> 11) & 1) != 0; }

    TESFileArray* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;                           // 0x14
    unsigned short usInGameFormFlags;
    unsigned char cFormType;                         // 0x1a
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { AtomicInc(uiRefCount); }
    void DecRefCount()
    {
        if ((AtomicDec(uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QRefCount() const { return uiRefCount & 0x3ff; }
    unsigned int QHandleEntryIndex() const { return uiRefCount >> 11; }

protected:
    unsigned int uiRefCount;
};

class TESObjectCELL
{
public:
    bool IsWarnToLeave() const { return bWarnToLeave; }   // 0x1406e09e0

    unsigned char ucPad00[0x40];
    unsigned short usCellFlags : 9;                  // 0x40, the cell flags below the one read here
    unsigned short bWarnToLeave : 1;
};

class ExtraDataList
{
public:
    ObjectRefHandle GetContainerReferenceHandle() const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    const ExtraDataList* QExtraList() const { return pExtraList; }
    const NiPoint3A& GetLocation() const { return kLocation; }
    float GetDistanceSqFromReference(const TESObjectREFR* apReference, bool ab1, bool ab2, bool ab3) const;
    float GetRelevantWaterHeight() const;

    unsigned char ucPad30[0x88];
    TESObjectCELL* pParentCell;                      // 0xb8
    unsigned char ucPadC0[0x10];
    NiPoint3A kLocation;                             // 0xd0
    unsigned char ucPadE0[0x20];
    ExtraDataList* pExtraList;                       // 0x100

private:
    static TESObjectREFR* pPlayerRefr;
public:
    static TESObjectREFR* QPlayerRef() { return pPlayerRefr; }
};

class DetectionState
{
public:
    bool HasLOS() const { return ((uiFlags >> 2) & 1) != 0; }              // 0x1406e0b30

    unsigned char ucPad00[0x50];
    unsigned int uiFlags;                            // 0x50
};
enum DETECTION_PRIORITY { DETECTION_PRIORITY_NORMAL = 3 };

class Actor : public TESObjectREFR
{
public:
    ActorHandle GetActorHandle();
    void StopMoving(float afDeceleration);
    bool SetPathfindingGoal(const BSPathingRequestPtr& arspRequest);
    bool GetCurrentPathingRequest(BSPathingRequestPtr& arspRequest) const;   // Asks the actor's mover: GetCurrentRequest
    void BuildRequest(const BSPathingRequestPtr& arspRequest, const NiPoint3& arGoal, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid, bool abUseActorGoal);
    float GetPathingRadius() const;
    float GetHeight() const;
    float GetNormalizedAcceleration() const;                     // GetNormalizedAcceleration: from the race's acceleration rate
    float GetNormalizedDeceleration() const;                     // GetNormalizedDeceleration: from the race's deceleration rate
    float GetNormalizedAngleAcceleration() const;
    float GetRunSpeed() const;
    float GetWalkSpeed() const;
    void AdjustSpeedForFollowing(Actor& arTarget, float& arfSpeed, float afMinRadius, float afMaxRadius, float afDistance);
    int ModifyMoveModeForFollow(Actor& arTarget, int aiMoveMode, float afRadius, float afDistanceSq);
    bool HasFollower(Actor* apFollower);
    DetectionState* RequestDetectionState(Actor* apTarget, DETECTION_PRIORITY aePriority);
    bool RequestLOS(Actor* apTarget, DETECTION_PRIORITY aePriority);
    const MovementControllerNPCPtr& QMovementControllerNPC() const;
    bool IsPathingComplete() const;
    bool IsWaitingOnPath() const;                      // Whether the actor waits for a path
    bool IsPathing() const;
    bool IsStopping() const;                      // Asks the actor's mover: IsStopping
    bool DidPathingFail() const;
    bool GetMoving() const;
    bool GetHadTimeToFindPathErrors() const;
    bool GetMount(NiPointer<Actor>& arspMount) const;
    bool SwimsOnly() const;
    bool DoesSwim() const;                      // DoesSwim: the swim flag of the race (bit 6)
    bool IsAllowedToSwim() const;
    bool IsInSittingSleepingState(bool abCheckIntent);
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
    bool IsUnderwater() const { return ((uiActorFlags >> 18) & 1) != 0; }   // Q14: flag bit 18

    unsigned char ucPad110[0x18];
    ActorState kState;                               // 0x128
    unsigned char ucPad130[0x1a0];
    unsigned int uiActorFlags;                       // 0x2d0
    unsigned char ucPad2d4[0x2c];
    AIProcess* pCurrentProcess;                      // 0x300
    unsigned char ucPad308[0x74];
    ActorHandle hGreetTarget;                        // 0x37c
};

class PlayerCharacter : public Actor
{
public:
    bool QWarnToLeave() const;
    void ModWarnToLeave();
};
extern NiPointer<PlayerCharacter> pPlayer;

template<class Handle> class BSPointerHandleManager;
template<>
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

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || arspSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
    // The look-up through a handle it may clear; a stale handle is cleared.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || arspSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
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
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class TESTopicInfo
{
public:
    unsigned char ucPad00[0x20];
    TESTopic* pParentTopic;                          // 0x20
};

class AIProcess
{
public:
    void SetTarget(Actor* apActor, ObjectRefHandle ahTarget);
    void SetLastSeenLocation(const NiPoint3& arLocation);
    void SetActionHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
    bool GetGreetingFlag() const;
    bool ProcessGreet(Actor* apActor, TESTopic* apTopic, TESTopicInfo* apTopicInfo, bool ab1, bool ab2, bool ab3, bool ab4);
};

struct CompanionWarpUtil
{
    bool UpdateTrackerAndCheckIfReadyToRun();
    void Initialize(unsigned int auiFailsBeforeWarp, float afFailDistanceRatio, unsigned int auiUpdatesPerRun, bool abReset);
    bool CheckDistancesWarpRequest(const Actor& arFollower, const Actor& arLeader, bool abForce);

    float PathToStraightLineFailRatio;
    unsigned short FailCount;
    unsigned short FailThreshold;
    unsigned short FramesToSkip;
    unsigned short FramesToWaitAfterWarp;
};

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone() const;
    virtual void RecycleChildren() const;
    virtual void IsInSameSpaceAs() const;
    virtual void GetRefDistanceSqFrom() const;
    virtual bool IsWithinLocation(const TESObjectREFR* apReference) const;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class TESQuest;
class BGSProcessParams
{
public:
    float QSeconds() const { return fSeconds; }
    Actor& QActor() const { return rActor; }

    Actor& rActor;
    TESQuest* pQuest;
    void* pPackageData;
    void* pPackage;
    void* pVisitor;
    float fSeconds;                                  // 0x28
    int iProcessLevel;
    bool bPackageDone;                               // 0x30
};

class BGSProcessContext
{
public:
    void SetNodeSucceeded();
    void SetNodeFailed();
    BGSProcessParams& QParams() const { return rParams; }
    float QSeconds() const { return QParams().QSeconds(); }
    Actor& QActor() const { return QParams().QActor(); }

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureBase
{
public:
    static bool MountOrDismountHorse(BGSProcessContext& arContext, bool abRideHorse);
};

class AiFormulas
{
public:
    static float GetFollowRadiusFudgeForMultipleFollowers(Actor* apFollower, Actor* apTarget);
};

class BGSAIOperationsMeter;
extern BGSAIOperationsMeter* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;          // BGSAIOperationsMeter::pInstanceS
class BGSAIOperationsMeter
{
public:
    static BGSAIOperationsMeter* QInstance() { return BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter; }
    bool CheckAndLogPermissionForPathing();
};

class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;            // TaskQueueInterface::pInstanceS
class TaskQueueInterface
{
public:
    static TaskQueueInterface* QInstance() { return TaskQueueInterface_pInstance; }
    void QueueAddFollower(ActorHandle ahLeader, ActorHandle ahFollower, float afRadius);
};

enum DIALOGUE_TYPE { DIALOGUE_TYPE_MISC = 7 };
enum DIALOGUE_SUBTYPE { DIALOGUE_SUBTYPE_TRESPASS = 0x56 };
class BGSStoryTeller;
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;                // BGSStoryTeller::pInstanceS
class BGSStoryTeller
{
public:
    static BGSStoryTeller* QInstance() { return BSTSingletonSDMBase_pinstanceS_BGSStoryTeller; }
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, TESTopic* apTopic, BGSDialogueBranch* apBranch, BGSKeyword* apKeyword);
};

enum MEM_CONTEXT { MC_PATHING = 0x4a };              // the memory context of path requests

// Puts the thread's allocations into a memory context for a scope
struct AutoMemContext
{
    AutoMemContext(unsigned int auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~AutoMemContext() { etMemContextS = uiOldContext; }

    unsigned int uiOldContext;
};

template <class T> inline T BSMax(T a, T b) { return a > b ? a : b; }
template <class T> inline T BSMin(T a, T b) { return a < b ? a : b; }

class BGSProcedureFollowExecState : public IProcedureTreeExecState
{
protected:
    void ProcessHigh(BGSProcessContext& arContext, bool abRideHorse);
    void SetTargetNotFollowingPath(bool abNotFollowingPath);
    void ClearTargetNotFollowingPathData();
    bool ValidateTargetNotFollowingPathRequest(BGSProcessContext& arContext, bool abRideHorse, const Actor* apTarget, float afRadiusSq) const;
    void UseTargetNotFollowingPathRequest(const Actor& arActor);
    void CheckForPlayerFollowerWarping(const Actor& arFollower, const Actor& arLeader);

public:
    ObjectRefHandle hTarget;
    const IAIWorldLocation* pEndWhenFollowerAtLocation;
    const IAIWorldLocation* pEndWhenLeaderAtLocation;
    const IAIWorldLocation* pEndWhenLeaderLeavesLocation;
    PathingRequestPtr spRequest;
    BSActorPathingMessageQueuePtr spTargetNotFollowingPathBuildingQueue;
    PathingRequestPtr spTargetNotFollowingPathRequest;
    BSPathingSolutionPtr spTargetNotFollowingPathNextPath;
    CompanionWarpUtil WarpUtil;
    float SpliceParameter;
    float fPursueTimer;
    float fFollowRadiusMin;
    float fFollowRadiusMax;
    float fDelayUntilMove;
    bool bNeedLOS;
    bool bAccompany;
    bool bOnlyNeedLOS;
    bool bWarnToLeave;
    bool bProtectLeader;
    bool TargetNotFollowingPath;
};

extern BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;  // BSUntypedPointerHandle<21,5>::hNull

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

template <class TManager> class BSPointerHandleSmartPointer;
// Q14: our own stand-in for the engine's handle smart pointer (the look-up fills the pointer when it is built)
template <class T, class TManager> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, TManager> > : public NiPointer<T>
{
public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<T>& arHandle)
    {
        BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(arHandle, *this);
    }
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T>& arHandle)
    {
        BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(arHandle, *this);
    }
};
typedef BSPointerHandleSmartPointer<RefHandleManager> ObjectRefPtr;

// The handle of an actor, null when nothing holds the actor
inline ActorHandle GetHandle(Actor* apActor)
{
    if (apActor->QRefCount() == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return ActorHandleManager::CreateHandle(apActor);
}

// Whether a form is an actor
inline bool IsActor(const TESForm* apForm) { return apForm->GetFormType() == TESForm::FORM_ACTOR; }
// The reference as an actor, or null when it is not one
inline Actor* AsActor(TESObjectREFR* apRef) { return IsActor(apRef) ? static_cast<Actor*>(apRef) : 0; }

// Angles of the unit, made from the shared degree when the program starts
extern const float DEG_TO_RAD_BGSProcedureFollow;                    // DEG_TO_RAD
static const float DEG_1_BGSProcedureFollow = DEG_TO_RAD_BGSProcedureFollow;    // DEG_1
static const float DEG_15_BGSProcedureFollow = 15.0f * DEG_1_BGSProcedureFollow;   // DEG_15
static const float DEG_45_BGSProcedureFollow = 45.0f * DEG_1_BGSProcedureFollow;   // DEG_45
static const float fMaxAngleToConsiderForwardC_BGSProcedureFollow = DEG_15_BGSProcedureFollow;    // fMaxAngleToConsiderForwardC
static const float fSmallAngleSpeedS_BGSProcedureFollow = DEG_1_BGSProcedureFollow;    // the slowest turn that counts as one

extern SettingT<INISettingCollection> bUseTargetNotFollowingPathBehaviorS;
extern SettingT<INISettingCollection> bEndOfPathTracksTargetWhenTargetNotFollowingPathS;
extern SettingT<INISettingCollection> fMaxSpeedPercentageReachedToMakeNewPathS;
extern SettingT<INISettingCollection> fPathDistanceOnNewPathToCheckSpeedS;
extern SettingT<INISettingCollection> fDistanceToStopMultiplierToBuildNewPathS;
extern SettingT<INISettingCollection> fDefaultTimeAheadToCalculateGoalS;
extern SettingT<INISettingCollection> fMinTimeToStartMovingS;
extern SettingT<INISettingCollection> fMaxTimeToStartMovingS;
extern SettingT<INISettingCollection> fPrecentageMinRadiusToGetFollowersToS;
extern SettingT<INISettingCollection> fPercentageOfRadiusToStartPathingIntoRequestS;
extern SettingT<INISettingCollection> uFollowingCompanionFailsBeforeWarpAttempt;
extern SettingT<INISettingCollection> fFollowingCompanionFailsAtDistanceRatio;
extern SettingT<GameSettingCollection> fAIMoveDistanceToRecalcFollowPath;
extern SettingT<GameSettingCollection> fAIPursueDistanceLineOfSight;
extern SettingT<GameSettingCollection> fFollowStartSprintDistance;
extern SettingT<GameSettingCollection> fFollowMinRadiusPadding;
extern SettingT<GameSettingCollection> fFollowMaxRadiusPadding;

namespace
{
// Lets the follower join the fight against the combat groups that attack its leader
struct EnterIntoCombatToProtectLeaderFunctor
{
    EnterIntoCombatToProtectLeaderFunctor(Actor* apActor, AIProcess* apProcess) : pActor(apActor), pProcess(apProcess), bEnteredCombat(false) {}

    Actor* pActor;
    AIProcess* pProcess;
    bool bEnteredCombat;
};
}

extern "C" void CombatManager_ForEachCombatGroupTargetingActor_EnterIntoCombatToProtectLeaderFunctor(void* apManager, EnterIntoCombatToProtectLeaderFunctor& arFunctor, Actor* apActor);   // CombatManager::ForEachCombatGroupTargetingActor

extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;                          // CombatManager::pInstanceS

extern const float TWOPI_BGSProcedureFollow;                    // TWO_PI

// Brings a value into a range by whole turns of the range
inline void Wrap(float& arfValue, float afMin, float afMax)
{
    if (afMax >= afMin)
    {
        if (arfValue > afMax)
            arfValue = fmodf(arfValue - afMin, afMax - afMin) + afMin;
        else if (arfValue < afMin)
            arfValue = fmodf(arfValue - afMin, afMax - afMin) + afMax;
    }
}

// Turns a direction by a rotation
inline __m128 Rotate(const __m128& arDirection, const DirectX::XMMATRIX& arRotation)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(DirectX::XMVectorSplatX(arDirection), arRotation.r[0]), _mm_mul_ps(DirectX::XMVectorSplatY(arDirection), arRotation.r[1])), _mm_mul_ps(DirectX::XMVectorSplatZ(arDirection), arRotation.r[2]));
}

// A movement as a direction in angles and a speed
struct PolarVelocity
{
    PolarVelocity(const NiPoint3& arAngles, float afSpeed)
    {
        fSpeed = afSpeed;
        kAngles = arAngles;
    }
    void GetVector(NiPoint3& arVector) const
    {
        NiPoint3 kVector(NiPoint3::ZERO);
        if (fSpeed > 0.0f)
        {
            MovementUtils::ComputeDirectionFromEulerAngles(kAngles, kVector);
            arVector = kVector * fSpeed;
        }
        else
            arVector = kVector;
    }

    NiPoint3A kAngles;
    float fSpeed;
};

namespace
{
    // Where the target will be after a time at its speed: straight on, or along a circle while it turns.
    // @f4-second-body 0x1406df3b0
    void CalculateAnticipatedTargetLocation(const Actor& arTarget, float afTime, float afMinDistance, NiPoint3A& arLocation)
    {
        arLocation = arTarget.GetLocation();
        if (afTime > 0.0f)
        {
            const ActorState& rState = arTarget.kState;
            float fSpeed = rState.GetCurrentSpeed();
            fSpeed = BSMax(fSpeed, afMinDistance / afTime);
            if (fSpeed >= 5.0f)
            {
                NiPoint3A kRotationSpeed(NiPoint3::ZERO);
                rState.GetCurrentRotationSpeed(kRotationSpeed);
                const float fTurnSpeed = kRotationSpeed.z;
                NiPoint3A kAngles;
                rState.GetDirectionAngles(kAngles, true);
                NiPoint3A kVelocity;
                PolarVelocity(kAngles, fSpeed).GetVector(kVelocity);
                kVelocity.z = 0.0f;
                if (fabsf(fTurnSpeed) < fSmallAngleSpeedS_BGSProcedureFollow)
                {
                    arLocation += kVelocity * afTime;
                }
                else
                {
                    float fTurn = fTurnSpeed * afTime;
                    Wrap(fTurn, 0.0f, TWOPI_BGSProcedureFollow);
                    const float fRadius = fSpeed / fabsf(fTurnSpeed);
                    NiPoint3A kToCenter(fTurnSpeed > 0.0f ? kVelocity.y : -kVelocity.y, fTurnSpeed > 0.0f ? -kVelocity.x : kVelocity.x, 0.0f);
                    kToCenter.Unitize();
                    const NiPoint3A kCenter = arLocation + kToCenter * fRadius;
                    const NiPoint3A kFromCenter(Rotate(kToCenter, DirectX::XMMatrixRotationZ(-fTurn)));
                    arLocation = kCenter + kFromCenter * -fRadius;
                }
            }
        }
    }

    // Fills a new request for a path to a point near the target.
    // @f4-second-body 0x1406df100
    void BuildPathRequest(Actor& arActor, Actor* apTarget, const NiPoint3A& arLocation, const NiPoint3A& arToTarget, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace,
        float afRadius, bool abFaceTarget, bool abFacePoint, bool abUseHeading, PathingRequestPtr& arspRequest)
    {
        AutoMemContext memContext(MC_PATHING);
        arspRequest = new PathingRequest;
        // aim a little in front of the point, on the actor's side
        NiPoint3A kOffset = -arToTarget;
        kOffset.Unitize();
        kOffset *= 10.0f;
        arActor.BuildRequest(arspRequest, arLocation + kOffset, apCell, apWorldSpace, afRadius, 0, false);
        unsigned int uiIgnoredActor = 0;
        if (apTarget)
        {
            if (abFaceTarget)
            {
                if (abFacePoint)
                {
                    arspRequest->kGoal.SetPointToFace(apTarget->GetLocation(), DEG_45_BGSProcedureFollow);
                }
                else
                {
                    NiPoint3A kAngles;
                    apTarget->kState.GetDirectionAngles(kAngles, true);
                    arspRequest->kGoal.SetAngle(kAngles.z, DEG_45_BGSProcedureFollow);
                }
            }
            uiIgnoredActor = apTarget->GetFormID();
        }
        arspRequest->SetActorAvoidanceParametersIgnoreOneActor(uiIgnoredActor);
        arspRequest->SetGoalExact(apTarget && apTarget->kState.CurrentlyMoving());
        if (abUseHeading)
            arspRequest->SetStartHeading(arActor.GetHeading());
    }
}

// @f4-second-body 0x1406deb00
void BGSProcedureFollowExecState::SetTargetNotFollowingPath(bool abNotFollowingPath)
{
    if (TargetNotFollowingPath != abNotFollowingPath && TargetNotFollowingPath)
    {
        ClearTargetNotFollowingPathData();
        fDelayUntilMove = FLT_MAX;
    }
    TargetNotFollowingPath = abNotFollowingPath;
}

// @f4-second-body 0x1406deb50
void BGSProcedureFollowExecState::ClearTargetNotFollowingPathData()
{
    spTargetNotFollowingPathBuildingQueue.Reset();
    spTargetNotFollowingPathRequest.Reset();
    spTargetNotFollowingPathNextPath.Reset();
    SpliceParameter = -FLT_MAX;
    if (spRequest)
    {
        spRequest->SetSpeedAtGoal(0.0f);
        spRequest->SetMaintainSpeedAtGoal(false);
    }
}


// @f4-second-body 0x1406deed0
void BGSProcedureFollowExecState::UseTargetNotFollowingPathRequest(const Actor& arActor)
{
    spTargetNotFollowingPathRequest->SetSpeedAtGoal(0.0f);
    if (arActor.QMovementControllerNPC())
    {
        IMovementSetGoal* pSetGoal = arActor.QMovementControllerNPC()->QSetGoal();
        if (pSetGoal)
            pSetGoal->SetPathingSolution(spTargetNotFollowingPathNextPath, spTargetNotFollowingPathRequest);
    }
    Swap(spRequest, spTargetNotFollowingPathRequest);
    ClearTargetNotFollowingPathData();
}

// @f4-second-body 0x1406defc0
void BGSProcedureFollowExecState::CheckForPlayerFollowerWarping(const Actor& arFollower, const Actor& arLeader)
{
    if (&arLeader == TESObjectREFR::QPlayerRef())
    {
        if (WarpUtil.UpdateTrackerAndCheckIfReadyToRun())
        {
            WarpUtil.Initialize(uFollowingCompanionFailsBeforeWarpAttempt.uValue.u, fFollowingCompanionFailsAtDistanceRatio.uValue.f, 150, false);
            if (WarpUtil.CheckDistancesWarpRequest(arFollower, arLeader, false))
                spRequest.Reset();
        }
    }
}

// One update of the follow procedure for an actor in high process: keeps the actor between the smaller and the larger
// follow radius of the target. A follower that accompanies its leader heads for the goal of the leader's own path, and
// for a point ahead of a leader who moves without a path. The end locations of the package end it.
// src: PC_PDB_2019 0x1406dbfd0
void BGSProcedureFollowExecState::ProcessHigh(BGSProcessContext& arContext, bool abRideHorse)
{
    Actor* pActor = &arContext.QActor();
    NiPoint3A targetloc;
    ObjectRefPtr sptarget(hTarget);
    if (!sptarget)
        return;
    AIProcess* pProcess = pActor->GetCurrentProcess();
    if (!pProcess)
        return;

    const bool bHasEndCondition = pEndWhenFollowerAtLocation || pEndWhenLeaderAtLocation || pEndWhenLeaderLeavesLocation || bWarnToLeave;
    // an actor in furniture gets up first
    if (pActor->IsInSittingSleepingState(false))
    {
        pActor->InitiateGetUpPackage();
        return;
    }

    // the radii are never smaller than what the two bodies need plus the paddings of the game settings
    const float fRadiusPadding = fFollowMinRadiusPadding.uValue.f;
    float fRadius = (sptarget->GetSoftCollisionRadius() + pActor->GetSoftCollisionRadius()) * 0.5f + fRadiusPadding;
    fFollowRadiusMin = BSMax(fFollowRadiusMin, fRadius);
    const float fSmallestMaxRadius = fFollowMaxRadiusPadding.uValue.f + fFollowRadiusMin;
    fFollowRadiusMax = BSMax(fFollowRadiusMax, fSmallestMaxRadius);

    // the actor no longer works on our request: forget it
    if (spRequest)
    {
        BSPathingRequestPtr spcurrentRequest;
        pActor->GetCurrentPathingRequest(spcurrentRequest);
        if (spRequest.GetPtr() != spcurrentRequest.GetPtr())
            spRequest.Reset();
    }

    pProcess->SetTarget(pActor, hTarget);

    // fight whoever attacks the player this actor protects
    if (bProtectLeader)
    {
        Actor* pLeader = AsActor(sptarget);
        if (pLeader && pLeader->IsPlayerRef() && pLeader == TESObjectREFR::QPlayerRef())
        {
            EnterIntoCombatToProtectLeaderFunctor functor(pActor, pProcess);
            CombatManager_ForEachCombatGroupTargetingActor_EnterIntoCombatToProtectLeaderFunctor(BSTSingletonSDMBase_pinstanceS_CombatManager, functor, pLeader);
            if (functor.bEnteredCombat)
                return;
        }
    }

    if (sptarget->IsInitiallyDisabled())
    {
        if (bHasEndCondition)
            arContext.SetNodeFailed();
        return;
    }

    {
        // a deleted target that is in no container ends the package, a dead one fails the node
        ObjectRefPtr sprefPointer(sptarget->QExtraList()->GetContainerReferenceHandle());
        if (sptarget->IsDeleted() && !sprefPointer)
        {
            arContext.QParams().bPackageDone = true;
            if (bHasEndCondition)
                arContext.SetNodeFailed();
            return;
        }
        if (sptarget->IsDead(true))
        {
            arContext.SetNodeFailed();
            return;
        }
    }

    // the warning is over when the target is no longer with the actor in a cell of the warning kind
    if (bWarnToLeave)
    {
        const TESObjectCELL* pTargetCell = sptarget->GetParentCell();
        if (!pTargetCell || !pTargetCell->IsWarnToLeave() || pActor->GetParentCell() != pTargetCell)
        {
            arContext.SetNodeSucceeded();
            return;
        }
    }

    targetloc = sptarget->GetLocation();
    pProcess->SetLastSeenLocation(targetloc);

    // the target's group learns of this follower; an actor that cannot follow into or out of the water stops
    bool bTargetSwimming = false;
    const NiPointer<Actor> spTargetActor(AsActor(sptarget));
    if (spTargetActor)
    {
        TaskQueueInterface::QInstance()->QueueAddFollower(spTargetActor->GetActorHandle(), pActor->GetActorHandle(), (fFollowRadiusMax + fFollowRadiusMin) * 0.5f);
        bTargetSwimming = spTargetActor->kState.IsSwimming();
        if (bTargetSwimming)
        {
            if (!pActor->DoesSwim() || !pActor->IsAllowedToSwim())
            {
                pActor->StopMoving(1.0f);
                return;
            }
        }
        else if (pActor->SwimsOnly())
        {
            pActor->StopMoving(1.0f);
            return;
        }
    }

    // a package that only needs a line of sight: stop when there is one, move when there is none and no path is on its way
    bool bContinue = true;
    bool bMoveForLOS = false;
    if (bOnlyNeedLOS)
    {
        pProcess->SetActionHeadTrackTarget(pActor, sptarget);
        if (AsActor(sptarget))
        {
            if (pActor->IsInSittingSleepingState(false))
            {
                pActor->InitiateGetUpPackage();
                bContinue = false;
            }
            else
            {
                const DetectionState* pDetection = pActor->RequestDetectionState(AsActor(sptarget), DETECTION_PRIORITY_NORMAL);
                if (pDetection)
                {
                    if (pDetection->HasLOS())
                    {
                        if (pActor->GetMoving() && !pActor->IsStopping())
                            pActor->StopMoving(1.0f);
                        bContinue = false;
                    }
                    else if (!pActor->IsPathing() && !pActor->IsWaitingOnPath())
                        bMoveForLOS = true;
                }
                else
                    bContinue = false;
            }
        }
    }

    // the end conditions of the package
    if (bHasEndCondition)
    {
        if ((pEndWhenFollowerAtLocation && pEndWhenFollowerAtLocation->IsWithinLocation(pActor))
            || (pEndWhenLeaderAtLocation && pEndWhenLeaderAtLocation->IsWithinLocation(sptarget))
            || (pEndWhenLeaderLeavesLocation && !pEndWhenLeaderLeavesLocation->IsWithinLocation(sptarget)))
        {
            arContext.SetNodeSucceeded();
            if (pActor->GetMoving())
                pActor->StopMoving(1.0f);
            return;
        }
    }

    if (bContinue)
    {
        float fDistanceSq = pActor->GetDistanceSqFromReference(sptarget, false, false, true);
        const AIProcess* pTargetProcess = spTargetActor ? spTargetActor->GetCurrentProcess() : 0;
        const bool bWalkWithLeader = bAccompany && pTargetProcess && spTargetActor->HasFollower(pActor);

        if (fDistanceSq < FLT_MAX && !bWalkWithLeader && pActor->IsPathing())
        {
            MovementControllerNPCPtr spMovement(pActor->QMovementControllerNPC());
            if (spMovement)
            {
                const IMovementQueryPathFollowing* pPathFollower = spMovement->QPathFollower();
                if (pPathFollower)
                {
                    // the way along the path counts when it is longer than the straight line
                    float fpathDistFromTargetSq = fDistanceSq;
                    if (pPathFollower->GetDistanceToGoal(fpathDistFromTargetSq))
                        fpathDistFromTargetSq *= fpathDistFromTargetSq;
                    fDistanceSq = BSMax(fDistanceSq, fpathDistFromTargetSq);
                }
            }
        }

        // more followers get more room
        const float fFudge = AiFormulas::GetFollowRadiusFudgeForMultipleFollowers(pActor, spTargetActor);
        fRadius = fFollowRadiusMin;   // Q14: the variable of the first radius is used again
        float fGoalTolerance = (sqrtf(fDistanceSq) - (fFudge + fRadius)) * 0.5f;
        const float fRadiusMin = fFudge + fRadius;
        const float fRadiusMax = fFudge + fFollowRadiusMax;
        // the actor starts to move a quarter of the way from the smaller to the larger radius
        const float fMoveRadius = fRadiusMin * 0.75f + fRadiusMax * 0.25f;

        // riders: the mounts are what moves
        NiPointer<Actor> spmount;
        Actor* pMover = pActor;
        if (pActor->GetMount(spmount))
            pMover = spmount;
        Actor* pTargetMover = AsActor(sptarget);
        if (pTargetMover)
        {
            NiPointer<Actor> sptargetMount;
            if (pTargetMover->GetMount(sptargetMount))
                pTargetMover = sptargetMount;
        }

        if (!bWalkWithLeader && spTargetActor && (bTargetSwimming || spTargetActor->IsUnderwater()))
        {
            // a swimming target: aim at its head, at most at the surface of the water
            targetloc.z += spTargetActor->GetHeight();
            const float fWaterHeight = spTargetActor->GetRelevantWaterHeight();
            if (targetloc.z >= fWaterHeight)
                targetloc.z = fWaterHeight;
        }

        // how far the target may move away from the goal before a new path is made
        fGoalTolerance = BSMin(fAIMoveDistanceToRecalcFollowPath.uValue.f, fGoalTolerance);
        // beside the leader: take the goal of the leader's path when there is one
        float ftheirGoalRadius = fRadiusMin;
        if (bWalkWithLeader)
        {
            MovementControllerNPCPtr spMovement(spTargetActor->QMovementControllerNPC());
            if (spMovement)
            {
                const IMovementQueryPathFollowing* pPathFollower = spMovement->QPathFollower();
                SetTargetNotFollowingPath((!pPathFollower || !pPathFollower->GetGoal(targetloc, ftheirGoalRadius)) && bUseTargetNotFollowingPathBehaviorS.uValue.b);
            }
        }

        // does the present request still fit the target?
        bool bNeedNewPath = true;
        bool bWaitForPath = false;
        if (spRequest)
        {
            if (!pMover->IsWaitingOnPath() && (!pMover->IsPathing() || pMover->GetHadTimeToFindPathErrors()))
            {
                bWaitForPath = false;
                BSPathingLocation targLoc(Pathing::QInstance()->MakePathingLocation(targetloc, sptarget));
                // the target (or, when the actor is to face a point, the actor) has turned more than 45 degrees from the goal's angle
                bool bTurned = false;
                if (pTargetMover && !TargetNotFollowingPath)
                {
                    if (spRequest->HasFixedGoalAngle())
                    {
                        NiPoint3A rotAngles;
                        pTargetMover->kState.GetDirectionAngles(rotAngles, true);
                        const float fTargetAngle = rotAngles.z;
                        bTurned = fabsf(GetAngleDelta(spRequest->GetGoalAngle(FLT_MAX), fTargetAngle)) > DEG_45_BGSProcedureFollow;
                    }
                    else if (spRequest->HasGoalAngle())
                    {
                        NiPoint3A rotAngles;
                        pMover->kState.GetEulerAngles(rotAngles);
                        spRequest->kGoal.ComputeTargetAngle(pMover->GetLocation(), rotAngles, 0.0f, rotAngles);
                        const float fGoalAngle = rotAngles.z;
                        bTurned = fabsf(GetAngleDelta(fGoalAngle, pMover->GetHeading())) > DEG_45_BGSProcedureFollow;
                    }
                }
                if (!pMover->DidPathingFail()
                    && (TargetNotFollowingPath
                        || (!bTurned && spRequest->QGoalLocation().IsCloseTo(targLoc, fGoalTolerance)
                            && spRequest->QGoalLocation().GetCell() == targLoc.GetCell())))
                {
                    bNeedNewPath = false;
                    if (!bWalkWithLeader && pTargetMover && pTargetMover->GetMoving())
                    {
                        // the target moves on and the actor is about to reach the old goal
                        BSPathingLocation myLoc(Pathing::QInstance()->MakePathingLocation(pMover));
                        bNeedNewPath = spRequest->QGoalLocation().IsCloseTo(myLoc, fRadiusMin);
                    }
                }
                else
                    bNeedNewPath = true;
            }
            else
            {
                bNeedNewPath = false;
                bWaitForPath = true;
            }
        }

        if (pTargetMover)
            CheckForPlayerFollowerWarping(*pMover, *pTargetMover);

        const bool bUpdateFreePath = !bNeedNewPath && TargetNotFollowingPath;
        const bool bPathingComplete = pActor->IsPathingComplete();
        float distanceToGoal = FLT_MAX;
        BSPathingSolutionPtr spcurrentPath;
        bool bAheadOfLeader = false;
        if ((bWalkWithLeader || fDistanceSq > fMoveRadius * fMoveRadius || pMover->GetMoving()) && (bMoveForLOS || bNeedNewPath || bUpdateFreePath))
        {
            // a long pursuit without a line of sight fails after 30 seconds
            if (bNeedLOS)
            {
                if (fDistanceSq > fAIPursueDistanceLineOfSight.uValue.f * fAIPursueDistanceLineOfSight.uValue.f)
                {
                    if (spTargetActor && !pActor->RequestLOS(spTargetActor, DETECTION_PRIORITY_NORMAL))
                    {
                        fPursueTimer += arContext.QSeconds();
                        if (fPursueTimer >= 30.0f)
                        {
                            arContext.SetNodeFailed();
                            fPursueTimer = 0.0f;
                            return;
                        }
                    }
                    else
                        fPursueTimer = 0.0f;
                }
                else
                    fPursueTimer = 0.0f;
            }

            if (bWalkWithLeader)
            {
                NiPoint3A myGoal(sptarget->GetLocation());
                NiPoint3A theirGoal(targetloc);
                TESObjectCELL* pTargetCell = sptarget->GetParentCell();
                TESWorldSpace* pTargetWorld = sptarget->GetWorldSpace();
                float fmyGoalRadius = fRadiusMin;
                const bool bTargetMoving = pTargetMover && pTargetMover->kState.CurrentlyMoving();

                MovementControllerNPCPtr spMovement(pActor->QMovementControllerNPC());
                const IMovementQueryPathFollowing* pPathFollower = spMovement && spRequest ? spMovement->QPathFollower() : 0;
                if (pPathFollower)
                {
                    pPathFollower->GetGoal(myGoal, fmyGoalRadius);
                    if (!bPathingComplete)
                    {
                        pPathFollower->GetPathingSolution(spcurrentPath);
                        pPathFollower->GetDistanceToGoal(distanceToGoal);
                    }
                    else
                        pPathFollower = 0;
                }

                // a leader without a path: head for where the leader will be
                if (TargetNotFollowingPath && bTargetMoving)
                    CalculateAnticipatedTargetLocation(*pTargetMover, fDefaultTimeAheadToCalculateGoalS.uValue.f, fRadiusMin, theirGoal);

                const NiPoint3A& rTargetLocation = sptarget->GetLocation();
                const NiPoint3A meToTarget(theirGoal - pActor->GetLocation());
                const NiPoint3A themToTarget(theirGoal - rTargetLocation);
                const NiPoint3A meToThem(rTargetLocation - pActor->GetLocation());
                const float fRadiusMaxSq = fRadiusMax * fRadiusMax;
                const float fRadiusMinSq = fRadiusMin * fRadiusMin;
                const float fMeToTargetSq = meToTarget.SqrLength();
                const float fThemToTargetSq = themToTarget.SqrLength();
                const float fMeToThemSq = meToThem.SqrLength();
                bool bCloseToGoal = false;

                if (TargetNotFollowingPath)
                {
                    // the next path, which is built while the actor still walks on the present one
                    if ((spTargetNotFollowingPathRequest || spTargetNotFollowingPathNextPath)
                        && !ValidateTargetNotFollowingPathRequest(arContext, abRideHorse, pTargetMover, fRadiusMinSq))
                        ClearTargetNotFollowingPathData();

                    BSActorPathingMessage pathMessage;
                    while (spTargetNotFollowingPathBuildingQueue && spTargetNotFollowingPathBuildingQueue->TryPop(pathMessage))
                    {
                        if (pathMessage.spRequest.GetPtr() == spTargetNotFollowingPathRequest.GetPtr() && pathMessage.spSolution)
                        {
                            if (pathMessage.spSolution->IsValid())
                            {
                                spTargetNotFollowingPathNextPath = pathMessage.spSolution;
                                if (SpliceParameter != -FLT_MAX && spcurrentPath)
                                {
                                    spTargetNotFollowingPathNextPath->SpliceStart(SpliceParameter, spcurrentPath, true);
                                    spcurrentPath = spTargetNotFollowingPathNextPath;
                                    UseTargetNotFollowingPathRequest(*pActor);
                                    bNeedNewPath = false;
                                    if (pPathFollower)
                                    {
                                        pPathFollower->GetGoal(myGoal, fmyGoalRadius);
                                        if (!bPathingComplete)
                                        {
                                            pPathFollower->GetPathingSolution(spcurrentPath);
                                            pPathFollower->GetDistanceToGoal(distanceToGoal);
                                        }
                                        else
                                            pPathFollower = 0;
                                    }
                                }
                                if (spRequest)
                                    spRequest->SetMaintainSpeedAtGoal(true);
                                spTargetNotFollowingPathBuildingQueue.Reset();
                            }
                            else
                                ClearTargetNotFollowingPathData();
                        }
                    }

                    if (spRequest)
                    {
                        // close to the leader and ahead of it on its way
                        bAheadOfLeader = fMeToThemSq < fRadiusMinSq && meToThem.Dot(themToTarget) < 0.0f;
                        if (bPathingComplete)
                        {
                            if (spTargetNotFollowingPathNextPath)
                            {
                                UseTargetNotFollowingPathRequest(*pActor);
                                bNeedNewPath = false;
                            }
                            else
                                bNeedNewPath = !bWaitForPath;
                        }
                        else if (!spTargetNotFollowingPathRequest)
                        {
                            const float fCurrentSpeed = pMover->kState.GetCurrentSpeed();
                            float fPathSpeed = 0.0f;
                            if (spRequest->HasMovementParameters())
                                fPathSpeed = pMover->kState.DenormalizeSpeed(spRequest->GetMovementParameters()->GetNormalizedSpeed());
                            // near the end of the present path (measured by the way the actor needs to stop) the next path starts at its goal
                            float distanceToStop = distanceToGoal;
                            bool bAlmostThere = false;
                            const bool bAtPathSpeed = fabsf(fPathSpeed - fCurrentSpeed) < fMaxSpeedPercentageReachedToMakeNewPathS.uValue.f * fPathSpeed;
                            const float fDeceleration = pMover->kState.DenormalizeAcceleration(pMover->GetNormalizedAcceleration());   // the game takes the acceleration rate here
                            if (bAtPathSpeed)
                            {
                                float unusedTimeToDecelerate = 0.0f;
                                if (fDeceleration > 0.0f)
                                    MovementUtils::ComputeTimeAndDistanceToStop(fCurrentSpeed, fDeceleration, unusedTimeToDecelerate, distanceToStop);
                                const float fDistanceLeft = BSMax(distanceToGoal - fRadiusMin, 10.0f);
                                bAlmostThere = BSMax(distanceToStop, fPathDistanceOnNewPathToCheckSpeedS.uValue.f) * fDistanceToStopMultiplierToBuildNewPathS.uValue.f > fDistanceLeft;
                            }
                            else if (fDeceleration > 0.0f)
                            {
                                float unusedTimeToDecelerate = 0.0f;
                                MovementUtils::ComputeTimeAndDistanceToStop(fPathSpeed, fDeceleration, unusedTimeToDecelerate, distanceToStop);
                            }

                            // a leader who turned away from the end of the present path: the next path branches off the present one
                            bool bSpliceNextPath = false;
                            NiPoint3A anticipatedLocation(theirGoal);
                            if (!bAlmostThere && pPathFollower && spcurrentPath && !bAheadOfLeader)
                            {
                                bool bGoalMoved = (myGoal - sptarget->GetLocation()).SqrLength() > fRadiusMinSq;
                                if (bGoalMoved)
                                {
                                    const BSPathingNode* pLastNode = spcurrentPath->GetLastNode();
                                    if (pLastNode && pLastNode->HasTangent())
                                        bGoalMoved = BSNavmeshMath::SqrDistanceFromLine(sptarget->GetLocation(), myGoal, pLastNode->GetTangent()) > fRadiusMaxSq;
                                }
                                if (bGoalMoved)
                                {
                                    if (pTargetMover && bAtPathSpeed)
                                        CalculateAnticipatedTargetLocation(*pTargetMover, distanceToGoal / fCurrentSpeed, fRadiusMin, anticipatedLocation);
                                    float closestParameter = -1.0f;
                                    if ((myGoal - anticipatedLocation).SqrLength() > fRadiusMinSq)
                                    {
                                        NiPoint3A closestPointOnPath;
                                        NiPoint3A closestPointTangent;
                                        if (pPathFollower->GetClosestPointOnPath(anticipatedLocation, closestParameter, closestPointOnPath, closestPointTangent))
                                        {
                                            bSpliceNextPath = true;
                                            if (closestParameter < static_cast<float>(spcurrentPath->GetNodeCount() - 1))
                                            {
                                                NiPoint3A targetDirection_WS(NiPoint3::ZERO);
                                                if (pTargetMover)
                                                    pTargetMover->kState.GetDirectionAngles(targetDirection_WS, true);
                                                bSpliceNextPath = MovementUtils::ComputeAngleBetweenVectors(closestPointTangent, targetDirection_WS) > fMaxAngleToConsiderForwardC_BGSProcedureFollow;
                                            }
                                        }
                                    }
                                }
                            }

                            if (bAlmostThere || bSpliceNextPath)
                            {
                                if ((!bSpliceNextPath || !bAtPathSpeed) && pTargetMover && bAtPathSpeed)
                                    CalculateAnticipatedTargetLocation(*pTargetMover, distanceToGoal / fCurrentSpeed, fRadiusMin, anticipatedLocation);
                                BSPathingLocation targetPathingLoc(Pathing::QInstance()->MakePathingLocation(targetloc, pTargetCell, pTargetWorld));
                                BSPathingLocation anticipatedPathingLocation(anticipatedLocation, targetPathingLoc);
                                const bool bFaceGoal = bEndOfPathTracksTargetWhenTargetNotFollowingPathS.uValue.b || bTargetMoving;
                                BuildPathRequest(*pActor, pTargetMover, anticipatedPathingLocation.GetLocation(), meToTarget, pTargetCell, pTargetWorld,
                                    fMeToThemSq <= fRadiusMaxSq ? pActor->GetPathingRadius() : fRadiusMin, bFaceGoal, !bTargetMoving, false, spTargetNotFollowingPathRequest);
                                spTargetNotFollowingPathRequest->SetKeepStartHeading(true);
                                if (bTargetMoving)
                                    spTargetNotFollowingPathRequest->SetSpeedAtGoal(1.0f);
                                if (bAlmostThere)
                                {
                                    spTargetNotFollowingPathRequest->SetStart(spRequest->QGoalLocation());
                                    if (spRequest->HasFixedGoalAngle())
                                        spTargetNotFollowingPathRequest->SetStartHeading(spRequest->GetGoalAngle(FLT_MAX));
                                    else if (spRequest->HasGoalAngle())
                                    {
                                        const BSPathingNode* pLastNode = spcurrentPath->GetLastNode();
                                        if (pLastNode && pLastNode->HasTangent())
                                            spTargetNotFollowingPathRequest->SetStartHeading(pLastNode->GetTangent().GetZAngleFromVector());
                                    }
                                }
                                else if (bSpliceNextPath && pPathFollower)
                                {
                                    NiPoint3A pointOnPath(pActor->GetLocation());
                                    NiPoint3A tangentAtParameter(meToTarget);
                                    float unusedParameter = 0.0f;
                                    pPathFollower->PredictLocation(distanceToStop, pointOnPath, tangentAtParameter, unusedParameter);
                                    SpliceParameter = pPathFollower->GetPathParameter();
                                    // looked up but not used
                                    BSPathingLocation actorLoc(Pathing::QInstance()->MakePathingLocation(pMover));
                                    BSPathingLocation originLocation(Pathing::QInstance()->MakePathingLocation(pointOnPath, pMover->GetParentCell(), pMover->GetWorldSpace()));
                                    spTargetNotFollowingPathRequest->SetStart(originLocation);
                                    if (tangentAtParameter.x != 0.0f || tangentAtParameter.y != 0.0f)
                                        spTargetNotFollowingPathRequest->SetStartHeading(tangentAtParameter.GetZAngleFromVector());
                                }
                                spTargetNotFollowingPathBuildingQueue = new BSActorPathingMessageQueue;
                                BSPathManager::QInstance()->BuildPath(spTargetNotFollowingPathRequest, spTargetNotFollowingPathBuildingQueue, true);
                            }
                        }
                    }
                }

                if (spRequest && bNeedNewPath)
                {
                    BSPathingLocation targLoc(Pathing::QInstance()->MakePathingLocation(targetloc, sptarget));
                    bCloseToGoal = spRequest->QGoalLocation().IsCloseTo(targLoc, fRadiusMin);
                }

                const bool bKeepPath = fMeToThemSq <= fRadiusMaxSq
                    && (fMeToThemSq >= fRadiusMinSq || (TargetNotFollowingPath && bTargetMoving && !bPathingComplete && spRequest))
                    && bCloseToGoal;
                if (bKeepPath)
                {
                    // in range, and the goal of the present path is close enough
                }
                else if ((fMeToTargetSq >= fThemToTargetSq && fMeToThemSq >= fRadiusMinSq) || (TargetNotFollowingPath && bTargetMoving))
                {
                    if (bNeedNewPath && !BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse))
                    {
                        // a follower in range of a leader who starts to move waits a moment, unless the leader is about to walk into it
                        bool bBuildPath = BGSAIOperationsMeter::QInstance()->CheckAndLogPermissionForPathing();
                        if (bBuildPath && TargetNotFollowingPath && fMeToThemSq <= fRadiusMaxSq && !spRequest)
                        {
                            bBuildPath = false;
                            if (bTargetMoving)
                            {
                                if (fDelayUntilMove == FLT_MAX)
                                {
                                    if (pTargetMover && pTargetMover->kState.NormalizeSpeed(pTargetMover->kState.GetCurrentSpeed()) > 1.0f)
                                        fDelayUntilMove = fMinTimeToStartMovingS.uValue.f;
                                    else
                                    {
                                        const float fRandom = BSRandom::Float0To1();
                                        fDelayUntilMove = (fMaxTimeToStartMovingS.uValue.f - fMinTimeToStartMovingS.uValue.f) * fRandom + fMinTimeToStartMovingS.uValue.f;
                                    }
                                }
                                else
                                {
                                    fDelayUntilMove -= arContext.QSeconds();
                                    bBuildPath = fDelayUntilMove <= 0.0f;
                                }
                                float timeUntilImpact = 0.0f;
                                float timeUntilExitUnused = 0.0f;
                                if (BSNavmeshMath::RaySphereIntersection(sptarget->GetLocation(), themToTarget * fPercentageOfRadiusToStartPathingIntoRequestS.uValue.f, pActor->GetLocation(), pActor->GetPathingRadius(), timeUntilImpact, timeUntilExitUnused)
                                    && timeUntilImpact >= 0.0f)
                                {
                                    fDelayUntilMove = FLT_MAX;
                                    bBuildPath = true;
                                }
                            }
                            else
                                fDelayUntilMove = FLT_MAX;
                        }
                        if (!bBuildPath)
                            return;

                        bool bPathing;
                        {
                            AutoMemContext memContext(MC_PATHING);
                            ClearTargetNotFollowingPathData();
                            PathingRequestPtr sppathRequest;
                            BuildPathRequest(*pActor, pTargetMover, theirGoal, meToTarget, pTargetCell, pTargetWorld,
                                TargetNotFollowingPath ? pActor->GetPathingRadius() : fRadiusMin, true,
                                !TargetNotFollowingPath && (!bTargetMoving || fDistanceSq <= fRadiusMaxSq), pActor->kState.CurrentlyMoving(), sppathRequest);
                            sppathRequest->SetMaintainSpeedAtGoal(fRadiusMaxSq >= fMeToThemSq);
                            pActor->kState.SetMoveMode(static_cast<unsigned short>(pActor->ModifyMoveModeForFollow(*spTargetActor, pActor->kState.GetMoveMode(), fMoveRadius, fDistanceSq)));
                            bPathing = pActor->SetPathfindingGoal(sppathRequest);
                            spRequest = sppathRequest;
                            fDelayUntilMove = FLT_MAX;
                        }
                        if (!bPathing)
                            return;
                    }
                }
                else
                {
                    if (!(TargetNotFollowingPath && fMeToThemSq < fRadiusMinSq * fPrecentageMinRadiusToGetFollowersToS.uValue.f && meToTarget.Dot(meToThem) < 0.0f))
                    {
                        // near enough: stop, unless the actor stands close in front of a leader who comes this way
                        pActor->StopMoving(1.0f);
                        spRequest.Reset();
                    }
                    ClearTargetNotFollowingPathData();
                    fDelayUntilMove = FLT_MAX;
                }
            }
            else if (bMoveForLOS || bNeedNewPath)
            {
                // not beside a leader: a path to the target itself
                if (!BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse) && BGSAIOperationsMeter::QInstance()->CheckAndLogPermissionForPathing())
                {
                    AutoMemContext memContext(MC_PATHING);
                    PathingRequestPtr sprequest(new PathingRequest);
                    pActor->BuildRequest(sprequest, targetloc, sptarget->GetParentCell(), sptarget->GetWorldSpace(), fRadius, 0, false);
                    if (pTargetMover)
                    {
                        if (pTargetMover->GetMoving())
                        {
                            NiPoint3 rotAngles;
                            pTargetMover->kState.GetDirectionAngles(rotAngles, true);
                            sprequest->SetGoalAngleToFace(rotAngles.z, DEG_45_BGSProcedureFollow);
                        }
                        else
                            sprequest->kGoal.SetPointToFace(pTargetMover->GetLocation(), DEG_45_BGSProcedureFollow);
                        sprequest->SetActorAvoidanceParametersIgnoreOneActor(pTargetMover->GetFormID());
                    }
                    sprequest->SetGoalExact(pTargetMover && pTargetMover->GetMoving());
                    if (pActor->kState.CurrentlyMoving())
                        sprequest->SetStartHeading(pActor->GetHeading());
                    pActor->SetPathfindingGoal(sprequest);
                    spRequest = sprequest;
                }
                if (!spRequest)
                    return;
            }

            pProcess->SetLastSeenLocation(sptarget->GetLocation());
        }

        // the speed for the rest of the path: run, walk or sprint by the distance, never faster than the next path allows
        if (!bPathingComplete)
        {
            unsigned short usMoveMode = pMover->kState.GetMoveMode();
            if (pTargetMover)
            {
                usMoveMode = static_cast<unsigned short>(pMover->ModifyMoveModeForFollow(*pTargetMover, usMoveMode, fMoveRadius, fDistanceSq));
                pMover->kState.SetMoveMode(usMoveMode);
            }
            const bool bRun = (usMoveMode & ActorState::MOVE_MODE_RUN) != 0;
            const bool bWalk = !bRun;
            float fSpeed = 0.0f;
            if (bRun)
            {
                float frunSpeed = pMover->GetRunSpeed();
                if (pTargetMover)
                    pMover->AdjustSpeedForFollowing(*pTargetMover, frunSpeed, fRadiusMin, fRadiusMax, sqrtf(fDistanceSq));
                fSpeed = frunSpeed;
            }
            if (bWalk)
            {
                float fwalkSpeed = pMover->GetWalkSpeed();
                if (pTargetMover && !bAheadOfLeader)
                    pMover->AdjustSpeedForFollowing(*pTargetMover, fwalkSpeed, fRadiusMin, fRadiusMax, sqrtf(fDistanceSq));
                fSpeed = fwalkSpeed;
            }
            if (pTargetMover)
                pTargetMover->kState.GetMoveMode();   // the game asks for it here and does not use it
            bool bSprint = spTargetActor == TESObjectREFR::QPlayerRef() && bRun && (spTargetActor->kState.IsSprinting() || sqrtf(fDistanceSq) > fFollowStartSprintDistance.uValue.f);

            float fSpeedAtGoal = FLT_MAX;
            BSPathingRequestPtr spcurrentRequest;
            pMover->GetCurrentPathingRequest(spcurrentRequest);
            if (TargetNotFollowingPath && spTargetNotFollowingPathNextPath && spcurrentRequest)
            {
                if (spcurrentRequest->GetSpeedAtGoal() == 0.0f)
                {
                    Movement::MaxSpeeds maxSpeeds;
                    if (spTargetActor->kState.GetMaxSpeeds(maxSpeeds))
                    {
                        float forwardParameter = 0.0f;
                        const BSPathingNode* pLastNode = spcurrentPath ? spcurrentPath->GetLastNode() : 0;
                        NiPoint3A pointUnused;
                        if (spTargetNotFollowingPathNextPath->FindPointOnPath(0.0f, fPathDistanceOnNewPathToCheckSpeedS.uValue.f, true, forwardParameter, pointUnused, 1.0f) && pLastNode && pLastNode->HasTangent())
                        {
                            NiPoint3A currentRotationSpeed;
                            spTargetActor->kState.GetCurrentRotationSpeed(currentRotationSpeed);
                            const float fAngleAcceleration = spTargetActor->kState.DenormalizeAngleAcceleration(DefaultRotationSpeedMultS_BGSProcedureFollow.z);
                            const float fMaxSpeed = spTargetNotFollowingPathNextPath->FindMaximumSpeedAtParameter(pLastNode->GetTangent().GetZAngleFromVector(), forwardParameter, fPathDistanceOnNewPathToCheckSpeedS.uValue.f, currentRotationSpeed.z, fAngleAcceleration, maxSpeeds.Speeds[Movement::DIRECTION_YAW][Movement::SPEED_SPRINT]);
                            bSprint = bSprint && fMaxSpeed != FLT_MAX && fMaxSpeed > maxSpeeds.Speeds[Movement::DIRECTION_FORWARD][Movement::SPEED_SPRINT];
                            fSpeedAtGoal = bSprint ? 2.0f : pMover->kState.NormalizeSpeed(BSMin(fSpeed, fMaxSpeed));
                        }
                    }
                }
                else
                    bSprint = bSprint && spcurrentRequest->GetSpeedAtGoal() >= 2.0f;
            }

            float fNormalizedSpeed = pMover->kState.NormalizeSpeed(fSpeed);
            if (bSprint && fNormalizedSpeed < 2.0f)
                fNormalizedSpeed = 2.0f;
            if (spcurrentRequest)
            {
                BSTSmartPointer<IMovementParameters> spParameters(spcurrentRequest->GetMovementParameters());
                if (spParameters && spParameters->QClassType() == MovementParameters::GetClassType())
                    static_cast<MovementParameters*>(spParameters.GetPtr())->Set(fNormalizedSpeed, pMover->GetNormalizedAcceleration(), pMover->GetNormalizedDeceleration(), DefaultRotationSpeedMultS_BGSProcedureFollow, pMover->GetNormalizedAngleAcceleration());
                else
                    spcurrentRequest->SetMovementParameters(MovementParametersPtr(new MovementParameters(fNormalizedSpeed, pMover->GetNormalizedAcceleration(), pMover->GetNormalizedDeceleration(), DefaultRotationSpeedMultS_BGSProcedureFollow, pMover->GetNormalizedAngleAcceleration())));
                if (spcurrentRequest->IsGoalExact())
                {
                    if (!TargetNotFollowingPath || (spTargetNotFollowingPathNextPath && fSpeedAtGoal != FLT_MAX))
                    {
                        if (!TargetNotFollowingPath)
                            fSpeedAtGoal = fNormalizedSpeed;
                        spcurrentRequest->SetSpeedAtGoal(fSpeedAtGoal);
                        spcurrentRequest->SetMaintainSpeedAtGoal(spcurrentRequest->GetSpeedAtGoal() >= 0.0f);
                    }
                }
            }
            pMover->QMovementControllerNPC()->SetSprinting(bSprint);
        }

        // inside the smaller radius: stop
        if (!bMoveForLOS && !bWalkWithLeader && fDistanceSq < fRadius * fRadius && !pActor->IsPathingComplete() && pActor->GetMoving())
            pActor->StopMoving(1.0f);

        // tell the target to leave, in one update of five
        if (bWarnToLeave && pPlayer->QWarnToLeave() && spTargetActor && pActor->IsPathingComplete()
            && (spTargetActor != pPlayer || pActor->RequestLOS(pPlayer, DETECTION_PRIORITY_NORMAL)))
        {
            TESTopicInfo* pTopicInfo = BGSStoryTeller::QInstance()->GetRunningQuestTopicInfo(DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_TRESPASS, pActor, spTargetActor, 0, 0, 0);
            pActor->hGreetTarget = GetHandle(spTargetActor);
            if ((pTopicInfo || pProcess->GetGreetingFlag()) && !BSRandom::Int(0, 4))
            {
                pPlayer->ModWarnToLeave();
                pProcess->ProcessGreet(pActor, pTopicInfo ? pTopicInfo->pParentTopic : 0, pTopicInfo, false, false, true, false);
            }
        }
    }
}
