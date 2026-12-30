// Functions of bspathfinding/MovementAgentPathFollowerStandard in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "NiPoint3A.h"
#include <intrin.h>
#include <math.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "IMovementState.h"
#include <float.h>
#include "shared/IMovementHandlerAgent.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/IMovementPlayIdleResult.h"
#include "shared/IMovementQueryPathFollowing.h"
#include "shared/IMovementSetPathFollowing.h"
#include "shared/IMovementTweenerAgent.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "IMovementInterface.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSPathingSolution.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/MovementMessage.h"
#include "types/BSVirtualPathingNode.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingRestrictions.h"
#include "shared/BSPathingSearchParameters.h"
#include "types/CheckParameterReachedFunctor.h"
#include "types/CheckGoalReachedFunctor.h"
#include "types/CheckStoppedMovingFunctor.h"
#include "shared/IPathFollowerState.h"
#include "types/NiNode.h"
#include "types/BSPathingNode.h"
#include "types/IMovementSelectIdle.h"
#include "types/MovementCorrection.h"
#include "types/PathFollowerStatePlayIdle.h"
#include "types/PathFollowerStateTurnToAngle.h"
#include "types/PathFollowerStateShortcut.h"
#include "types/BSPathingFaceTarget.h"

// @f4 0x1425051d0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1146
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_MovementAgentPathFollowerStandard_SetNewPath {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class PathIdleData;

// src: PC_PDB_2019 BSIntrusiveRefCounted
struct BSIntrusiveRefCounted
{
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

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
    static void Release(T* apObject);
};

template <class T> void BSTSmartPointerIntrusiveRefCount<T>::Release(T* apObject)
{
    if (apObject->DecRef() == 0)
        delete apObject;
}

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
  public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr) { RefManager<T>::Acquire(arRhs.pPtr); }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arRhs);

    void reset()
    {
        if (pPtr)
        {
            T* pOld = pPtr;
            pPtr = 0;
            RefManager<T>::Release(pOld);
        }
    }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator!=(const BSTSmartPointer& arRhs) const { return pPtr != arRhs.pPtr; }

    T* pPtr;
};

template <class T, template <class> class RefManager>
const BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arRhs)
{
    // Q14: the new pointer is read first, as in the game's out-of-line copy of this assignment
    T* pNew = arRhs.pPtr;
    if (pNew != pPtr)
    {
        T* pOld = pPtr;
        pPtr = RefManager<T>::Acquire(pNew);
        if (pOld)
            RefManager<T>::Release(pOld);
    }
    return *this;
}

// src: PC_PDB_2019 BSTArray (only the members used here)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocatorCore
class BSTSmallArrayHeapAllocatorCore
{
  public:
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const
    {
        return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocator
template <unsigned int N> class BSTSmallArrayHeapAllocator
{
  public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[N + 8];
    } ExtendedBuffer;
};


// One node of a built path: where it is and the navmesh triangle it lies on.
class BSPathingNode
{
  public:
    BSPathingLocation Location;
    const MovementMessage* pTriangle;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
};


// src: PC_PDB_2019 BSPathingSolution
class BSPathingSolution : public BSIntrusiveRefCounted
{
  public:
    // FindClosestPointOnPathXY: the nearest point of the path to a location, seen from above
    bool FindClosestPointOnPath(const NiPoint3& arLocation, float afStartParameter, float& arfParameter, NiPoint3A& arPoint) const;

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// The movement parameters a pathing request carries.
class MovementParameters : public BSIntrusiveRefCounted
{
  public:
    virtual ~MovementParameters();
    virtual float GetNormalizedSpeed() const;
};







// src: PC_PDB_2019 BSPathingRequest
class BSPathingRequest : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount> spMovementParameters;
};

class PathIdleData : public BSIntrusiveRefCounted
{
};

// Q14: these two are out of line in the game (calls in the bytes), so they are declared here without a body
template <> void BSTSmartPointerIntrusiveRefCount<PathIdleData>::Release(PathIdleData* apObject);
template <>
const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&
BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>::operator=(const BSTSmartPointer& arRhs);

// The write lock held for a scope.
class BSAutoWriteLock
{
  public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

class IMovementState
{
  public:
    virtual void unk00();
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
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void GetMovementParameters(BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount>& arspParameters) const;
};

class IMovementFormIDObject
{
  public:
    virtual ~IMovementFormIDObject();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void GetLocation(NiPoint3& arLocation) const;
};

class IMovementFormIDManager
{
  public:
    virtual ~IMovementFormIDManager();
    virtual IMovementFormIDObject* GetObjectFromFormID(unsigned int auiFormID);
};
extern IMovementFormIDManager* BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS;

class IMovementSelectIdle
{
  public:
    virtual ~IMovementSelectIdle();
    virtual void SelectIdle();
    virtual void RetrieveIdleData();
    virtual void PlayIdle();
    virtual void unk20();
    virtual void StopIdle();
};

extern const BSFixedString IMovementSelectIdle_TypeString;

class IMovementControllerRegisterInterface
{
  public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void unk10();
    virtual IMovementSelectIdle* QueryInterface(const BSFixedString& arName);
};

class MovementAgent
{
  public:
    virtual ~MovementAgent();
    unsigned __int64 unk08;
    IMovementState* pMovementController;
};

class IMovementPathManagerAgent
{
  public:
    virtual ~IMovementPathManagerAgent();
    virtual void GetPathManagerAgentType();
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                            const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution) = 0;
};



struct PathFollowerStateFollowPathToParameter
{
    void* vtable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 pEndReachedFunctor;
    unsigned __int64 spAnimationAtEndParameter_pPtr;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
};

struct PathFollowerStateKeepLastDirection
{
    void* vtable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 pCheckEndReachedFunctor;
};





struct MovementTweenerAgentOutputData
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
};


