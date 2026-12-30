// Functions of game/ai/animation/ActorAnimationChannels in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSPathingLocation.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/hkbBlendCurveUtils.h"
#include "Actor.h"

// @f4 0x140f627f0  game/ai/animation/ActorAnimationChannels.cpp:94
namespace ns_ActorSpeedChannel_Actor_float_operator_call {
extern const float real_40a00000;
template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
public:
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head;
  Page **appendLink;
  Page *tail;
  Page *freePages;
  T *back;
  T *front;
  unsigned count;
  BSTObjectArena()
      : head(0), appendLink(&head), tail(0), freePages(0), back(0), front(0), count(0) {}
  ~BSTObjectArena() throw();
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const void *arEventName);
  virtual void ModifyInitialAnimationStateImpl(bool abFlag);
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual bool SetupAnimEventSinks(const void *aspGraph);
  virtual void unresolved_vfunc_7();
  virtual bool InitializeAnimationGraphVariables(const void *aspGraph) const;
  virtual bool CreateAnimationChannels(void *arChannels);
  virtual void DoFailedToLoadGraph() const;
  virtual void PostCreateAnimationGraphManager(void *aspManager);
  virtual bool ShouldUpdateAnimation() const;
  virtual void PostChangeAnimationManager(const void *aspOld, const void *aspNew);
  virtual unsigned int GetGraphVariableCacheSize() const;
  virtual void unresolved_vfunc_15();
  virtual void PostUpdateAnimationGraphManager(const void *aspManager) const;
  virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool &arOut) const;
};

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed { RequestedSpeed(float); float fSpeed; };
struct GraphSpeedInput { float fSpeed; };
struct AnimationStateAdjustment;
enum GraphSpeedInputResponse { NoResponse };
}
using namespace AnimationSpeedInformationTypes;
typedef BSTObjectArena<AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> AdjustmentArena;
enum DEFAULT_OBJECT { MovementStart = 0x5e, MovementStop = 0x5f };
class AIProcess {
public:
    void GetLastQueuedAnimationGraphAdjustments(AdjustmentArena&);
    void QueueAnimationGraphAdjustments(const AdjustmentArena&);
    void QueueAnimationAction(const DEFAULT_OBJECT&);
};
class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder {};
class Actor : public TESObjectREFR {
public:
    char actorComponents[0x300-0x50];
    AIProcess* pCurrentProcess;
    void QueueAnimationAction(const DEFAULT_OBJECT& action) const { if (pCurrentProcess) pCurrentProcess->QueueAnimationAction(action); }
    bool GetFreezeGraphLocomotionChannel() const;
    bool GetFreezeGraphLocomotionEvents() const;
    float GetDesiredSpeed() const;
};
extern float Actor_GetDirection(const Actor* actor);
class AnimationSpeedContour {
public:
    virtual ~AnimationSpeedContour();
    long refCount;
    GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirection(const RequestedSpeed&, float, const AdjustmentArena&, GraphSpeedInput&, AdjustmentArena&) const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* pObject;
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* object = pObject;
        if (object && !_InterlockedDecrement(&object->refCount))
            delete object;
    }
    T* operator->() const { return pObject; }
};
namespace BGSAnimationSystemUtils { bool UseSpeedContoursForMovementCalculations(const Actor&); }
namespace AnimationSystemUtils { bool GetActiveContourFromHolder(const IAnimationGraphManagerHolder&, BSTSmartPointer<AnimationSpeedContour>&); }
extern void AnimationSpeedInformationTypes_GraphSpeedInput_ctor(GraphSpeedInput*);
template<class T, class V> class ActorSpeedChannel {
    V LastSpeed;
    float fScale;
protected:
    void operator()(const BSFixedString&, bool, const T&, V&) throw();
};

