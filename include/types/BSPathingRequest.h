// BSPathingRequest: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "NiPointer.h"
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/BSPathingSearchParameters.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingRestrictions.h"
#include "types/BSPathingStart.h"
#include "types/MeanderSettingsData.h"
#include "types/MovementActorAvoidanceParameters.h"

struct BSPathSmootherRayCastParams;
class BSPathingActorAttributes;
class BSPathingGoal;
class BSPathingLocation;
class BSPathingStart;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IDebugText;
class IPathBuilderTracker;
class MovementActorAvoidanceParameters;
class NiPoint3;

class BSPathingAvoidNodeArray;
struct BSPathingFaceTarget;
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest *) const;
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText *) const;
    virtual bool UpdateRequest();
    static unsigned int GetClassType();
    bool QRequiresHavok() const;
    bool QAllowUnattachedCell() const;
    void SetOrigin(const BSPathingLocation &);
    void SetDestination(const BSPathingLocation &);
    float GetActorRadius() const;
    void SetGoalAngleToFace(float, float);
    void SetGoalPointToFace(const NiPoint3 &, float);
    void SetNormalizedSpeedAtGoal(float);
    float QNormalizedSpeedAtGoal() const;
    void SetStartsMoving(bool);
    void RemoveAvoidNodes(int);
    void SetTraversalFlags(const unsigned char);
    bool GetAllowIncompletePath() const;
    void SetAllowIncompletePath(bool);
    bool GetCanWalk() const;
    bool GetCanSwim() const;
    bool GetCanFly() const;
    void SetInitialPathHeading(float);
    MovementActorAvoidanceParameters &QActorAvoidanceParameters();
    const MovementActorAvoidanceParameters &QActorAvoidanceParameters() const;
    BSPathingActorAttributes &QActorAttributes();
    const BSPathingActorAttributes &QActorAttributes() const;
    void SetActorAvoidanceParametersAllActors();
    void SetActorAvoidanceParametersNoActor();
    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int);
    const BSPathingStart &QStart() const;
    const BSPathingGoal &QGoal() const;
    void GetSmoothingParameters(BSPathSmootherRayCastParams &) const;
    IPathBuilderTracker &GetPathBuilderTracker() const;
    bool IsValid() const;
    bool GetLargeCreature() const;
    void AddOptionalStart(const BSPathingLocation &, bool, float, const bool);

    BSPathingStart Start;   // 0x10
    BSPathingGoal Goal;   // 0x48
    BSPathingRestrictions Restrictions;   // 0x98
    BSPathingSearchParameters SearchParameters;   // 0xb0
    BSPathingActorAttributes ActorAttributes;   // 0xc0
    MovementActorAvoidanceParameters ActorAvoidanceParameters;   // 0xe0
    __declspec(align(8)) uint8_t spDefaultParameters[0x8];   // BSTSmartPointer<IMovementParameters,BSTSmartPointerIntrusiveRefCount>, 0x100
    MeanderSettingsData MeanderSettings;   // 0x108
    BSTArray<BSPathingStart,BSTArrayHeapAllocator> OptionalStartArray;   // 0x120
    bool bShouldMotionCorrectStartIdle;   // 0x138
    bool bRequiresPathStartIdle;   // 0x139
    bool bDisablePathEndIdle;   // 0x13a

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitSDM();
    static void KillSDM();
    void SetProcessSynchronously(bool);
    void SetMustQueue(bool);
    void SetNoDestination();
    BSPathingLocation &GetDestination();
    const BSPathingLocation &GetDestination() const;
    void SetActorRadius(float);
    void SetActorHeight(float);
    void SetActorFloatHeight(float);
    float GetGoalZDelta() const;
    void SetTargetRadius(float);
    const NiPoint3 &GetCenter() const;
    bool GetFaceTargetAtGoal() const;
    float GetGoalAngleToFace(float) const;
    void SetAvoidNodeArray(const NiPointer<BSPathingAvoidNodeArray> &);
    void SetUsePreferredPath(bool);
    bool GetSoftGoalRadius() const;
    void SetGoalHeightFixed(bool);
    void SetCantOpenDoors(bool);
    bool GetWaitIfPlayerWaits() const;
    void SetIgnoreSmoothingIfFails(bool);
    bool GetIgnoreLocks() const;
    unsigned short GetRetryCount() const;
    void SetFaceTarget(const BSPathingFaceTarget &);
    bool QAllowWarpOnConsecutiveFailure() const;
    void SetPathAsLargeCreature(bool);
};   // 0x140
