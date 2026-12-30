// Functions of bspathfinding/MovementAgentActorAvoider in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"
#include "Setting.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/IMovementQueryActorAvoidance.h"
#include "shared/BSPathingRequest.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "BSTArray_inst.h"
#include "types/AvoidActorInfo.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/MovementAvoidancePriority.h"

// @f4 0x142543b70  bspathfinding/MovementAgentActorAvoider.cpp:169
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementAgentActorAvoider_ctor {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142543b70 (function name)
// src: PDB 1.10.155 (class, base, member and enumerator names, the members' constructors, layouts)

struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member, the default constructor)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};



// src: PDB 1.10.155 (members, the default constructor as the game's own copy 0x140f266a0 does it)
class MovementAvoidancePriority
{
public:
    MovementAvoidancePriority() : iPriority(0xFFFFFFFF), iTieBreaker(0) {}

    unsigned int iPriority;
    unsigned int iTieBreaker;
};

// src: PDB 1.10.155 (the default constructor, the virtual destructor; the size, 0x18); a private stand-in until
// include/ has it
class MovementAgent
{
public:
    MovementAgent();
    virtual ~MovementAgent();

private:
    uint8_t unknown008[0x10];
};



// src: PDB 1.10.155 (bases, members, states, the default constructor and the virtual destructor); a private stand-in
// until include/ has it
class MovementAgentActorAvoider : public MovementAgent,
                                  public IMovementPlannerAgent,
                                  public IMovementPathManagerAgent,
                                  public IMovementQueryActorAvoidance
{
public:
    enum STATE
    {
        FULL_AVOIDANCE = 0,
        ADD_AVOID_NODES_ONLY = 1
    };

    MovementAgentActorAvoider();
    virtual ~MovementAgentActorAvoider();

private:
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> AvoidActorsA;
    MovementAvoidancePriority Priority;
    STATE eState;
};

// An avoider with no id, no controller to register with, no request, no actors to avoid, the lowest priority and full
// avoidance.
MovementAgentActorAvoider::MovementAgentActorAvoider()
    : MyID(0), pRegisterInterface(0), eState(FULL_AVOIDANCE)
{
}
}   // namespace ns_MovementAgentActorAvoider_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142544200  bspathfinding/MovementAgentActorAvoider.cpp:413
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MovementAgentActorAvoider_AddRestrictionsForRepath {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, member and method names, layouts)

struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (the member at offset 0 and its intrusive copy, assignment and release forms)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRefCount();
    }
    BSTSmartPointer(const BSTSmartPointer& arPtr)
    {
        T* pObject = arPtr.pPtr;
        pPtr = pObject;
        if (arPtr.pPtr)
            pObject->IncRefCount();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRefCount();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
    {
        T* pOld = pPtr;
        if (pOld != arPtr.pPtr)
        {
            if (arPtr.pPtr)
                arPtr.pPtr->IncRefCount();
            pPtr = arPtr.pPtr;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the element, its constructor form and member layout)
class BSPathingAvoidNode
{
public:
    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost, int aeType)
    {
        Point1 = arPoint;
        fRadius = afRadius;
        fCost = afCost;
        eType = aeType;
    }

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    int eType;
};

// src: PDB 1.10.155 (members and the default constructor's values)
class MovementAvoidancePriority
{
public:
    MovementAvoidancePriority() : iPriority(0xFFFFFFFF), iTieBreaker(0) {}

    unsigned int iPriority;
    unsigned int iTieBreaker;
};

// src: PDB 1.10.155 (member layout)
struct AvoidActorInfo
{
    NiPoint3 CurrentLocation;
    NiPoint3 AvoidNodeLocation;
    NiPoint3 MovementDirection;
    MovementAvoidancePriority Priority;
    unsigned int iActorID;
    float fActorRadius;
    float fTimeSinceLastCheck;
    float fMovementSpeed;
    bool bTriggerRepath;
};

// src: PDB 1.10.155 (the shared array base types and its accessors and Add form)
template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aItem)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        T* pSlot = &static_cast<T*>(this->QBuffer())[index];
        if (pSlot)
            new (pSlot) T(aItem);
        return index;
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (the refcounted array form; its layout is unproven here)
template <class T, class Allocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator>
{
public:
    BSTArrayRefCounted() : uiRefCount(0) {}
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount();

    long uiRefCount;
};

