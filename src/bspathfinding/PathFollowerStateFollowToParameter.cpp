// Functions of bspathfinding/PathFollowerStateFollowToParameter in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include "NiPoint3A.h"
#include "IMovementState.h"
#include <DirectXMath.h>
#include "Setting.h"
#include "shared/IPathFollowerState.h"
#include "shared/BSPathingSolution.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "fields/PathFollowerStateFollowPathToParameter.h"
#include "types/ICheckEndReachedFunctor.h"

// @f4 0x1425680a0  bspathfinding/PathFollowerStateFollowToParameter.cpp:56
namespace ns_PathFollowerStateFollowPathToParameter_ctor {
extern uint8_t PathFollowerStateFollowPathToParameter_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern void IPathFollowerState_ctor(void);

uint64_t * PathFollowerStateFollowPathToParameter_ctor(uint64_t *self)
{
  IPathFollowerState_ctor();
  *self = reinterpret_cast<uint64_t>(PathFollowerStateFollowPathToParameter_vftable);
  *(float *)(self + 2) = NiPoint3_ZERO;
  ((fields::PathFollowerStateFollowPathToParameter *)self)->GoalPosition_y = NiPoint3_ZERO_y;
  *(float *)(self + 3) = NiPoint3_ZERO_z;
  self[4] = 0;
  self[5] = 0;
  self[6] = 0;
  *(uint16_t *)(self + 7) = 0;
  *(uint8_t *)&((fields::PathFollowerStateFollowPathToParameter *)self)->bNextNodeSpeedNormalized = 0;
  return self;
}
}   // namespace ns_PathFollowerStateFollowPathToParameter_ctor

// @f4 0x142568110  bspathfinding/PathFollowerStateFollowToParameter.cpp:62
namespace ns_PathFollowerStateFollowPathToParameter_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MovementCorrection_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void IPathFollowerState_dtor(void* self);
extern "C" void* PathFollowerStateFollowPathToParameter_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct PathIdleData {
    volatile long refCount;
};

struct PathFollowerStateFollowPathToParameter {
    void* vtable;
    uint8_t unk08[0x20];
    PathIdleData* spAnimationAtEndParameter;
};

extern "C" void PathFollowerStateFollowPathToParameter_dtor(PathFollowerStateFollowPathToParameter* self)
{
    PathIdleData* rbx = self->spAnimationAtEndParameter;
    self->vtable = &PathFollowerStateFollowPathToParameter_vftable;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 0x170);
            MovementCorrection_dtor(reinterpret_cast<uint8_t*>(rbx) + 4);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
    IPathFollowerState_dtor(self);
}
}   // namespace ns_PathFollowerStateFollowPathToParameter_dtor

// @f4 0x142568190  bspathfinding/PathFollowerStateFollowToParameter.cpp:79
namespace ns_PathFollowerStateFollowPathToParameter_Init_PathFollowerStateUpdateData_float {
struct TargetData;

class PathIdleData;
struct PathFollowerStateFollowPathToParameter {
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    uint64_t pEndReachedFunctor;
    PathIdleData* spAnimationAtEndParameter;
    float fNextNodeSpeed;
    float fNextNodeParameter;
    uint8_t bActorVectorToPathContributing;
    uint8_t bPassedParameterIsGoal;
    uint8_t bNextNodeSpeedNormalized;
};

class BSPathingSolution;
struct PathFollowerStateUpdateData {
    uint8_t unk00[0x28];
    BSPathingSolution* spPath;
};
void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(TargetData*);
bool BSPathingSolution_ComputeLocationFromParameter(void* first, float value, void* data);

void PathFollowerStateFollowPathToParameter_Init_PathFollowerStateUpdateData_float(PathFollowerStateFollowPathToParameter* obj, const PathFollowerStateUpdateData& arDataC, float afNextNodeSpeed, bool abNormalizedSpeed, float afNextNodeParameter, uint64_t arCheckEndReachedFunctorC, bool abPassedParameterIsGoalC)
{
    void* old = obj->spAnimationAtEndParameter;
    int found = 0;
    uint8_t flags = abNormalizedSpeed;

    if (old) {
        obj->spAnimationAtEndParameter = 0;
        BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(reinterpret_cast<TargetData*>(old));
    }
    obj->fNextNodeSpeed = afNextNodeSpeed;
    obj->pEndReachedFunctor = arCheckEndReachedFunctorC;
    obj->fNextNodeParameter = afNextNodeParameter;
    found = abPassedParameterIsGoalC && BSPathingSolution_ComputeLocationFromParameter(arDataC.spPath, afNextNodeParameter, obj->unk10);
    obj->bNextNodeSpeedNormalized = flags;
    obj->bPassedParameterIsGoal = found;
    obj->bActorVectorToPathContributing = 0;
}
}   // namespace ns_PathFollowerStateFollowPathToParameter_Init_PathFollowerStateUpdateData_float

