// Functions of bspathfinding/MovementAgentPathFollowerStandard in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <math.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <float.h>
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiTransform.h"
#include "BSFixedString.h"
#include "IMovementState.h"
#include "BSSpinLock.h"
#include <new>
#include "shared/IMovementHandlerAgent.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/IMovementPlayIdleResult.h"
#include "shared/IMovementQueryPathFollowing.h"
#include "shared/IMovementSetPathFollowing.h"
#include "shared/IMovementTweenerAgent.h"
#include "shared/IPathFollowerState.h"
#include "shared/MovementMessage.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "shared/BSPathingRequest.h"
#include "shared/MovementAgent.h"
#include "shared/Point3.h"
#include "shared/BSPathingSolution.h"
#include "NiPoint3A.h"
#include "types/BSVirtualPathingNode.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingStreamWrite.h"
#include "types/BSPathingNode.h"
#include "types/BSPathingFaceTarget.h"
#include "types/IMovementSelectIdle.h"

// @f4 0x142503e40  bspathfinding/MovementAgentPathFollowerStandard.cpp:3344
namespace ns_CheckGoalReachedFunctor_IsEndReached {
extern "C" {
    extern const __m128 DirectX_g_XMInfinity;    // g_XMInfinity
    extern const float real_40a00000;
}
namespace DirectX
{
    struct XMVECTORI32
    {
        union
        {
            int i[4];
            __m128 v;
        };
    };

    extern const XMVECTORI32 g_XMInfinity;
}

// src: PDB 1.10.155 (the class, its base, the size, the constructor, the conversion, the subtraction and Length; the kit's
// NiPoint3A header carries none of them, so this stand-in carries them, counted debt)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }
    NiPoint3A(const __m128& avVector) { _mm_store_ps(&x, avVector); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& arPoint) const
    {
        return NiPoint3A(_mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x)));
    }

    unsigned int unknown00c;
};
// src: PDB 1.10.155 (XMVector3Length's shape followed by a guard that turns an infinite length into zero; not in the map)
inline float Length3(const NiPoint3A& v)
{
    __m128 V = v;
    __m128 vLengthSq = _mm_mul_ps(V, V);
    __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x66);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
    __m128 vLength = _mm_sqrt_ps(vLengthSq);
    vLength = _mm_and_ps(vLength, _mm_cmpneq_ps(vLength, DirectX_g_XMInfinity));
    return _mm_cvtss_f32(vLength);
}

// src: PDB 1.10.155 (class, enumeration, member, method and parameter names and layouts of the stand-in types)

class BSPathingNode;
class BSPathingRequest;
class BSPathingSolution;
struct PathFollowerStateUpdateData;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (the class template, from its instance, the getPtr accessor and the smart pointer member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (the class template, from its instance, the size accessor and the element access)
template <class T, class TAllocator>
class BSTArray
{
public:
    unsigned int QSize() const { return iSize; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(pBuffer)[auiIndex]; }

    void* pBuffer;
    unsigned int iAllocSize;
    unsigned int unknown00c;
    unsigned int iSize;
    unsigned int Start_Location_Location_y;
};



// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingNode
{
public:
    bool IsTeleportDoorNode() const;

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
    unsigned int unknown044;
};

// src: PDB 1.10.155 (the class template, from its instance, the size accessor; the size, 0x80)
template <class T>
class BSTSmallArray
{
public:
    unsigned int QSize() const { return iSize; }

    unsigned int unknown000;
    unsigned int unknown004;
    unsigned int uiRefCount;
    unsigned int unknown00c;
    unsigned int Start_Location_Location_x;
    unsigned int Start_Location_Location_y;
    unsigned int Start_Location_Location_z;
    unsigned int unknown01c;
    unsigned int unknown020;
    unsigned int unknown024;
    unsigned int unknown028;
    unsigned int unknown02c;
    unsigned int unknown030;
    unsigned int unknown034;
    unsigned int unknown038;
    unsigned int unknown03c;
    unsigned int Start_Tangent;
    unsigned int unknown044;
    unsigned int unknown048;
    unsigned int unknown04c;
    unsigned int unknown050;
    unsigned int unknown054;
    unsigned int unknown058;
    unsigned int unknown05c;
    unsigned int unknown060;
    unsigned int unknown064;
    unsigned int unknown068;
    unsigned int unknown06c;
    unsigned int unknown070;
    unsigned int unknown074;
    unsigned int iSize;
    unsigned int unknown07c;
};


// src: PDB 1.10.155 (the class, its members, the size, the methods used)
class BSPathingSolution
{
public:
    bool FindPointOnPath(float afFirstParameter, float afDistance, bool abUseSplineLength, float& arfRetParameter,
                         NiPoint3A& arRetPoint, float afTolerance) const;
    bool FindTangentOnPath(float afParameter, NiPoint3& arRetTangent) const;
    float ComputeDistanceBetweenParameters(float afFirstParameter, float afSecondParameter) const;
    const BSPathingNode* GetLastNode() const
    {
        return CurrentPathingNodes.QSize() == 0 ? 0 : &CurrentPathingNodes[CurrentPathingNodes.QSize() - 1];
    }

    unsigned int uiRefCount;
    unsigned int unknown004;
    BSTSmallArray<BSVirtualPathingNode> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
    unsigned short unknown0ae;
};


// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingRequest
{
public:
    unsigned int unknown000;
    unsigned int unknown004;
    unsigned int uiRefCount;
    unsigned int unknown00c;
    unsigned int Start_Location_Location_x;
    unsigned int Start_Location_Location_y;
    unsigned int Start_Location_Location_z;
    unsigned int unknown01c;
    unsigned int unknown020;
    unsigned int unknown024;
    unsigned int unknown028;
    unsigned int unknown02c;
    unsigned int unknown030;
    unsigned int unknown034;
    unsigned int unknown038;
    unsigned int unknown03c;
    unsigned int Start_Tangent;
    unsigned int unknown044;
    BSPathingGoal Goal;
    unsigned int unknown098;
    unsigned int unknown09c;
    unsigned int Restrictions_AreaRestrictions_Center_x;
    unsigned int Restrictions_AreaRestrictions_Center_y;
    unsigned int Restrictions_AreaRestrictions_Center_z;
    unsigned int Restrictions_AreaRestrictions_fRadius;
    unsigned int SearchParameters_fPreferredCostFactor;
    unsigned int SearchParameters_fTangentSmoothingFactor;
    unsigned int unknown0b8;
    unsigned int unknown0bc;
    unsigned int ActorAttributes_fRadius;
    unsigned int ActorAttributes_fHeight;
    unsigned int ActorAttributes_fFloatHeight;
    unsigned int unknown0cc;
    unsigned int unknown0d0;
    unsigned int unknown0d4;
    unsigned int ActorAttributes_uiData;
    unsigned int unknown0dc;
    unsigned int unknown0e0;
    unsigned int unknown0e4;
    unsigned int unknown0e8;
    unsigned int unknown0ec;
    unsigned int ActorAvoidanceParameters_Actors_iSize;
    unsigned int unknown0f4;
    unsigned int ActorAvoidanceParameters_uiFlags;
    unsigned int unknown0fc;
    unsigned int unknown100;
    unsigned int unknown104;
    unsigned int MeanderSettings_eType;
    unsigned int MeanderSettings_AmplitudeRange_x;
    unsigned int MeanderSettings_AmplitudeRange_y;
    unsigned int MeanderSettings_WavelengthRange_x;
    unsigned int MeanderSettings_WavelengthRange_y;
    unsigned int unknown11c;
    unsigned int unknown120;
    unsigned int unknown124;
    unsigned int OptionalStartArray_iAllocSize;
    unsigned int unknown12c;
    unsigned int OptionalStartArray_iSize;
    unsigned int unknown134;
    unsigned int unknown138;
    unsigned int unknown13c;
};


// src: PDB 1.10.155 (the class, its base, virtual slots 0 to 5, the methods used)
struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation& arLocation) const = 0;
    virtual void DoGetLocation(NiPoint3& arLocation) const = 0;
    virtual void DoGetEulerAngles(NiPoint3& arEuler) const = 0;
    virtual float DoGetMovementSpeed() const = 0;

    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    bool IsCharacterStateGroundBased() const;
    bool CanMoveVertical() const;
};