// src: PC_PDB_2019 0x140f627f0
template<> void ActorSpeedChannel<Actor,float>::operator()(const BSFixedString&, bool abAllowEventQueuesC, const Actor& arActorC, float& arfVal) throw()
{
    bool bfreezeSpeed = false;
    arActorC.GetGraphVariableImpl(4, bfreezeSpeed);
    if (arActorC.GetFreezeGraphLocomotionChannel() || bfreezeSpeed) {
        arfVal = LastSpeed;
        return;
    }
    arfVal = arActorC.GetDesiredSpeed() / fScale;
    BSTSmartPointer<AnimationSpeedContour> spcontour;
    if (BGSAnimationSystemUtils::UseSpeedContoursForMovementCalculations(arActorC) && arfVal >= real_40a00000 &&
        AnimationSystemUtils::GetActiveContourFromHolder(arActorC, spcontour)) {
        AdjustmentArena lastAdjustmentA;
        if (arActorC.pCurrentProcess) arActorC.pCurrentProcess->GetLastQueuedAnimationGraphAdjustments(lastAdjustmentA);
        GraphSpeedInput graphInput;
        AnimationSpeedInformationTypes_GraphSpeedInput_ctor(&graphInput);
        AdjustmentArena adjustmentA;
        if (spcontour->GetGraphSpeedForRequestedSpeedAndDirection(RequestedSpeed(arfVal), Actor_GetDirection(&arActorC), lastAdjustmentA, graphInput, adjustmentA) != NoResponse) {
            if (abAllowEventQueuesC && arActorC.pCurrentProcess) arActorC.pCurrentProcess->QueueAnimationGraphAdjustments(adjustmentA);
            arfVal = graphInput.fSpeed;
        }
    }
    if (abAllowEventQueuesC) {
        if (LastSpeed < real_40a00000 && arfVal >= real_40a00000) {
            arActorC.QueueAnimationAction(MovementStart);
        } else if (LastSpeed >= real_40a00000 && arfVal < real_40a00000 && !arActorC.GetFreezeGraphLocomotionEvents()) {
            arActorC.QueueAnimationAction(MovementStop);
        }
    }
    LastSpeed = arfVal;
}
}   // namespace ns_ActorSpeedChannel_Actor_float_operator_call

// @f4 0x140f62b40  game/ai/animation/ActorAnimationChannels.cpp:173
namespace ns_ActorTurnDeltaChannel_Actor_float_operator_call {
// src: PDB 1.10.155 (class BSFixedString)

// src: PDB 1.10.155 (enumeration DEFAULT_OBJECT: the enumerators this function passes)
enum DEFAULT_OBJECT
{
    DO_ACTION_TURN_RIGHT = 0x60,
    DO_ACTION_TURN_LEFT = 0x61,
    DO_ACTION_TURN_STOP = 0x62
};

// src: PC_PDB_2019 0x140e39300 (QueueAnimationAction); src: PDB 1.10.155 (class, member and its parameter)
class AIProcess
{
public:
    void QueueAnimationAction(const DEFAULT_OBJECT& arAction);
};


// src: PDB 1.10.155 (struct IMovementState: the virtual functions up to DoGetRotationSpeed in the PDB's order; the size, 0x8)
struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation&) const;
    virtual void DoGetLocation(NiPoint3&) const;
    virtual void DoGetEulerAngles(NiPoint3&) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const;
};

// src: PDB 1.10.155 (class ActorState: base, bit-field members; the size, 0x10)
class ActorState : public IMovementState
{
public:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, int& arOut) const;

    bool GetFreezeGraphLocomotionChannel() const;
    // inline forwarder: the action is bound to a temporary before the process check (PDB: no named local for it)
    void QueueAnimationAction(const DEFAULT_OBJECT& aeAction) const
    {
        if (pCurrentProcess)
            pCurrentProcess->QueueAnimationAction(aeAction);
    }  // src: PC_PDB_2019 0x140db79c0
    float GetDirection();                          // src: PC_PDB_2019 0x140db8860
    float GetDesiredSpeed() const;                 // src: PC_PDB_2019 0x140db8820

    uint8_t unknown138[0x1c8];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x188];
};

// a .data global with no name in the shared map (src: PDB 1.10.155)
extern const float DEG_1_ActorAnimationChannels;                      // Movement::Constants::DEG_1
static const float fSmallAngleSpeedS_ActorAnimationChannels = DEG_1_ActorAnimationChannels;     // Movement::Constants::fSmallAngleSpeedS
extern const float RAD_TO_DEG_ActorAnimationChannels;   // RAD_TO_DEG
extern const float DEG_TO_RAD_ActorAnimationChannels;   // DEG_TO_RAD