// @f4 0x142568230  bspathfinding/PathFollowerStateFollowToParameter.cpp:100
namespace ns_PathFollowerStateFollowPathToParameter_Init_BSTSmartPointer {
// 142 B: constructor-style initializer — refcounted pointer assign (incref new,
// store, release old via helper), two field stores, then a `&&`-gated init call
// whose bool result and two more bytes land at +0x39/+0x3a/+0x38.
struct PathIdleData {
    volatile long refs;
};

class BSPathingSolution;
struct PathFollowerStateUpdateData {
    unsigned char pad[0x28];
    BSPathingSolution* spPath;
};

class ICheckEndReachedFunctor;
struct PathFollowerStateFollowPathToParameter {
    unsigned char pad[0x10];
    unsigned char out[0x10];
    void* pEndReachedFunctor;
    PathIdleData* spAnimationAtEndParameter;
    float fNextNodeSpeed;
    float fNextNodeParameter;
    unsigned char bActorVectorToPathContributing;
    unsigned char bPassedParameterIsGoal;
    unsigned char bNextNodeSpeedNormalized;
    void Init(const PathFollowerStateUpdateData& arDataC, PathIdleData** aspAnimationAtEndParameterC, float f, bool b1, float f2, void* p, bool b2);
};

extern void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(PathIdleData* old);
extern char BSPathingSolution_ComputeLocationFromParameter(void* a, float f, unsigned char* out);

// src: reasoned name (config constructor with refcounted source assign)
void PathFollowerStateFollowPathToParameter::Init(const PathFollowerStateUpdateData& arDataC, PathIdleData** aspAnimationAtEndParameterC, float afNextNodeSpeed, bool abNormalizedSpeed, float afNextNodeParameter, void* arCheckEndReachedFunctorC, bool abPassedParameterIsGoalC)
{
    PathIdleData* n = *aspAnimationAtEndParameterC;
    PathIdleData* o = spAnimationAtEndParameter;
    if (n != o) {
        if (n)
            _InterlockedIncrement(&n->refs);
        spAnimationAtEndParameter = n;
        BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(o);
    }
    pEndReachedFunctor = arCheckEndReachedFunctorC;
    fNextNodeSpeed = afNextNodeSpeed;
    fNextNodeParameter = afNextNodeParameter;
    int r = (abPassedParameterIsGoalC && BSPathingSolution_ComputeLocationFromParameter(arDataC.spPath, afNextNodeParameter, out) != 0);
    bPassedParameterIsGoal = (unsigned char)r;
    bNextNodeSpeedNormalized = abNormalizedSpeed;
    bActorVectorToPathContributing = 0;
}
}   // namespace ns_PathFollowerStateFollowPathToParameter_Init_BSTSmartPointer

// @f4 0x1425682d0  bspathfinding/PathFollowerStateFollowToParameter.cpp:117
struct Self {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    bool value38;
};

void PathFollowerStateFollowPathToParameter_Init_PathFollowerStateFollowToParameter(Self* self) {
    self->value38 = false;
}

