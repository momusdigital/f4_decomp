// Functions of bspathfinding/PathFollowerStatePlayIdle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "fields/PathFollowerStatePlayIdle.h"
#include "types/PathFollowerStatePlayIdle.h"

// @f4 0x142567a40  bspathfinding/PathFollowerStatePlayIdle.cpp:31
uint64_t MovementCorrection_Write(uint64_t);
uint64_t IdleResultMovementData_Write(uint64_t, uint64_t);
class DispatchInterface142567a40_36 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142567a40_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface142567a40_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t PathIdleData_Write(uint64_t self, uint64_t arStream)
{
    MovementCorrection_Write((self + 4));
    IdleResultMovementData_Write(self + 0xa0, arStream);
    const float value4 = *reinterpret_cast<const float*>(self + 0x180);
    reinterpret_cast<DispatchInterface142567a40_36*>(arStream)->Invoke(value4);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(self + 0x184);
    reinterpret_cast<DispatchInterface142567a40_46*>(arStream)->Invoke(static_cast<uint32_t>(value7));
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>(self + 0x185);
    return reinterpret_cast<DispatchInterface142567a40_60*>(arStream)->Invoke(static_cast<uint32_t>(value10));
}

// @f4 0x142567ab0  bspathfinding/PathFollowerStatePlayIdle.cpp:41
struct BSPathingStreamRead {
    virtual void vf0() = 0;
    virtual void DoRead_2(float* out) = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void DoRead_11(bool* out) = 0;
};

void MovementCorrection_Read(unsigned char* correction, BSPathingStreamRead* stream); // MovementCorrection::Read // src: PDB 1.10.155
void IdleResultMovementData_Read(unsigned char* idleData, BSPathingStreamRead* stream);   // IdleResultMovementData::Read // src: PDB 1.10.155

struct PathIdleData { // src: PDB 1.10.155
    unsigned int m_uiRefCount;       // 0x0, BSIntrusiveRefCounted
    unsigned char Correction[0x9c];  // 0x4
    unsigned char IdleData[0xe0];    // 0xa0
    float StrafingZAngle;            // 0x180
    bool UsingGoalAngle;             // 0x184
    bool StrafingIdle;               // 0x185
};

void PathIdleData_Read(PathIdleData* self, BSPathingStreamRead* arStream) { // PathIdleData::Read // src: PDB 1.10.155
    MovementCorrection_Read(self->Correction, arStream);
    IdleResultMovementData_Read(self->IdleData, arStream);
    arStream->DoRead_2(&self->StrafingZAngle);
    arStream->DoRead_11(&self->UsingGoalAngle);
    arStream->DoRead_11(&self->StrafingIdle);
}

// @f4 0x142567b20  bspathfinding/PathFollowerStatePlayIdle.cpp:54
namespace ns_PathFollowerStatePlayIdle_ctor {
struct PathFollowerStatePlayIdle
{
	void** pVtable;
	unsigned __int64 spIdleData;
	unsigned int eState;
};
extern void* PathFollowerStatePlayIdle_vftable[];
void IPathFollowerState_ctor(PathFollowerStatePlayIdle* apThis);

PathFollowerStatePlayIdle* PathFollowerStatePlayIdle_ctor(PathFollowerStatePlayIdle* apThis)
{
	IPathFollowerState_ctor(apThis);
	apThis->pVtable = PathFollowerStatePlayIdle_vftable;
	apThis->spIdleData = 0;
	apThis->eState = ::PathFollowerStatePlayIdle::STATE_IDLE;
	return apThis;
}
}   // namespace ns_PathFollowerStatePlayIdle_ctor

// @f4 0x142567b50  bspathfinding/PathFollowerStatePlayIdle.cpp:60
namespace ns_PathFollowerStatePlayIdle_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MovementCorrection_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void IPathFollowerState_dtor(void* self);
extern "C" void* PathFollowerStatePlayIdle_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct PathFollowerStatePlayIdle {
    void* vtable;
    long* spIdleData;
};

extern "C" void PathFollowerStatePlayIdle_dtor(PathFollowerStatePlayIdle* self)
{
    long* ref = self->spIdleData;
    self->vtable = &PathFollowerStatePlayIdle_vftable;
    if (ref != nullptr) {
        if (_InterlockedDecrement(ref) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(ref) + 0x170);
            MovementCorrection_dtor(reinterpret_cast<uint8_t*>(ref) + 4);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ref, false);
        }
    }
    IPathFollowerState_dtor(self);
}
}   // namespace ns_PathFollowerStatePlayIdle_dtor