// src: PDB 1.10.155 (class template and its member); the store of the result is the member LastTurnDelta
template <class TActor, class TValue>
class ActorTurnDeltaChannel
{
public:
    TValue LastTurnDelta;  // 00

protected:
    void operator()(const BSFixedString& __formal, const bool abAllowEventQueuesC, const TActor& arActorC,
                    TValue& arfVal);
};

// src: PC_PDB_2019 0x140f62b40
template <>
void ActorTurnDeltaChannel<Actor, float>::operator()(const BSFixedString& __formal, const bool abAllowEventQueuesC,
                                                     const Actor& arActorC, float& arfVal)
{
    bool bfreezeRotation = false;
    arActorC.GetGraphVariableImpl(3, bfreezeRotation);
    if (arActorC.GetFreezeGraphLocomotionChannel() || bfreezeRotation)
    {
        arfVal = LastTurnDelta;
    }
    else
    {
        NiPoint3 currentRotationSpeed;
        arActorC.DoGetRotationSpeed(currentRotationSpeed);
        arfVal = -(RAD_TO_DEG_ActorAnimationChannels * currentRotationSpeed.z);
        if (fabsf(arfVal) < fSmallAngleSpeedS_ActorAnimationChannels)
            arfVal = 0.0f;

        float fLastTurnDelta = fabsf(LastTurnDelta) * DEG_TO_RAD_ActorAnimationChannels;
        float fTurnDelta = fabsf(arfVal) * DEG_TO_RAD_ActorAnimationChannels;
        if (abAllowEventQueuesC)
        {
            if (fLastTurnDelta >= fSmallAngleSpeedS_ActorAnimationChannels && fTurnDelta < fSmallAngleSpeedS_ActorAnimationChannels)
            {
                arActorC.QueueAnimationAction(DO_ACTION_TURN_STOP);
            }
            else if ((fLastTurnDelta < fSmallAngleSpeedS_ActorAnimationChannels && fTurnDelta >= fSmallAngleSpeedS_ActorAnimationChannels)
                     || (fLastTurnDelta >= fSmallAngleSpeedS_ActorAnimationChannels && fTurnDelta >= fSmallAngleSpeedS_ActorAnimationChannels && LastTurnDelta * arfVal < 0.0f))
            {
                arActorC.QueueAnimationAction(arfVal > 0.0f ? DO_ACTION_TURN_LEFT : DO_ACTION_TURN_RIGHT);
            }
        }
        LastTurnDelta = arfVal;
    }
}
}   // namespace ns_ActorTurnDeltaChannel_Actor_float_operator_call

// @f4 0x140f63440  game/ai/animation/ActorAnimationChannels.cpp:444
extern float appTimer_fDelta;
extern const float real_3f800000;


namespace MovementUtils
{
    float QuadraticSmoothing(float afLast, float afSpeed, float afTarget, float afTargetSpeed, float afDeltaTime,
                             float afMaxAccel, float afMaxSpeed, float afScale, float afThreshold);
}

namespace
{
// src: PC_PDB_2019 0x140f63440
float RotationSpeedQuadraticSmoother(float afLastVal, float afCurrentVal, float& arfZeroOutValStart,
                                    float& arfZeroOutTime, float aMaxSpeedC, float aMaxAccelC,
                                    float aBlendOutTimeC)
{
    const float fDeltaTime = appTimer_fDelta;
    const float fEpsilon = FLT_EPSILON;
    const float fSpeed = fDeltaTime > fEpsilon ? (afCurrentVal - afLastVal) / fDeltaTime : 0.0f;

    if (!(fabsf(afCurrentVal) >= 1.0f))
    {
        if (fabsf(afLastVal) >= 1.0f)
        {
            if (fEpsilon >= arfZeroOutTime)
                arfZeroOutValStart = afLastVal;
            arfZeroOutTime += fDeltaTime;

            float fT;
            if (aBlendOutTimeC > 0.0f)
            {
                fT = arfZeroOutTime / aBlendOutTimeC;
                if (fT > 1.0f)
                    fT = 1.0f;
                else if (!(fT >= 0.0f))
                    fT = 0.0f;
            }
            else
            {
                fT = 0.0f;
            }
            // Q14: use the game's unit constant so it reloads after the curve call.
            return (real_3f800000 - hkbBlendCurveUtils::evaluateBlendCurve(0, fT)) * arfZeroOutValStart;
        }
        return afCurrentVal;
    }
    arfZeroOutTime = 0.0f;
    return MovementUtils::QuadraticSmoothing(afLastVal, fSpeed, afCurrentVal, 0.0f, fDeltaTime, aMaxAccelC,
                                             aMaxSpeedC, 1.0f, aMaxSpeedC * 0.01f);
}
}