// src: PDB 1.10.155 (the struct, its members, the size)
struct PathFollowerStateUpdateData
{
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentEuler;
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    const IMovementState& rMovementState;
    IMovementControllerRegisterInterface* pRegisterInterface;
    const NiPoint3A& rCurrentPointOnPath;
    const float fCurrentParameter;
    const float fDistanceToGoal;
    const float fTimeDelta;
    unsigned int unknown054;
    unsigned int unknown058;
    unsigned int unknown05c;
};

// src: PDB 1.10.155 (the class, virtual slots 0 to 3)
struct ICheckEndReachedFunctor
{
    virtual ~ICheckEndReachedFunctor();
    virtual bool IsEndReached(const PathFollowerStateUpdateData& arUpdateData) const = 0;
    virtual void SaveGame(BSPathingStreamWrite& arStream) const;
    virtual void LoadGame(BSPathingStreamRead& arStream);
};

// src: PDB 1.10.155 (the struct, its base, its member, the size)
struct CheckGoalReachedFunctor : public ICheckEndReachedFunctor
{
    virtual bool IsEndReached(const PathFollowerStateUpdateData& arUpdateData) const;

    float fPointOnRadiusParameter;
    unsigned int unknown00c;
};

// src: PDB 1.10.155 (the two distance checks, inlined in the game; the names are this stand-in's own)
__forceinline bool IsWithinGroundRange(const PathFollowerStateUpdateData& arUpdateData)
{
    NiPoint3A kOffset = arUpdateData.CurrentLocation - NiPoint3A(arUpdateData.spPath->GetLastNode()->Location.Location);
    float fMaxDist = arUpdateData.rMovementState.GetMovementSpeed() * arUpdateData.fTimeDelta;
    return sqrtf(kOffset.y * kOffset.y + kOffset.x * kOffset.x) < fMaxDist;
}
__forceinline bool IsWithinVerticalRange(const PathFollowerStateUpdateData& arUpdateData)
{
    NiPoint3A kOffset = arUpdateData.CurrentLocation - NiPoint3A(arUpdateData.spPath->GetLastNode()->Location.Location);
    return Length3(kOffset) < arUpdateData.rMovementState.GetMovementSpeed() * arUpdateData.fTimeDelta;
}
// src: PC_PDB_2019 0x142503e40
bool CheckGoalReachedFunctor::IsEndReached(const PathFollowerStateUpdateData& arUpdateData) const
{
    // Q14: one boolean expression, returned directly. The early exit, the two null-selects of the inlined
    // GetLastNode() and the epilogue order all follow from this shape; the statement form hoists a zero register.
    return (arUpdateData.fCurrentParameter >= fPointOnRadiusParameter) &&
           (!(((arUpdateData.spRequest->Goal.Location.uiClientData & 3) != 1) ||
              (arUpdateData.fCurrentParameter >=
               static_cast<float>(arUpdateData.spPath->CurrentPathingNodes.QSize() - 1)))
                ? (((arUpdateData.rMovementState.IsCharacterStateGroundBased() &&
                    IsWithinGroundRange(arUpdateData)) ||
                   (arUpdateData.rMovementState.CanMoveVertical() && IsWithinVerticalRange(arUpdateData)) ||
                   (arUpdateData.rMovementState.GetMovementSpeed() < real_40a00000)))
                : true);
}
}   // namespace ns_CheckGoalReachedFunctor_IsEndReached

// @f4 0x1425060d0  bspathfinding/MovementAgentPathFollowerStandard.cpp:3175
namespace ns_MovementAgentPathFollowerStandard_CalculateMaximumSpeedToFollowPath {
struct __declspec(align(16)) FollowVector {
  float x, y, z, w;
};
struct SamplePath {
  char pathHeader[0xa0];
  unsigned count;
  bool BSPathingSolution_FindPointOnPath(float, float, bool, float *, FollowVector *, float);
  bool BSPathingSolution_FindTangentOnPath(float, FollowVector *);
  float BSPathingSolution_FindMaximumSpeedAtParameter(float, float, float, float, float, float);
};
struct MovementState;
struct MovementStateMethods {
  void *properties[5];
  float (*movementSpeed)(MovementState *);
  void *otherProperties[11];
  float (*pathingRadius)(MovementState *);
};
struct MovementState {
  MovementStateMethods *methods;
};
struct FollowBase {
  char baseHeader[0x10];
  MovementState *agent;
  char agentState[0x10];
};
struct MovementAgentPathFollowerStandard {
  char queryHeader[0x168];
  float parameter;
  char followData[0x14];
  unsigned LastPointOnPath_x;
  void *request;
  SamplePath *path;
  bool canSample() const {
    return LastPointOnPath_x == 1 || LastPointOnPath_x == 2 || LastPointOnPath_x == 3 || LastPointOnPath_x == 4 || LastPointOnPath_x == 6 ||
           LastPointOnPath_x == 7 || LastPointOnPath_x == 8 || LastPointOnPath_x == 13 || LastPointOnPath_x == 15 || LastPointOnPath_x == 16 ||
           LastPointOnPath_x == 17;
  }
};
struct PathFollowerStandard : FollowBase, MovementAgentPathFollowerStandard {};
void MovementUtils_ComputeTimeAndDistanceToStop(float, float, float *, float *);
float NiPoint3_GetZAngleFromVector(const FollowVector *);
// src: MovementAgentPathFollowerStandard virtual table and IMovementState
// interface
bool MovementAgentPathFollowerStandard_CalculateMaximumSpeedToFollowPath(MovementAgentPathFollowerStandard *query, float aSpeedToTestFor, float aYawRotationSpeedC,
                   float aRotationAccelerationC, float aMaxDecelerationC, float aMaxTurnSpeedC,
                   float aDistanceToGoalC, float *arOutSpeed) {
  bool success;
  if (query->canSample() && query->path && query->path->count) {
    PathFollowerStandard *follower = static_cast<PathFollowerStandard *>(query);
    float speed = follower->agent->methods->movementSpeed(follower->agent);
    if ((speed >= 5.f || aSpeedToTestFor >= 5.f) && aMaxTurnSpeedC > 0.f &&
        aMaxDecelerationC > 0.f) {
      success = true;

      float unusedTime = 0, distance = 0;
      MovementUtils_ComputeTimeAndDistanceToStop(speed, aMaxDecelerationC, &unusedTime, &distance);
      float minimum = follower->agent->methods->pathingRadius(follower->agent);
      minimum = minimum > 10.f ? minimum : 10.f;
      if (!(distance > minimum))
        distance = minimum;
      if (distance > aDistanceToGoalC)
        distance = aDistanceToGoalC;
      unsigned samples = static_cast<unsigned>(distance / minimum);
      samples = samples < 5 ? samples : 5u;
      *arOutSpeed = FLT_MAX;
      float step = distance / samples;
      float turnStep = step / speed * aRotationAccelerationC;
      float parameter = query->parameter;
      for (unsigned i = 0; i < samples && success; ++i) {
        float forwardParameter = parameter;
        FollowVector pointUnused, currentTangent;
        success = query->path->BSPathingSolution_FindPointOnPath(parameter, step, true, &forwardParameter,
                                             &pointUnused, 1.f) &&
                  query->path->BSPathingSolution_FindTangentOnPath(parameter, &currentTangent) &&
                  (currentTangent.x != 0.f || currentTangent.y != 0.f);
        if (success) {
          SamplePath *path = query->path;
          float previous = *arOutSpeed;
          float value = path->BSPathingSolution_FindMaximumSpeedAtParameter(NiPoint3_GetZAngleFromVector(&currentTangent), forwardParameter,
                                            step, aYawRotationSpeedC, aRotationAccelerationC, aMaxTurnSpeedC);
          *arOutSpeed = value < previous ? value : previous;
          parameter = forwardParameter;
          if (aYawRotationSpeedC >= 0.f) {
            aYawRotationSpeedC -= turnStep;
            aYawRotationSpeedC = aYawRotationSpeedC > 0.f ? aYawRotationSpeedC : 0.f;
          } else {
            aYawRotationSpeedC += turnStep;
            aYawRotationSpeedC = aYawRotationSpeedC < 0.f ? aYawRotationSpeedC : 0.f;
          }
        }
      }
    } else
      success = false;
  } else
    success = false;
  return success;
}
}   // namespace ns_MovementAgentPathFollowerStandard_CalculateMaximumSpeedToFollowPath

