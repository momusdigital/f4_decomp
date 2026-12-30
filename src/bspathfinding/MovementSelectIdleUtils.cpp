// Functions of bspathfinding/MovementSelectIdleUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "shared/Position.h"
#include "Setting.h"
#include "shared/IMovementQueryPathFollowing.h"
#include "shared/IMovementPlayIdleResult.h"
#include "MemoryManager.h"
#include "NiPoint3A.h"
#include "types/MovementCorrection.h"
#include "types/IdleResultMovementData.h"

// @f4 0x1424f3b40  bspathfinding/MovementSelectIdleUtils.cpp:55
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IMovementPlayIdleResult_vftable[];
}

void IMovementPlayIdleResult_dtor(void* self)
{
    *(void**)self = IMovementPlayIdleResult_vftable;
}

// @f4 0x1424f3b60  bspathfinding/MovementSelectIdleUtils.cpp:60
class StubOwner {
public:
    void IMovementPlayIdleResult_SelectIdleResultIncRef(void* entry, int index);
};

// The entry slot needs no cleanup; the call is kept as a virtual-shaped hook.
void StubOwner::IMovementPlayIdleResult_SelectIdleResultIncRef(void* entry, int index)
{
    (void)entry;
    (void)index;
}

// @f4 0x1424f3b70  bspathfinding/MovementSelectIdleUtils.cpp:65
class IMovementPlayIdleResult;

unsigned int IMovementPlayIdleResult_SelectIdleResultDecRef(const IMovementPlayIdleResult*)
{
    return 1u;
}

// @f4 0x1424f3b80  bspathfinding/MovementSelectIdleUtils.cpp:80
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char ISelectIdleFilter_vftable[];
}

void ISelectIdleFilter_dtor(void* self)
{
    *(void**)self = ISelectIdleFilter_vftable;
}

// @f4 0x1424f3ba0  bspathfinding/MovementSelectIdleUtils.cpp:72
namespace ns_IMovementSelectIdle_PlayIdle {
extern char* BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS;  // a manager singleton

struct IMovementSelectIdle {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Run(void* first, void* second, void* third, void* context);
};

// Calls the object's fourth virtual function with its three arguments and the member at +0x28 of BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS.
void IMovementSelectIdle_PlayIdle(IMovementSelectIdle* object, void* aIdleFormIDC, void* arDynamicIdleNameC, void* arCorrectionC)
{
    object->Run(aIdleFormIDC, arDynamicIdleNameC, arCorrectionC, BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS + 0x28);
}
}   // namespace ns_IMovementSelectIdle_PlayIdle

// @f4 0x1424f3bd0  bspathfinding/MovementSelectIdleUtils.cpp:401
namespace ns_MovementSelectIdleUtils_PickPathStartIdle {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {};

struct IMovementState {
  virtual ~IMovementState();
  virtual void DoGetNumericID();
  virtual void DoGetPathingLocation();
  virtual void DoGetLocation(NiPoint3 &arLocation) const;
  virtual void DoGetRotation(NiPoint3 &arRotation) const;
};
struct __declspec(align(16)) IdleSelectionMovementData {
  char data[0xf0];
  IdleSelectionMovementData();
};

namespace MovementSelectIdleUtils {
class SelectClosestIdleToPath {
public:
  SelectClosestIdleToPath(const IMovementState &arState,
                          const IMovementQueryPathFollowing &arPathFollowing,
                          float afDeceleration, float afDistanceToGoal,
                          float afSpeedAtGoal, bool abIdleRequired,
                          bool abShouldApplyMotionCorrection)
      : pState(&arState), pPathFollowing(&arPathFollowing),
        fDeceleration(afDeceleration), fDistanceToGoal(afDistanceToGoal),
        fSpeedAtGoal(afSpeedAtGoal), bIdleRequired(abIdleRequired),
        bShouldApplyMotionCorrection(abShouldApplyMotionCorrection) {}
  virtual void Filter();
  const IMovementState *pState;
  const IMovementQueryPathFollowing *pPathFollowing;
  float fDeceleration, fDistanceToGoal, fSpeedAtGoal;
  bool bIdleRequired, bShouldApplyMotionCorrection;
};

class PathStartIdleSelector {
public:
  PathStartIdleSelector(const IMovementState &arState,
                        const IMovementQueryPathFollowing &arPathFollowing,
                        float afTargetSpeed, float afDistanceToGoal)
      : pState(&arState), pPathFollowing(&arPathFollowing) {
    pState->DoGetLocation(StartLocation);
    pState->DoGetRotation(StartRotation);
    fTargetSpeed = afTargetSpeed;
    fDistanceToGoal = afDistanceToGoal;
  }
  bool BuildSelectionData(IdleSelectionMovementData &arRetData);
  bool BuildCorrectionData(const IdleResultMovementData &arResultData,
                           MovementCorrection &arOutCorrection);
  const IMovementState *pState;
  const IMovementQueryPathFollowing *pPathFollowing;
  NiPoint3A StartLocation;
  NiPoint3A StartRotation;
  float fTargetSpeed, fDistanceToGoal;
};
} // namespace MovementSelectIdleUtils

class IMovementSelectIdle {
public:
  virtual ~IMovementSelectIdle();
  virtual bool SelectIdle(const IdleSelectionMovementData &arData,
                          MovementSelectIdleUtils::SelectClosestIdleToPath &arFilter,
                          IdleResultMovementData &arOut);
  virtual void RetrieveIdleData();
  virtual void PlayIdle();
  virtual void StopIdle();
  virtual void FlushIdle();
};

namespace MovementSelectIdleUtils {
// src: PC_PDB_2019 0x1424f3bd0
bool PickPathStartIdle(const IMovementState &arState,
                       IMovementSelectIdle &arSelectIdleInterface,
                       const IMovementQueryPathFollowing &arPathFollowingInterface,
                       float afDesiredSpeeed, float afDeceleration,
                       float afDistanceToGoal, float afSpeedAtGoal,
                       bool abShouldApplyMotionCorrection,
                       IdleResultMovementData &arOutIdleData,
                       MovementCorrection &arOutCorrection,
                       bool abIdleRequired) {
  PathStartIdleSelector selector(arState, arPathFollowingInterface,
                                 afDesiredSpeeed, afDistanceToGoal);
  IdleSelectionMovementData selectIdleData;
  bool bResult = false;
  if (selector.BuildSelectionData(selectIdleData)) {
    SelectClosestIdleToPath filter(arState, arPathFollowingInterface,
                                   afDeceleration, afDistanceToGoal,
                                   afSpeedAtGoal, abIdleRequired,
                                   abShouldApplyMotionCorrection);
    if (arSelectIdleInterface.SelectIdle(selectIdleData, filter, arOutIdleData)) {
      bResult = !abShouldApplyMotionCorrection ||
                selector.BuildCorrectionData(arOutIdleData, arOutCorrection);
      if (!bResult)
        arSelectIdleInterface.FlushIdle();
    }
  }
  return bResult;
}
} // namespace MovementSelectIdleUtils
}   // namespace ns_MovementSelectIdleUtils_PickPathStartIdle