// @f4 0x142568850  bspathfinding/PathFollowerStateFollowToParameter.cpp:403
class Writer {
public:
    virtual void unk00();
    virtual void unk08(float value);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(int value);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(uint8_t value);
};

class Reader {
public:
    virtual void unk00();
    virtual int unk08(void* value);
};

struct Settings {
    uint8_t unk00[0x10];
    float value10;
    float value14;
    float value18;
    uint8_t unk1c[0x4];
    void* value20;
    uint8_t unk28[0x8];
    float value30;
    float value34;
    uint8_t unk38;
    uint8_t unk39;
    uint8_t unk3a;
};

void PathFollowerStateFollowPathToParameter_SaveGame(Settings* self, Writer* writer, Reader* reader)
{
    writer->unk08(self->value30);
    writer->unk50(self->unk3a);
    writer->unk08(self->value34);
    int value = reader->unk08(self->value20);
    writer->unk20(value);
    writer->unk50(self->unk38);
    writer->unk50(self->unk39);
    writer->unk08(self->value10);
    writer->unk08(self->value14);
    writer->unk08(self->value18);
}

// @f4 0x142568910  bspathfinding/PathFollowerStateFollowToParameter.cpp:419
namespace ns_PathFollowerStateFollowPathToParameter_LoadGame {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read,
// PathingStreamLoadGame::GetDynamicDataVersionNumber at vtable slot 0x98)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
    virtual bool Unknown28();
    virtual bool Unknown30();
    virtual bool Unknown38();
    virtual bool Unknown40();
    virtual bool Unknown48();
    virtual bool ReadBool(bool& arValue);
    virtual bool Unknown58();
    virtual bool Unknown60();
    virtual bool DoReadPathingRequest();
    virtual bool DoReadPathingSolution();
    virtual bool DoReadPlayIdleResult();
    virtual bool Unknown80();
    virtual bool GetType();
    virtual bool GetStaticDataVersionNumber();
    virtual uint32_t GetDynamicDataVersionNumber() const;
};

// Checks whether a path follower reached the end of its path.  src: RTTI (ICheckEndReachedFunctor)

// Turns end-reached functors into ids for save games and back.  src: RTTI (ICheckEndReachedFunctorMapper)
struct ICheckEndReachedFunctorMapper {
    virtual ~ICheckEndReachedFunctorMapper();
    virtual uint32_t GetCheckEndReachedFunctorIndex(const ICheckEndReachedFunctor* apFunctor) const;
    virtual const ICheckEndReachedFunctor* GetCheckEndReachedFunctorFromIndex(uint32_t auiID) const;
};

// A 16-byte aligned point.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// Reads and writes values on pathing streams.  src: f4decomp_symbols.json (BSPathingStream::Trait)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3A> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3A& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}

// The reference-count policy of an intrusively counted smart pointer.  src: f4decomp_symbols.json (BSTSmartPointerIntrusiveRefCount::Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject);
    static void Release(T* apObject);
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* apObject)
    {
        T* old = pObject;
        if (old != apObject) {
            if (apObject) {
                RefCount<T>::Acquire(apObject);
            }
            pObject = apObject;
            if (old) {
                RefCount<T>::Release(old);
            }
        }
        return *this;
    }

    T* pObject;
};

class PathIdleData;


// Follows a path to a parameter along it.  src: PC_PDB_2019 PathFollowerStateFollowPathToParameter
class PathFollowerStateFollowPathToParameter : public IPathFollowerState {
public:
    virtual void LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper);

    NiPoint3A GoalPosition;
    const ICheckEndReachedFunctor* pEndReachedFunctor;
    BSTSmartPointer<PathIdleData> spAnimationAtEndParameter;
    float fNextNodeSpeed;
    float fNextNodeParameter;
    bool bActorVectorToPathContributing;
    bool bPassedParameterIsGoal;
    bool bNextNodeSpeedNormalized;
};