class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent
{
  public:
    enum PATH_FOLLOWER_STATE
    {
        PFS_FOLLOW_PATH = 1,
        PFS_PLAY_IDLE = 2,
        PFS_PLAY_IDLE_TURN = 6,
        PFS_NO_PATH = 11,
        PFS_PLAY_IDLE_START = 13,
        PFS_PLAY_IDLE_END = 14
    };
    enum CANNED_TURN_STATE
    {
        CTS_NONE = 0
    };

    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                            const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);

  private:
    void ResetLastMovementEuler();
    float ComputePointOnGoalRadiusParameter() const;
    void SetNextActionParameter();
    float GetCurrentNormalizedSpeedAtGoal() const;
    // Q14: an inline helper with its own this; its read of spPath is not merged with the earlier ones
    void SetNextActionSpeed()
    {
        if (spPath && uiNextNodeWithAction < spPath->CurrentPathingNodes.QSize() - 1)
        {
            fNextActionSpeed = spRequest->spMovementParameters->GetNormalizedSpeed();
            bNextActionNormalized = true;
        }
        else
        {
            fNextActionSpeed = GetCurrentNormalizedSpeedAtGoal();
            bNextActionNormalized = true;
        }
    }

  public:
    PathFollowerStatePlayIdle PlayIdleState;
    PathFollowerStateTurnToAngle TurnToAngleState;
    PathFollowerStateFollowPathToParameter FollowPathToParameterState;
    PathFollowerStateKeepLastDirection KeepLastDirectionState;
    PathFollowerStateShortcut ShortcutState;
    CheckParameterReachedFunctor ParameterReachedFunctor;
    CheckGoalReachedFunctor GoalReachedFunctor;
    CheckStoppedMovingFunctor StoppedMovingFunctor;
    MovementTweenerAgentOutputData TweenerOutput;
    NiPoint3A LastMovementEuler;
    NiPoint3A LastPointOnPath;
    float fLastParameter;
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    BSTSmartPointer<PathIdleData, BSTSmartPointerIntrusiveRefCount> spStoredIdle;
    NiNode* spPathDebugGeometry;
    NiNode* spCurrentStateDebugGeometry;
    IPathFollowerState* pCurrentState;
    float fPointOnRadiusParameter;
    float fNextActionParameter;
    float fNextActionSpeed;
    unsigned int uiNextNodeWithAction;
    unsigned int uiPathWaitForUpdateFrameCount;
    CANNED_TURN_STATE eCannedTurnState;
    bool bNextActionNormalized;
};

// src: PC_PDB_2019 0x1425051d0
void MovementAgentPathFollowerStandard::SetNewPath(
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution)
{
    BSAutoWriteLock locker(&Lock);
    if (aspSolution != spPath)
    {
        spRequest = aspRequest;
        spPath = aspSolution;

        if (!spRequest->spMovementParameters)
        {
            BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount> spmovementParameters;
            pMovementController->GetMovementParameters(spmovementParameters);
            spRequest->spMovementParameters = spmovementParameters;
        }

        IMovementFormIDObject* pObject = BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS->GetObjectFromFormID(MyID);
        NiPoint3 location;
        if (pObject)
        {
            pObject->GetLocation(location);
            spPath->FindClosestPointOnPath(location, 0.0f, fLastParameter, LastPointOnPath);
        }
        else
        {
            fLastParameter = 0.0f;
            LastPointOnPath = spPath->VirtualPathingNodes[0].Location.Location;
        }

        if (eState == PFS_PLAY_IDLE || eState == PFS_PLAY_IDLE_TURN || eState == PFS_PLAY_IDLE_START ||
            eState == PFS_PLAY_IDLE_END)
        {
            if (pRegisterInterface)
            {
                IMovementSelectIdle* pControl = pRegisterInterface->QueryInterface(IMovementSelectIdle_TypeString);
                if (pControl)
                    pControl->StopIdle();
            }
        }

        spStoredIdle.reset();

        if (spPath->CurrentPathingNodes.QSize())
        {
            eState = PFS_FOLLOW_PATH;
            pCurrentState = 0;
            ResetLastMovementEuler();
            fPointOnRadiusParameter = ComputePointOnGoalRadiusParameter();
            uiNextNodeWithAction = (unsigned int)fLastParameter;
            if (pObject && uiNextNodeWithAction < spPath->CurrentPathingNodes.QSize())
            {
                for (int i = uiNextNodeWithAction; i >= 0; --i)
                {
                    const BSPathingNode* pNode = &spPath->CurrentPathingNodes[i];
                    if (pNode && pNode->pTriangle &&
                        fabsf(pNode->Location.Location.x - location.x) < spRequest->ActorAttributes.fRadius &&
                        fabsf(pNode->Location.Location.y - location.y) < spRequest->ActorAttributes.fRadius)
                    {
                        uiNextNodeWithAction = i - 1;
                    }
                }
            }
            SetNextActionParameter();
            SetNextActionSpeed();
        }
        else
        {
            eState = PFS_NO_PATH;
        }
    }
}
}   // namespace ns_MovementAgentPathFollowerStandard_SetNewPath
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x142508470  bspathfinding/MovementAgentPathFollowerStandard.cpp:917
namespace ns_MovementAgentPathFollowerStandard_StartPlayEndIdleState {
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
};

class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w;
};

extern const __m128 NiTransform_IDENTITY; // identity row 0
extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x; // identity row 1
extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x; // identity row 2

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];

    NiMatrix3()
    {
        _mm_store_ps(&m_pEntry[0].x, NiTransform_IDENTITY);
        _mm_store_ps(&m_pEntry[1].x, NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x);
        _mm_store_ps(&m_pEntry[2].x, NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x);
    }
};

extern const __m128 NiTransform_IDENTITY_m_Translate_x; // identity row 3

class NiTransform
{
public:
    NiMatrix3 m_Rotate;    // 0x00
    NiPoint3 m_Translate;  // 0x30
    float m_fScale;        // 0x3c

    NiTransform() : m_fScale(1.0f)
    {
        _mm_store_ps(&m_Translate.x, NiTransform_IDENTITY_m_Translate_x);
    }

    // SIMD row form (the kept copy 0x14000a540 is scalar and does not give these bytes)
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        __m128 point = _mm_load_ps(&pt.x);
        __m128 translate = _mm_load_ps(&m_Translate.x);
        __m128 result = _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(point, point, _MM_SHUFFLE(1, 1, 1, 1)), _mm_load_ps(&m_Rotate.m_pEntry[1].x)),
                       _mm_mul_ps(_mm_shuffle_ps(point, point, _MM_SHUFFLE(0, 0, 0, 0)), _mm_load_ps(&m_Rotate.m_pEntry[0].x))),
            _mm_mul_ps(_mm_shuffle_ps(point, point, _MM_SHUFFLE(2, 2, 2, 2)), _mm_load_ps(&m_Rotate.m_pEntry[2].x)));
        result = _mm_add_ps(_mm_mul_ps(result, _mm_shuffle_ps(translate, translate, _MM_SHUFFLE(3, 3, 3, 3))), translate);
        NiPoint3A out;
        _mm_store_ps(&out.x, result);
        return out;
    }
};