// @f4 0x1424f3d30  bspathfinding/MovementSelectIdleUtils.cpp:653
namespace ns_MovementSelectIdleUtils_PickLargeDeltaWithPathIdle {
extern __m128 DirectX_g_XMInfinity;
extern float real_3f800000;
extern float fTweeningMaxPercentSpeedDeltaSC_uValue_str;

bool MovementUtils_ComputeSpeedForDistanceAndTargetSpeed(float distance, float speed, float speedFactor, float targetSpeed, float adjustment, float& outA, float& outB, bool flag);

struct ObjectA;
struct ObjectB;
struct ObjectC;

struct IMovementSelectIdle
{
    virtual void unk00();
    virtual bool SelectIdle(void* data, void* selection, void* result);
};

struct IdleResultMovementData
{
    float position[3];
    uint32_t unk0c;
    uint8_t unk10[0x20];
    float velocity[3];
    uint32_t unk3c;
};

namespace MovementSelectIdleUtils
{
    // src: PC_PDB_2019 MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData
    struct SelectClosestIdleToMovementSelectionData
    {
        virtual void unk00();
        virtual bool SelectIdle();

        ObjectC* rIdleSelectionMovementDataC;
        ObjectA* rStateC;
        ObjectB* pPathFollowingInterfaceC;
        float fDistanceToGoalC;
        bool bCheckFinalHeadingC;
        bool bCheckFinalMovementRotationC;
    };
}

static inline float Length(const float* values, __m128 mask)
{
    __m128 a = _mm_load_ps(values);
    __m128 sum = _mm_mul_ps(a, a);
    __m128 pair = _mm_shuffle_ps(sum, sum, 0x66);
    sum = _mm_add_ss(sum, pair);
    pair = _mm_shuffle_ps(pair, pair, 0x55);
    sum = _mm_add_ss(sum, pair);
    sum = _mm_shuffle_ps(sum, sum, 0x00);
    __m128 root = _mm_sqrt_ps(sum);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(mask, root), root));
}

static inline float ScaledLength(const float* values, __m128 mask)
{
    return Length(values, mask) * (real_3f800000 - fTweeningMaxPercentSpeedDeltaSC_uValue_str);
}

bool MovementSelectIdleUtils_PickLargeDeltaWithPathIdle(
    ObjectA* arStateC,
    IMovementSelectIdle& arSelectIdleInterface,
    ObjectB* arPathFollowingInterfaceC,
    ObjectC* arMovementDataC,
    float afDeceleration,
    float afDistanceToGoal,
    float afSpeedAtGoal,
    bool flag1,
    bool flag2,
    IdleResultMovementData& arResultData)
{
    MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData filter;
    filter.rIdleSelectionMovementDataC = arMovementDataC;
    filter.rStateC = arStateC;
    filter.pPathFollowingInterfaceC = arPathFollowingInterfaceC;
    filter.fDistanceToGoalC = afDistanceToGoal;
    filter.bCheckFinalHeadingC = flag1;
    filter.bCheckFinalMovementRotationC = flag2;

    bool accepted = arSelectIdleInterface.SelectIdle(arMovementDataC, &filter, &arResultData);
    if (accepted)
    {
        __m128 mask = _mm_load_ps(DirectX_g_XMInfinity.m128_f32);
        float lengthA = Length(&arResultData.position[0], mask);
        float outA = 0.0f;
        float threshold = ScaledLength(&arResultData.velocity[0], DirectX_g_XMInfinity);
        float adjusted = afDistanceToGoal - lengthA;
        float outB = threshold;
        MovementUtils_ComputeSpeedForDistanceAndTargetSpeed(afDeceleration, afDeceleration, threshold, afSpeedAtGoal, adjusted, outA, outB, true);
        accepted = outB >= threshold;
    }
    return accepted;
}
}   // namespace ns_MovementSelectIdleUtils_PickLargeDeltaWithPathIdle

// @f4 0x1424f4290  bspathfinding/MovementSelectIdleUtils.cpp:755
namespace ns_MovementSelectIdleUtils_PickAndPlayLargeDeltaWithoutPathIdle {
extern const float real_7f7fffff;
extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
extern const __m128 DirectX_g_XMInfinity;
template <unsigned i> static inline __m128 sum3(__m128 p) {
  __m128 rest = _mm_shuffle_ps(p, p, i);
  p = _mm_add_ss(p, rest);
  rest = _mm_shuffle_ps(rest, rest, 85);
  __m128 sum = _mm_add_ss(p, rest);
  return _mm_shuffle_ps(sum, sum, 0);
}
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  __forceinline void Normalize() {
    __m128 v = vector();
    __m128 len = _mm_sqrt_ps(sum3<0x99>(_mm_mul_ps(v, v)));
    set(_mm_and_ps(
        _mm_and_ps(_mm_div_ps(v, len), _mm_cmpneq_ps(len, _mm_setzero_ps())),
        _mm_cmpneq_ps(len, DirectX_g_XMInfinity)));
  }
  __m128 vector() const { return _mm_load_ps(&x); }
  void set(__m128 value) { _mm_store_ps(&x, value); }
};