// @f4 0x140f639f0  game/ai/animation/ActorAnimationChannels.cpp:610
namespace ns_PlayerDirectionSmoothedChannel_Actor_float_operator_call {

namespace MovementUtils
{
    float QuadraticSmoothing(float, float, float, float, float, float, float, float, float);  // src: PC_PDB_2019 0x1424ebff0
}

extern "C" float fmodf_2(float, float);  // fmodf

extern const float real_3f800000;      // 1.0
extern const float real_34000000;      // minimum timer step
extern const float real_3a83126f;      // 0.001
extern const float real_3c23d70a;      // 0.01
extern const float real_3f000000;      // 0.5
extern const float real_bf800000;      // -1.0
extern const float real_3dcccccd;      // 0.1
extern float TWOPI_ActorAnimationChannels;            // TWOPI
extern float fDirectionSmoothedMaxSpeedSC_uValue_str;            // max speed setting
extern float fDirectionSmoothedAccelerationSC_uValue_str;            // acceleration setting
extern float appTimer_fDelta;            // frame delta time

template <class T, class U>
class PlayerDirectionSmoothedChannel
{
protected:
    float LastDirection;
    void operator()(BSFixedString const&, bool, Actor const&, float&);
};

// src: PC_PDB_2019 0x140f639f0
// Wraps an actor's facing direction into one turn, then smooths the change
// in facing angle into the animation variable.
void PlayerDirectionSmoothedChannel<Actor, float>::operator()(
    BSFixedString const&, bool, Actor const& arActorC, float& arfVariableToSet)
{
    float direction = arActorC.GetDirection();
    float twoPi = TWOPI_ActorAnimationChannels;
    float wrapped = direction;
    if (twoPi >= 0.0f)
    {
        if (direction > twoPi)
            wrapped = fmodf_2(direction, twoPi);
        else if (direction < 0.0f)
            wrapped = fmodf_2(direction, twoPi) + twoPi;
    }

    float lastDirection = LastDirection;
    float normalized = wrapped / twoPi;
    float one = real_3f800000;
    if (fabsf(normalized - lastDirection) > real_3f000000)
    {
        if (lastDirection < normalized)
            normalized += real_bf800000;
        else
            normalized += one;
    }

    float fDelta = appTimer_fDelta;
    float velocity;
    if (fDelta > real_34000000)
        velocity = (normalized - lastDirection) / fDelta;
    else
        velocity = 0.0f;

    float smoothed = MovementUtils::QuadraticSmoothing(
        lastDirection, velocity, normalized, 0.0f, fDelta,
        real_3dcccccd, fDirectionSmoothedAccelerationSC_uValue_str, real_3a83126f,
        real_3c23d70a * fDirectionSmoothedMaxSpeedSC_uValue_str);

    arfVariableToSet = smoothed;
    if (smoothed > one)
        arfVariableToSet = fmodf_2(smoothed, one);
    else if (smoothed < 0.0f)
        arfVariableToSet = fmodf_2(smoothed, one) + one;
    LastDirection = arfVariableToSet;
}
}   // namespace ns_PlayerDirectionSmoothedChannel_Actor_float_operator_call