struct IMovementState : IMovementInterface
{
    virtual void UnknownVirtual08() const = 0;
    virtual void UnknownVirtual10() const = 0;
    virtual void DoGetLocation(NiPoint3& arRetLocation) const = 0;
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const = 0;
    void GetTransform(NiTransform& arTransform) const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class IMovementPlayIdleResult
{
public:
    virtual ~IMovementPlayIdleResult();
    virtual void UnknownVirtual08();
    virtual void IncRef() const;
    virtual unsigned int DecRef() const;
};

class BSPathingRequest
{
public:
    unsigned char ucUnknown00[0x83];
    unsigned char ucFlags83; // 0x83
};

class BSPathingSolution
{
public:
    unsigned char ucUnknown00[0xa0];
    unsigned int uiNodeCount; // 0xa0
    bool FindTangentOnPath(float afParameter, NiPoint3& arTangent) const;
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const;
};

struct IdleResultMovementData
{
    NiPoint3A Location; // 0x00
    NiPoint3A Rotation; // 0x10
};

class MovementCorrection
{
public:
    unsigned char ucUnknown00[0x9c];
    void SetupCorrectionFixedDelta(const IdleResultMovementData& arIdleData, const NiPoint3& arDeltaLocation, const NiPoint3& arDeltaAngle);
};

class PathIdleData
{
public:
    unsigned int uiRefCount;                   // 0x000
    MovementCorrection Correction;             // 0x004
    IdleResultMovementData IdleData;           // 0x0a0
    unsigned char ucUnknownC0[0x50];
    NiPoint3A AltLocation;                     // 0x110
    unsigned char ucUnknown120[0x44];
    bool bUseAltLocation;                      // 0x164
    unsigned char ucUnknown165[0x1b];
    float fEndAngle;                           // 0x180
    bool bFaceGoalTarget;                      // 0x184
    bool bUseEndAngle;                         // 0x185
};

struct BSPathingFaceTarget
{
    unsigned int eType;          // 0x00
    NiPoint3 Point;              // 0x04
    float fAngleToleranceCCW;    // 0x10
    float fAngleToleranceCW;     // 0x14
    float fUnknown18;            // 0x18
    bool HasFaceTarget() const;
    void ComputeTargetAngle(const NiPoint3A& arLocation, const NiPoint3A& arEuler, const NiPoint3A& arGoalLocation,
                            const NiPoint3A& arGoalEuler, NiPoint3& arTargetAngle, bool abUseTolerance) const;
};

extern const float NiPoint3_INFINITY_POINT3;
extern const float NiPoint3_INFINITY_POINT3_y;
extern const float NiPoint3_INFINITY_POINT3_z;

namespace MovementUtils
{
    void WrapEulerAngleVector(NiPoint3A& arAngles);
}

float NiPoint3_GetZAngleFromVector(const NiPoint3& arPoint); // NiPoint3::GetZAngleFromVector

struct PathFollowerStateUpdateData;

class PathFollowerStatePlayIdle
{
public:
    void* pVtable; // 0x00
    unsigned char ucUnknown08[0x10];
    void Init(const PathFollowerStateUpdateData& arUpdateData, const BSTSmartPointer<PathIdleData>& aspIdleData,
              const BSTSmartPointer<IMovementPlayIdleResult>& aspPlayIdleResult);
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    void* pUnknown08;                // 0x08
    IMovementState* pMovementState;  // 0x10
};

class MovementAgentPathFollowerStandard : public MovementAgent,
    public IMovementPlannerAgent,
    public IMovementPathManagerAgent,
    public IMovementQueryPathFollowing,
    public IMovementSetPathFollowing,
    public IMovementPlayIdleResult,
    public IMovementHandlerAgent,
    public IMovementTweenerAgent
{
public:
    PathFollowerStatePlayIdle PlayIdleState;                // 0x50
    unsigned char ucUnknown68[0x1a8 - 0x68];
    int eState;                                             // 0x1a8
    BSTSmartPointer<BSPathingRequest> spRequest;            // 0x1b0
    BSTSmartPointer<BSPathingSolution> spPath;              // 0x1b8
    BSTSmartPointer<PathIdleData> spStoredIdle;             // 0x1c0
    NiNode* spPathDebugGeometry;                              // 0x1c8
    NiNode* spCurrentStateDebugGeometry;                      // 0x1d0
    PathFollowerStatePlayIdle* pCurrentState;               // 0x1d8
    float fPointOnRadiusParameter;                          // 0x1e0
    float fNextActionParameter;                             // 0x1e4
    float fNextActionSpeed;                                 // 0x1e8
    unsigned int uiNextNodeWithAction;                      // 0x1ec

    bool GetCurrentGoalFaceTarget(BSPathingFaceTarget& arFaceTarget) const;
    void StartPlayEndIdleState(const PathFollowerStateUpdateData& arUpdateData);
};

// src: PC_PDB_2019 0x142508470
void MovementAgentPathFollowerStandard::StartPlayEndIdleState(const PathFollowerStateUpdateData& arUpdateData)
{
    BSTSmartPointer<IMovementPlayIdleResult> spthisAsPlayIdleResult(this);

    if (spRequest.pPtr && spPath.pPtr) {
        NiPoint3A currentOrientation_WS;
        pMovementState->DoGetEulerAngles(currentOrientation_WS);
        NiTransform actorTransform;
        pMovementState->GetTransform(actorTransform);

        float fParameter = fPointOnRadiusParameter;
        NiPoint3A endAnimRotationC;
        _mm_store_ps(&endAnimRotationC.x, _mm_add_ps(_mm_load_ps(&spStoredIdle->IdleData.Rotation.x), _mm_load_ps(&currentOrientation_WS.x)));

        if ((spRequest->ucFlags83 & 3) == 1 && uiNextNodeWithAction == 0xFFFFFFFF)
            fParameter = (float)(spPath->uiNodeCount - 1);

        float fangleDiff = 0.0f;
        if (spStoredIdle->bFaceGoalTarget) {
            fangleDiff = endAnimRotationC.z;
            BSPathingFaceTarget targetAtGoal;
            targetAtGoal.eType = ::BSPathingFaceTarget::FACE_TARGET_NONE;
            targetAtGoal.Point.x = NiPoint3_INFINITY_POINT3;
            targetAtGoal.Point.y = NiPoint3_INFINITY_POINT3_y;
            targetAtGoal.Point.z = NiPoint3_INFINITY_POINT3_z;
            targetAtGoal.fAngleToleranceCCW = 0.0f;
            targetAtGoal.fAngleToleranceCW = 3.402823466e+38f;
            targetAtGoal.fUnknown18 = 3.402823466e+38f;
            if (GetCurrentGoalFaceTarget(targetAtGoal) && targetAtGoal.HasFaceTarget()) {
                NiPoint3A wantedIdleEndOrientation;
                targetAtGoal.ComputeTargetAngle(actorTransform.m_Translate, currentOrientation_WS, actorTransform.m_Translate,
                                                currentOrientation_WS, wantedIdleEndOrientation, false);
                fangleDiff = wantedIdleEndOrientation.z;
            }
        } else if (spStoredIdle->bUseEndAngle) {
            fangleDiff = spStoredIdle->fEndAngle;
        } else {
            NiPoint3A pathEndTangent;
            spPath->FindTangentOnPath(fParameter, pathEndTangent);
            if (pathEndTangent.x != 0.0f || pathEndTangent.y != 0.0f)
                fangleDiff = NiPoint3_GetZAngleFromVector(pathEndTangent);
        }

        NiPoint3A endAnimLocation = actorTransform * (spStoredIdle->bUseAltLocation ? spStoredIdle->AltLocation : spStoredIdle->IdleData.Location);
        NiPoint3A goalLocation;
        _mm_store_ps(&goalLocation.x, _mm_load_ps(&endAnimLocation.x));
        spPath->ComputeLocationFromParameter(fParameter, goalLocation);

        NiPoint3A angleDelta(0.0f, 0.0f, fangleDiff - endAnimRotationC.z);
        MovementUtils::WrapEulerAngleVector(angleDelta);

        {
            NiPoint3A locationDelta;
            _mm_store_ps(&locationDelta.x, _mm_sub_ps(_mm_load_ps(&goalLocation.x), _mm_load_ps(&endAnimLocation.x)));
            spStoredIdle->Correction.SetupCorrectionFixedDelta(spStoredIdle->IdleData, locationDelta, angleDelta);
        }
    }

    PlayIdleState.Init(arUpdateData, spStoredIdle, spthisAsPlayIdleResult);
    pCurrentState = &PlayIdleState;
    eState = 6;
}
}   // namespace ns_MovementAgentPathFollowerStandard_StartPlayEndIdleState