struct CurrentMovementData {
  NiPoint3A MovementSpeed, RotationSpeed;
};
struct DesiredMovementData {
  NiPoint3A Position, Orientation, MovementSpeed, RotationSpeed;
};
struct IdleSelectionMovementData {
  int eType;
  CurrentMovementData CurrentMovement;
  DesiredMovementData DesiredMovement;
  float Speeds[28];
  bool bRequestQuickTurn;
};
struct IdleMovementData {
  NiPoint3A Translation, Rotation, StartVelocity, EndVelocity, StartRotSpeed,
      EndRotSpeed, AverageRotSpeed;
  NiPoint3A TranslationUntilAllowRotation, VelocityAtAllowRotation,
      RotSpeedAtAllowRotation;
  float fDuration, fTweenStart, fTweenEnd, fRotationTweenStart,
      fRotationTweenEnd, SyncAnimTimes[4];
  bool bUsesAllowRotation;
  IdleMovementData() throw();
};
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
};
class NiMatrix3 {
public:
  __m128 columns[3];
  __m128 rotate(__m128 a) const {
    return _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(a, a, 0), columns[0]),
                   _mm_mul_ps(_mm_shuffle_ps(a, a, 85), columns[1])),
        _mm_mul_ps(_mm_shuffle_ps(a, a, 170), columns[2]));
  }
};
struct IMovementState {
  void GetCCRotation(NiMatrix3 &) const;
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const = 0;
  virtual void DoGetPathingLocation(void *) const = 0;
  virtual void DoGetLocation(NiPoint3 &) const = 0;
};

class MovementCorrection {
public:
  int eCorrectionType;
  NiPoint3 Parameters[10];
  float fCorrectionStartTime, fCorrectionEndTime, fStartRotateTime,
      fEndRotateTime, fTotalTime;
  void SetupCorrectionFixedDelta(const IdleResultMovementData &,
                                 const NiPoint3 &, const NiPoint3 &);
  MovementCorrection();
  ~MovementCorrection();
};
extern const __m128 DirectX_g_XMInfinity;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
  T *ptr;
};
typedef BSTSmartPointer<IMovementPlayIdleResult,
                        BSTSmartPointerIntrusiveRefCount>
    IdleResultPtr;
struct MovementDefaults {
  void *arbitrators[5];
  IdleResultPtr idle;
};
extern MovementDefaults *BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS;

namespace MovementUtils {
void WrapEulerAngleVector(NiPoint3A &);
void ComputeRotationFromEulerAngles(float, float, float, NiMatrix3 &);
} // namespace MovementUtils

static inline __m128 magnitude(__m128 v) {
  __m128 len = _mm_sqrt_ps(sum3<0x66>(_mm_mul_ps(v, v)));
  return _mm_and_ps(len, _mm_cmpneq_ps(len, DirectX_g_XMInfinity));
}

template <unsigned int Align> struct BSTObjectArenaScrapAlignAlloc;
template <class T, class Allocator, unsigned Count> class BSTObjectArena;
typedef BSTObjectArena<IdleResultMovementData,
                       BSTObjectArenaScrapAlignAlloc<16>, 32>
    IdleResultArena;
struct ISelectIdleFilter {
public:
  virtual ~ISelectIdleFilter() {}
  virtual const IdleResultMovementData *operator()(const IdleResultArena &) = 0;
};
class IMovementSelectIdle {
public:
  virtual ~IMovementSelectIdle();
  virtual bool SelectIdle(const IdleSelectionMovementData &,
                          ISelectIdleFilter &, IdleResultMovementData &);
  enum MOVEMENT_IDLE_TYPE;
  virtual bool RetrieveIdleData(unsigned, const BSFixedString &,
                                const MOVEMENT_IDLE_TYPE &,
                                IdleMovementData &) const;
  virtual void PlayIdle(unsigned, const BSFixedString &,
                        const MovementCorrection &, const IdleResultPtr &);
};
namespace MovementSelectIdleUtils {
class SelectClosestIdleToMovementSelectionData : public ISelectIdleFilter {
public:
  const IdleSelectionMovementData &rIdleSelectionMovementDataC;
  const IMovementState &rStateC;
  const IMovementQueryPathFollowing *pPathFollowingInterfaceC;
  const float fDistanceToGoalC;
  const bool bCheckFinalHeadingC, bCheckFinalMovementRotationC;
  SelectClosestIdleToMovementSelectionData(
      const IdleSelectionMovementData &data, const IMovementState &state)
      : rIdleSelectionMovementDataC(data), rStateC(state),
        pPathFollowingInterfaceC(0), fDistanceToGoalC(real_7f7fffff),
        bCheckFinalHeadingC(false), bCheckFinalMovementRotationC(false) {}
  virtual const IdleResultMovementData *operator()(const IdleResultArena &);
};
// src: PC_PDB_2019 0x1424f4290
bool PickAndPlayLargeDeltaWithoutPathIdle(
    const IMovementState &arState, IMovementSelectIdle &arSelectIdleInterface,
    const IdleSelectionMovementData &arMovementData) throw() {
  IdleResultMovementData resultData;
  SelectClosestIdleToMovementSelectionData filter(arMovementData, arState);
  bool picked = false;
  if (arSelectIdleInterface.SelectIdle(arMovementData, filter, resultData)) {
    NiMatrix3 actorCCRot;
    arState.GetCCRotation(actorCCRot);
    NiPoint3A idleEndLoc;
    arState.DoGetLocation(idleEndLoc);
    const IdleMovementData &motion = resultData.MovementData;
    idleEndLoc.set(_mm_add_ps(actorCCRot.rotate(motion.Translation.vector()),
                              idleEndLoc.vector()));
    NiPoint3A orientationAngleCorrection;
    orientationAngleCorrection.set(
        _mm_sub_ps(arMovementData.DesiredMovement.Orientation.vector(),
                   motion.Rotation.vector()));
    MovementUtils::WrapEulerAngleVector(orientationAngleCorrection);
    orientationAngleCorrection.y = 0;
    NiMatrix3 desiredOrientationChange;
    MovementUtils::ComputeRotationFromEulerAngles(
        motion.Rotation.z, motion.Rotation.x, motion.Rotation.y,
        desiredOrientationChange);
    NiPoint3A desiredDirection;
    desiredDirection.set(desiredOrientationChange.rotate(
        arMovementData.DesiredMovement.MovementSpeed.vector()));
    desiredDirection.Normalize();
    float distance = _mm_cvtss_f32(magnitude(motion.Translation.vector()));
    desiredDirection.set(
        _mm_mul_ps(desiredDirection.vector(), _mm_set1_ps(distance)));
    MovementCorrection correction;
    NiPoint3A translation;
    translation.set(actorCCRot.rotate(
        _mm_sub_ps(desiredDirection.vector(), motion.Translation.vector())));
    correction.SetupCorrectionFixedDelta(resultData, translation,
                                         orientationAngleCorrection);
    arSelectIdleInterface.PlayIdle(resultData.IdleFormID,
                                   resultData.DynamicAnimationFilename,
                                   correction, BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS->idle);
    picked = true;
  }
  return picked;
}
} // namespace MovementSelectIdleUtils
}   // namespace ns_MovementSelectIdleUtils_PickAndPlayLargeDeltaWithoutPathIdle