class IMovementParameters
{
public:
    virtual ~IMovementParameters();
    virtual float GetMaxSpeed() const;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

private:
    long uiRefCount;
};

class MovementActorAvoidanceParameters
{
public:
    bool ShouldAvoidActor(unsigned int auiMyID, const MovementAvoidancePriority& arMyPriority, unsigned int auiActorID,
                          const MovementAvoidancePriority& arActorPriority) const;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    MovementActorAvoidanceParameters& QActorAvoidanceParameters();

private:
    uint8_t unknown008[0x90];
public:
    BSTSmartPointer<BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>, BSTSmartPointerIntrusiveRefCount> spAvoidNodeArray;
private:
    uint8_t unknown0A0[0x60];
public:
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
};

class IMovementAvoidanceManager
{
public:
    virtual ~IMovementAvoidanceManager();
    virtual unsigned int GetNClosestActorsWithinRangeOfPoint(const NiPoint3& arPoint, float afRange, void* apData, unsigned int auiCount) const;
    virtual void GetAvoidancePriority(unsigned int auiID, float afHeight, float afSpeed, MovementAvoidancePriority& arPriority) const;
};

// src: PDB 1.10.155 (the virtual order; the movement-height and velocity-obstacle slots used here, and the speed conversion)
class IMovementState
{
public:
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(void* apLocation) const;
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
    virtual float DoGetMovementPitch() const;
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual bool DoMakeDefaultMovementParameters(void* apParameters) const;
    virtual const void* DoGetDefaultMovementParameters() const;
    virtual float DoGetFlightAngleGain() const;
    virtual unsigned int DoGetCharacterState() const;
    virtual bool DoGetUseVelocityObstacles() const;

    float GetMovementHeight() const { return DoGetMovementHeight(); }
    bool GetUseVelocityObstacles() const { return DoGetUseVelocityObstacles(); }
    float DenormalizeSpeed(float afSpeed) const;
};

class IMovementQueryPathingState
{
public:
    virtual ~IMovementQueryPathingState();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void DidRequestComplete();
    virtual void DidRequestFail();
    virtual void IsRequestProcessing();
    virtual void IsRequestBuilding();
    virtual unsigned int GetCurrentPathingState() const;
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void unknown010();
    virtual IMovementQueryPathingState* unknown018(const void* apID);
};

extern const unsigned char IMovementQueryPathingState_TypeString[];
extern IMovementAvoidanceManager* BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS;
extern const float real_3f800000;
extern const float real_40a00000;
extern const float fAvoidNodeRadiusAddSC_uValue_str;
extern const float fAvoidNodeCostSC_uValue_str;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

// src: PDB 1.10.155 (the movement-state member at offset 0x10; the rest is not used here)
class MovementAgent
{
public:
    virtual ~MovementAgent();

private:
    uint8_t unknown008[0x8];
public:
    const IMovementState* pMovementState;
};

class IMovementPathManagerAgent
{
public:
    virtual ~IMovementPathManagerAgent();
    virtual void GetPathManagerAgentType();
    virtual void SetNewPath();
    virtual void PathManagerUpdate();
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) = 0;
};

// src: PDB 1.10.155 (bases and members)
class MovementAgentActorAvoider : public MovementAgent,
                                  public IMovementPlannerAgent,
                                  public IMovementPathManagerAgent,
                                  public IMovementQueryActorAvoidance
{
public:
    enum STATE
    {
        FULL_AVOIDANCE = 0,
        ADD_AVOID_NODES_ONLY = 1
    };

    virtual ~MovementAgentActorAvoider();
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest);

private:
    void UpdateAvoidActors(float afDelta);

    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> AvoidActorsA;
    MovementAvoidancePriority Priority;
    STATE eState;
};