// @f4 0x142567bd0  bspathfinding/PathFollowerStatePlayIdle.cpp:68
extern const float NiPoint3_ZERO[3];  // the zero point

void PathFollowerStatePlayIdle_Init_NiPoint3(void* object, void* first, void* second, const float* offset, float radius, void* third);

// Calls PathFollowerStatePlayIdle_Init_NiPoint3 with the zero point NiPoint3_ZERO as the offset and a radius of 0.
void PathFollowerStatePlayIdle_Init(void* object, void* first, void* second, void* third)
{
    PathFollowerStatePlayIdle_Init_NiPoint3(object, first, second, NiPoint3_ZERO, 0.0f, third);
}

// @f4 0x142567df0  bspathfinding/PathFollowerStatePlayIdle.cpp:160
namespace ns_PathFollowerStatePlayIdle_OnPlayIdleResult {
struct Counted_142568a00 {
    volatile long refCount;
};

void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(Counted_142568a00* object);  // drops one reference

// Moves the state at +0x10 on (4 becomes 5, anything else 3) and drops the reference held at +0x8.
void PathFollowerStatePlayIdle_OnPlayIdleResult(char* object)
{
    uint32_t& state = *reinterpret_cast<uint32_t*>(object + 0x10);
    state = state == 4 ? 5 : 3;
    Counted_142568a00* held = *reinterpret_cast<Counted_142568a00**>(object + 8);
    if (held) {
        *reinterpret_cast<Counted_142568a00**>(object + 8) = 0;
        BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(held);
    }
}
}   // namespace ns_PathFollowerStatePlayIdle_OnPlayIdleResult

// @f4 0x142567e30  bspathfinding/PathFollowerStatePlayIdle.cpp:121

// src: reasoned layout: the interface the idle player is asked for; slot 6 reports whether the idle still plays
class PlayIdleInterface {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual bool IsPlaying();  // slot 6
};

extern char IMovementSelectIdle_TypeString;  // the identifier of the interface asked for

// src: reasoned layout: an object that hands out interfaces by identifier (slot 3)
class IMovementControllerRegisterInterface {
public:
    virtual void Slot00();
    virtual void RegisterInterface();
    virtual void Slot02();
    virtual PlayIdleInterface* GetInterface(const void* id);  // slot 3
};

// src: reasoned layout from this function: the path-following context, its idle source at +0x38
struct PathFollowerStateUpdateData {
    uint8_t unk00[0x38];
    IMovementControllerRegisterInterface* pRegisterInterface;  // 38
};


// src: RTTI (slot 1 of PathFollowerStatePlayIdle's vtable); the function's name is not known. Steps the idle
// state: 5 moves to 3; 3 waits while the context's idle still plays, then moves to 2; 2 reports 1.
int PathFollowerStatePlayIdle_Update(PathFollowerStatePlayIdle* follower, PathFollowerStateUpdateData* context)
{
    switch (follower->eState) {
    case 0:
        return 0;
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        if (context->pRegisterInterface) {
            PlayIdleInterface* idle = context->pRegisterInterface->GetInterface(&IMovementSelectIdle_TypeString);
            if (idle && idle->IsPlaying()) {
                return 0;
            }
        }
        follower->eState = 2;
        return 1;
    case 5:
        follower->eState = 3;
        return 0;
    }
    return 0;
}

// @f4 0x142567eb0  bspathfinding/PathFollowerStatePlayIdle.cpp:174
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);

void PathFollowerStatePlayIdle_SaveGame(int64_t self,int64_t *arStream)

{

  bool value1;

  value1 = *(int64_t *)&((fields::PathFollowerStatePlayIdle *)self)->spIdleData_pPtr != 0;

  (*reinterpret_cast<const StoredCallback1*>((*arStream + 0x50)))((uint64_t)(arStream), (uint64_t)(value1));

  if (value1) {

    (*reinterpret_cast<const StoredCallback2*>((*arStream + 0x58)))((uint64_t)(arStream), (uint64_t)(*(uint32_t *)(*(int64_t *)&((fields::PathFollowerStatePlayIdle *)self)->spIdleData_pPtr + 0x178)));

  }

  (*reinterpret_cast<const StoredCallback3*>((*arStream + 0x20)))((uint64_t)(arStream), (uint64_t)(*(uint32_t *)&((fields::PathFollowerStatePlayIdle *)self)->eState));

  return;

}