// @f4 0x1424f4530  bspathfinding/MovementSelectIdleUtils.cpp:87
struct BSPathingStreamWrite {
    virtual void Write(void* value);
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void WriteValue(uint32_t value);
};

// Writes the object's member at +0xD0 (the stream's first virtual function) and its 32-bit value at +0xD8.
void IdleResultMovementData_Write(char* object, BSPathingStreamWrite& stream)
{
    stream.Write(object + 0xD0);
    stream.WriteValue(*reinterpret_cast<uint32_t*>(object + 0xD8));
}

// @f4 0x1424f4570  bspathfinding/MovementSelectIdleUtils.cpp:94
struct BSPathingStreamRead {
    virtual void Read(void* value);
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void ReadValue(void* value);
};

// Reads the object's member at +0xD0 (the stream's first virtual function) and its value at +0xD8 (the fifth).
void IdleResultMovementData_Read(char* object, BSPathingStreamRead& stream)
{
    stream.Read(object + 0xD0);
    stream.ReadValue(object + 0xD8);
}

// @f4 0x1424f4610  bspathfinding/MovementSelectIdleUtils.cpp:115
struct Source {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void ReadFirst(void* target);
    virtual void ReadSecond(void* target);
};

// Binds the reader to its source and context, then fills the parts at +0x10 and +0x20 from the source; returns the
// reader.
void** MovementSelectIdleUtils_PathEventIdleSelector_ctor(void** reader, Source* source, void* context)
{
    reader[0] = source;
    reader[1] = context;
    source->ReadFirst(reader + 2);
    static_cast<Source*>(reader[0])->ReadSecond(reader + 4);
    return reader;
}

// @f4 0x1424f4650  bspathfinding/MovementSelectIdleUtils.cpp:153
struct Cls {
    void* ptr00;
    void* ptr08;
    uint8_t unk10[0x10];
    uint8_t unk20[0x10];
    float f30;
    float f34;
};

extern "C" Cls* MovementSelectIdleUtils_PathStartIdleSelector_ctor(Cls* self, void* a, void* b, float f, float g)
{
    self->ptr00 = a;
    self->ptr08 = b;
    void** vt = *reinterpret_cast<void***>(a);
    typedef void (*Fn18)(void*, void*);
    Fn18 fn18 = reinterpret_cast<Fn18>(vt[3]);
    fn18(a, &self->unk10);
    void** vt2 = *reinterpret_cast<void***>(self->ptr00);
    typedef void (*Fn20)(void*, void*);
    Fn20 fn20 = reinterpret_cast<Fn20>(vt2[4]);
    fn20(self->ptr00, &self->unk20);
    self->f30 = f;
    self->f34 = g;
    return self;
}

// @f4 0x1424f58f0
namespace ns_IMovementPlayIdleResult_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMovementPlayIdleResult, vtable slot 0 is its scalar deleting destructor)
class IMovementPlayIdleResult
{
public:
	virtual ~IMovementPlayIdleResult() {}

	void* IMovementPlayIdleResult_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementPlayIdleResult::IMovementPlayIdleResult_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementPlayIdleResult::~IMovementPlayIdleResult();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementPlayIdleResult_scalar_deleting_dtor

// @f4 0x1424f5940
namespace ns_ISelectIdleFilter_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISelectIdleFilter, vtable slot 0 is its scalar deleting destructor)
class ISelectIdleFilter
{
public:
	virtual ~ISelectIdleFilter() {}

	void* ISelectIdleFilter_scalar_deleting_dtor(unsigned int flags);
};

void* ISelectIdleFilter::ISelectIdleFilter_scalar_deleting_dtor(unsigned int flags)
{
	this->ISelectIdleFilter::~ISelectIdleFilter();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ISelectIdleFilter_scalar_deleting_dtor

// @f4 0x1424f5990
namespace ns_MovementSelectIdleUtils_SelectClosestIdleToMovementSelectionData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISelectIdleFilter, vtable slot 0 is its scalar deleting destructor)
class ISelectIdleFilter
{
public:
	virtual ~ISelectIdleFilter() {}

	void* MovementSelectIdleUtils_SelectClosestIdleToMovementSelectionData_scalar_deleting_dtor(unsigned int flags);
};

