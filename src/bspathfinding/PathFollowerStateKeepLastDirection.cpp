// Functions of bspathfinding/PathFollowerStateKeepLastDirection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include <atomic>
#include <float.h>
#include "shared/BSPathingStreamRead.h"
#include "shared/DispatchObject.h"
#include "shared/IPathFollowerState.h"
#include "types/ICheckEndReachedFunctor.h"

// @f4 0x142568fe0  bspathfinding/PathFollowerStateKeepLastDirection.cpp:32
namespace ns_PathFollowerStateKeepLastDirection_ctor {
struct PathFollowerStateKeepLastDirection;

class ICheckEndReachedFunctor;
struct PathFollowerStateKeepLastDirection
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    float LastDirectionEuler_x; // +0x10
    float LastDirectionEuler_y; // +0x14
    float LastDirectionEuler_z; // +0x18
    uint8_t pad1c[0x4];
    int fLastSpeed; // +0x20
    uint8_t pad24[0x4];
    ICheckEndReachedFunctor* pCheckEndReachedFunctor; // +0x28
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char PathFollowerStateKeepLastDirection_vftable[];
void IPathFollowerState_ctor(void*);

void* PathFollowerStateKeepLastDirection_ctor(PathFollowerStateKeepLastDirection* apArg1)
{
    IPathFollowerState_ctor(apArg1);
    apArg1->m0 = PathFollowerStateKeepLastDirection_vftable;
    apArg1->LastDirectionEuler_x = NiPoint3_ZERO;
    apArg1->LastDirectionEuler_y = NiPoint3_ZERO_y;
    (&apArg1->LastDirectionEuler_z)[0] = NiPoint3_ZERO_z;
    apArg1->fLastSpeed = 0;
    apArg1->pCheckEndReachedFunctor = 0;
    return apArg1;
}
}   // namespace ns_PathFollowerStateKeepLastDirection_ctor

// @f4 0x142569040  bspathfinding/PathFollowerStateKeepLastDirection.cpp:38
extern const char PathFollowerStateKeepLastDirection_vftable[];
void IPathFollowerState_dtor(DispatchObject* self);

void PathFollowerStateKeepLastDirection_dtor(DispatchObject* self)
{
    self->dispatch = PathFollowerStateKeepLastDirection_vftable;
    IPathFollowerState_dtor(self);
}

// @f4 0x142569060  bspathfinding/PathFollowerStateKeepLastDirection.cpp:46
struct QueryState
{
    void* owner;
    void* filter;
    __m128 direction;
    float distance;
    const void* context;

    void PathFollowerStateKeepLastDirection_Init_float(const __m128& direction, float distance, const void* context);
};

void QueryState::PathFollowerStateKeepLastDirection_Init_float(const __m128& queryDirection, float queryDistance,
                              const void* queryContext)
{
    _mm_store_ps(direction.m128_f32, _mm_load_ps(queryDirection.m128_f32));
    distance = queryDistance;
    context = queryContext;
}

// @f4 0x142569080  bspathfinding/PathFollowerStateKeepLastDirection.cpp:54
// Stores a 16-byte vector into the object's member at offset 0x10.
void PathFollowerStateKeepLastDirection_Init(void* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(static_cast<char*>(object) + 0x10) = *value;
}

// @f4 0x142569210  bspathfinding/PathFollowerStateKeepLastDirection.cpp:85
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, slot 4 a 32-bit value)
class KeepDirectionSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
};

// src: reasoned layout from this function: the ID map (slot 1 gives an object's saved ID)
class KeepDirectionIDMap {
public:
    virtual void v00();
    virtual uint32_t GetID(const void* object);
};

// src: RTTI (.?AVPathFollowerStateKeepLastDirection@@); fields from this function
struct PathFollowerStateKeepLastDirectionView {
    uint8_t unk00[0x10];
    float x;          // 10
    float y;          // 14
    float z;          // 18
    uint8_t unk1C[4];
    float unk20;      // 20
    uint8_t unk24[4];
    void* target;     // 28
};