// @f4 0x140f63bb0  game/ai/animation/ActorAnimationChannels.cpp:655
namespace ns_PlayerControllerXSumChannel_Actor_float_operator_call {
class IAnimationGraphManagerHolder {
public:
    virtual void Unk00(); virtual void NotifyAnimationGraphImpl(); virtual void EventSuccessfullyProcessed(); virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl(); virtual void SetAnimationGraphManagerImpl(); virtual void PopulateGraphNodesToTarget(); virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables(); virtual void SetupAnimEventSinks(); virtual void DoFailedToLoadGraph(); virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager(); virtual void PostChangeAnimationManager(); virtual void ShouldUpdateAnimation(); virtual void GetGraphVariableCacheSize();
    virtual void Unk16();
    virtual bool GetGraphVariableCacheBool(uint32_t auiIndex, bool& abValue) const;
};

class Actor {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    IAnimationGraphManagerHolder AnimGraphHolder;   // 48
    uint8_t unk50[0x134 - 0x50];
    uint32_t uiStateFlags;                          // 134
    uint32_t GetSitSleepState() const { return (uiStateFlags >> 14) & 0xf; }
};

class PlayerControls {
public:
    uint8_t unk00[0x4c];
    float fLookSpeed;   // 4c
};

extern float fControllerXSpeedSC_uValue_str;
extern float appTimer_fDelta;
extern float fControllerIronSightMultSC_uValue_str;
extern float fControllerXMaxSC_uValue_str;
extern float fControllerXOffsetSC_uValue_str;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;

template <class T, class V>
class PlayerControllerXSumChannel {
public:
    void operator()(const BSFixedString&, bool arActorC, const T& arfVariableToSet, V& abacceptInput);
    V XSum;
};

// src: PC_PDB_2019 0x140f63bb0
template <>
void PlayerControllerXSumChannel<Actor, float>::operator()(const BSFixedString&, bool arActorC, const Actor& arfVariableToSet, float& abacceptInput) {
    bool bValue = false;
    arfVariableToSet.AnimGraphHolder.GetGraphVariableCacheBool(0xf, bValue);
    if (bValue) {
        float fDelta = appTimer_fDelta * fControllerXSpeedSC_uValue_str;
        if (arfVariableToSet.GetSitSleepState() == 6 || arfVariableToSet.GetSitSleepState() == 8)
            fDelta *= fControllerIronSightMultSC_uValue_str;
        XSum += fDelta * BSTSingletonSDMBase_pinstanceS_PlayerControls->fLookSpeed;
        float fMax = fControllerXMaxSC_uValue_str;
        float fMin = -fMax;
        if (XSum > fMax)
            XSum = fMax;
        else if (XSum < fMin)
            XSum = fMin;
    } else {
        XSum = 0.0f;
    }
    abacceptInput = fControllerXOffsetSC_uValue_str + XSum;
}
}   // namespace ns_PlayerControllerXSumChannel_Actor_float_operator_call

// @f4 0x140f63ca0  game/ai/animation/ActorAnimationChannels.cpp:690
namespace ns_PlayerControllerYSumChannel_Actor_float_operator_call {
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void Unk10();
    virtual bool GetGraphVariableBool(uint32_t id, bool& value);
};

struct Actor {
    IAnimationGraphManagerHolder* GetGraphHolder()
    {
        return reinterpret_cast<IAnimationGraphManagerHolder*>(reinterpret_cast<uint8_t*>(this) + 0x48);
    }
    uint32_t GetState() const { return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x134) >> 14) & 0xF; }
};

struct FrameTimer {
    float GetDelta() const { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + 0x50); }
};

extern float fControllerYSpeedSC_uValue_str;
extern float appTimer_fDelta;
extern float fPitchSpeedRatioSC_uValue_str;
extern float fControllerIronSightMultSC_uValue_str;
extern float fControllerYMaxSC_uValue_str;
extern float fControllerYOffsetSC_uValue_str;
extern FrameTimer* BSTSingletonSDMBase_pinstanceS_PlayerControls;

// Drains the value over the frame while the graph flag is set (faster in states 6 and 8), clamps it to
// +/- the limit, clears it otherwise, and writes the offset value to result.
void PlayerControllerYSumChannel_Actor_float_operator_call(float* value, void*, void*, Actor* arActorC, float* arfVariableToSet)
{
    bool active = false;
    arActorC->GetGraphHolder()->GetGraphVariableBool(0xF, active);
    if (active) {
        float rate = appTimer_fDelta * fControllerYSpeedSC_uValue_str * fPitchSpeedRatioSC_uValue_str;
        if (arActorC->GetState() == 6 || arActorC->GetState() == 8)
            rate *= fControllerIronSightMultSC_uValue_str;
        *value -= rate * BSTSingletonSDMBase_pinstanceS_PlayerControls->GetDelta();
        float maximum = fControllerYMaxSC_uValue_str;
        float minimum = -maximum;
        if (*value > maximum)
            *value = maximum;
        else if (*value < minimum)
            *value = minimum;
    } else {
        *value = 0.0f;
    }
    *arfVariableToSet = fControllerYOffsetSC_uValue_str + *value;
}
}   // namespace ns_PlayerControllerYSumChannel_Actor_float_operator_call