// @f4 0x142506b10  bspathfinding/MovementAgentPathFollowerStandard.cpp:2865
namespace ns_MovementAgentPathFollowerStandard_IterateOverNextNodes {
// One node of a pathing solution (size 0x48).  // src: PDB 1.10.155
class MovementMessage;

// The node block of a pathing solution: BSTArray<BSPathingNode, BSTAlignedHeapArrayAllocator<16>>.  // src: PDB 1.10.155
struct PathingNodeArray
{
    const BSPathingNode* pBuffer;    // +0x00
    unsigned int uiAllocationSize;   // +0x08
    unsigned int uiUnused;           // +0x0c
    unsigned int iSize;              // +0x10
};

// BSPathingSolution: the members and the call this function uses.  // src: PDB 1.10.155
struct BSPathingSolution
{
    float ComputeDistanceBetweenParameters(float fFromParameter, float fToParameter) const;   // BSPathingSolution_ComputeDistanceBetweenParameters

    int iRefCount;                              // +0x00
    char padVirtualPathingNodes[0x84];          // +0x04  VirtualPathingNodes
    int iFirstLoadedVirtualNodeIndex;           // +0x88
    int iLastLoadedVirtualNodeIndex;            // +0x8c
    PathingNodeArray CurrentPathingNodes;       // +0x90
    float fGoalRadius;                          // +0xa4
    bool bIncompletePath;                       // +0xa8
    bool bRequestGoalUnused;                    // +0xa9
};

// IMovementQueryPathFollowing: the visitor this function walks the nodes for.  // src: PDB 1.10.155
struct IMovementQueryPathFollowing
{
    struct INodeVisitor
    {
        virtual ~INodeVisitor();
        virtual int operator()(const BSPathingNode* pNode, float fParameter, float fDistance) = 0;
    };
};


// MovementAgentPathFollowerStandard: the members this function touches, at their offsets.  // src: PDB 1.10.155
class MovementAgentPathFollowerStandard
{
public:
    enum PATH_FOLLOWER_STATE
    {
        PLAYING_START_IDLE = 2,
        ROTATE_BEFORE_MOVING = 3,
        FOLLOWING_PATH_FIRST_HALF = 4,
        UNUSED_WAS_PICK_END_IDLE = 5,
        PLAYING_END_IDLE = 6,
        ROTATE_AFTER_MOVING = 7,
        WAITING_FOR_FULL_STOP = 8,
        PATH_INTERRUPTED = 9,
        LOADED_PATH_COMPLETE = 10,
        WAITING_FOR_PATH_UPDATE = 11,
        PATH_COMPLETE = 12,
        FOLLOWING_PATH_SECOND_HALF = 13,
        WAITING_TO_PLAY_PATH_START_IDLE = 14,
        DOING_SHORTCUT = 15,
        ROTATE_WHILE_MOVING_FIRST_HALF = 16,
        ROTATE_WHILE_MOVING_SECOND_HALF = 17,
    };

    // a virtual in the PDB (IMovementQueryPathFollowing's); declared plainly here, with the members at their offsets
    bool IterateOverNextNodes(IMovementQueryPathFollowing::INodeVisitor& arVisitor) const;

    char padStates[0x168];              // +0x000  bases, the follower states, the tweener output
    float fLastParameter;               // +0x168
    char padReference[0xc];             // +0x16c  MyID, pRegisterInterface
    char padLock[0x8];                  // +0x178  Lock
    PATH_FOLLOWER_STATE eState;         // +0x180
    unsigned int uiUnused;              // +0x184
    BSPathingRequest* spRequest;        // +0x188
    BSPathingSolution* spPath;          // +0x190
};

// src: PC_PDB_2019 0x142506b10
bool MovementAgentPathFollowerStandard::IterateOverNextNodes(IMovementQueryPathFollowing::INodeVisitor& arVisitor) const
{
    // Q14: one result flag computed from the whole condition and returned once (early returns give another epilogue
    // and the visitor's vtable in rax instead of r8)
    bool bResult = (eState == 1 || eState == PLAYING_START_IDLE || eState == ROTATE_BEFORE_MOVING ||
                    eState == FOLLOWING_PATH_FIRST_HALF || eState == PLAYING_END_IDLE || eState == ROTATE_AFTER_MOVING ||
                    eState == WAITING_FOR_FULL_STOP || eState == FOLLOWING_PATH_SECOND_HALF || eState == DOING_SHORTCUT ||
                    eState == ROTATE_WHILE_MOVING_FIRST_HALF || eState == ROTATE_WHILE_MOVING_SECOND_HALF) &&
                   spPath && spPath->CurrentPathingNodes.iSize != 0;
    if (bResult)
    {
        float fParameter = fLastParameter;
        unsigned int uiNode = (unsigned int)ceil(fParameter);
        float fDistance = 0.0f;
        bool bContinue = true;
        while (bContinue && uiNode < spPath->CurrentPathingNodes.iSize)
        {
            const BSPathingNode* pNode = &spPath->CurrentPathingNodes.pBuffer[uiNode];
            float fNodeParameter = (float)uiNode;
            fDistance += spPath->ComputeDistanceBetweenParameters(fParameter, fNodeParameter);
            fParameter = fNodeParameter;
            ++uiNode;
            bContinue = arVisitor(pNode, fNodeParameter, fDistance) != 0;
        }
    }
    return bResult;
}
}   // namespace ns_MovementAgentPathFollowerStandard_IterateOverNextNodes