// src: RTTI (slot 2 of PathFollowerStateKeepLastDirection's vtable); the function's name is not known. Saves the
// direction, the float at +0x20 and the saved ID of the object at +0x28.
void PathFollowerStateKeepLastDirection_SaveGame(PathFollowerStateKeepLastDirectionView* state, KeepDirectionSaveStream* stream, KeepDirectionIDMap* ids)
{
    stream->WriteFloat(state->x);
    stream->WriteFloat(state->y);
    stream->WriteFloat(state->z);
    stream->WriteFloat(state->unk20);
    uint32_t id = ids->GetID(state->target);
    stream->WriteUInt32(id);
}

// @f4 0x142569290  bspathfinding/PathFollowerStateKeepLastDirection.cpp:98
namespace ns_PathFollowerStateKeepLastDirection_LoadGame {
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


// Keeps moving in the last direction.  src: PC_PDB_2019 PathFollowerStateKeepLastDirection
class PathFollowerStateKeepLastDirection : public IPathFollowerState {
public:
    virtual void LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper);

    NiPoint3A LastDirectionEuler;
    float fLastSpeed;
    const ICheckEndReachedFunctor* pCheckEndReachedFunctor;
};

// Reads the last direction and speed, then the end-reached functor by its id.  src: PC_PDB_2019 0x142569290
void PathFollowerStateKeepLastDirection::LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper)
{
    BSPathingStream::Trait<NiPoint3A>::Read(arStream, LastDirectionEuler);
    arStream.ReadFloat(fLastSpeed);
    uint32_t uifunctorIndex = 0xffffffff;
    arStream.ReadUInt32(uifunctorIndex);
    pCheckEndReachedFunctor = arFunctorMapper.GetCheckEndReachedFunctorFromIndex(uifunctorIndex);
}
}   // namespace ns_PathFollowerStateKeepLastDirection_LoadGame

// @f4 0x142569320
namespace ns_PathFollowerStateKeepLastDirection_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IPathFollowerState_dtor(void* object);

// src: RTTI (PathFollowerStateKeepLastDirection, vtable slot 0 is its scalar deleting destructor)
class PathFollowerStateKeepLastDirection
{
public:
	virtual ~PathFollowerStateKeepLastDirection() { IPathFollowerState_dtor(this); }

	void* PathFollowerStateKeepLastDirection_scalar_deleting_dtor(unsigned int flags);
};

void* PathFollowerStateKeepLastDirection::PathFollowerStateKeepLastDirection_scalar_deleting_dtor(unsigned int flags)
{
	this->PathFollowerStateKeepLastDirection::~PathFollowerStateKeepLastDirection();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_PathFollowerStateKeepLastDirection_scalar_deleting_dtor

// @f4 0x142b408e0  bscore/bscoremath.h:47
extern float DEG_1_PathFollowerStateKeepLastDirection;
extern float DEG_15_PathFollowerStateKeepLastDirection;

// Derives one global setting from another at startup.
void init_DEG_15_PathFollowerStateKeepLastDirection()
{
    DEG_15_PathFollowerStateKeepLastDirection = DEG_1_PathFollowerStateKeepLastDirection * 15.0f;
}

// @f4 0x142b40900  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PathFollowerStateKeepLastDirection;
extern float DEG_1_PathFollowerStateKeepLastDirection;

void init_DEG_1_PathFollowerStateKeepLastDirection()
{
    DEG_1_PathFollowerStateKeepLastDirection = DEG_TO_RAD_PathFollowerStateKeepLastDirection;
}

// @f4 0x142b40920  bspathfinding/MovementDefines.h:247
extern float DEG_15_PathFollowerStateKeepLastDirection;
extern float fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection()
{
    fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection = DEG_15_PathFollowerStateKeepLastDirection;
}

// @f4 0x142b40940  bspathfinding/MovementDefines.h:205
extern float DEG_1_PathFollowerStateKeepLastDirection;
extern float fSmallAngleS_PathFollowerStateKeepLastDirection;

void init_Movement_Constants_fSmallAngleS_PathFollowerStateKeepLastDirection()
{
    fSmallAngleS_PathFollowerStateKeepLastDirection = DEG_1_PathFollowerStateKeepLastDirection;
}

// @f4 0x142b40960  bspathfinding/MovementDefines.h:208
extern float DEG_1_PathFollowerStateKeepLastDirection;
extern float fSmallAngleSpeedS_PathFollowerStateKeepLastDirection;

void init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateKeepLastDirection()
{
    fSmallAngleSpeedS_PathFollowerStateKeepLastDirection = DEG_1_PathFollowerStateKeepLastDirection;
}