void* ISelectIdleFilter::MovementSelectIdleUtils_SelectClosestIdleToMovementSelectionData_scalar_deleting_dtor(unsigned int flags)
{
	this->ISelectIdleFilter::~ISelectIdleFilter();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementSelectIdleUtils_SelectClosestIdleToMovementSelectionData_scalar_deleting_dtor

// @f4 0x1424f59e0
namespace ns_MovementSelectIdleUtils_SelectClosestIdleToPath_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISelectIdleFilter, vtable slot 0 is its scalar deleting destructor)
class ISelectIdleFilter
{
public:
	virtual ~ISelectIdleFilter() {}

	void* MovementSelectIdleUtils_SelectClosestIdleToPath_scalar_deleting_dtor(unsigned int flags);
};

void* ISelectIdleFilter::MovementSelectIdleUtils_SelectClosestIdleToPath_scalar_deleting_dtor(unsigned int flags)
{
	this->ISelectIdleFilter::~ISelectIdleFilter();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementSelectIdleUtils_SelectClosestIdleToPath_scalar_deleting_dtor

// @f4 0x1424f5a30  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_IdleResultMovementData {
struct Page
{
    unsigned char data[0x1c00];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1c00 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin_IdleResultMovementData() const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin_IdleResultMovementData() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_IdleResultMovementData

// @f4 0x1424f5aa0  bspathfinding/MovementSelectIdleUtils.cpp:203
namespace ns_MovementSelectIdleUtils_PathStartIdleSelector_BuildCorrectionData {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float nx, float ny, float nz) : x(nx), y(ny), z(nz) {}
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  __m128 vector() const { return _mm_load_ps(&x); }
  void set(__m128 value) { _mm_store_ps(&x, value); }
};
extern const NiPoint3 NiPoint3_ZERO;
extern const float real_3c23d70b;
extern __declspec(align(16)) const float DirectX_g_XMInfinity[4];
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;

struct IdleMovementData {
  NiPoint3A Translation, Rotation;
};
struct IdleResultMovementData {
  IdleMovementData MovementData;
};

extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern float MovementUtils_ComputeHeadingFromVector(const NiPoint3 &aVector);
extern void MovementCorrection_SetupCorrectionFixedDelta(MovementCorrection *self,
                          const IdleResultMovementData &arAnimData,
                          const NiPoint3 &arTranslation,
                          const NiPoint3 &arRotation);

struct RotationZ {
  __m128 r[3];
  RotationZ(float Angle) {
    float fSinAngle, fCosAngle;
    DirectX_XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, 0xe1);
    r[1] = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    r[2] = DirectX_g_XMIdentityR2;
  }
  __m128 TransformNormal(__m128 V) const {
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(V, V, 0), r[0]),
                                 _mm_mul_ps(_mm_shuffle_ps(V, V, 0x55), r[1])),
                      _mm_mul_ps(_mm_shuffle_ps(V, V, 0xaa), r[2]));
  }
};

static inline __m128 Length3(__m128 v) {
  __m128 sq = _mm_mul_ps(v, v);
  __m128 rest = _mm_shuffle_ps(sq, sq, 0x66);
  sq = _mm_add_ss(sq, rest);
  rest = _mm_shuffle_ps(rest, rest, 0x55);
  sq = _mm_add_ss(sq, rest);
  sq = _mm_shuffle_ps(sq, sq, 0);
  __m128 len = _mm_sqrt_ps(sq);
  return _mm_and_ps(_mm_cmpneq_ps(_mm_load_ps(DirectX_g_XMInfinity), len), len);
}

class IMovementQueryPathFollowing {
public:
  virtual void vf00();
  virtual void QLastGoalReached();
  virtual void QLastPathInterrupted();
  virtual void QCurrentPathParameter();
  virtual void IsPathing();
  virtual void IsMoving();
  virtual void GetCurrentRequest();
  virtual void GetCurrentPath();
  virtual void GetCurrentGoalAndRadius();
  virtual void GetDistanceToCurrentGoal();
  virtual void HasCurrentGoalAngle();
  virtual void CalculateAnticipatedLocation();
  virtual void CalculateAnticipatedLocationAndDirection();
  virtual void CalculateMaximumSpeedToFollowPath();
  virtual bool GetPathPointAtDistance(float afDistance, NiPoint3 &arPoint,
                                      NiPoint3 &arTangent,
                                      const float &afStartHeading) const;
};

namespace MovementSelectIdleUtils {
class PathEventIdleSelector {
public:
  void *vtable;
  IMovementQueryPathFollowing *pPathFollowing;
  NiPoint3A StartLocation;
  float pad20[2];
  float fStartHeading;
  float pad2c[1];
};
class PathStartIdleSelector : public PathEventIdleSelector {
public:
  float fTargetSpeed;
  float fDistanceToGoal;
  float pad38[2];
  bool BuildCorrectionData(const IdleResultMovementData &arResultData,
                           MovementCorrection &arOutCorrection);
};

// src: PC_PDB_2019 0x1424f5aa0
bool PathStartIdleSelector::BuildCorrectionData(
    const IdleResultMovementData &arResultData,
    MovementCorrection &arOutCorrection) {
  __m128 translation = arResultData.MovementData.Translation.vector();
  float fLength = _mm_cvtss_f32(Length3(translation));
  bool bResult = false;
  if (!(fLength > fDistanceToGoal)) {
    RotationZ rot(-fStartHeading);
    NiPoint3A tangentAtPoint;
    NiPoint3A closestPointOnPath;
    tangentAtPoint.set(
        _mm_add_ps(rot.TransformNormal(translation), StartLocation.vector()));
    bResult = pPathFollowing->GetPathPointAtDistance(
        fLength, closestPointOnPath, tangentAtPoint, -1.0f);
    if (bResult) {
      float fHeading = fStartHeading;
      if (tangentAtPoint.y * tangentAtPoint.y +
              tangentAtPoint.x * tangentAtPoint.x >
          real_3c23d70b)
        fHeading = MovementUtils_ComputeHeadingFromVector(tangentAtPoint);
      MovementCorrection_SetupCorrectionFixedDelta(&arOutCorrection, arResultData, NiPoint3_ZERO,
                    NiPoint3(0, 0,
                             fHeading - fStartHeading -
                                 arResultData.MovementData.Rotation.z));
    }
  }
  return bResult;
}
} // namespace MovementSelectIdleUtils
}   // namespace ns_MovementSelectIdleUtils_PathStartIdleSelector_BuildCorrectionData