// @f4 0x142506d40  bspathfinding/MovementAgentPathFollowerStandard.cpp:3110
namespace ns_MovementAgentPathFollowerStandard_GetNextNode {
class BSPathingNode {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    class MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};

class BSPathingSolution {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88;
    BSTArrayHeapAllocator nodes;
    BSTArrayBase nodeCount;
    BSPathingNode const* GetNode(unsigned int index) const {
        return index < nodeCount.size ? static_cast<BSPathingNode const*>(nodes.data) + index : 0;
    }
};

class IMovementQueryPathFollowing {
public:
    virtual BSPathingNode const* GetNextNode() const;
};
class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent,
    public IMovementPathManagerAgent, public IMovementQueryPathFollowing {
public:
    virtual BSPathingNode const* GetNextNode() const;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168;
    NiPoint3 LastMovementEuler;
    float unk17C;
    NiPoint3 LastPointOnPath;
    float unk18C;
    float fLastParameter;
    unsigned int MyID;
    class IMovementControllerRegisterInterface* pRegisterInterface;
    uint64_t Lock;
    unsigned int eState;
    class BSPathingRequest* spRequest;
    BSPathingSolution* spPath;
    bool IsUsingDetailedPath() const {
        return (eState == 1 || eState == 2 || eState == 3 || eState == 4 ||
                eState == 6 || eState == 7 || eState == 8 || eState == 13 ||
                eState == 15 || eState == 16 || eState == 17) && spPath && spPath->nodeCount.size;
    }
};

// src: PC_PDB_2019 0x142506d40
BSPathingNode const* MovementAgentPathFollowerStandard::GetNextNode() const
{
    if (IsUsingDetailedPath()) {
        unsigned int index = static_cast<unsigned int>(ceilf(fLastParameter + 0.0001f));
        return spPath->GetNode(index);
    }
    return 0;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetNextNode

// @f4 0x142506de0  bspathfinding/MovementAgentPathFollowerStandard.cpp:3125
namespace ns_MovementAgentPathFollowerStandard_GetLastNode {
class BSPathingNode {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    class MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};

class BSPathingSolution {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88;
    BSTArrayHeapAllocator nodes;
    BSTArrayBase nodeCount;
    BSPathingNode const* GetNode(unsigned int index) const {
        return index < nodeCount.size ? static_cast<BSPathingNode const*>(nodes.data) + index : 0;
    }
};

class IMovementQueryPathFollowing {
public:
    virtual BSPathingNode const* GetLastNode() const;
};
class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent,
    public IMovementPathManagerAgent, public IMovementQueryPathFollowing {
public:
    virtual BSPathingNode const* GetLastNode() const;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168;
    NiPoint3 LastMovementEuler;
    float unk17C;
    NiPoint3 LastPointOnPath;
    float unk18C;
    float fLastParameter;
    unsigned int MyID;
    class IMovementControllerRegisterInterface* pRegisterInterface;
    uint64_t Lock;
    unsigned int eState;
    class BSPathingRequest* spRequest;
    BSPathingSolution* spPath;
    bool IsUsingDetailedPath() const {
        return (eState == 1 || eState == 2 || eState == 3 || eState == 4 ||
                eState == 6 || eState == 7 || eState == 8 || eState == 13 ||
                eState == 15 || eState == 16 || eState == 17) && spPath && spPath->nodeCount.size;
    }
};

// src: PC_PDB_2019 0x142506de0
BSPathingNode const* MovementAgentPathFollowerStandard::GetLastNode() const
{
    if (IsUsingDetailedPath()) {
        unsigned int index = static_cast<unsigned int>(floorf(fLastParameter + 0.0001f));
        return spPath->GetNode(index);
    }
    return 0;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetLastNode

// @f4 0x142506f30  bspathfinding/MovementAgentPathFollowerStandard.cpp:1936
namespace ns_MovementAgentPathFollowerStandard_StopMoving {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  float w;
  NiPoint3A &operator=(const NiPoint3A &rhs) {
    _mm_store_ps(&x, _mm_load_ps(&rhs.x));
    return *this;
  }
  NiPoint3A operator-(const NiPoint3A &rhs) const {
    NiPoint3A result;
    _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
    return result;
  }
};
class IMovementState {
public:
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const;
  virtual void DoGetPathingLocation(class BSPathingLocation &) const;
  virtual void DoGetLocation(NiPoint3 &) const throw();
};
class MovementAgent {
public:
  virtual ~MovementAgent();
  void *controller;
  IMovementState *pMovementState;
};
class IMovementQueryPathFollowing {
public:
  virtual ~IMovementQueryPathFollowing();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual bool GetCurrentGoalAndRadius(NiPoint3 &, float &) const throw();
};
class IMovementSetPathFollowing {
public:
  enum STOP_MOVING_PREFERENCE { Immediate, AtGoal };
  enum STOP_MOVING_RESULT { NoChange, Completed, Interrupted };
  virtual ~IMovementSetPathFollowing();
  virtual STOP_MOVING_RESULT StopMoving(STOP_MOVING_PREFERENCE) throw();
};
struct WriteGuard {
  BSReadWriteLock *lock;
  WriteGuard(BSReadWriteLock &l) : lock(&l) { l.LockForWrite(); }
  ~WriteGuard() throw() {
    if (lock)
      lock->UnlockWrite();
  }
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest() throw();
  long refCount;
  char requestData[0x7c];
  float fZDelta;
};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *) throw();
class BSPathingSolution {
public:
  ~BSPathingSolution() throw() { BSPathingSolution_dtor(this); }
  static void operator delete(void *ptr) throw() {
    MemoryManager::Instance().Deallocate(ptr, false);
  }
  long refCount;
  char pathData[0x8c];
  BSTArrayHeapAllocator nodesAllocator;
  BSTArrayBase CurrentPathingNodes;
  char nodeState[8];
  bool bIncompletePath;
};
class PathIdleData;
extern void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(PathIdleData *) throw();
class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing {
public:
  char pathFollowerStates[0x158];
  float fLastParameter;
  unsigned MyID;
  IMovementControllerRegisterInterface* pRegisterInterface;
  BSReadWriteLock Lock;
  unsigned eState;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
  PathIdleData *spStoredIdle;

private:
  bool IsFollowingPath() const {
    return eState == 1 || eState == 2 || eState == 3 || eState == 4 ||
           eState == 6 || eState == 7 || eState == 8 || eState == 13 ||
           eState == 15 || eState == 16 || eState == 17;
  }
  bool ShouldRotateAtGoal() const throw();
  void StartRotatingTowardsGoal() throw();
  void StartLoadedPathCompleteState() throw();
  void StartPathInterruptedState() throw();
  void FlushStoredIdle() throw();

public:
  virtual STOP_MOVING_RESULT StopMoving(STOP_MOVING_PREFERENCE) throw();
};
// src: PC_PDB_2019 0x142506f30
IMovementSetPathFollowing::STOP_MOVING_RESULT
MovementAgentPathFollowerStandard::StopMoving(
    STOP_MOVING_PREFERENCE aePreference) throw() {
  WriteGuard guard(Lock);
  STOP_MOVING_RESULT result = NoChange;
  if (IsFollowingPath()) {
    if (spPath && spPath->CurrentPathingNodes.size) {
      NiPoint3A location, goalPoint;
      pMovementState->DoGetLocation(location);
      float fgoalRadius = 0.0f;
      if (!GetCurrentGoalAndRadius(goalPoint, fgoalRadius))
        goalPoint = location;
      NiPoint3A deltaToGoal = goalPoint - location;
      if (sqrtf(deltaToGoal.y * deltaToGoal.y + deltaToGoal.x * deltaToGoal.x) <
              fgoalRadius &&
          fabsf(deltaToGoal.z) < spRequest->fZDelta) {
        if (eState != 6) {
          if (ShouldRotateAtGoal() && !spPath->bIncompletePath)
            StartRotatingTowardsGoal();
          else
            StartLoadedPathCompleteState();
          if (PathIdleData *idle = spStoredIdle) {
            spStoredIdle = 0;
            BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(idle);
          }
        }
        result = Completed;
      } else if (aePreference == Immediate) {
        if (BSPathingRequest *request = spRequest) {
          spRequest = 0;
          if (!_InterlockedDecrement(&request->refCount))
            delete request;
        }
        if (BSPathingSolution *path = spPath) {
          spPath = 0;
          if (!_InterlockedDecrement(&path->refCount)) {
            delete path;
          }
        }
        fLastParameter = 0.0f;
        StartPathInterruptedState();
        FlushStoredIdle();
        result = Interrupted;
      }
    }
  }
  return result;
}
}   // namespace ns_MovementAgentPathFollowerStandard_StopMoving

// @f4 0x142507e30  bspathfinding/MovementAgentPathFollowerStandard.cpp:1047
namespace ns_MovementAgentPathFollowerStandard_StartMovingTowardsGoal {
extern const Point3 NiPoint3_ZERO;
struct __declspec(align(16)) PathFollowerStateUpdateData {
    float x, y, z, w;
    PathFollowerStateUpdateData(const Point3& p) : x(p.x), y(p.y), z(p.z) {}
    __m128 packed() const { return _mm_load_ps(&x); }
};
struct BSPathingSolution {
    char pathState[0xa0];
    unsigned CurrentPathingNodes_iSize;
    bool BSPathingSolution_FindPointOnPath(float parameter, float distance, bool forward, float* sampledParameter,
                       PathFollowerStateUpdateData* position, float scale);
};
struct BSPathingRequest {
    char requestState[0x83];
    unsigned char Goal_Location_uiClientData;
    bool isDirect() const { return (Goal_Location_uiClientData & 3) == 1; }
};
struct Endpoint;
struct EndpointOps {
    void* baseMethods[8];
    bool (*get)(Endpoint*, PathFollowerStateUpdateData&, float&);
};
struct Endpoint { EndpointOps* ops; };
struct CheckGoalReachedFunctor {
    char state[8];
    float parameter;
};
struct MovementAgentPathFollowerStandard {
    char baseState[0x10];
    IMovementState* pMovementState;
    char movementState[0x10];
    Endpoint endpoint;
    char queryState[0x90-0x30];
    char step[0x138-0x90];
    CheckGoalReachedFunctor GoalReachedFunctor;
    char followState[0x1a8-0x144];
    unsigned eState;
    BSPathingRequest* spRequest;
    BSPathingSolution* spPath;
    char cache[0x18];
    void* pCurrentState;
    char stepState[4];
    float parameter, speed;
    char speeds[0xc];
    bool bNextActionNormalized;
    void StartMovingTowardsGoal(const PathFollowerStateUpdateData& position);
};
extern bool IMovementState_IsCharacterStateGroundBased(void*);
extern void PathFollowerStateFollowPathToParameter_Init_PathFollowerStateUpdateData_float(void*, const PathFollowerStateUpdateData&, float, bool, float, CheckGoalReachedFunctor*, bool);

static float distanceSquared(__m128 difference) {
    __m128 squares = _mm_mul_ps(difference, difference);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    squares = _mm_add_ss(squares, yz);
    return _mm_cvtss_f32(_mm_shuffle_ps(squares, squares, 0));
}

void MovementAgentPathFollowerStandard::StartMovingTowardsGoal(const PathFollowerStateUpdateData& arUpdateData) {
    float parameter = this->parameter;
    if (spRequest && spPath && !spRequest->isDirect()) {
        PathFollowerStateUpdateData unusedPointOnPath(NiPoint3_ZERO), goalLocation(NiPoint3_ZERO);
        float distFromLastNodeToPointOnRadius = 10.f;
        float newSplinePoint = parameter;
        if (spPath->BSPathingSolution_FindPointOnPath(parameter, 10.f, false, &newSplinePoint, &unusedPointOnPath, 1.f)) {
            parameter = newSplinePoint;
        } else if (endpoint.ops->get(&endpoint, goalLocation, distFromLastNodeToPointOnRadius)) {
            float distance;
            if (IMovementState_IsCharacterStateGroundBased(pMovementState)) {
                __m128 delta = _mm_sub_ps(goalLocation.packed(), arUpdateData.packed());
                float y = delta.m128_f32[1];
                float x = delta.m128_f32[0];
                distance = y * y + x * x;
            } else {
                distance = distanceSquared(_mm_sub_ps(goalLocation.packed(), arUpdateData.packed()));
            }
            if (distance < (distFromLastNodeToPointOnRadius + 10.f) * (distFromLastNodeToPointOnRadius + 10.f))
                parameter = 0.f;
        }
    }
    GoalReachedFunctor.parameter = parameter;
    float limit = float(spPath->CurrentPathingNodes_iSize - 1);
    if (spRequest && !spRequest->isDirect())
        limit = this->parameter;
    PathFollowerStateFollowPathToParameter_Init_PathFollowerStateUpdateData_float(step, arUpdateData, speed, bNextActionNormalized, limit, &GoalReachedFunctor, true);
    pCurrentState = step;
    eState = 13;
}
}   // namespace ns_MovementAgentPathFollowerStandard_StartMovingTowardsGoal

// @f4 0x142508190  bspathfinding/MovementAgentPathFollowerStandard.cpp:876
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MovementAgentPathFollowerStandard_EndIdleIsValid {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void UnregisterInterface();
    virtual IMovementInterface *GetInterfaceByName(const BSFixedString &name);
};

struct IMovementMotionDrivenControl : IMovementInterface {
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual bool AllowsIdle() const;
};
struct IMovementQueryState : IMovementInterface {
    virtual const BSPathingFaceTarget *GetFaceTarget() const;
    virtual bool IsFaceTargetDone() const;
};

class BSPathingRequest {
public:
    unsigned char requestBase[0x10], Start[0x38];
    BSPathingGoal Goal;
    unsigned char pathSettings[0xa0];
    bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle, bDisablePathEndIdle;
};
struct IdleMovementData {
    NiPoint3A Translation, Rotation, StartVelocity, EndVelocity;
    unsigned char rotationAndTiming[0x90];
};
struct IdleResultMovementData {
    IdleMovementData MovementData;
    BSFixedString DynamicAnimationFilename;
    unsigned IdleFormID;
};
class PathIdleData {
public:
    unsigned char correctionState[0xa0];
    IdleResultMovementData IdleData;
    float StrafingZAngle;
    bool UsingGoalAngle, StrafingIdle;
};

class MovementAgentPathFollowerStandard {
    unsigned char agentBase[0x10];
    const IMovementState *pMovementState;
    unsigned char followerState[0x180];
    IMovementControllerRegisterInterface *pRegisterInterface;
    unsigned char lockAndState[0x10];
    BSPathingRequest *spRequest;
    BSPathingSolution *spPath;
    PathIdleData *spStoredIdle;

    template<class T> T *Query(const BSFixedString &name) {
        return pRegisterInterface ? static_cast<T *>(pRegisterInterface->GetInterfaceByName(name)) : 0;
    }
    bool EndIdleIsValid();
};

extern const BSFixedString IMovementMotionDrivenControl_TypeString, IMovementQueryState_TypeString;
extern const NiTransform NiTransform_IDENTITY;
extern const float MaxAllowableStrafingAngleErrorSC, fMinMoveSpeedSqrS_MovementAgentPathFollowerStandard;
extern void IMovementState_GetTransform(const IMovementState *, NiTransform &);
extern float IMovementState_DenormalizeSpeed(const IMovementState *, float);
extern void BSPathingFaceTarget_ComputeTargetAngle_NiPoint3A(const BSPathingFaceTarget *, const NiPoint3A &, const NiPoint3A &,
                          const NiPoint3A &, const NiPoint3A &, NiPoint3 &, bool);
extern void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(PathIdleData *);

// src: PC_PDB_2019 0x142508190
bool MovementAgentPathFollowerStandard::EndIdleIsValid() {
    bool valid = false;
    IMovementMotionDrivenControl *condition = Query<IMovementMotionDrivenControl>(IMovementMotionDrivenControl_TypeString);
    bool allowed = !condition || condition->AllowsIdle();
    if (spStoredIdle && allowed && !spRequest->bDisablePathEndIdle) {
        NiTransform actorTransform;
        actorTransform.m_Rotate = NiTransform_IDENTITY.m_Rotate;
        actorTransform.m_fScale = 1.0f;
        _mm_store_ps(&actorTransform.m_Translate.x, _mm_load_ps(&NiTransform_IDENTITY.m_Translate.x));
        IMovementState_GetTransform(pMovementState, actorTransform);
        if (spStoredIdle->StrafingIdle) {
            IMovementQueryState *control = Query<IMovementQueryState>(IMovementQueryState_TypeString);
            if (control && !control->IsFaceTargetDone()) {
                const BSPathingFaceTarget *target = control->GetFaceTarget();
                NiPoint3 faceTargetAngleWS;
                BSPathingFaceTarget_ComputeTargetAngle_NiPoint3A(target, actorTransform.m_Translate, NiPoint3::ZERO,
                              actorTransform.m_Translate, NiPoint3::ZERO, faceTargetAngleWS, false);
                float delta = spStoredIdle->StrafingZAngle - faceTargetAngleWS.z;
                const float pi = 3.14159265f;
                if (delta > pi)
                    delta = fmodf(delta - (-pi), 2 * pi) - pi;
                else if (delta < -pi)
                    delta = fmodf(delta - (-pi), 2 * pi) + pi;
                if (fabsf(delta) < MaxAllowableStrafingAngleErrorSC) {
                    spStoredIdle->StrafingZAngle = faceTargetAngleWS.z;
                    valid = true;
                }
            }
        } else if (spRequest) {
            float speed = IMovementState_DenormalizeSpeed(pMovementState, spRequest->Goal.fNormalizedSpeedAtGoal);
            float squared = spStoredIdle->IdleData.MovementData.EndVelocity.SqrXYLength();
            if ((speed < 5 && squared < fMinMoveSpeedSqrS_MovementAgentPathFollowerStandard) ||
                (speed >= 5 && squared >= fMinMoveSpeedSqrS_MovementAgentPathFollowerStandard))
                valid = true;
        }
    }
    if (!valid) {
        PathIdleData *old = spStoredIdle;
        if (old) {
            spStoredIdle = 0;
            BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(old);
        }
    }
    return valid;
}
}   // namespace ns_MovementAgentPathFollowerStandard_EndIdleIsValid
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x142508810  bspathfinding/MovementAgentPathFollowerStandard.cpp:972
namespace ns_MovementAgentPathFollowerStandard_StartRotateTowardsPathState {

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    explicit NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}
    NiPoint3A operator-(const NiPoint3A& right) const
    {
        NiPoint3A result;
        _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&right.x)));
        return result;
    }