// src: PC_PDB_2019 0x142544200
void MovementAgentActorAvoider::AddRestrictionsForRepath(
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest)
{
    IMovementQueryPathingState* pPathingState = pRegisterInterface ? pRegisterInterface->unknown018(IMovementQueryPathingState_TypeString) : 0;
    if (!pPathingState || pPathingState->GetCurrentPathingState() != 2)
        UpdateAvoidActors(0.0f);

    if (AvoidActorsA.size == 0)
        return;

    BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>* pAvoidNodes = aspRequest->spAvoidNodeArray;
    if (!pAvoidNodes)
    {
        pAvoidNodes = new BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>;
        aspRequest->spAvoidNodeArray = pAvoidNodes;
    }

    // Keep the default movement parameters alive while the request is updated.
    MovementAvoidancePriority pathPriority;
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spParameters(aspRequest->spDefaultParameters);
    float fSpeed = spParameters ? spParameters->GetMaxSpeed() : real_3f800000;
    const IMovementState* pState = pMovementState;
    IMovementAvoidanceManager* pManager = BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS;
    float fHeight = pState->GetMovementHeight();
    pManager->GetAvoidancePriority(MyID, fHeight, pState->DenormalizeSpeed(fSpeed), pathPriority);

    for (unsigned int i = 0; i < AvoidActorsA.size; ++i)
    {
        AvoidActorInfo& rInfo = AvoidActorsA[i];
        bool bAvoid = aspRequest->QActorAvoidanceParameters().ShouldAvoidActor(MyID, pathPriority, rInfo.iActorID, rInfo.Priority);
        // Moving actors can be handled by velocity obstacles instead of fixed nodes.
        bool bMoving = pMovementState->GetUseVelocityObstacles() && !(rInfo.fMovementSpeed < real_40a00000);
        if (bAvoid && !bMoving)
        {
            pAvoidNodes->Add(BSPathingAvoidNode(rInfo.CurrentLocation, fAvoidNodeRadiusAddSC_uValue_str + rInfo.fActorRadius, fAvoidNodeCostSC_uValue_str, 2));
            rInfo.AvoidNodeLocation = rInfo.CurrentLocation;
        }
        else
        {
            rInfo.AvoidNodeLocation = NiPoint3_INFINITY_POINT3;
        }
        rInfo.bTriggerRepath = false;
    }
}
}   // namespace ns_MovementAgentActorAvoider_AddRestrictionsForRepath
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x142544920  bspathfinding/MovementAgentActorAvoider.cpp:725
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementAgentActorAvoider_GetSphereObstacles {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return (this->QBuffer())[i]; }
    const T& operator[](uint32_t i) const { return ((const T*)this->QBuffer())[i]; }
    uint32_t GetSize() const { return this->size; }
};


template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T aObjects[N];
        Page* pNext;
    };

    // src: reasoned (the game's Add(const T&) returns an index; its body is inlined here)
    unsigned int Add(const T& rObject)
    {
        void* pMem = Reserve();
        if (pMem)
            new (pMem) T(rObject);
        return Size - 1;
    }

    void RemoveHeadPage(bool bFree)
    {
        Page* pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNext;
        }
        if (!bFree) {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = pNext;
    }

    void ClearFront(bool bFree)
    {
        ((T*)pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= (char*)&pHead->pNext)
            RemoveHeadPage(bFree);
        --Size;
    }

    void Clear(bool bFree)
    {
        while (Size)
            ClearFront(bFree);
        while (pHead)
            RemoveHeadPage(bFree);
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

private:
    void* Reserve();
};

namespace VelocityObstacle {
class ObstacleMovingSphere {
public:
    ObstacleMovingSphere();
    ~ObstacleMovingSphere();
    // src: reasoned (seven floats, copied member-wise; field names guessed)
    NiPoint3 kApex;
    NiPoint3 kAxis;
    float fHalfAngle;
};
namespace Utilities {
bool BuildVOForMovingSphere(float fRadius, const NiPoint3& rkPosition, float fOtherRadius, const NiPoint3& rkVelocity, ObstacleMovingSphere& rObstacle);
}
}


class MovementActorAvoidanceParameters {
public:
    bool ShouldAvoidActor(unsigned int uiID, const MovementAvoidancePriority& rPriority, unsigned int uiOtherID, const MovementAvoidancePriority& rOtherPriority) const;
};

class BSPathingRequest {
public:
    MovementActorAvoidanceParameters& QActorAvoidanceParameters();
};

template <class T>
class BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

struct AvoidActorInfo {
    NiPoint3 kPosition;
    uint32_t unk0c[3];
    NiPoint3 kDirection;
    MovementAvoidancePriority Priority;
    unsigned int uiID;
    float fRadius;
    uint32_t fTimeSinceLastCheck;
    float fSpeed;
    uint32_t unk3c;
};

class IMovementState {
public:
    virtual void v00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual float GetRadius() const;
};