// @f4 0x1424f5c60  bspathfinding/MovementSelectIdleUtils.cpp:160
namespace ns_MovementSelectIdleUtils_PathStartIdleSelector_BuildSelectionData {
// src: RTTI and the aligned movement vectors
class NiPoint3A
{
public:
    union
    {
        NiPoint3 point;
        __m128 vector;
    };
};

// src: PC_PDB_2019 and movement data usage
struct CurrentMovementData
{
    NiPoint3A velocity;
    NiPoint3A angularVelocity;
};

struct DesiredMovementData
{
    NiPoint3A worldVelocity;
    NiPoint3A rotationDelta;
    NiPoint3A localVelocity;
    NiPoint3A angularVelocity;
};

class IMovementSelectIdle
{
public:
    // src: PC_PDB_2019 type and path-start selection
    enum MOVEMENT_IDLE_TYPE
    {
        kPathStart
    };
};

// src: PC_PDB_2019, fields used by path-start selection
struct IdleSelectionMovementData
{
    IMovementSelectIdle::MOVEMENT_IDLE_TYPE eType;
    CurrentMovementData CurrentMovement;
    DesiredMovementData DesiredMovement;
};

// src: PC_PDB_2019 overrides and movement state queries
struct IMovementState
{
    virtual ~IMovementState();
    virtual void UnidentifiedQuery1() const = 0;
    virtual void UnidentifiedQuery2() const = 0;
    virtual void UnidentifiedQuery3() const = 0;
    virtual void UnidentifiedQuery4() const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual void UnidentifiedQuery6() const = 0;
    virtual void UnidentifiedQuery7() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3& rotationSpeed) const = 0;
    virtual void DoGetMovementRotation(NiPoint3& rotation) const = 0;
};

// src: PC_PDB_2019 override for the closest-point query
class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual void UnidentifiedQuery1() const = 0;
    virtual void UnidentifiedQuery2() const = 0;
    virtual void UnidentifiedQuery3() const = 0;
    virtual void UnidentifiedQuery4() const = 0;
    virtual void UnidentifiedQuery5() const = 0;
    virtual void UnidentifiedQuery6() const = 0;
    virtual void UnidentifiedQuery7() const = 0;
    virtual void UnidentifiedQuery8() const = 0;
    virtual void UnidentifiedQuery9() const = 0;
    virtual void UnidentifiedQuery10() const = 0;
    virtual void UnidentifiedQuery11() const = 0;
    virtual void UnidentifiedQuery12() const = 0;
    virtual void UnidentifiedQuery13() const = 0;
    virtual void UnidentifiedQuery14() const = 0;
    virtual void UnidentifiedQuery15() const = 0;
    virtual bool FindClosestPointOnPath(const NiPoint3A& location, float& pathParameter,
        NiPoint3A& closestPoint, NiPoint3A& tangent) const = 0;
};

namespace MovementUtils
{
    // src: PC_PDB_2019
    void ComputeDirectionFromEulerAngles(const NiPoint3& angles, NiPoint3& direction);
    float ComputeHeadingFromVector(const NiPoint3& direction);
}

namespace MovementSelectIdleUtils
{
    // src: PC_PDB_2019 base type, fields inferred from the path queries
    struct PathEventIdleSelector
    {
        const IMovementState* pMovementState;
        const IMovementQueryPathFollowing* pPath;
        NiPoint3A pathStart;
        float fStartSpeed;
        float fCurrentSpeed;
        float fCurrentHeading;
        float fMinimumSpeed;
    };

    // src: PC_PDB_2019
    struct PathStartIdleSelector : PathEventIdleSelector
    {
        float fTargetSpeed;
        float fDistanceToGoal;

        bool BuildSelectionData(IdleSelectionMovementData& arRetData);
    };
}

// src: components of the default movement vector
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

// src: PC_PDB_2019 0x1424f5c60
bool MovementSelectIdleUtils::PathStartIdleSelector::BuildSelectionData(IdleSelectionMovementData& arRetData)
{
    arRetData.eType = IMovementSelectIdle::kPathStart;

    NiPoint3A movRot;
    pMovementState->DoGetMovementRotation(movRot.point);
    MovementUtils::ComputeDirectionFromEulerAngles(movRot.point, arRetData.CurrentMovement.velocity.point);
    const float speed = pMovementState->DoGetMovementSpeed();
    float* const velocity = arRetData.CurrentMovement.velocity.vector.m128_f32;
    _mm_store_ps(velocity, _mm_mul_ps(_mm_load_ps(velocity), _mm_set1_ps(speed)));
    pMovementState->DoGetRotationSpeed(arRetData.CurrentMovement.angularVelocity.point);

    arRetData.DesiredMovement.localVelocity.point.x = 0.0f;
    arRetData.DesiredMovement.localVelocity.point.y = fTargetSpeed;
    arRetData.DesiredMovement.localVelocity.point.z = 0.0f;
    arRetData.DesiredMovement.angularVelocity.point.x = NiPoint3_ZERO;
    arRetData.DesiredMovement.angularVelocity.point.y = NiPoint3_ZERO_y;
    arRetData.DesiredMovement.angularVelocity.point.z = NiPoint3_ZERO_z;
    arRetData.DesiredMovement.worldVelocity.point.x = NiPoint3_ZERO;
    arRetData.DesiredMovement.worldVelocity.point.y = NiPoint3_ZERO_y;
    arRetData.DesiredMovement.worldVelocity.point.z = NiPoint3_ZERO_z;

    NiPoint3A tangent;
    NiPoint3A ignorePoint3;
    float pathParameter = 0.0f;
    if (pPath->FindClosestPointOnPath(pathStart, pathParameter, ignorePoint3, tangent))
    {
        float heading = MovementUtils::ComputeHeadingFromVector(tangent.point);
        arRetData.DesiredMovement.rotationDelta.point.x = 0.0f;
        arRetData.DesiredMovement.rotationDelta.point.y = 0.0f;
        arRetData.DesiredMovement.rotationDelta.point.z = heading;
        arRetData.DesiredMovement.rotationDelta.point.z -= fCurrentHeading;
    }
    else
    {
        arRetData.DesiredMovement.rotationDelta.point.x = NiPoint3_ZERO;
        arRetData.DesiredMovement.rotationDelta.point.y = NiPoint3_ZERO_y;
        arRetData.DesiredMovement.rotationDelta.point.z = NiPoint3_ZERO_z;
    }
    return true;
}
}   // namespace ns_MovementSelectIdleUtils_PathStartIdleSelector_BuildSelectionData