private:
    NiPoint3A() {}
    float w;
};

class BSPathingRequest {
public:
    float GetActorRadius() const { return actorRadius; }

private:
    unsigned char requestData[0xc0];
    float actorRadius;
};

struct PathFollowerStateUpdateData {
    NiPoint3A position;
    float pitch;
    float roll;
    float yaw;
};

class PathFollowerStateFollowPathToParameter {
public:
    static bool ComputeCurrentPathDirection(const BSPathingSolution& path, const NiPoint3A& pathOffset,
                                            float actorRadius, float parameter, const NiPoint3A& pathStart,
                                            NiPoint3A& direction);
};

extern "C" const NiPoint3 NiPoint3_ZERO;
extern "C" const NiPoint3 NiPoint3_INFINITY_POINT3;
extern "C" const float fRotateTowardsPathThreshold_uValue_str;
extern "C" const float DEG_TO_RAD_MovementAgentPathFollowerStandard;

struct BSPathingFaceTarget {
    enum Mode { kAngle = 1 };

    BSPathingFaceTarget(float angle, float angleTolerance, float distanceTolerance)
        : mode(kAngle), target(NiPoint3_INFINITY_POINT3), angle(angle), angleTolerance(angleTolerance),
          distanceTolerance(distanceTolerance) {}