// @f4 0x142567f20  bspathfinding/PathFollowerStatePlayIdle.cpp:193
namespace ns_PathFollowerStatePlayIdle_LoadGame {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

struct PathIdleData;

PathIdleData* MemoryManager_Allocate(uint64_t* manager, uint64_t size, uint32_t alignment, bool aligned);
PathIdleData* PathIdleData_ctor(PathIdleData* data);
void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(PathIdleData* data);

struct PathIdleData
{
    long uiRefCount;
    uint8_t unk04[0x174];
    uint8_t unk178;
};

struct PathFollowerStatePlayIdle
{
    uint8_t unk00[8];
    PathIdleData* spIdleData;
    uint32_t eState;
};

struct BSPathingStreamRead
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t* value);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(bool* needed);
    virtual void unk58();
    virtual void unk60(void* data);
};

void PathFollowerStatePlayIdle_LoadGame(PathFollowerStatePlayIdle* target, BSPathingStreamRead* source)
{
    bool needed = false;
    source->unk50(&needed);
    if (needed) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        PathIdleData* fresh = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x190, 0, false);
        if (fresh)
            fresh = PathIdleData_ctor(fresh);
        PathIdleData* old = target->spIdleData;
        if (fresh != old) {
            if (fresh)
                _InterlockedIncrement(&fresh->uiRefCount);
            target->spIdleData = fresh;
            BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(old);
        }
        source->unk60(&target->spIdleData->unk178);
    }
    uint32_t value;
    source->unk20(&value);
    target->eState = value;
}
}   // namespace ns_PathFollowerStatePlayIdle_LoadGame

// @f4 0x142567fe0  bspathfinding/bspathingstream.h:142
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142567fe0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_PathFollowerStatePlayIdle_STATE(Source142567fe0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}

// @f4 0x142568010  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_PathFollowerStatePlayIdle {
// Counted-pointer assignment: when the object changes, adds a reference to the new one (count at +0x00), stores it
// and releases the old one.

struct CountedData
{
	long refCount;  // 00
};

void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(CountedData* a_object);

struct CountedDataPtr
{
	CountedDataPtr* BSTSmartPointer_operator_assign_PathFollowerStatePlayIdle(const CountedDataPtr& a_rhs);

	CountedData* ptr;  // 00
};

CountedDataPtr* CountedDataPtr::BSTSmartPointer_operator_assign_PathFollowerStatePlayIdle(const CountedDataPtr& aRhs)
{
	CountedData* object = aRhs.ptr;
	CountedData* old = ptr;
	if (object != old) {
		if (object)
			_InterlockedIncrement(&object->refCount);
		ptr = object;
		BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(old);
	}
	return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathFollowerStatePlayIdle

// @f4 0x142568040
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void PathFollowerStatePlayIdle_dtor(void*, int);

void* PathFollowerStatePlayIdle_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PathFollowerStatePlayIdle_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x142b406b0  bscore/bscoremath.h:47
extern float DEG_1_PathFollowerStatePlayIdle;
extern float DEG_15_PathFollowerStatePlayIdle;

// Derives one global setting from another at startup.
void init_DEG_15_PathFollowerStatePlayIdle()
{
    DEG_15_PathFollowerStatePlayIdle = DEG_1_PathFollowerStatePlayIdle * 15.0f;
}

// @f4 0x142b406d0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PathFollowerStatePlayIdle;
extern float DEG_1_PathFollowerStatePlayIdle;

void init_DEG_1_PathFollowerStatePlayIdle()
{
    DEG_1_PathFollowerStatePlayIdle = DEG_TO_RAD_PathFollowerStatePlayIdle;
}

// @f4 0x142b406f0  bspathfinding/MovementDefines.h:247
extern float DEG_15_PathFollowerStatePlayIdle;
extern float fMaxAngleToConsiderForwardC_PathFollowerStatePlayIdle;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStatePlayIdle()
{
    fMaxAngleToConsiderForwardC_PathFollowerStatePlayIdle = DEG_15_PathFollowerStatePlayIdle;
}

// @f4 0x142b40710  bspathfinding/MovementDefines.h:205
extern float DEG_1_PathFollowerStatePlayIdle;
extern float fSmallAngleS_PathFollowerStatePlayIdle;

void init_Movement_Constants_fSmallAngleS_PathFollowerStatePlayIdle()
{
    fSmallAngleS_PathFollowerStatePlayIdle = DEG_1_PathFollowerStatePlayIdle;
}

// @f4 0x142b40730  bspathfinding/MovementDefines.h:208
extern float DEG_1_PathFollowerStatePlayIdle;
extern float fSmallAngleSpeedS_PathFollowerStatePlayIdle;

void init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStatePlayIdle()
{
    fSmallAngleSpeedS_PathFollowerStatePlayIdle = DEG_1_PathFollowerStatePlayIdle;
}