// Reads the speed, the parameter, the end-reached functor by its id, the flags and the goal from a save game.
// src: PC_PDB_2019 0x142568910
void PathFollowerStateFollowPathToParameter::LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper)
{
    arStream.ReadFloat(fNextNodeSpeed);
    if (arStream.GetDynamicDataVersionNumber() >= 28) {
        arStream.ReadBool(bNextNodeSpeedNormalized);
    } else {
        bNextNodeSpeedNormalized = false;
    }
    arStream.ReadFloat(fNextNodeParameter);
    uint32_t uifunctorIndex = 0xffffffff;
    arStream.ReadUInt32(uifunctorIndex);
    pEndReachedFunctor = arFunctorMapper.GetCheckEndReachedFunctorFromIndex(uifunctorIndex);
    arStream.ReadBool(bActorVectorToPathContributing);
    arStream.ReadBool(bPassedParameterIsGoal);
    BSPathingStream::Trait<NiPoint3A>::Read(arStream, GoalPosition);
    spAnimationAtEndParameter = 0;
}
}   // namespace ns_PathFollowerStateFollowPathToParameter_LoadGame

// @f4 0x142568a00  bspathfinding/PathFollowerStateFollowToParameter.cpp:438
namespace ns_PathFollowerStateFollowPathToParameter_SetAnimationAtEndOnLoad {
struct Counted {
    volatile long refCount;
};

void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(Counted* object);  // drops one reference

// Assigns a reference-counted pointer to the member at +0x28: takes a reference on the new pointee and drops the old one.
void PathFollowerStateFollowPathToParameter_SetAnimationAtEndOnLoad(char* object, Counted* const* aspAnimationAtEndDataC)
{
    Counted* incoming = *aspAnimationAtEndDataC;
    Counted* old = *reinterpret_cast<Counted**>(object + 0x28);
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *reinterpret_cast<Counted**>(object + 0x28) = incoming;
        BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(old);
    }
}
}   // namespace ns_PathFollowerStateFollowPathToParameter_SetAnimationAtEndOnLoad

// @f4 0x142568a30  bspathfinding/PathFollowerStateFollowToParameter.cpp:131
namespace ns_PathFollowerStateFollowPathToParameter_ComputeCurrentPathDirection_PathFollowerStateUpdateData {
class NiPoint3A
{
public:
    NiPoint3A() {}
    NiPoint3A operator-(const NiPoint3A& o) const { NiPoint3A r; r.v = _mm_sub_ps(v, o.v); return r; }
    __m128 v;
};


struct PathFollowerActor
{
    char pad0[0xc0];
    float fSpeed;
};

struct PathFollowerData
{
    NiPoint3A kPosition;
    char pad10[0x10];
    PathFollowerActor* pActor;
    BSPathingSolution* pSolution;
    char pad30[0x10];
    NiPoint3A* pTarget;
    float fDistance;
};

class PathFollowerStateFollowPathToParameter
{
public:
    static bool ComputeCurrentPathDirection(const PathFollowerData& arDataC, NiPoint3A& arRetDirection);
    static bool ComputeCurrentPathDirection(const BSPathingSolution& arSolution, const NiPoint3A& arOffset, float afSpeed, float afDistance, const NiPoint3A& arTarget, NiPoint3A& arRetDirection);
};

// src: PC_PDB_2019 0x142568a30
bool PathFollowerStateFollowPathToParameter::ComputeCurrentPathDirection(const PathFollowerData& arDataC, NiPoint3A& arRetDirection)
{
    if (arDataC.pSolution && arDataC.pActor)
    {
        const NiPoint3A& kTarget = *arDataC.pTarget;
        float fDistance = arDataC.fDistance;
        float fSpeed = arDataC.pActor->fSpeed;
        if (ComputeCurrentPathDirection(*arDataC.pSolution, kTarget - arDataC.kPosition, fSpeed, fDistance, kTarget, arRetDirection))
            return true;
    }
    return false;
}
}   // namespace ns_PathFollowerStateFollowPathToParameter_ComputeCurrentPathDirection_PathFollowerStateUpdateData