    Mode mode;
    NiPoint3 target;
    float angle;
    float angleTolerance;
    float distanceTolerance;
};

class PathFollowerStateTurnToAngle : public IPathFollowerState {
public:
    void Init(const BSPathingFaceTarget& faceTarget);

private:
    BSPathingFaceTarget faceTarget;
};

class MovementAgent {
public:
    virtual ~MovementAgent();

protected:
    unsigned int refCount;
    const IMovementState* movementState;
};



struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T& operator*() const { return *pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent {
    void StartRotateTowardsPathState(const PathFollowerStateUpdateData& update);

    enum State { kRotatingTowardsPath = 3 };
    unsigned char precedingStates[0x18];
    PathFollowerStateTurnToAngle turnToAngle;
    unsigned char otherPathStates[0xf0];
    NiPoint3A pathStart;
    float currentParameter;
    unsigned char goalParameters[0xc];
    BSReadWriteLock pathLock;
    State state;
    BSTSmartPointer<BSPathingRequest> request;
    BSTSmartPointer<BSPathingSolution> solution;
    unsigned char pathStateData[0x18];
    IPathFollowerState* activeState;
};

// src: PC_PDB_2019 0x142508810
void MovementAgentPathFollowerStandard::StartRotateTowardsPathState(const PathFollowerStateUpdateData& arUpdateData)
{
    NiPoint3A pathDirection(NiPoint3_ZERO);
    PathFollowerStateFollowPathToParameter::ComputeCurrentPathDirection(
        *solution, pathStart - arUpdateData.position, request->GetActorRadius(), currentParameter, pathStart, pathDirection);

    const float tolerance = DEG_TO_RAD_MovementAgentPathFollowerStandard * fRotateTowardsPathThreshold_uValue_str;
    const float angle = pathDirection.x == 0.0f && pathDirection.y == 0.0f ? arUpdateData.yaw : pathDirection.GetZAngleFromVector();
    const BSPathingFaceTarget faceTarget(angle, tolerance, tolerance);
    turnToAngle.Init(faceTarget);
    activeState = &turnToAngle;
    state = kRotatingTowardsPath;
}
}   // namespace ns_MovementAgentPathFollowerStandard_StartRotateTowardsPathState

// @f4 0x142508960  bspathfinding/MovementAgentPathFollowerStandard.cpp:988
namespace ns_MovementAgentPathFollowerStandard_StartRotateDuringPathState {
// MovementAgentPathFollowerStandard_StartRotateDuringPathState  src: PDB 1.10.155 (MovementAgentPathFollowerStandard::StartRotateDuringPathState)

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float fRotateTowardsPathThreshold_uValue_str;
extern float DEG_TO_RAD_MovementAgentPathFollowerStandard;
extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;

struct PathFollowerStateUpdateData {
    uint8_t unk_00[0x18];
    float angle;  // +0x18
};



struct BSPathingFaceTarget {
    uint32_t type;      // +0x00
    NiPoint3 location;  // +0x04
    float angle;        // +0x10
    float minSpeed;     // +0x14
    float maxSpeed;     // +0x18
};

class PathFollowerStateFollowPathToParameter {
public:
    static bool ComputeCurrentMovementDirection(const PathFollowerStateUpdateData& data, NiPoint3A& direction);
};

class PathFollowerStateTurnToAngle {
public:
    void Init(const BSPathingFaceTarget& target);
};

class MovementAgentPathFollowerStandard {
public:
    uint8_t unk_00[0x68];               // +0x000
    PathFollowerStateTurnToAngle turnToAngle;  // +0x068
    uint8_t unk_69[0x13f];              // +0x069
    uint32_t state;                     // +0x1a8
    uint8_t unk_1ac[0x2c];              // +0x1ac
    PathFollowerStateTurnToAngle* currentState;  // +0x1d8
public:
    uint32_t StartRotateDuringPathState(const PathFollowerStateUpdateData& data);
};

uint32_t MovementAgentPathFollowerStandard::StartRotateDuringPathState(const PathFollowerStateUpdateData& arUpdateData)
{
    NiPoint3A pathDirection;
    pathDirection.x = NiPoint3_ZERO;
    pathDirection.y = NiPoint3_ZERO_y;
    pathDirection.z = NiPoint3_ZERO_z;
    PathFollowerStateFollowPathToParameter::ComputeCurrentMovementDirection(arUpdateData, pathDirection);

    float turnSpeed = DEG_TO_RAD_MovementAgentPathFollowerStandard * fRotateTowardsPathThreshold_uValue_str;
    float angle = (pathDirection.x == 0.0f && pathDirection.y == 0.0f) ? arUpdateData.angle : pathDirection.GetZAngleFromVector();

    BSPathingFaceTarget faceTarget;
    faceTarget.type = 1;
    faceTarget.location.x = NiPoint3_INFINITY_POINT3;
    faceTarget.location.y = NiPoint3_INFINITY_POINT3_y;
    faceTarget.location.z = NiPoint3_INFINITY_POINT3_z;
    faceTarget.angle = angle;
    faceTarget.minSpeed = turnSpeed;
    faceTarget.maxSpeed = turnSpeed;

    PathFollowerStateTurnToAngle* turnState = &turnToAngle;
    turnState->Init(faceTarget);

    uint32_t nextState = state != 4 ? 0x11 : 0x10;
    currentState = turnState;
    state = nextState;
    return nextState;
}
}   // namespace ns_MovementAgentPathFollowerStandard_StartRotateDuringPathState

// @f4 0x1425098c0  bspathfinding/MovementAgentPathFollowerStandard.cpp:2755
namespace ns_MovementAgentPathFollowerStandard_PickPathStartIdle {
struct IMovementState {
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const;
  virtual void DoGetPathingLocation(BSPathingLocation &) const;
  virtual void DoGetLocation(NiPoint3 &) const;
  virtual void DoGetEulerAngles(NiPoint3 &) const;
  virtual float DoGetMovementSpeed() const;
  virtual float DoGetAnimationSpeed() const;
  virtual float DoGetCurrentSpeed() const;
  virtual void DoGetRotationSpeed(NiPoint3 &) const;
  virtual void DoGetMovementRotation(NiPoint3 &) const;
  virtual void unresolved_vfunc_10();
  virtual float GetRadius() const throw();
  float DenormalizeSpeed(float) const throw();
  float DenormalizeAcceleration(float) const throw();
};
struct IMovementControllerRegisterInterface {
  virtual ~IMovementControllerRegisterInterface();
  virtual void Register();
  virtual void Unregister();
  virtual void *GetInterface(const BSFixedString &) const throw();
};
struct IMovementQueryActorAvoidance {
  virtual ~IMovementQueryActorAvoidance();
  virtual bool HasObstacle() const throw();
};
extern const BSFixedString IMovementSelectIdle_TypeString, MovementManager_CurrentMovementStateInterfaceName, IMovementQueryActorAvoidance_TypeString;
extern const float fAvoidanceDistanceRadiusMultS_uValue_str;
extern __declspec(align(16)) const float DirectX_g_XMInfinity[4];
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  __m128 Vector() const { return _mm_load_ps(&x); }
};
struct IdleMovementData {
  NiPoint3A Translation, Rotation, StartVelocity, EndVelocity, StartRotSpeed,
      EndRotSpeed, AverageRotSpeed;
  NiPoint3A TranslationUntilAllowRotation, VelocityAtAllowRotation,
      RotSpeedAtAllowRotation;
  float fDuration, fTweenStart, fTweenEnd, fRotationTweenStart,
      fRotationTweenEnd;
  float SyncAnimTimes[4];
  bool bUsesAllowRotation;
  IdleMovementData() throw();
  IdleMovementData &operator=(const IdleMovementData &) throw();
};
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern BSFixedString &BSFixedString_operator_assign(BSFixedString *,
                                    const BSFixedString &) throw();