// @f4 0x1424f5df0  bspathfinding/IMovementQueryPathFollowing.h:103
namespace ns_IMovementQueryPathFollowing_FindPointOnPath_MovementSelectIdleUtils {

class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool IsFinished() const = 0;
    virtual void ReservedPathQuery2() const = 0;
    virtual void ReservedPathQuery3() const = 0;
    virtual void ReservedPathQuery4() const = 0;
    virtual bool IsMoving() const = 0;
    virtual void ReservedPathQuery6() const = 0;
    virtual void ReservedPathQuery7() const = 0;
    virtual bool GetCurrentGoalAndRadius(NiPoint3& point, float& radius) const = 0;
    virtual void ReservedPathQuery9() const = 0;
    virtual bool HasCurrentGoalAngle() const;
    virtual bool CalculateAnticipatedLocation(float distance, NiPoint3& point) const;
    virtual bool CalculateAnticipatedLocationAndDirection(float distance, NiPoint3& point, NiPoint3& direction) const;
    virtual void ReservedPathQuery13() const;
    virtual bool FindPointOnPath(float distance, NiPoint3A& point, NiPoint3A& tangent, float& distanceAlongPath) const;

    bool FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent) const;
};

// src: PC_PDB_2019 0x1424f5df0
bool IMovementQueryPathFollowing::FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent) const
{
    float unusedParameter = -1.0f;
    return FindPointOnPath(afDistance, arRetPoint, arRetTangent, unusedParameter);
}
}   // namespace ns_IMovementQueryPathFollowing_FindPointOnPath_MovementSelectIdleUtils

// @f4 0x1424f5e30  bspathfinding/IMovementSelectIdle.h:96
class ISelectIdleFilter;

bool ISelectIdleFilter_QTweenabilityRequired(const ISelectIdleFilter*)
{
    return true;
}

// @f4 0x1424f5e40  bspathfinding/MovementSelectIdleUtils.cpp:362
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
    uint8_t unk25;
};

unsigned int MovementSelectIdleUtils_SelectClosestIdleToPath_QTweenabilityRequired(UnkObject* self) {
    return self->unk25;
}

// @f4 0x1424f5e50  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_IdleResultMovementData {
struct Page
{
    unsigned char data[0x1c00];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1c00 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin_IdleResultMovementData() const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin_IdleResultMovementData() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_begin_IdleResultMovementData

// @f4 0x142b39ae0  bscore/bscoremath.h:47
extern float DEG_1_MovementSelectIdleUtils;
extern float real_41700000;
extern float DEG_15_MovementSelectIdleUtils;

void init_DEG_15_MovementSelectIdleUtils()
{
	DEG_15_MovementSelectIdleUtils = real_41700000 * DEG_1_MovementSelectIdleUtils;
}

// @f4 0x142b39b00  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementSelectIdleUtils;
extern float DEG_1_MovementSelectIdleUtils;

void init_DEG_1_MovementSelectIdleUtils()
{
    DEG_1_MovementSelectIdleUtils = DEG_TO_RAD_MovementSelectIdleUtils;
}

// @f4 0x142b39b20  bscore/bscoremath.h:49
extern float DEG_1_MovementSelectIdleUtils;
extern float real_42340000;
extern float DEG_45_MovementSelectIdleUtils;

void init_DEG_45_MovementSelectIdleUtils()
{
	DEG_45_MovementSelectIdleUtils = real_42340000 * DEG_1_MovementSelectIdleUtils;
}

// @f4 0x142b39b40  bscore/bscoremath.h:45
extern float DEG_1_MovementSelectIdleUtils;
extern float real_40a00000;
extern float DEG_5_MovementSelectIdleUtils;

void init_DEG_5_MovementSelectIdleUtils()
{
	DEG_5_MovementSelectIdleUtils = real_40a00000 * DEG_1_MovementSelectIdleUtils;
}

// @f4 0x142b39b60  bspathfinding/MovementSelectIdleUtils.cpp:35
extern float DEG_5_MovementSelectIdleUtils;
extern float fIdleSelectMaxAngleDifferenceInPathSC;

void init_fIdleSelectMaxAngleDifferenceInPathSC()
{
    fIdleSelectMaxAngleDifferenceInPathSC = DEG_5_MovementSelectIdleUtils;
}

// @f4 0x142b39b80  bspathfinding/MovementSelectIdleUtils.cpp:34
extern float DEG_45_MovementSelectIdleUtils;
extern float fIdleSelectMovementAngleMaxDifferenceSC;

void init_fIdleSelectMovementAngleMaxDifferenceSC()
{
    fIdleSelectMovementAngleMaxDifferenceSC = DEG_45_MovementSelectIdleUtils;
}

// @f4 0x142b39c80  bspathfinding/MovementDefines.h:247
extern float DEG_15_MovementSelectIdleUtils;
extern float fMaxAngleToConsiderForwardC_MovementSelectIdleUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementSelectIdleUtils()
{
    fMaxAngleToConsiderForwardC_MovementSelectIdleUtils = DEG_15_MovementSelectIdleUtils;
}

// @f4 0x142b39d80  bspathfinding/MovementSelectIdleUtils.cpp:33
extern float DEG_15_MovementSelectIdleUtils;
extern float fPathSelectRotationAngleEpsilonSC;

void init_fPathSelectRotationAngleEpsilonSC()
{
    fPathSelectRotationAngleEpsilonSC = DEG_15_MovementSelectIdleUtils;
}

// @f4 0x142b39e10  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementSelectIdleUtils;
extern float fSmallAngleS_MovementSelectIdleUtils;

void init_Movement_Constants_fSmallAngleS_MovementSelectIdleUtils()
{
    fSmallAngleS_MovementSelectIdleUtils = DEG_1_MovementSelectIdleUtils;
}

// @f4 0x142b39e30  bspathfinding/MovementDefines.h:208
extern float DEG_1_MovementSelectIdleUtils;
extern float fSmallAngleSpeedS_MovementSelectIdleUtils;

void init_Movement_Constants_fSmallAngleSpeedS_MovementSelectIdleUtils()
{
    fSmallAngleSpeedS_MovementSelectIdleUtils = DEG_1_MovementSelectIdleUtils;
}

// @f4 0x142c02360


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxAcceptablePercentDesiredSpeedS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxAcceptablePercentDesiredSpeed:Pathfinding" (the key of the setting at fMaxAcceptablePercentDesiredSpeedS)
void DestroyINISetting_fMaxAcceptablePercentDesiredSpeed_Pathfinding()
{
	fMaxAcceptablePercentDesiredSpeedS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxAcceptablePercentDesiredSpeedS));
	Setting_dtor(&fMaxAcceptablePercentDesiredSpeedS);
}