// @f4 0x142568aa0  bspathfinding/PathFollowerStateFollowToParameter.cpp:146
namespace ns_PathFollowerStateFollowPathToParameter_ComputeCurrentPathDirection_BSPathingSolution {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    float w;
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A &operator=(__m128 v) {
        _mm_store_ps(&x, v);
        return *this;
    }
};
struct PathPoint {
    NiPoint3 position;
    unsigned char pathData[60];
};
struct PathPoints : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    unsigned length() const { return size; }
    const PathPoint *dataPtr() const { return static_cast<const PathPoint *>(data); }
    const PathPoint &operator[](unsigned i) const { return dataPtr()[i]; }
    const PathPoint *lookup(unsigned i) const {
        if (empty())
            return 0;
        return &(*this)[i];
    }
};
struct BSPathingSolution {
    unsigned char pathState[0x90];
    PathPoints points;
    const PathPoint *BSPathingSolution_GetLastNode() const { return points.lookup(points.length() - 1); }
    bool BSPathingSolution_FindTangentOnPath(float parameter, NiPoint3A *direction);
    bool BSPathingSolution_FindPointOnPath(float parameter, float distance, bool forward, float *sampledParameter,
                       NiPoint3A *position, float scale);
};
extern float fSmallVectorSqrLengthS_PathFollowerStateFollowToParameter;
extern const __m128 DirectX_g_XMInfinity;

static __m128 dot3(__m128 a, __m128 b) {
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 1, 2, 1));
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(product, yz);
}

static float projection(__m128 a, __m128 b) {
    __m128 sum = dot3(a, b);
    __m128 all = _mm_shuffle_ps(sum, sum, 0);
    return _mm_cvtss_f32(all);
}
static const float sampleDistance = 10.0f;
bool PathFollowerStateFollowPathToParameter_ComputeCurrentPathDirection(BSPathingSolution *arPathC, const NiPoint3A &arDeltaToPathC, float afActorRadiusC, float afCurrentParameterC,
                   const NiPoint3A &arCurrentPointOnPathC, NiPoint3A &arRetDirection) {
    arPathC->BSPathingSolution_FindTangentOnPath(afCurrentParameterC, &arRetDirection);
    float along = projection(arDeltaToPathC, arRetDirection);
    float squared = projection(arRetDirection, arRetDirection);
    bool found;
    if (squared > fSmallVectorSqrLengthS_PathFollowerStateFollowToParameter &&
        (along >= 0.0f || !(arDeltaToPathC.x * arDeltaToPathC.x + arDeltaToPathC.y * arDeltaToPathC.y > afActorRadiusC * afActorRadiusC)))
        found = true;
    else {
        float fignore = 0;
        found = arPathC->BSPathingSolution_FindPointOnPath(afCurrentParameterC, sampleDistance, true, &fignore, &arRetDirection, 1.0f);
        if (found) {
            arRetDirection = _mm_sub_ps(arRetDirection, arCurrentPointOnPathC);
        } else {
            found = arPathC->BSPathingSolution_FindPointOnPath(afCurrentParameterC, sampleDistance, false, &fignore, &arRetDirection,
                                        1.0f);
            if (found) {
                arRetDirection = _mm_sub_ps(arRetDirection, arCurrentPointOnPathC);
                arRetDirection = _mm_mul_ps(arRetDirection, _mm_set1_ps(-1.0f));
            } else {
                const PathPoint *end = arPathC->BSPathingSolution_GetLastNode();
                if (end) {
                    static_cast<NiPoint3 &>(arRetDirection) = end->position;
                    arRetDirection = _mm_sub_ps(arRetDirection, arCurrentPointOnPathC);
                    found = projection(arRetDirection, arRetDirection) >= fSmallVectorSqrLengthS_PathFollowerStateFollowToParameter;
                }
            }
        }
    }
    if (found) {
        __m128 sum = dot3(arRetDirection, arRetDirection);
        __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
        __m128 direction = _mm_div_ps(arRetDirection, length);
        direction = _mm_and_ps(direction, _mm_cmpneq_ps(length, _mm_setzero_ps()));
        arRetDirection = _mm_and_ps(direction, _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
    }
    return found;
}
}   // namespace ns_PathFollowerStateFollowPathToParameter_ComputeCurrentPathDirection_BSPathingSolution