class MovementAgent {
public:
    virtual ~MovementAgent();
    uint32_t uiRefCount;
    IMovementState* pMovementController;
};

class IMovementQueryActorAvoidance {
public:
    virtual ~IMovementQueryActorAvoidance();
    virtual bool AreActorsToAvoidCloseBy() const;
    virtual bool GetSphereObstacles(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>& arMovingSphereObstacles) const = 0;
};

class MovementAgentActorAvoider : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryActorAvoidance {
public:
    virtual bool GetSphereObstacles(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>& arMovingSphereObstacles) const;

    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> AvoidActorsA;
    MovementAvoidancePriority Priority;
    uint32_t eState;
};

// src: PC_PDB_2019 0x142544920
bool MovementAgentActorAvoider::GetSphereObstacles(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>& arMovingSphereObstacles) const
{
    arMovingSphereObstacles.Clear(false);
    if (spRequest) {
        float fRadius = pMovementController->GetRadius();
        for (uint32_t i = 0; i < AvoidActorsA.GetSize(); ++i) {
            if (spRequest->QActorAvoidanceParameters().ShouldAvoidActor(MyID, Priority, AvoidActorsA[i].uiID, AvoidActorsA[i].Priority)) {
                VelocityObstacle::ObstacleMovingSphere robstacle;
                if (VelocityObstacle::Utilities::BuildVOForMovingSphere(fRadius, AvoidActorsA[i].kPosition, AvoidActorsA[i].fRadius, AvoidActorsA[i].kDirection * AvoidActorsA[i].fSpeed, robstacle))
                    arMovingSphereObstacles.Add(robstacle);
            }
        }
    }
    return arMovingSphereObstacles.Size != 0;
}
}   // namespace ns_MovementAgentActorAvoider_GetSphereObstacles
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1425459a0  bscore/BSTArray.inl:166
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_AvoidActorInfo {
#define BSTARRAY_SPECIAL_MEMBERS

struct AvoidActorData
{
    AvoidActorData& operator=(const AvoidActorData& arRHS)
    {
        fValue0 = arRHS.fValue0;
        fValue1 = arRHS.fValue1;
        fValue2 = arRHS.fValue2;
        fValue3 = arRHS.fValue3;
        fValue4 = arRHS.fValue4;
        fValue5 = arRHS.fValue5;
        fValue6 = arRHS.fValue6;
        fValue7 = arRHS.fValue7;
        fValue8 = arRHS.fValue8;
        fValue9 = arRHS.fValue9;
        fValue10 = arRHS.fValue10;
        fValue11 = arRHS.fValue11;
        return *this;
    }

    float fValue0;
    float fValue1;
    float fValue2;
    float fValue3;
    float fValue4;
    float fValue5;
    float fValue6;
    float fValue7;
    float fValue8;
    float fValue9;
    float fValue10;
    float fValue11;
};

// One actor that a mover is steering around.
struct AvoidActorInfo
{
    uint32_t uiActorHandle;
    float fRadius;
    float fHeight;
    AvoidActorData kData;
    bool bValid;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiCapacity = Allocator::capacity;
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItems<const T&>(uiIndex, 1, arItem);
        return uiIndex;
    }

    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;

private:
    template <class Arg>
    void ConstructItems(uint32_t auiIndex, uint32_t auiCount, Arg aArg);
};

// src: PC_PDB_2019 0x1425459a0
template <>
template <>
bool BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::CopyTo<AvoidActorInfo, BSScrapArrayAllocator>(BSTArray<AvoidActorInfo, BSScrapArrayAllocator>& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        return true;
    }

    const uint32_t uiCapacity = arDestArray.capacity;
    if (uiCapacity < size) {
        if (!arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(AvoidActorInfo)))
            return false;
    }

    uint32_t uiIndex = 0;
    const uint32_t uiDestSize = arDestArray.size;
    for (auto& rItem : *this) {
        if (uiIndex < uiDestSize)
            arDestArray[uiIndex++] = rItem;
        else
            arDestArray.Add(rItem);
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_AvoidActorInfo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142c036c0
// src: PC_PDB_2019 0x142b3da10: fAvoidNodeCostSC. One definition, two functions: its dynamic initializer 0x142b3da10 and its atexit
// destructor 0x142c036c0.
SettingT<INISettingCollection> fAvoidNodeCostSC("fAvoidNodeCost:Pathfinding", 24.0f);