struct IdleResultMovementData {
  IdleMovementData MovementData;
  BSFixedString DynamicAnimationFilename;
  unsigned IdleFormID;
  IdleResultMovementData() throw() {
    BSFixedString_ctor(&DynamicAnimationFilename);
    IdleFormID = 0;
  }
  ~IdleResultMovementData() throw() {
    BSFixedString_dtor(&DynamicAnimationFilename);
  }
  IdleResultMovementData &operator=(const IdleResultMovementData &idle) {
    MovementData = idle.MovementData;
    BSFixedString_operator_assign(&DynamicAnimationFilename, idle.DynamicAnimationFilename);
    IdleFormID = idle.IdleFormID;
    return *this;
  }
};
class MovementCorrection {
public:
  int eCorrectionType;
  NiPoint3 Parameters[10];
  float fCorrectionStartTime, fCorrectionEndTime, fCorrectionStartRotateTime,
      fCorrectionEndRotateTime, fTotalTime;
  MovementCorrection() throw();
  ~MovementCorrection() throw();
  const MovementCorrection &operator=(const MovementCorrection &) throw();
};
class PathIdleData {
public:
  long refCount;
  MovementCorrection Correction;
  IdleResultMovementData IdleData;
  float StrafingZAngle;
  bool UsingGoalAngle, StrafingIdle;
  PathIdleData() throw();
};
extern void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(PathIdleData *) throw();
struct BSPathingSolution {
  float ComputeDistanceBetweenParameters(float, float) const throw();
  float FindMinimumTurnRadius(float, float) throw();
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
  T *operator->() const { return pPtr; }
  operator T *() const { return pPtr; }
};
struct IMovementParameters {
  virtual ~IMovementParameters();
  virtual float GetSpeed() const throw();
  virtual void GetAcceleration();
  virtual float GetDeceleration() const throw();
};
struct BSPathingRequest {
  char pathState[0x100];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char optionalStartState[0x30];
  bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle;
};
namespace MovementSelectIdleUtils {
bool PickPathStartIdle(const IMovementState &, IMovementSelectIdle &,
                       const IMovementQueryPathFollowing &, float, float, float,
                       float, bool, IdleResultMovementData &,
                       MovementCorrection &, bool) throw();
}
class MovementAgent {
public:
  virtual ~MovementAgent();
  void *pMovementController;
  IMovementState *pMovementState;
  const IMovementState &GetMovementState() const { return *pMovementState; }
};
class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent {
  char followState[0x190 - 0x50];
  float fLastParameter;
  unsigned MyID;
  IMovementControllerRegisterInterface *pRegisterInterface;
  char lockAndState[0x10];
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spPath;
  BSTSmartPointer<PathIdleData> spStoredIdle;
  char debugState[0x1e4 - 0x1c8];
  float fNextActionParameter, fNextActionSpeed;
  bool PickPathStartIdle() throw();
};
static inline float Length(__m128 displacement) {
  __m128 sq = _mm_mul_ps(displacement, displacement);
  __m128 rest = _mm_shuffle_ps(sq, sq, 0x66);
  sq = _mm_add_ss(sq, rest);
  rest = _mm_shuffle_ps(rest, rest, 0x55);
  sq = _mm_add_ss(sq, rest);
  __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmpneq_ps(_mm_load_ps(DirectX_g_XMInfinity), len), len));
}
// src: PC_PDB_2019 0x1425098c0
bool MovementAgentPathFollowerStandard::PickPathStartIdle() throw() {
  bool result = pRegisterInterface != 0;
  if (result) {
    IMovementSelectIdle *select = static_cast<IMovementSelectIdle *>(
        pRegisterInterface->GetInterface(IMovementSelectIdle_TypeString));
    IMovementState *state = static_cast<IMovementState *>(
        pRegisterInterface->GetInterface(MovementManager_CurrentMovementStateInterfaceName));
    IMovementQueryActorAvoidance *obstacles = static_cast<IMovementQueryActorAvoidance *>(
        pRegisterInterface->GetInterface(IMovementQueryActorAvoidance_TypeString));
    result = select && state;
    if (result) {
      fLastParameter = 0;
      IdleResultMovementData idleData;
      MovementCorrection correction;
      IMovementParameters *parameters = spRequest->spDefaultParameters;
      float distance = fLastParameter < fNextActionParameter
                           ? spPath->ComputeDistanceBetweenParameters(
                                 fLastParameter, fNextActionParameter)
                           : 0.0f;
      float radius = spPath->FindMinimumTurnRadius(
          fLastParameter, Length(idleData.MovementData.Translation.Vector()));
      float actorRadius = GetMovementState().GetRadius();
      bool tightTurn = radius <= fAvoidanceDistanceRadiusMultS_uValue_str * actorRadius;
      bool blocked = obstacles && obstacles->HasObstacle();
      float speed = 0;
      if (!tightTurn && !blocked) {
        const IMovementState &motion = GetMovementState();
        speed = motion.DenormalizeSpeed(parameters->GetSpeed());
      }
      const bool required = spRequest->bRequiresPathStartIdle;
      const bool correct = spRequest->bShouldMotionCorrectStartIdle;
      const IMovementState &motion = GetMovementState();
      bool picked = MovementSelectIdleUtils::PickPathStartIdle(
          *state, *select, *this, speed,
          motion.DenormalizeAcceleration(parameters->GetDeceleration()),
          distance, fNextActionSpeed, correct, idleData, correction, required);
      if (picked) {
        void *storage =
            MemoryManager::Instance().Allocate(sizeof(PathIdleData), 0, false);
        PathIdleData *idle = storage ? ::new (storage) PathIdleData : 0;
        PathIdleData *previous = spStoredIdle;
        if (idle != previous) {
          if (idle)
            _InterlockedIncrement(&idle->refCount);
          spStoredIdle.pPtr = idle;
          BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(previous);
        }
        spStoredIdle->IdleData = idleData;
        spStoredIdle->Correction = correction;
      }
      result = picked;
    }
  }
  return result;
}
}   // namespace ns_MovementAgentPathFollowerStandard_PickPathStartIdle

// @f4 0x14250a360  bspathfinding/MovementAgentPathFollowerStandard.cpp:2317
namespace ns_MovementAgentPathFollowerStandard_ComputeDistanceToCurrentGoal {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    __m128 vector() const { return _mm_load_ps(&x); }
};
extern const __m128 DirectX_g_XMInfinity;

static inline __m128 Length3(__m128 v) {
    __m128 sq = _mm_mul_ps(v, v);
    __m128 rest = _mm_shuffle_ps(sq, sq, 0x66);
    sq = _mm_add_ss(sq, rest);
    rest = _mm_shuffle_ps(rest, rest, 0x55);
    sq = _mm_add_ss(sq, rest);
    sq = _mm_shuffle_ps(sq, sq, 0);
    __m128 len = _mm_sqrt_ps(sq);
    return _mm_and_ps(_mm_cmpneq_ps(len, DirectX_g_XMInfinity), len);
}

struct BSPathingNode {
    NiPoint3 Location;
    char pad0c[0x48 - 0xc];
};
struct BSVirtualPathingNodeArray {
    char storage[0x78];
    unsigned size;
    unsigned pad7c;
};
struct BSPathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    const BSPathingNode &operator[](unsigned i) const { return static_cast<const BSPathingNode *>(data)[i]; }
};

class BSPathingSolution {
public:
    float ComputeDistanceBetweenParameters(float afStartParameter, float afGoalParameter) const;
    unsigned GetNumNodes() const { return CurrentPathingNodes.size; }
    const BSPathingNode *GetLastNode() const {
        return CurrentPathingNodes.size == 0 ? 0 : &CurrentPathingNodes[CurrentPathingNodes.size - 1];
    }