// @f4 0x142508bc0  bspathfinding/MovementAgentPathFollowerStandard.cpp:2610
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementAgentPathFollowerStandard_PickPathEndIdle {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern const BSFixedString IMovementSelectIdle_TypeString;
extern const BSFixedString IMovementQueryState_TypeString;
extern const BSFixedString IMovementQueryPathFollowing_TypeString;
extern bool bShouldTryPathEndIdlesS_uValue_str;
extern float fPathEndIdlePickLocationDistanceMultS_uValue_str;
extern float fMaxAngleToConsiderForwardC_MovementAgentPathFollowerStandard;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;
extern const __m128 DirectX_g_XMInfinity;

// Our wrapper name: 16-byte aligned wrapper over kit NiPoint3A (kit NiPoint3A lacks align(16) and a 16-byte copy ctor).
// Q14: _mm_load_ps/_mm_store_ps on &x reproduces the game's 16-byte stack spills and non-merged stack slots.
struct __declspec(align(16)) AlignedPoint : public NiPoint3A {
    AlignedPoint() {}
    AlignedPoint(const NiPoint3 &pt) : NiPoint3A(pt) {}
    AlignedPoint(const NiPoint3A &pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    AlignedPoint(const AlignedPoint &pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    AlignedPoint(const __m128 &v) { _mm_store_ps(&x, v); }
    __m128 Load() const { return _mm_load_ps(&x); }
    AlignedPoint operator-(const AlignedPoint &pt) const { return AlignedPoint(_mm_sub_ps(Load(), pt.Load())); }
    const AlignedPoint &operator=(const NiPoint3 &pt) {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    const AlignedPoint &operator=(const AlignedPoint &pt) {
        _mm_store_ps(&x, _mm_load_ps(&pt.x));
        return *this;
    }
};

class MovementAgentPathFollowerStandard;

namespace Movement {
struct MaxSpeeds {
    float Speeds[7][4];
};
} // namespace Movement

class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters();
    virtual float GetSpeed() const;
    virtual float GetAcceleration() const;
    virtual float GetDeceleration() const;
};

// Our name for the IMovementState vtable view (kit IMovementState.h has unresolved_vfunc placeholders).
struct IMovementState {
    virtual ~IMovementState();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void GetMaxSpeeds(Movement::MaxSpeeds &arSpeeds) const; // +0x50
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual const IMovementParameters *GetDefaultParameters() const; // +0x98
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual bool IsSprinting() const; // +0xf8
};

struct BSPathingFaceTarget {
    int eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;

    BSPathingFaceTarget()
        : eType(0), Point(NiPoint3_INFINITY_POINT3), fAngle(0.0f), fAngleToleranceCCW(FLT_MAX), fAngleToleranceCW(FLT_MAX) {}

    bool HasFaceTarget() const;
    void ComputeTargetAngle(const NiPoint3A &arSourceLocationC, const NiPoint3A &arSourceOrientationC,
                            const NiPoint3A &arActorLocationC, const NiPoint3A &arActorEulerC, NiPoint3 &arRetAngle,
                            bool abAllowRoll) const;
};

// Our name for the face-target query interface returned for IMovementQueryState_TypeString.
struct IMovementQueryState {
    virtual ~IMovementQueryState();
    virtual const BSPathingFaceTarget *GetFaceTarget() const; // +0x08
    virtual bool IsFaceTargetDone() const;                    // +0x10
};

struct IMovementControllerRegisterInterface {
    virtual ~IMovementControllerRegisterInterface();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void *GetInterface(const BSFixedString &arName) const; // +0x18
};

struct __declspec(align(16)) CurrentMovementData {
    AlignedPoint MovementSpeed;
    AlignedPoint RotationSpeed;
};

struct __declspec(align(16)) DesiredMovementData {
    AlignedPoint Position;
    AlignedPoint Orientation;
    AlignedPoint MovementSpeed;
    AlignedPoint RotationSpeed;
};

struct __declspec(align(16)) IdleSelectionMovementData {
    int eType;
    CurrentMovementData CurrentMovement;
    DesiredMovementData DesiredMovement;
    Movement::MaxSpeeds Speeds;
    bool bRequestQuickTurn;

    IdleSelectionMovementData();
};

struct __declspec(align(16)) IdleMovementData {
    AlignedPoint Translation;
    AlignedPoint Rotation;
    AlignedPoint StartVelocity;
    AlignedPoint EndVelocity;
    AlignedPoint StartRotSpeed;
    AlignedPoint EndRotSpeed;
    AlignedPoint AverageRotSpeed;
    AlignedPoint TranslationUntilAllowRotation;
    AlignedPoint VelocityAtAllowRotation;
    AlignedPoint RotSpeedAtAllowRotation;
    float fDuration;
    float fTweenStart;
    float fTweenEnd;
    float fRotationTweenStart;
    float fRotationTweenEnd;
    float SyncAnimTimes[4];
    bool bUsesAllowRotation;

    IdleMovementData();
    IdleMovementData &operator=(const IdleMovementData &rhs);
};

struct __declspec(align(16)) IdleResultMovementData {
    IdleMovementData MovementData;
    BSFixedString DynamicAnimationFilename;
    unsigned int IdleFormID;

    IdleResultMovementData() : IdleFormID(0) {}
    IdleResultMovementData &operator=(const IdleResultMovementData &rhs) {
        MovementData = rhs.MovementData;
        DynamicAnimationFilename = rhs.DynamicAnimationFilename;
        IdleFormID = rhs.IdleFormID;
        return *this;
    }
};


class PathIdleData : public BSIntrusiveRefCounted {
public:
    MovementCorrection Correction;
    IdleResultMovementData IdleData;
    float StrafingZAngle;
    bool UsingGoalAngle;
    bool StrafingIdle;

    PathIdleData();
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T *apPtr);
};

// Our name for the intrusive smart pointer wrapper (BSTSmartPointer is already forward-declared via BSPathingLocation.h).
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSPathSmartPointer {
public:
    T *pPtr;
    T *operator->() const { return pPtr; }
    operator T *() const { return pPtr; }
    BSPathSmartPointer &operator=(T *apNew) {
        T *pOld = pPtr;
        if (apNew != pOld) {
            if (apNew)
                _InterlockedIncrement(reinterpret_cast<long *>(&apNew->uiRefCount));
            pPtr = apNew;
            RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }
};


class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    BSIntrusiveRefCounted RefCount;
    char Start[56];
    BSPathingGoal Goal;
    char Middle[104];
    BSPathSmartPointer<IMovementParameters> spDefaultParameters;
    char Tail[48];
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    char VirtualNodes[136];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    bool FindPointOnPath(float afCurrentParameter, float afDist, bool abForward, float &arfNewSplineT,
                         NiPoint3A &arNewPoint, float afTolerance) const;
    bool FindTangentOnPath(float afCurrentParameter, NiPoint3 &arReturnTangent) const;
    bool ComputeLocationFromParameter(float afCurrentSplineParameter, NiPoint3A &arOutLoc) const;
    float ComputeDistanceBetweenParameters(float afStartParameter, float afGoalParameter) const;
};

class __declspec(align(16)) MovementVector {
public:
    AlignedPoint EulerAngles;
    float fSpeed;

    // Q14: assigning fSpeed before EulerAngles in the body matches the game's store order in the retry block (+0x0a26..+0x0a37).
    MovementVector(const NiPoint3 &arEulerAngles, float afSpeed) {
        fSpeed = afSpeed;
        EulerAngles = arEulerAngles;
    }
};

namespace MovementUtils {
float DenormalizeSpeed(float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC, bool abSprintingC);
float DenormalizeAcceleration(float afAcceleration, const Movement::MaxSpeeds &arCurrentMaxSpeeds);
bool ComputeTimeAndDistanceToStop(float afCurrentSpeed, float afDeceleration, float &arfOutTime,
                                  float &arfOutDistance);
void WrapEulerAngleVector(NiPoint3A &arAngleVector);
void ComputeDirectionFromEulerAngles(const NiPoint3 &aAngles, NiPoint3 &arOutDirection);
} // namespace MovementUtils

namespace MovementSelectIdleUtils {
bool PickLargeDeltaWithPathIdle(const IMovementState &arStateC, IMovementSelectIdle &arSelectIdleInterface,
                                const IMovementQueryPathFollowing &arPathFollowingInterfaceC,
                                const IdleSelectionMovementData &arMovementDataC, float afDeceleration,
                                float afDistanceToGoal, float afSpeedAtGoal, bool abCheckFinalHeadingC,
                                bool abCheckFinalMovementRotationC, IdleResultMovementData &arResultData);
}

class MovementAgent {
public:
    virtual ~MovementAgent();
    void *pMovementController;
    IMovementState *pMovementState;
    const IMovementState &GetState() const {
        return *reinterpret_cast<const IMovementState *>(pMovementState);
    }
};

class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent {
    char StateFields[0x190 - 0x50];
    float fLastParameter;
    unsigned int MyID;
    IMovementControllerRegisterInterface *pRegisterInterface;
    char LockAndState[0x10];
    BSPathSmartPointer<BSPathingRequest> spRequest;
    BSPathSmartPointer<BSPathingSolution> spPath;
    BSPathSmartPointer<PathIdleData> spStoredIdle;
    char DebugAndCurrentState[0x18];
    float fPointOnRadiusParameter;
    float fNextActionParameter;
    float fNextActionSpeed;
    unsigned int uiNextNodeWithAction;
    unsigned int uiPathWaitForUpdateFrameCount;
    int eCannedTurnState;
    bool bNextActionNormalized;

    bool GetCurrentGoalFaceTarget(BSPathingFaceTarget &arOutFaceTarget) const;
    bool PickPathEndIdle();
};

// Our helper names: engine inline idioms for zero-safe Z angle, MovementVector velocity, DirectXMath 3D dot/length, and angle wrapping.
static __forceinline float GetSafeZAngle(const NiPoint3 &arVec) {
    return (arVec.x == 0.0f && arVec.y == 0.0f) ? 0.0f : arVec.GetZAngleFromVector();
}

static __forceinline void ComputeVelocity(const MovementVector &arMoveVec, NiPoint3A &arOutVel) {
    if (arMoveVec.fSpeed > 0.0f) {
        MovementUtils::ComputeDirectionFromEulerAngles(arMoveVec.EulerAngles, arOutVel);
        arOutVel *= arMoveVec.fSpeed;
    } else {
        arOutVel = NiPoint3::ZERO;
    }
}

static __forceinline float Dot3A(const AlignedPoint &a, const AlignedPoint &b) {
    __m128 prod = _mm_mul_ps(a.Load(), b.Load());
    __m128 yz = _mm_shuffle_ps(prod, prod, 0x99);
    prod = _mm_add_ss(prod, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    prod = _mm_add_ss(prod, yz);
    return _mm_cvtss_f32(prod);
}

static __forceinline float Length3A(const AlignedPoint &v) {
    __m128 lv = v.Load();
    __m128 sq = _mm_mul_ps(lv, lv);
    __m128 zy = _mm_shuffle_ps(sq, sq, 0x66);
    sq = _mm_add_ss(sq, zy);
    zy = _mm_shuffle_ps(zy, zy, 0x55);
    sq = _mm_add_ss(sq, zy);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
    return _mm_cvtss_f32(_mm_and_ps(len, _mm_cmpneq_ps(len, DirectX_g_XMInfinity)));
}

static __forceinline float WrapAngleDiff(float afDiff) {
    const float fPi = 3.1415927f;
    const float fNegPi = -3.1415927f;
    const float fTwoPi = 6.2831855f;
    if (afDiff > fPi)
        return fmodf(afDiff - fNegPi, fTwoPi) - fPi;
    if (afDiff < fNegPi)
        return fmodf(afDiff - fNegPi, fTwoPi) + fPi;
    return afDiff;
}

// src: PC_PDB_2019 0x142508bc0
bool MovementAgentPathFollowerStandard::PickPathEndIdle() {
    bool bResult = false;
    IMovementSelectIdle *pSelectIdle =
        pRegisterInterface ? static_cast<IMovementSelectIdle *>(pRegisterInterface->GetInterface(IMovementSelectIdle_TypeString)) : 0;

    if (spPath && spRequest && pSelectIdle && !spRequest->bDisablePathEndIdle && bShouldTryPathEndIdlesS_uValue_str) {
        float fEndParameter = fPointOnRadiusParameter;
        if ((spRequest->Goal.Location.uiClientData & 3) == 1 && uiNextNodeWithAction == 0xffffffffu) {
            fEndParameter = static_cast<float>(spPath->CurrentPathingNodes.size - 1u);
        }

        IdleSelectionMovementData idleSelectionData;
        GetState().GetMaxSpeeds(idleSelectionData.Speeds);

        const IMovementParameters *pParams =
            spRequest->spDefaultParameters ? spRequest->spDefaultParameters
                                           : GetState().GetDefaultParameters();
        float fCurrentSpeed = MovementUtils::DenormalizeSpeed(pParams->GetSpeed(), idleSelectionData.Speeds,
                                                              GetState().IsSprinting());
        // Q14: direct .pPtr avoids hoisting the smart-pointer operator->() call ahead of GetState().IsSprinting().
        float fSpeedAtGoal = MovementUtils::DenormalizeSpeed(spRequest.pPtr->Goal.fNormalizedSpeedAtGoal,
                                                             idleSelectionData.Speeds, GetState().IsSprinting());
        const IMovementParameters *pAccelParams =
            spRequest->spDefaultParameters ? spRequest->spDefaultParameters
                                           : GetState().GetDefaultParameters();
        float fDeceleration =
            MovementUtils::DenormalizeAcceleration(pAccelParams->GetAcceleration(), idleSelectionData.Speeds);

        float ftimeUnused = 0.0f;
        float fdistanceToStop = 0.0f;
        if (fCurrentSpeed >= 5.0f && fDeceleration > 0.0f) {
            MovementUtils::ComputeTimeAndDistanceToStop(fCurrentSpeed, fDeceleration, ftimeUnused, fdistanceToStop);
        }
        fdistanceToStop *= fPathEndIdlePickLocationDistanceMultS_uValue_str;

        float fstopAnimParameter = 0.0f;
        AlignedPoint potentialIdleStartPoint(NiPoint3::ZERO);
        AlignedPoint potentialIdleStartTangent(NiPoint3::ZERO);
        AlignedPoint stoppingPoint(NiPoint3::ZERO);
        AlignedPoint tangentAtStoppingPoint(NiPoint3::ZERO);

        if (fEndParameter > fLastParameter &&
            spPath->FindPointOnPath(fEndParameter, fdistanceToStop, false, fstopAnimParameter,
                                    potentialIdleStartPoint, 1.0f) &&
            spPath->FindTangentOnPath(fstopAnimParameter, potentialIdleStartTangent) &&
            fEndParameter > fstopAnimParameter &&
            spPath->ComputeLocationFromParameter(fEndParameter, stoppingPoint) &&
            spPath->FindTangentOnPath(fEndParameter, tangentAtStoppingPoint)) {
            idleSelectionData.eType = IMovementSelectIdle::MOVEMENT_IDLE_LARGE_DELTA;
            idleSelectionData.CurrentMovement.RotationSpeed = NiPoint3::ZERO;
            idleSelectionData.DesiredMovement.Position = NiPoint3::ZERO;
            idleSelectionData.DesiredMovement.RotationSpeed = NiPoint3::ZERO;

            float fStoppingAngleZ = GetSafeZAngle(tangentAtStoppingPoint);
            float fStartingAngleZ = GetSafeZAngle(potentialIdleStartTangent);

            AlignedPoint movementDirectionAtStoppingPointWS(NiPoint3(0.0f, 0.0f, fStoppingAngleZ));
            AlignedPoint movementDirectionAtStartingPointWS(NiPoint3(0.0f, 0.0f, fStartingAngleZ));
            NiPoint3 faceTargetStartingAngleWS(0.0f, 0.0f, fStartingAngleZ);
            NiPoint3 faceTargetStoppingAngleWS(0.0f, 0.0f, fStoppingAngleZ);

            bool bNeedRetry = false;
            IMovementQueryState *pFaceTarget =
                pRegisterInterface
                    ? static_cast<IMovementQueryState *>(pRegisterInterface->GetInterface(IMovementQueryState_TypeString))
                    : 0;
            bool bUsingGoalAngle = false;
            bool bStrafingIdle = false;

            if (pFaceTarget && !pFaceTarget->IsFaceTargetDone()) {
                bStrafingIdle = true;
                const BSPathingFaceTarget *pTarget = pFaceTarget->GetFaceTarget();
                pTarget->ComputeTargetAngle(potentialIdleStartPoint, AlignedPoint(NiPoint3::ZERO),
                                            potentialIdleStartPoint, AlignedPoint(NiPoint3::ZERO),
                                            faceTargetStartingAngleWS, false);
                faceTargetStartingAngleWS.x = 0.0f;
                faceTargetStartingAngleWS.y = 0.0f;
                pTarget->ComputeTargetAngle(stoppingPoint, AlignedPoint(NiPoint3::ZERO), stoppingPoint,
                                            AlignedPoint(NiPoint3::ZERO), faceTargetStoppingAngleWS, false);
                faceTargetStoppingAngleWS.x = 0.0f;
                faceTargetStoppingAngleWS.y = 0.0f;
                idleSelectionData.DesiredMovement.Orientation.x = 0.0f;
                idleSelectionData.DesiredMovement.Orientation.y = 0.0f;
                idleSelectionData.DesiredMovement.Orientation.z =
                    faceTargetStoppingAngleWS.z - faceTargetStartingAngleWS.z;
                movementDirectionAtStoppingPointWS.z = GetSafeZAngle(potentialIdleStartTangent);
            } else {
                AlignedPoint wantedIdleEndOrientation(movementDirectionAtStoppingPointWS);
                BSPathingFaceTarget targetAtGoal;
                if (GetCurrentGoalFaceTarget(targetAtGoal) && targetAtGoal.HasFaceTarget()) {
                    targetAtGoal.ComputeTargetAngle(stoppingPoint, AlignedPoint(faceTargetStoppingAngleWS),
                                                    stoppingPoint, AlignedPoint(faceTargetStoppingAngleWS),
                                                    wantedIdleEndOrientation, false);
                    bUsingGoalAngle = true;
                }
                float fWrappedDiff = WrapAngleDiff(wantedIdleEndOrientation.z - fStoppingAngleZ);
                bNeedRetry = fabsf(fWrappedDiff) >= fMaxAngleToConsiderForwardC_MovementAgentPathFollowerStandard;

                float fDeltaZ =
                    (potentialIdleStartTangent.x == 0.0f && potentialIdleStartTangent.y == 0.0f)
                        ? 0.0f
                        : (wantedIdleEndOrientation.z - potentialIdleStartTangent.GetZAngleFromVector());
                idleSelectionData.DesiredMovement.Orientation = AlignedPoint(NiPoint3(0.0f, 0.0f, fDeltaZ));
            }
            MovementUtils::WrapEulerAngleVector(idleSelectionData.DesiredMovement.Orientation);

            MovementVector currentMovementVector_BS(
                movementDirectionAtStartingPointWS - AlignedPoint(faceTargetStartingAngleWS), fCurrentSpeed);
            ComputeVelocity(currentMovementVector_BS, idleSelectionData.CurrentMovement.MovementSpeed);

            MovementVector desiredMovementVector_BS(
                movementDirectionAtStoppingPointWS - AlignedPoint(faceTargetStoppingAngleWS), fSpeedAtGoal);
            ComputeVelocity(desiredMovementVector_BS, idleSelectionData.DesiredMovement.MovementSpeed);

            IMovementQueryPathFollowing *pQueryPath =
                pRegisterInterface
                    ? static_cast<IMovementQueryPathFollowing *>(pRegisterInterface->GetInterface(IMovementQueryPathFollowing_TypeString))
                    : 0;
            IdleResultMovementData resultData;
            if (pQueryPath) {
                float fDistToGoal = spPath->ComputeDistanceBetweenParameters(fLastParameter, fEndParameter);
                bool bPicked = MovementSelectIdleUtils::PickLargeDeltaWithPathIdle(
                    *pMovementState, *pSelectIdle, *pQueryPath, idleSelectionData, fDeceleration, fDistToGoal,
                    fSpeedAtGoal, false, false, resultData);
                if (!bPicked && bNeedRetry) {
                    float fRetryZ =
                        (potentialIdleStartTangent.x == 0.0f && potentialIdleStartTangent.y == 0.0f)
                            ? 0.0f
                            : (fStoppingAngleZ - potentialIdleStartTangent.GetZAngleFromVector());
                    idleSelectionData.DesiredMovement.Orientation = AlignedPoint(NiPoint3(0.0f, 0.0f, fRetryZ));
                    MovementUtils::WrapEulerAngleVector(idleSelectionData.DesiredMovement.Orientation);
                    ComputeVelocity(MovementVector(idleSelectionData.DesiredMovement.Orientation, fSpeedAtGoal),
                                    idleSelectionData.DesiredMovement.MovementSpeed);
                    bPicked = MovementSelectIdleUtils::PickLargeDeltaWithPathIdle(
                        *pMovementState, *pSelectIdle, *pQueryPath, idleSelectionData, fDeceleration, fDistToGoal,
                        fSpeedAtGoal, false, false, resultData);
                    bUsingGoalAngle = false;
                }

                const AlignedPoint translationToCheckC(resultData.MovementData.bUsesAllowRotation
                                                           ? resultData.MovementData.TranslationUntilAllowRotation
                                                           : resultData.MovementData.Translation);
                if (bPicked && Dot3A(idleSelectionData.CurrentMovement.MovementSpeed, translationToCheckC) >= 0.0f) {
                    AlignedPoint unusedFutureIdleStartPoint;
                    if (spPath->FindPointOnPath(fEndParameter, Length3A(translationToCheckC), false,
                                                fNextActionParameter, unusedFutureIdleStartPoint, 1.0f)) {
                        spStoredIdle = new PathIdleData();
                        spStoredIdle->IdleData = resultData;
                        spStoredIdle->UsingGoalAngle = bUsingGoalAngle;
                        spStoredIdle->StrafingIdle = bStrafingIdle;
                        spStoredIdle->StrafingZAngle = faceTargetStartingAngleWS.z;
                        fNextActionSpeed = fCurrentSpeed;
                        bNextActionNormalized = false;
                        bResult = true;
                    }
                }
            }
        }
    }

    return bResult;
}
}   // namespace ns_MovementAgentPathFollowerStandard_PickPathEndIdle
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142509c80  bspathfinding/MovementAgentPathFollowerStandard.cpp:2161
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementAgentPathFollowerStandard_ShouldRotateTowardsMovementVector {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

static __forceinline __m128 dot3(__m128 a, __m128 b) {
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 1, 2, 1));
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(product, yz);
}

extern const __m128 DirectX_g_XMInfinity;
static __forceinline void normalize(NiPoint3A &direction) {
    __m128 v = direction;
    __m128 square = dot3(v, v);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(square, square, 0));
    __m128 unit = _mm_div_ps(v, length);
    unit = _mm_and_ps(unit, _mm_cmpneq_ps(length, _mm_setzero_ps()));
    direction = _mm_and_ps(unit, _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
}
// The state dispatch uses point outputs and Boolean queries in slots 3, 4, 9, 22 and 24.
struct MovementStateMethods {
    void *identity[3];
    void (*getLocation)(IMovementState *, NiPoint3 &);
    void (*getEulerAngles)(IMovementState *, NiPoint3 &);
    void *speeds[4];
    void (*getMovementRotation)(IMovementState *, NiPoint3 &);
    void *dimensions[12];
    bool (*useVelocityObstacles)(IMovementState *);
    void *collisionFilter;
    bool (*canRotate)(IMovementState *);
};
static inline const MovementStateMethods *stateMethods(IMovementState *state) {
    return *reinterpret_cast<const MovementStateMethods *const *>(state);
}
extern float IMovementState_DenormalizeSpeed(const IMovementState *, float);
struct SphereArena;
extern void BSTObjectArena_dtor_ObstacleMovingSphere(SphereArena *);
struct SphereArena : BSTObjectArenaScrapAllocBase {
    void *head;
    void **link;
    void *tail, *spare, *back, *front;
    unsigned count;

    SphereArena() {
        head = 0;
        link = &head;
        tail = 0;
        spare = 0;
        back = 0;
        front = 0;
        count = 0;
    }
    ~SphereArena() { BSTObjectArena_dtor_ObstacleMovingSphere(this); }
};
struct IMovementMotionDrivenControl : IMovementInterface {
    virtual void getMotion();
    virtual void getTranslation();
    virtual void getRotation();
    virtual bool allowRotation() const;
};
struct IMovementQueryState : IMovementInterface {
    virtual BSPathingFaceTarget *faceTarget() const;
};
struct IMovementQueryActorAvoidance : IMovementInterface {
    virtual void getObstacles();
    virtual bool getSpheres(SphereArena &) const;
};
struct IMovementControllerRegisterInterface {
    virtual ~IMovementControllerRegisterInterface();
    virtual void registerInterface(const BSFixedString &, IMovementInterface *);
    virtual void removeInterface(const BSFixedString &);
    virtual IMovementInterface *findInterface(const BSFixedString &) const;
};
struct IMovementParameters {
    struct Methods {
        void *destructor;
        float (*normalizedSpeed)(IMovementParameters *);
    } *methods;
};
struct BSPathingRequest {
    char settings[0xc0];
    struct {
        float radius;
    } ActorAttributes;
    char requestData[0x3c];
    IMovementParameters *spDefaultParameters;
};
struct PathFollowerStateUpdateData;
class MovementAgentPathFollowerStandard {
    char agentHeader[0x10];
    IMovementState *pMovementState;
    char stateData[0x168];
    __declspec(align(16)) NiPoint3A LastPointOnPath;
    float fLastParameter;
    unsigned MyID;
    IMovementControllerRegisterInterface *pRegisterInterface;
    char followerState[0x10];
    // The two intrusive handles are read only as pointers. Neither changes ownership here.
    BSPathingRequest *spRequest;
    BSPathingSolution *spPath;
    template <class T> T *query(const BSFixedString &key) const {
        return pRegisterInterface ? static_cast<T *>(pRegisterInterface->findInterface(key)) : 0;
    }
    bool ShouldRotateTowardsMovementVector(const PathFollowerStateUpdateData *, bool &, bool &) const;
};
extern const BSFixedString IMovementMotionDrivenControl_TypeString, IMovementQueryState_TypeString, IMovementQueryActorAvoidance_TypeString;
extern float MaxAngleToConsiderFacingPathWhileMovingSC, fMaxAngleToConsiderForwardC_MovementAgentPathFollowerStandard, fMaxCollisionTimeSC_uValue_str;
extern bool IMovementState_CanStrafe(const IMovementState *);

extern bool IMovementState_RequestedMoving(const IMovementState *);
class PathFollowerStateFollowPathToParameter {
  public:
    static bool ComputeCurrentMovementDirection(const PathFollowerStateUpdateData &, NiPoint3A &);
    static bool ComputeCurrentPathDirection(const BSPathingSolution &, const NiPoint3A &, float, float,
                                            const NiPoint3A &, NiPoint3A &);
};
// The caller passes the arena by const reference as the first argument.
extern bool MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres(const SphereArena &, const NiPoint3 &, const NiPoint3 &, bool, float &);

// src: PC_PDB_2019 0x142509c80
bool MovementAgentPathFollowerStandard::ShouldRotateTowardsMovementVector(
    const PathFollowerStateUpdateData *apUpdateData, bool &arbAllowRotationViaLocomotion,
    bool &arbAllowRotationViaAnimation) const {
    bool rotate = false;
    IMovementMotionDrivenControl *control = query<IMovementMotionDrivenControl>(IMovementMotionDrivenControl_TypeString);
    bool allowed = !control || control->allowRotation();
    if (spPath && stateMethods(pMovementState)->canRotate(pMovementState) && allowed) {
        bool canStrafe = IMovementState_CanStrafe(pMovementState);
        IMovementQueryState *facing = query<IMovementQueryState>(IMovementQueryState_TypeString);
        bool faceTarget = facing && facing->faceTarget()->HasFaceTarget();
        bool moving = IMovementState_RequestedMoving(pMovementState);
        __declspec(align(16)) NiPoint3A location(NiPoint3::ZERO);
        stateMethods(pMovementState)->getLocation(pMovementState, location);
        __declspec(align(16)) NiPoint3A movementRotation(NiPoint3::ZERO);
        stateMethods(pMovementState)->getEulerAngles(pMovementState, movementRotation);
        if (moving) {
            __declspec(align(16)) NiPoint3A movementVector;
            stateMethods(pMovementState)->getMovementRotation(pMovementState, movementVector);
            movementRotation = _mm_add_ps(_mm_load_ps(&movementRotation.x), _mm_load_ps(&movementVector.x));
        }
        __declspec(align(16)) NiPoint3A pathDirection(NiPoint3::ZERO);
        if (apUpdateData)
            PathFollowerStateFollowPathToParameter::ComputeCurrentMovementDirection(*apUpdateData, pathDirection);
        else {
            float radius = spRequest->ActorAttributes.radius;
            __declspec(align(16)) NiPoint3A deltaToPath = LastPointOnPath - location;
            PathFollowerStateFollowPathToParameter::ComputeCurrentPathDirection(
                *spPath, deltaToPath, radius, fLastParameter, LastPointOnPath, pathDirection);
        }
        if (pathDirection.x != 0.0f || pathDirection.y != 0.0f) {
            float angle = movementRotation.z - pathDirection.GetZAngleFromVector();
            const float pi = 3.14159265f;
            if (angle > pi)
                angle = fmodf(angle - (-pi), 2 * pi) - pi;
            else if (angle < -pi)
                angle = fmodf(angle - (-pi), 2 * pi) + pi;
            rotate = fabsf(angle) >= (moving ? MaxAngleToConsiderFacingPathWhileMovingSC : fMaxAngleToConsiderForwardC_MovementAgentPathFollowerStandard) && (!canStrafe || !faceTarget);
            if (rotate && spRequest && stateMethods(pMovementState)->useVelocityObstacles(pMovementState)) {
                IMovementQueryActorAvoidance *queryObstacles = query<IMovementQueryActorAvoidance>(IMovementQueryActorAvoidance_TypeString);
                if (queryObstacles) {
                    SphereArena sphereObstacles;
                    if (queryObstacles->getSpheres(sphereObstacles) && sphereObstacles.count) {
                        normalize(pathDirection);
                        IMovementParameters *params = spRequest->spDefaultParameters;
                        IMovementState *state = pMovementState;
                        float speed = IMovementState_DenormalizeSpeed(state, params->methods->normalizedSpeed(params));
                        pathDirection = _mm_mul_ps(pathDirection, _mm_set1_ps(speed));
                        float fminTOI = FLT_MAX;
                        rotate = MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres(sphereObstacles, location, pathDirection, false, fminTOI) ||
                                 fminTOI >= fMaxCollisionTimeSC_uValue_str;
                    }
                }
            }
            arbAllowRotationViaLocomotion = rotate;
            arbAllowRotationViaAnimation = rotate;
        }
    }
    return rotate;
}
}   // namespace ns_MovementAgentPathFollowerStandard_ShouldRotateTowardsMovementVector
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