// @f4 0x142568cd0  bspathfinding/PathFollowerStateFollowToParameter.cpp:209
void PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection_bool(void* object, bool* result, void* argument);

// Calls PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection_bool with a result flag that starts false; the flag is not used afterwards.
void PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection_PathFollowerStateFollowToParameter(void* object, void* argument)
{
    bool result = false;
    PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection_bool(object, &result, argument);
}

// @f4 0x142568d00  bspathfinding/PathFollowerStateFollowToParameter.cpp:219
namespace ns_PathFollowerStateFollowPathToParameter_ComputePotentialMovementDirection {
void PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection_bool(void* object, bool* result, void* argument);

// Calls PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection_bool on the target with a copy of the object's flag at +0x38.
void PathFollowerStateFollowPathToParameter_ComputePotentialMovementDirection(const char* object, void* arData, void* arRetDirection)
{
    bool flag = *reinterpret_cast<const bool*>(object + 0x38);
    PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection_bool(arData, &flag, arRetDirection);
}
}   // namespace ns_PathFollowerStateFollowPathToParameter_ComputePotentialMovementDirection

// @f4 0x142568d30  bspathfinding/PathFollowerStateFollowToParameter.cpp:229
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection_bool {
#define NIPOINT3A_SPECIAL_MEMBERS

using namespace DirectX;

struct BSPathingRequest
{
    char pad_0000[0xc0];
    float fActorRadius;
};
struct BSPathingRequestPointer
{
    BSPathingRequest* pPtr;
    BSPathingRequest* operator->() const { return pPtr; }
};
struct BSPathingSolutionPointer
{
    BSPathingSolution* pPtr;
    BSPathingSolution& operator*() const { return *pPtr; }
};
// The movement state's virtual at slot 17 (+0x88), which the shared header leaves unresolved.
struct IMovementState
{
    virtual ~IMovementState();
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
    virtual float GetSlot17() const;
};
bool IMovementState_IsCharacterStateGroundBased(const IMovementState* apMovementState);
struct PathFollowerStateUpdateData
{
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentEuler;
    BSPathingRequestPointer spRequest;
    BSPathingSolutionPointer spPath;
    const IMovementState& rMovementState;
    IMovementControllerRegisterInterface* pRegisterInterface;
    const NiPoint3A& rCurrentPointOnPath;
    const float fCurrentParameter;
    const float fDistanceToGoal;
    const float fTimeDelta;
};
class PathFollowerStateFollowPathToParameter
{
public:
    static bool ComputeCurrentPathDirection(const BSPathingSolution& arSolution, const NiPoint3A& arActorToPathVector, float afRadius, float afCurrentParameter, const NiPoint3A& arPointOnPath, NiPoint3A& arRetDirection);
private:
    static bool ComputeCurrentMovementDirection(const PathFollowerStateUpdateData& arData, bool& arbActorVectorToPathContributing, NiPoint3A& arRetDirection);
};

extern const float fDistFromPathForFollowingRadiusMultSC_uValue_str;
extern const float fSmallVectorSqrLengthS_PathFollowerStateFollowToParameter;
extern const __m128 DirectX_g_XMInfinity;

// src: PC_PDB_2019 0x142568d30
bool PathFollowerStateFollowPathToParameter::ComputeCurrentMovementDirection(const PathFollowerStateUpdateData& arData, bool& arbActorVectorToPathContributing, NiPoint3A& arRetDirection)
{
    __declspec(align(16)) NiPoint3A pointOnPath;
    pointOnPath = arData.rCurrentPointOnPath;
    XMVECTOR vActorToPath = pointOnPath - arData.CurrentLocation;
    __declspec(align(16)) NiPoint3A actorToPathVector;
    actorToPathVector = vActorToPath;
    if (IMovementState_IsCharacterStateGroundBased(&arData.rMovementState))
    {
        actorToPathVector.z = 0.0f;
        vActorToPath = actorToPathVector;
    }
    __declspec(align(16)) NiPoint3A pathDirection;
    pathDirection = NiPoint3::ZERO;
    XMVECTOR vLength = XMVector3Length(vActorToPath);
    float fDistanceToPath = XMVectorGetX(_mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, vLength), vLength));
    bool bResult = ComputeCurrentPathDirection(*arData.spPath, actorToPathVector, arData.spRequest->fActorRadius, arData.fCurrentParameter, pointOnPath, pathDirection);
    if (bResult)
    {
        if (arbActorVectorToPathContributing)
        {
            if (fDistanceToPath > 0.1f)
                goto contributing;
        }
        else if (fDistanceToPath > arData.spRequest->fActorRadius)
            goto contributing;
        arRetDirection = pathDirection;
        arbActorVectorToPathContributing = false;
        return bResult;
contributing:
        {
            float fScale = fDistFromPathForFollowingRadiusMultSC_uValue_str;
            XMVECTOR vDirection = XMVectorMultiply(XMVectorReciprocal(XMVectorReplicate(fDistanceToPath)), actorToPathVector);
            float fRatio = fDistanceToPath / (reinterpret_cast<const IMovementState&>(arData.rMovementState).GetSlot17() * fScale);
            if (fRatio > 1.0f)
                fRatio = 1.0f;
            else if (!(fRatio >= 0.0f))
                fRatio = 0.0f;
            XMVECTOR vPathTerm = XMVectorMultiply(XMVectorReplicate(1.0f - fRatio), pathDirection);
            vDirection = XMVectorMultiply(vDirection, XMVectorReplicate(fRatio));
            if (bResult)
                arRetDirection = XMVectorAdd(vPathTerm, vDirection);
            else
                arRetDirection = XMVectorAdd(vPathTerm, vDirection);
            arbActorVectorToPathContributing = true;
        }
    }
    else
    {
        if (XMVectorGetX(XMVector3LengthSq(actorToPathVector)) > fSmallVectorSqrLengthS_PathFollowerStateFollowToParameter)
        {
            arRetDirection = actorToPathVector;
            arbActorVectorToPathContributing = false;
            return true;
        }
        arbActorVectorToPathContributing = false;
    }
    return bResult;
}
}   // namespace ns_PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection_bool
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x142568f80
namespace ns_PathFollowerStateFollowPathToParameter_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct PathFollowerStateFollowPathToParameter
{
    void PathFollowerStateFollowPathToParameter_dtor();
    PathFollowerStateFollowPathToParameter* PathFollowerStateFollowPathToParameter_scalar_deleting_dtor(uint32_t deleteFlags);
};