    char pad00[8];
    BSVirtualPathingNodeArray VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSPathingNodeArray CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

class BSPathingRequest {
public:
    char pad00[0x58];
    NiPoint3 StartLocation;
    char pad64[0x82 - 0x64];
    unsigned char ucFlags82;
    unsigned char ucFlags83;
    char pad84[4];
    float fGoalHalfHeight;
};

template <class T> class BSTSmartPointer {
public:
    T *pPtr;
    operator T *() const { return pPtr; }
    T *operator->() const { return pPtr; }
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    char pad08[0x20];
};

class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementQueryPathFollowing {
public:
    char pad30[0x1b0 - 0x30];
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    char pad1c0[0x1e4 - 0x1c0];
    float fNextActionParameter;
    char pad1e8[4];
    unsigned uiNextNodeWithAction;

private:
    float ComputeDistanceToCurrentGoal(float afParameter) const;
};

// src: PC_PDB_2019 0x14250a360
float MovementAgentPathFollowerStandard::ComputeDistanceToCurrentGoal(float afParameter) const {
    float fEndParameter = (float)(spPath->GetNumNodes() - 1);
    if (!spPath || uiNextNodeWithAction >= spPath->GetNumNodes() - 1) {
        if (spRequest && (spRequest->ucFlags83 & 3) != 1)
            fEndParameter = fNextActionParameter;
    }
    float fDistance;
    if (fEndParameter > afParameter)
        fDistance = spPath->ComputeDistanceBetweenParameters(afParameter, fEndParameter);
    else
        fDistance = 0.0f;
    if (!spPath->bIncompletePath && !spPath->bRequestGoalUnused && !((spRequest->ucFlags82 & 2) > 0) &&
        spPath->iLastLoadedVirtualNodeIndex == spPath->VirtualPathingNodes.size - 1) {
        const BSPathingNode *pLast = spPath->GetLastNode();
        NiPoint3A delta;
        delta.x = pLast->Location.x - spRequest->StartLocation.x;
        delta.y = pLast->Location.y - spRequest->StartLocation.y;
        delta.z = pLast->Location.z - spRequest->StartLocation.z;
        if (fabsf(delta.z) < spRequest->fGoalHalfHeight)
            fDistance += sqrtf(delta.y * delta.y + delta.x * delta.x);
        else
            fDistance += _mm_cvtss_f32(Length3(delta.vector()));
    }
    return fDistance;
}
}   // namespace ns_MovementAgentPathFollowerStandard_ComputeDistanceToCurrentGoal

// @f4 0x14250a4e0  bspathfinding/MovementAgentPathFollowerStandard.cpp:2348
namespace ns_MovementAgentPathFollowerStandard_ComputePointOnGoalRadiusParameter {
extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

struct BSPathingNode {
  NiPoint3 Location;
  char pad0c[0x2b - 0xc];
  unsigned char ucFlags;
  char pad2c[0x48 - 0x2c];
};

class BSPathingSolution {
public:
  bool FindPointOnPathOnCylinder(const NiPoint3 &arCylinderCenter, float afCylinderRadius,
                                 float afCylinderHalfHeight, float afCurrentParameter,
                                 bool abForward, float &arfNewSplineT, NiPoint3 &arNewPoint,
                                 float afTolerance);
  unsigned GetNumNodes() const { return uiNodeCount; }
  const BSPathingNode *GetFirstNode() const { return uiNodeCount ? pNodes : 0; }
  const BSPathingNode *GetLastNode() const { return uiNodeCount == 0 ? 0 : &pNodes[uiNodeCount - 1]; }

  char pad00[0x90];
  BSPathingNode *pNodes;
  unsigned uiCapacity;
  unsigned pad9c;
  unsigned uiNodeCount;
};

class BSPathingRequest {
public:
  char pad00[0x88];
  float fGoalHalfHeight;
};

class BSNavmeshMath {
public:
  static float SqrLengthFromVerticalSegment(const NiPoint3 &arPoint, const NiPoint3 &arSegmentMidPoint,
                                            float afSegmentHalfHeight);
};

template <class T> class BSTSmartPointer {
public:
  T *pPtr;
  operator T *() const { return pPtr; }
  T *operator->() const { return pPtr; }
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  char pad08[0x20];
};
class IMovementQueryPathFollowing {
public:
  virtual ~IMovementQueryPathFollowing();
  virtual void Query01() const;
  virtual void Query02() const;
  virtual void Query03() const;
  virtual void Query04() const;
  virtual void Query05() const;
  virtual void Query06() const;
  virtual void Query07() const;
  virtual bool GetGoalLocation(NiPoint3 &arGoalLocation, float &arfGoalRadius) const = 0;
};

class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementQueryPathFollowing {
public:
  char pad30[0x1b0 - 0x30];
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spPath;

private:
  float ComputePointOnGoalRadiusParameter() const;
};

// src: PC_PDB_2019 0x14250a4e0
float MovementAgentPathFollowerStandard::ComputePointOnGoalRadiusParameter() const {
  float fpointOnRadiusParameter = 0.0f;
  if (spPath && spRequest) {
    float flastParameter = (float)(spPath->GetNumNodes() - 1);
    float fdistFromLastNodeToPointOnRadius = 10.0f;
    NiPoint3 goalLocation;
    if (GetGoalLocation(goalLocation, fdistFromLastNodeToPointOnRadius) &&
        fdistFromLastNodeToPointOnRadius > 0.0f) {
      NiPoint3 ignorePoint3(NiPoint3_ZERO);
      fdistFromLastNodeToPointOnRadius -= 1.0f;
      float fhalfHeight = 0.0f;
      if (!(spPath->GetLastNode()->ucFlags & 0x10))
        fhalfHeight = spRequest->fGoalHalfHeight;
      if (!spPath->FindPointOnPathOnCylinder(goalLocation, fdistFromLastNodeToPointOnRadius, fhalfHeight,
                                             flastParameter, false, fpointOnRadiusParameter,
                                             ignorePoint3, 1.0f)) {
        if (BSNavmeshMath::SqrLengthFromVerticalSegment(spPath->GetFirstNode()->Location, goalLocation,
                                                        fhalfHeight) <
            fdistFromLastNodeToPointOnRadius * fdistFromLastNodeToPointOnRadius)
          fpointOnRadiusParameter = 0.0f;
        else
          fpointOnRadiusParameter = flastParameter;
      }
    }
  }
  return fpointOnRadiusParameter;
}
}   // namespace ns_MovementAgentPathFollowerStandard_ComputePointOnGoalRadiusParameter

// @f4 0x14250aeb0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1921
namespace ns_MovementAgentPathFollowerStandard_ResetLastMovementEuler {
struct MovementAgentPathFollowerStandard;
struct IMovementState;

struct MovementAgentPathFollowerStandard
{
    uint8_t pad0[0x10];
    IMovementState* pMovementState; // +0x10
    uint8_t pad18[0x160];
    float LastMovementEuler_z; // +0x178
    void ResetLastMovementEuler();
};

struct IMovementState
{
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void* DoGetEulerAngles(void*);
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void* DoGetMovementRotation(void*, float);
};

struct StackObj30
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

struct StackObj20
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
unsigned char IMovementState_RequestedMoving(void*);
float fmodf_2(float, float);

void MovementAgentPathFollowerStandard::ResetLastMovementEuler()
{
    StackObj20 movementRotation_BS;
    StackObj30 actorRotation_WS;
    IMovementState* value = pMovementState;
    movementRotation_BS.m0 = NiPoint3_ZERO;
    movementRotation_BS.m4 = NiPoint3_ZERO_y;
    movementRotation_BS.m8 = NiPoint3_ZERO_z;
    actorRotation_WS.m0 = NiPoint3_ZERO;
    actorRotation_WS.m4 = NiPoint3_ZERO_y;
    actorRotation_WS.m8 = NiPoint3_ZERO_z;
    value->DoGetMovementRotation(&movementRotation_BS, NiPoint3_ZERO);
    pMovementState->DoGetEulerAngles(&actorRotation_WS);
    unsigned char result3 = IMovementState_RequestedMoving(pMovementState);
    float value5;
    if (result3 != 0)
    {
        value5 = movementRotation_BS.m8;
    }
    else
    {
        value5 = 0.0f;
    }
    LastMovementEuler_z = value5 + actorRotation_WS.m8;
    if ((value5 + actorRotation_WS.m8) > 3.1415927f)
    {
        float result4 = fmodf_2((value5 + actorRotation_WS.m8) - -3.1415927f, 6.2831855f);
        LastMovementEuler_z = result4 - 3.1415927f;
        return;
    }
    if ((value5 + actorRotation_WS.m8) < -3.1415927f)
    {
        float result5 = fmodf_2((value5 + actorRotation_WS.m8) - -3.1415927f, 6.2831855f);
        LastMovementEuler_z = result5 + 3.1415927f;
    }
}
}   // namespace ns_MovementAgentPathFollowerStandard_ResetLastMovementEuler