// @f4 0x142c023a0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxAcceptablePercentStartSpeedS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxAcceptablePercentStartSpeed:Pathfinding" (the key of the setting at fMaxAcceptablePercentStartSpeedS)
void DestroyINISetting_fMaxAcceptablePercentStartSpeed_Pathfinding()
{
	fMaxAcceptablePercentStartSpeedS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxAcceptablePercentStartSpeedS));
	Setting_dtor(&fMaxAcceptablePercentStartSpeedS);
}

// @f4 0x142c023e0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxOffsetFromPathToIgnoreSqrSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxOffsetFromPathToIgnoreSqr:Pathfinding" (the key of the setting at fMaxOffsetFromPathToIgnoreSqrSC)
void DestroyINISetting_fMaxOffsetFromPathToIgnoreSqr_Pathfinding()
{
	fMaxOffsetFromPathToIgnoreSqrSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxOffsetFromPathToIgnoreSqrSC));
	Setting_dtor(&fMaxOffsetFromPathToIgnoreSqrSC);
}

// @f4 0x142c02420


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxPercentDesiredOrientationAngleToTweenS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxPercentDesiredOrientationAngleToTween:Pathfinding" (the key of the setting at fMaxPercentDesiredOrientationAngleToTweenS)
void DestroyINISetting_fMaxPercentDesiredOrientationAngleToTween_Pathfinding()
{
	fMaxPercentDesiredOrientationAngleToTweenS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxPercentDesiredOrientationAngleToTweenS));
	Setting_dtor(&fMaxPercentDesiredOrientationAngleToTweenS);
}

// @f4 0x142c02460


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fPathToAnimLengthMaxMultiplierSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPathToAnimLengthMaxMultiplier:Pathfinding" (the key of the setting at fPathToAnimLengthMaxMultiplierSC)
void DestroyINISetting_fPathToAnimLengthMaxMultiplier_Pathfinding()
{
	fPathToAnimLengthMaxMultiplierSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fPathToAnimLengthMaxMultiplierSC));
	Setting_dtor(&fPathToAnimLengthMaxMultiplierSC);
}

// @f4 0x142c024a0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fWeightOfMovementAnglePercentageToTiesS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWeightOfMovementAnglePercentageToTies:Pathfinding" (the key of the setting at fWeightOfMovementAnglePercentageToTiesS)
void DestroyINISetting_fWeightOfMovementAnglePercentageToTies_Pathfinding()
{
	fWeightOfMovementAnglePercentageToTiesS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fWeightOfMovementAnglePercentageToTiesS));
	Setting_dtor(&fWeightOfMovementAnglePercentageToTiesS);
}

// @f4 0x142c024e0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fWeightOfOrientationPercentageToTiesS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWeightOfOrientationPercentageToTies:Pathfinding" (the key of the setting at fWeightOfOrientationPercentageToTiesS)
void DestroyINISetting_fWeightOfOrientationPercentageToTies_Pathfinding()
{
	fWeightOfOrientationPercentageToTiesS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fWeightOfOrientationPercentageToTiesS));
	Setting_dtor(&fWeightOfOrientationPercentageToTiesS);
}

// @f4 0x142c02520


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fWeightOfSpeedPercentageToTiesS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWeightOfSpeedPercentageToTies:Pathfinding" (the key of the setting at fWeightOfSpeedPercentageToTiesS)
void DestroyINISetting_fWeightOfSpeedPercentageToTies_Pathfinding()
{
	fWeightOfSpeedPercentageToTiesS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fWeightOfSpeedPercentageToTiesS));
	Setting_dtor(&fWeightOfSpeedPercentageToTiesS);
}

// @f4 0x142c02560


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fWrongRotationalDirectionAdditiveToTiesS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWrongRotationalDirectionAdditiveToTies:Pathfinding" (the key of the setting at fWrongRotationalDirectionAdditiveToTiesS)
void DestroyINISetting_fWrongRotationalDirectionAdditiveToTies_Pathfinding()
{
	fWrongRotationalDirectionAdditiveToTiesS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fWrongRotationalDirectionAdditiveToTiesS));
	Setting_dtor(&fWrongRotationalDirectionAdditiveToTiesS);
}