PathFollowerStateFollowPathToParameter*
PathFollowerStateFollowPathToParameter::PathFollowerStateFollowPathToParameter_scalar_deleting_dtor(uint32_t deleteFlags)
{
    PathFollowerStateFollowPathToParameter_dtor();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_PathFollowerStateFollowPathToParameter_scalar_deleting_dtor

// @f4 0x142b40750  bscore/bscoremath.h:47
extern float DEG_1_PathFollowerStateFollowToParameter;
extern float DEG_15_PathFollowerStateFollowToParameter;

// Derives one global setting from another at startup.
void init_DEG_15_PathFollowerStateFollowToParameter()
{
    DEG_15_PathFollowerStateFollowToParameter = DEG_1_PathFollowerStateFollowToParameter * 15.0f;
}

// @f4 0x142b40770  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PathFollowerStateFollowToParameter {
extern float DEG_TO_RAD_PathFollowerStateFollowToParameter;
extern float DEG_1_PathFollowerStateFollowToParameter;

void init_DEG_1_PathFollowerStateFollowToParameter()
{
    DEG_1_PathFollowerStateFollowToParameter = DEG_TO_RAD_PathFollowerStateFollowToParameter;
}
}   // namespace ns_init_DEG_1_PathFollowerStateFollowToParameter

// @f4 0x142b40790  bspathfinding/PathFollowerStateFollowToParameter.cpp:35
extern float DEG_15_PathFollowerStateFollowToParameter;
extern float MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC;

void init_MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC()
{
    MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC = DEG_15_PathFollowerStateFollowToParameter;
}

// @f4 0x142b407b0  bspathfinding/PathFollowerStateFollowToParameter.cpp:40
namespace ns_init_bPathFollowerTweenBackToPathCenter {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bPathFollowerTweenBackToPathCenter;   // INISetting "bPathFollowerTweenBackToPathCenter:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bPathFollowerTweenBackToPathCenter();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPathFollowerTweenBackToPathCenter:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bPathFollowerTweenBackToPathCenter:Pathfinding" (the key of the setting at bPathFollowerTweenBackToPathCenter)
void InitINISetting_bPathFollowerTweenBackToPathCenter_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bPathFollowerTweenBackToPathCenter);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bPathFollowerTweenBackToPathCenter);
}
}   // namespace ns_init_bPathFollowerTweenBackToPathCenter

// @f4 0x142b40880  bspathfinding/MovementDefines.h:247
extern float DEG_15_PathFollowerStateFollowToParameter;
extern float fMaxAngleToConsiderForwardC_PathFollowerStateFollowToParameter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateFollowToParameter()
{
    fMaxAngleToConsiderForwardC_PathFollowerStateFollowToParameter = DEG_15_PathFollowerStateFollowToParameter;
}

// @f4 0x142b408a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PathFollowerStateFollowToParameter {
extern float DEG_1_PathFollowerStateFollowToParameter;
extern float fSmallAngleS_PathFollowerStateFollowToParameter;

void init_Movement_Constants_fSmallAngleS_PathFollowerStateFollowToParameter()
{
    fSmallAngleS_PathFollowerStateFollowToParameter = DEG_1_PathFollowerStateFollowToParameter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathFollowerStateFollowToParameter

// @f4 0x142b408c0  bspathfinding/MovementDefines.h:208
extern float DEG_1_PathFollowerStateFollowToParameter;
extern float fSmallAngleSpeedS_PathFollowerStateFollowToParameter;

void init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateFollowToParameter()
{
    fSmallAngleSpeedS_PathFollowerStateFollowToParameter = DEG_1_PathFollowerStateFollowToParameter;
}

// @f4 0x142c040c0
namespace ns_atexit_bPathFollowerTweenBackToPathCenter {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bPathFollowerTweenBackToPathCenter;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bPathFollowerTweenBackToPathCenter:Pathfinding" (the key of the setting at bPathFollowerTweenBackToPathCenter)
void DestroyINISetting_bPathFollowerTweenBackToPathCenter_Pathfinding()
{
	bPathFollowerTweenBackToPathCenter = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bPathFollowerTweenBackToPathCenter));
	Setting_dtor(&bPathFollowerTweenBackToPathCenter);
}
}   // namespace ns_atexit_bPathFollowerTweenBackToPathCenter

// @f4 0x142c04100


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fDistFromPathForFollowingRadiusMultSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDistFromPathForFollowingRadiusMult:Pathfinding" (the key of the setting at fDistFromPathForFollowingRadiusMultSC)
void DestroyINISetting_fDistFromPathForFollowingRadiusMult_Pathfinding()
{
	fDistFromPathForFollowingRadiusMultSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDistFromPathForFollowingRadiusMultSC));
	Setting_dtor(&fDistFromPathForFollowingRadiusMultSC);
}
