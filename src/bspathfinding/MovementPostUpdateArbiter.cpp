// Functions of bspathfinding/MovementPostUpdateArbiter in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <type_traits>
#include "NiMatrix3.h"
#include "BSIntrusiveRefCounted.h"
#include "IMovementState.h"
#include <string.h>
#include "BSTArray.h"
#include "shared/CreatorObject.h"
#include "shared/DispatchObject.h"
#include "shared/FactoryBase.h"
#include "shared/MovementArbiter.h"
#include "stddef.h"
#include "types/IMovementQueryDeltas.h"
#include "types/IMovementDeltaStore.h"
#include "types/MemoryManager.h"
#include "shared/BSTDerivedCreator.h"

// @f4 0x1425391d0  bspathfinding/MovementPostUpdateArbiter.cpp:37
namespace ns_IMovementQueryDeltas_dtor {
extern const char IMovementQueryDeltas_vftable[];
void IMovementInterface_dtor(DispatchObject* self);

void IMovementQueryDeltas_dtor(DispatchObject* self)
{
    self->dispatch = IMovementQueryDeltas_vftable;
    IMovementInterface_dtor(self);
}
}   // namespace ns_IMovementQueryDeltas_dtor

// @f4 0x1425391f0  bspathfinding/MovementPostUpdateArbiter.cpp:40
namespace ns_IMovementDeltaStore_dtor {
extern const char IMovementDeltaStore_vftable[];
void IMovementInterface_dtor(DispatchObject* self);

void IMovementDeltaStore_dtor(DispatchObject* self)
{
    self->dispatch = IMovementDeltaStore_vftable;
    IMovementInterface_dtor(self);
}
}   // namespace ns_IMovementDeltaStore_dtor

// @f4 0x142539210  bspathfinding/MovementPostUpdateArbiter.cpp:48
namespace ns_MovementPostUpdateArbiter_ctor {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class MovementArbiter_ctor_
{
public:
    MovementArbiter_ctor_() throw();
    virtual void Dummy0();

    char pad08[0x18 - 0x8];
};

class __declspec(novtable) MovementArbiter : public MovementArbiter_ctor_
{
public:
    MovementArbiter() throw() {}
    virtual void GetPipelineStage();
};



struct StateData
{
    StateData() throw();

    char pad00[0x60];
};

struct NiPoint3
{
    NiPoint3() throw() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
    float x, y, z;
};

class MovementPostUpdateArbiter : public MovementArbiter, public IMovementQueryDeltas, public IMovementDeltaStore
{
public:
    MovementPostUpdateArbiter() throw();
    virtual void Dummy4();

    char pad28[0x30 - 0x28];
    StateData deltas;    // 0x30
    NiPoint3 vec;                 // 0x90
    uint8_t flag;                       // 0x9c
    char pad9d[3];
    uint64_t extra;                     // 0xa0
};

MovementPostUpdateArbiter::MovementPostUpdateArbiter() throw()
{
    flag = 0;
    extra = 0;
}
}   // namespace ns_MovementPostUpdateArbiter_ctor

// @f4 0x1425392a0  bspathfinding/MovementPostUpdateArbiter.cpp:54
namespace ns_MovementPostUpdateArbiter_dtor {
// Target vftable and the subobject vtables used during teardown.  src: RTTI / vtable layout
extern "C" {
extern char MovementPostUpdateArbiter_vftable_MovementArbiter[];
extern char MovementPostUpdateArbiter_vftable_IMovementQueryDeltas[];
extern char MovementPostUpdateArbiter_vftable_IMovementDeltaStore[];
extern char IMovementQueryDeltas_vftable[];
extern char IMovementDeltaStore_vftable[];
extern char IMovementQueryDeltas_TypeString[];
extern char IMovementDeltaStore_TypeString[];
void IMovementInterface_dtor(void* obj);
void MovementArbiter_dtor(void* obj);
}

struct VTable {
    void* slots[4];
    void (*invoke)(void* self, void* arg);
};

struct Polymorphic {
    VTable* vtable;
};

struct Arbiter {
    VTable* vtable;                 // 0x00
    char reserved0[0x10];           // 0x08
    Polymorphic query;              // 0x18
    Polymorphic store;              // 0x20
    char reserved1[0x78];           // 0x28
    Polymorphic* observer;          // 0xa0
};

// MovementPostUpdateArbiter teardown: release the observer, destroy the two interface subobjects, then the base.
// src: RTTI (??_R0?AVMovementPostUpdateArbiter@@@8) and the vtable it owns
void MovementPostUpdateArbiter_teardown(Arbiter* self) {
    self->vtable = (VTable*)MovementPostUpdateArbiter_vftable_MovementArbiter;
    self->query.vtable = (VTable*)MovementPostUpdateArbiter_vftable_IMovementQueryDeltas;
    self->store.vtable = (VTable*)MovementPostUpdateArbiter_vftable_IMovementDeltaStore;

    if (self->observer) {
        Polymorphic* observer = self->observer;
        observer->vtable->invoke(observer, IMovementQueryDeltas_TypeString);
        observer = self->observer;
        observer->vtable->invoke(observer, IMovementDeltaStore_TypeString);
        self->observer = NULL;
    }

    self->store.vtable = (VTable*)IMovementDeltaStore_vftable;
    IMovementInterface_dtor(&self->store);
    self->query.vtable = (VTable*)IMovementQueryDeltas_vftable;
    IMovementInterface_dtor(&self->query);

    MovementArbiter_dtor(self);
}
}   // namespace ns_MovementPostUpdateArbiter_dtor

// @f4 0x142539350  bspathfinding/MovementPostUpdateArbiter.cpp:64
namespace ns_MovementPostUpdateArbiter_GetPipelineStage {
extern int S4_MovementPostUpdateArbiter;
extern unsigned char typeString_MovementPostUpdateArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPostUpdateArbiter_QClassArbiterType_typeString();

void* MovementPostUpdateArbiter_GetPipelineStage()
{
    if ((S4_MovementPostUpdateArbiter & 1) == 0)
    {
        S4_MovementPostUpdateArbiter = S4_MovementPostUpdateArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementPostUpdateArbiter, "Post Update Arbiter");
        atexit_atonexit(atexit_MovementPostUpdateArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementPostUpdateArbiter;
}
}   // namespace ns_MovementPostUpdateArbiter_GetPipelineStage

// @f4 0x1425393b0  bspathfinding/MovementPostUpdateArbiter.cpp:75
namespace ns_MovementPostUpdateArbiter_GetArbiterType {
extern int S4_MovementPostUpdateArbiter;
extern unsigned char typeString_MovementPostUpdateArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPostUpdateArbiter_QClassArbiterType_typeString();

void* MovementPostUpdateArbiter_GetArbiterType()
{
    if ((S4_MovementPostUpdateArbiter & 1) == 0)
    {
        S4_MovementPostUpdateArbiter = S4_MovementPostUpdateArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementPostUpdateArbiter, "Post Update Arbiter");
        atexit_atonexit(atexit_MovementPostUpdateArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementPostUpdateArbiter;
}
}   // namespace ns_MovementPostUpdateArbiter_GetArbiterType

// @f4 0x142539410  bspathfinding/MovementPostUpdateArbiter.cpp:85
namespace ns_MovementPostUpdateArbiter_QClassArbiterType {
extern int S4_MovementPostUpdateArbiter;
extern unsigned char typeString_MovementPostUpdateArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPostUpdateArbiter_QClassArbiterType_typeString();

void* MovementPostUpdateArbiter_QClassArbiterType()
{
    if ((S4_MovementPostUpdateArbiter & 1) == 0)
    {
        S4_MovementPostUpdateArbiter = S4_MovementPostUpdateArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementPostUpdateArbiter, "Post Update Arbiter");
        atexit_atonexit(atexit_MovementPostUpdateArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementPostUpdateArbiter;
}
}   // namespace ns_MovementPostUpdateArbiter_QClassArbiterType

// @f4 0x142539470  bspathfinding/MovementPostUpdateArbiter.cpp:94
// Virtual slot 3: the arbiter's stage index.
unsigned char MovementPostUpdateArbiter_GetArbiterSaveType()
{
    return 3;
}

// @f4 0x142539480  bspathfinding/MovementPostUpdateArbiter.cpp:102
// Returns a small constant stage index.
unsigned char MovementPostUpdateArbiter_QClassArbiterSaveType()
{
    return 3;
}

// @f4 0x142539490  bspathfinding/MovementPostUpdateArbiter.cpp:110
namespace ns_MovementPostUpdateArbiter_RegisterWithController {
class MovementPostUpdateArbiter;

extern const void* IMovementQueryDeltas_TypeString;  // an interface id
extern const void* IMovementDeltaStore_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPostUpdateArbiter's vtable); the function's name is not known. Keeps the registry at +0xA0 and asks it
// for its two interfaces, stored at +0x18 and +0x20.
void MovementPostUpdateArbiter_RegisterWithController(MovementPostUpdateArbiter* object, IMovementControllerRegisterInterface& arRegisterInterface)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0xA0) = &arRegisterInterface;
    arRegisterInterface.Find(&IMovementQueryDeltas_TypeString, bytes + 0x18);
    (*reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0xA0))->Find(&IMovementDeltaStore_TypeString, bytes + 0x20);
}
}   // namespace ns_MovementPostUpdateArbiter_RegisterWithController

// @f4 0x1425394e0  bspathfinding/MovementPostUpdateArbiter.cpp:127
namespace ns_MovementPostUpdateArbiter_UnregisterWithController {
class MovementPostUpdateArbiter;

extern const void* IMovementQueryDeltas_TypeString;  // an interface id
extern const void* IMovementDeltaStore_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementPostUpdateArbiter's vtable); the function's name is not known. Withdraws its two interfaces from the
// registry kept at +0xA0 and forgets the registry.
void MovementPostUpdateArbiter_UnregisterWithController(MovementPostUpdateArbiter* object)
{
    IMovementControllerRegisterInterface*& registry = *reinterpret_cast<IMovementControllerRegisterInterface**>(reinterpret_cast<char*>(object) + 0xA0);
    if (registry) {
        registry->Remove(&IMovementQueryDeltas_TypeString);
        registry->Remove(&IMovementDeltaStore_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementPostUpdateArbiter_UnregisterWithController

// @f4 0x142539530  bspathfinding/MovementPostUpdateArbiter.cpp:146
namespace ns_MovementPostUpdateArbiter_Init {
// Polymorphic helper held by the arbiter; the two calls below are virtual slots 3 and 4.
struct IMovementState {
    virtual void slot0() = 0;
    virtual void DoGetNumericID() = 0;
    virtual void DoGetPathingLocation() = 0;
    virtual void collect(void* out) = 0;
    virtual void finish(void* out) = 0;
};

struct MovementPostUpdateArbiter {
    char reserved0[0x10];
    IMovementState* helper;
    char reserved1[0x58];
    char collected[0xC];
    char finished[0x4];
};

void MovementPostUpdateArbiter_Init(MovementPostUpdateArbiter* self) {
    self->helper->collect(&self->collected);
    return self->helper->finish(&self->finished);
}
}   // namespace ns_MovementPostUpdateArbiter_Init

// @f4 0x142539570  bspathfinding/MovementPostUpdateArbiter.cpp:157
namespace ns_MovementPostUpdateArbiter_UpdateSmallDelta {
struct MovementPostUpdateArbiter;
struct MovementUpdateDataSmallDelta;
struct IMovementState;

struct MovementPostUpdateArbiter
{
    uint8_t pad0[0x10];
    IMovementState* pMovementState; // +0x10
    uint8_t pad18[0x18];
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    int State_LastOutputData_fMovementSpeed; // +0x50
    uint8_t pad54[0xc];
    int State_LastOutputData_fTimeDelta; // +0x60
    uint8_t pad64[0xc];
    unsigned char m70; // +0x70
    uint8_t pad71[0xb];
    unsigned char m7c; // +0x7c
    uint8_t pad7d[0xb];
    int State_fLastFrameDelta; // +0x88
    uint8_t pad8c[0x10];
    unsigned char bLastDeltaRequestedStored; // +0x9c
};

struct MovementUpdateDataSmallDelta
{
    uint8_t pad0[0xf0];
    __m128 mf0; // +0xf0
    __m128 m100; // +0x100
    int HandlerOutputData_fMovementSpeed; // +0x110
    uint8_t pad114[0xc];
    int HandlerOutputData_fTimeDelta; // +0x120
};

struct IMovementState
{
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation(void*);
    virtual void DoGetEulerAngles(void*);
};

void MovementPostUpdateArbiter_UpdateSmallDelta(MovementPostUpdateArbiter* apArg1, MovementUpdateDataSmallDelta& arUpdateData)
{
    apArg1->bLastDeltaRequestedStored = 0;
    _mm_store_ps((float*)&apArg1->m30, _mm_load_ps((const float*)&arUpdateData.mf0));
    _mm_store_ps((float*)&apArg1->m40, _mm_load_ps((const float*)&arUpdateData.m100));
    apArg1->State_LastOutputData_fMovementSpeed = arUpdateData.HandlerOutputData_fMovementSpeed;
    apArg1->State_LastOutputData_fTimeDelta = arUpdateData.HandlerOutputData_fTimeDelta;
    apArg1->pMovementState->DoGetLocation(&apArg1->m70);
    apArg1->pMovementState->DoGetEulerAngles(&apArg1->m7c);
    apArg1->State_fLastFrameDelta = arUpdateData.HandlerOutputData_fTimeDelta;
}
}   // namespace ns_MovementPostUpdateArbiter_UpdateSmallDelta

// @f4 0x1425395f0  bspathfinding/MovementPostUpdateArbiter.cpp:173
namespace ns_MovementPostUpdateArbiter_UpdateLargeDelta {
struct Point3
{
    float x;
    float y;
    float z;

    void CopyFrom(const Point3& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct IMovementState
{
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void GetPosition(Point3& position);
    virtual void GetRotation(Point3& rotation);
};

extern Point3 NiPoint3_ZERO;

struct MovementPostUpdateArbiter
{
    void* dispatch;
    void* owner;
    IMovementState* source;
    std::aligned_storage<0x18, 8>::type arbitrationState;
    Point3 pendingPosition;
    float pendingPositionWeight;
    Point3 pendingRotation;
    float pendingRotationWeight;
    float positionBlend;
    std::aligned_storage<0xc, 4>::type positionBlendState;
    float rotationBlend;
    std::aligned_storage<0xc, 4>::type rotationBlendState;
    Point3 position;
    Point3 rotation;
    uint32_t updateId;
    std::aligned_storage<0x10, 4>::type updateState;
    bool pendingUpdate;

    void UpdateLargeDelta(const uint32_t& id);
};

void MovementPostUpdateArbiter::UpdateLargeDelta(const uint32_t& arUpdateData)
{
    pendingPosition.CopyFrom(NiPoint3_ZERO);
    pendingRotation.CopyFrom(NiPoint3_ZERO);
    positionBlend = 0.0f;
    rotationBlend = 0.0f;
    pendingUpdate = false;
    source->GetPosition(position);
    source->GetRotation(rotation);
    updateId = arUpdateData;
}
}   // namespace ns_MovementPostUpdateArbiter_UpdateLargeDelta

// @f4 0x1425396a0  bspathfinding/MovementPostUpdateArbiter.cpp:189
namespace ns_MovementPostUpdateArbiter_SaveGame {
struct MovementPostUpdateArbiter;
class BSPathingStreamWrite;

struct MovementPostUpdateArbiter
{
	char pad00[0x30];
	float State_LastOutputData_MovementRotation_x;
	float State_LastOutputData_MovementRotation_y;
	float State_LastOutputData_MovementRotation_z;
	char pad3c[0x4];
	float State_LastOutputData_RotationSpeed_x;
	float State_LastOutputData_RotationSpeed_y;
	float State_LastOutputData_RotationSpeed_z;
	char pad4c[0x4];
	float State_LastOutputData_fMovementSpeed;
	char pad54[0x1c];
	float State_LastLocation_x;
	float State_LastLocation_y;
	float State_LastLocation_z;
	float State_LastOrientation_x;
	float State_LastOrientation_y;
	float State_LastOrientation_z;
	float State_fLastFrameDelta;
	char pad8c[0x4];
	float LastDeltaRequested_x;
	float LastDeltaRequested_y;
	float LastDeltaRequested_z;
	unsigned char bLastDeltaRequestedStored;
};

class BSPathingStreamWrite
{

public:
	virtual void V0();
	virtual unsigned __int64 V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual unsigned __int64 V10(unsigned int);
};

void MovementPostUpdateArbiter_SaveGame(const MovementPostUpdateArbiter* apThis, BSPathingStreamWrite& arStream)
{
	arStream.V1(apThis->State_LastOutputData_MovementRotation_x);
	arStream.V1(apThis->State_LastOutputData_MovementRotation_y);
	arStream.V1(apThis->State_LastOutputData_MovementRotation_z);
	arStream.V1(apThis->State_LastOutputData_fMovementSpeed);
	arStream.V1(apThis->State_LastOutputData_RotationSpeed_x);
	arStream.V1(apThis->State_LastOutputData_RotationSpeed_y);
	arStream.V1(apThis->State_LastOutputData_RotationSpeed_z);
	arStream.V1(apThis->State_LastLocation_x);
	arStream.V1(apThis->State_LastLocation_y);
	arStream.V1(apThis->State_LastLocation_z);
	arStream.V1(apThis->State_LastOrientation_x);
	arStream.V1(apThis->State_LastOrientation_y);
	arStream.V1(apThis->State_LastOrientation_z);
	arStream.V1(apThis->State_fLastFrameDelta);
	unsigned __int64 u9c2 = arStream.V10(apThis->bLastDeltaRequestedStored);
	unsigned __int64 v0;
	v0 = u9c2;
	if (apThis->bLastDeltaRequestedStored)
	{
	arStream.V1(apThis->LastDeltaRequested_x);
	arStream.V1(apThis->LastDeltaRequested_y);
	unsigned __int64 f982 = arStream.V1(apThis->LastDeltaRequested_z);
	v0 = f982;
	}
}
}   // namespace ns_MovementPostUpdateArbiter_SaveGame

// @f4 0x1425397e0  bspathfinding/MovementPostUpdateArbiter.cpp:205
namespace ns_MovementPostUpdateArbiter_LoadGame {
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }
};
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void Read(float&);
    virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void ReadFlag(bool&);
    void ReadPoint(NiPoint3& p) { Read(p.x); Read(p.y); Read(p.z); }
};
struct __declspec(align(16)) MovementVector { NiPoint3 value; };
// The interface portion ends at 0x30 before the aligned state.
struct ArbiterHeader {
    virtual void LoadGame(BSPathingStreamRead&) = 0;
    char movementInterfaces[40];
};
class MovementPostUpdateArbiter : public ArbiterHeader {
public:
    virtual void LoadGame(BSPathingStreamRead&);
    struct StateData {
        MovementVector delta, angle;
        float time;
        char stateInfo[28];
        NiPoint3 previousDelta;
        float previousTime;
        NiPoint3 previousAngle;
    } State;
    NiPoint3 LastDeltaRequested;
    bool bLastDeltaRequestedStored;
};
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x1425397e0
void MovementPostUpdateArbiter::LoadGame(BSPathingStreamRead& arStream) {
    static_assert(offsetof(MovementPostUpdateArbiter, State) == 0x30, "state");
    static_assert(offsetof(MovementPostUpdateArbiter, bLastDeltaRequestedStored) == 0x9c, "flag");
    arStream.ReadPoint(State.delta.value);
    arStream.Read(State.time);
    arStream.ReadPoint(State.angle.value);
    arStream.ReadPoint(State.previousDelta);
    arStream.Read(State.previousTime);
    arStream.ReadPoint(State.previousAngle);
    LastDeltaRequested = NiPoint3_ZERO;
    arStream.ReadFlag(bLastDeltaRequestedStored);
    if (bLastDeltaRequestedStored) arStream.ReadPoint(LastDeltaRequested);
}
}   // namespace ns_MovementPostUpdateArbiter_LoadGame

// @f4 0x142539950  bspathfinding/MovementPostUpdateArbiter.cpp:223
struct Obj {
    char m_pad[0x38];
    float m_value;
};

float MovementPostUpdateArbiter_GetMovementSpeed(Obj* self) { return self->m_value; }

// @f4 0x142539960  bspathfinding/MovementPostUpdateArbiter.cpp:231
namespace ns_MovementPostUpdateArbiter_GetMovementDirection {
struct MovementPostUpdateArbiter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pMovementState;
    uint8_t unk18;
};

void* MovementPostUpdateArbiter_GetMovementDirection(MovementPostUpdateArbiter* self) {
    return &self->unk18;
}
}   // namespace ns_MovementPostUpdateArbiter_GetMovementDirection

// @f4 0x142539970  bspathfinding/MovementPostUpdateArbiter.cpp:239
namespace ns_MovementPostUpdateArbiter_GetRotationSpeed {
struct MovementPostUpdateArbiter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pMovementState;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* MovementPostUpdateArbiter_GetRotationSpeed(MovementPostUpdateArbiter* self) {
    return &self->unk28;
}
}   // namespace ns_MovementPostUpdateArbiter_GetRotationSpeed

// @f4 0x142539980  bspathfinding/MovementPostUpdateArbiter.cpp:248
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_MovementPostUpdateArbiter_GetPredictedLocation {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

static inline __m128 loadRow(const NiPoint4 &row) { return _mm_load_ps(row.m_pt); }

// Q14: The last column weights Y before X. All three sums use the same grouping.
template <int first, int second> static inline __m128 rotate(const __m128 *axes, __m128 row) {
    NiMatrix3 scaled;
    _mm_store_ps(scaled.m_pEntry[first].m_pt,
                 _mm_mul_ps(_mm_shuffle_ps(row, row, first * 0x55), axes[first]));
    _mm_store_ps(scaled.m_pEntry[second].m_pt,
                 _mm_mul_ps(_mm_shuffle_ps(row, row, second * 0x55), axes[second]));
    _mm_store_ps(scaled.m_pEntry[2].m_pt, _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), axes[2]));
    return _mm_add_ps(_mm_add_ps(loadRow(scaled.m_pEntry[0]), loadRow(scaled.m_pEntry[1])),
                      loadRow(scaled.m_pEntry[2]));
}
static inline NiMatrix3 multiply(const NiMatrix3 &a, const NiMatrix3 &b) {
    const __m128 axes[] = {loadRow(a.m_pEntry[0]), loadRow(a.m_pEntry[1]), loadRow(a.m_pEntry[2])};
    NiMatrix3 result;
    NiPoint4 first = b.m_pEntry[0];
    NiPoint4 second = b.m_pEntry[1];
    _mm_store_ps(result.m_pEntry[0].m_pt, rotate<0, 1>(axes, loadRow(first)));
    NiPoint4 third = b.m_pEntry[2];
    _mm_store_ps(result.m_pEntry[1].m_pt, rotate<0, 1>(axes, loadRow(second)));
    _mm_store_ps(result.m_pEntry[2].m_pt, rotate<1, 0>(axes, loadRow(third)));
    return result;
}

static inline NiPoint3A project(const NiMatrix3 &m, const NiPoint3 &v) {
    NiPoint3A result;
    result.x = m.m_pEntry[0].v.x * v.x + m.m_pEntry[1].v.x * v.y + m.m_pEntry[2].v.x * v.z;
    result.y = m.m_pEntry[0].v.y * v.x + m.m_pEntry[1].v.y * v.y + m.m_pEntry[2].v.y * v.z;
    result.z = m.m_pEntry[0].v.z * v.x + m.m_pEntry[1].v.z * v.y + m.m_pEntry[2].v.z * v.z;
    return result;
}

namespace MovementUtils {
void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle, float afYAngle,
                                    NiMatrix3 &arOutRotation);
}
extern const NiPoint3 WorldForwardS_MovementPostUpdateArbiter;

class MovementArbiter : public BSIntrusiveRefCounted {
  public:
    virtual ~MovementArbiter();
    const IMovementState *pMovementState;
};
struct MovementData {
    __declspec(align(16)) NiPoint3A MovementRotation, RotationSpeed;
    float fMovementSpeed;
};
struct MovementHandlerOutputDataSmallDelta : MovementData {
    float fTimeDelta;
};
class MovementPostUpdateArbiter : public MovementArbiter,
                                  public IMovementQueryDeltas,
                                  public IMovementDeltaStore {
  public:
    struct StateData {
        MovementHandlerOutputDataSmallDelta LastOutputData;
        NiPoint3 LastLocation, LastOrientation;
        float fLastFrameDelta;
    } State;
    NiPoint3 LastDeltaRequested;
    bool bLastDeltaRequestedStored;
    class IMovementControllerRegisterInterface *pRegisterInterface;
    virtual void GetPredictedLocation(NiPoint3 &arRetLocation) const;
};

// src: PC_PDB_2019 0x142539980
void MovementPostUpdateArbiter::GetPredictedLocation(NiPoint3 &arRetLocation) const {
    arRetLocation = State.LastLocation;
    NiMatrix3 actorCCRot;
    const NiPoint3 &angles = State.LastOrientation;
    MovementUtils::ComputeRotationFromEulerAngles(angles.z, angles.x, angles.y, actorCCRot);
    if (bLastDeltaRequestedStored) {
        NiPoint3 delta = actorCCRot * LastDeltaRequested;
        arRetLocation += delta;
    } else {
        NiMatrix3 moveRot;
        const NiPoint3 &movement = State.LastOutputData.MovementRotation;
        MovementUtils::ComputeRotationFromEulerAngles(movement.z, movement.x, movement.y, moveRot);
        NiMatrix3 combined = multiply(actorCCRot, moveRot);
        __declspec(align(16)) NiPoint3A direction = project(combined, WorldForwardS_MovementPostUpdateArbiter);
        __m128 speed = _mm_set1_ps(State.LastOutputData.fMovementSpeed);
        // Q14: Keep the scaled direction in an aligned point before applying frame time.
        NiPoint4 velocity;
        _mm_store_ps(velocity.m_pt, _mm_mul_ps(direction, speed));
        __m128 frameTime = _mm_set1_ps(State.fLastFrameDelta);
        NiPoint3A delta = _mm_mul_ps(loadRow(velocity), frameTime);
        arRetLocation += delta;
    }
}
}   // namespace ns_MovementPostUpdateArbiter_GetPredictedLocation
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x142539c30  bspathfinding/MovementPostUpdateArbiter.cpp:263
// src: REASONED copies three fields and sets the accompanying marker.
void CopyThreeDwordsAndSetMarkerAt7C(uint8_t* fields, const uint32_t* source) {
    *reinterpret_cast<uint32_t*>(fields + 112) = source[0];
    *reinterpret_cast<uint32_t*>(fields + 116) = source[1];
    *reinterpret_cast<uint32_t*>(fields + 120) = source[2];
    fields[124] = 1;
}

// @f4 0x142539c50  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementPostUpdateArbiter {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPostUpdateArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementArbiter(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementArbiter();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementArbiter>* creator = this;
        BSTSingletonImplicit_QInstance_MovementArbiter()->creators.BSTScatterTableBase_SetAtImpl_MovementArbiter(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPostUpdateArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPostUpdateArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPostUpdateArbiter

// @f4 0x142539ca0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementPostUpdateArbiter {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPostUpdateArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementArbiter(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementArbiter();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    BSTSingletonImplicit_QInstance_MovementArbiter()->creators.BSTScatterTableBase_SetAtImpl_MovementArbiter(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPostUpdateArbiter

// @f4 0x142539cf0  bspathfinding/MovementArbiter.h:157
namespace ns_AutoRegisterMovementArbiterCreator_MovementPostUpdateArbiter_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementPostUpdateArbiter;
extern void* AutoRegisterMovementArbiterCreator_MovementPostUpdateArbiter_vftable;

FactoryBase* BSTSingletonImplicit_QInstance_MovementArbiter(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementArbiter(void* subobject, void* manager, CreatorObject** owner);
void MovementArbiter_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementArbiterCreator_MovementPostUpdateArbiter_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementPostUpdateArbiter;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementArbiter(object);
    BSTScatterTableBase_SetAtImpl_MovementArbiter(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementArbiterCreator_MovementPostUpdateArbiter_vftable;
    MovementArbiter_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_MovementPostUpdateArbiter_ctor

// @f4 0x142539d90  bspathfinding/MovementPostUpdateArbiter.h:112
namespace ns_MovementPostUpdateArbiter_StateData_ctor {
struct StateData;

struct StateData
{
    float LastOutputData_MovementRotation_x; // +0x0
    float LastOutputData_MovementRotation_y; // +0x4
    float LastOutputData_MovementRotation_z; // +0x8
    uint8_t padc[0x4];
    float LastOutputData_RotationSpeed_x; // +0x10
    float LastOutputData_RotationSpeed_y; // +0x14
    float LastOutputData_RotationSpeed_z; // +0x18
    uint8_t pad1c[0x4];
    int LastOutputData_fMovementSpeed; // +0x20
    uint8_t pad24[0xc];
    int LastOutputData_fTimeDelta; // +0x30
    uint8_t pad34[0xc];
    float LastLocation_x; // +0x40
    float LastLocation_y; // +0x44
    float LastLocation_z; // +0x48
    float LastOrientation_x; // +0x4c
    float LastOrientation_y; // +0x50
    float LastOrientation_z; // +0x54
    int fLastFrameDelta; // +0x58
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

StateData* MovementPostUpdateArbiter_StateData_ctor(StateData* apArg1)
{
    apArg1->LastOutputData_MovementRotation_x = NiPoint3_ZERO;
    apArg1->LastOutputData_MovementRotation_y = NiPoint3_ZERO_y;
    apArg1->LastOutputData_MovementRotation_z = NiPoint3_ZERO_z;
    apArg1->LastOutputData_RotationSpeed_x = NiPoint3_ZERO;
    apArg1->LastOutputData_RotationSpeed_y = NiPoint3_ZERO_y;
    (&apArg1->LastOutputData_RotationSpeed_z)[0] = NiPoint3_ZERO_z;
    apArg1->LastOutputData_fMovementSpeed = 0;
    apArg1->LastOutputData_fTimeDelta = 0;
    apArg1->LastLocation_x = NiPoint3_ZERO;
    apArg1->LastLocation_y = NiPoint3_ZERO_y;
    apArg1->LastLocation_z = NiPoint3_ZERO_z;
    apArg1->LastOrientation_x = NiPoint3_ZERO;
    apArg1->LastOrientation_y = NiPoint3_ZERO_y;
    apArg1->LastOrientation_z = NiPoint3_ZERO_z;
    (&apArg1->fLastFrameDelta)[0] = 0;
    apArg1->LastOutputData_MovementRotation_x = NiPoint3_ZERO;
    apArg1->LastOutputData_MovementRotation_y = NiPoint3_ZERO_y;
    apArg1->LastOutputData_MovementRotation_z = NiPoint3_ZERO_z;
    apArg1->LastOutputData_RotationSpeed_x = NiPoint3_ZERO;
    apArg1->LastOutputData_RotationSpeed_y = NiPoint3_ZERO_y;
    (&apArg1->LastOutputData_RotationSpeed_z)[0] = NiPoint3_ZERO_z;
    apArg1->LastOutputData_fMovementSpeed = 0;
    apArg1->LastOutputData_fTimeDelta = 0;
    return apArg1;
}
}   // namespace ns_MovementPostUpdateArbiter_StateData_ctor

// @f4 0x142539e90
namespace ns_AutoRegisterCreator_dtor_MovementPostUpdateArbiter {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IBSTCreator_MovementArbiter_vftable[];
}

void AutoRegisterCreator_dtor(void* self)
{
    *(void**)self = IBSTCreator_MovementArbiter_vftable;
}
}   // namespace ns_AutoRegisterCreator_dtor_MovementPostUpdateArbiter

// @f4 0x142539ea0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IBSTCreator_MovementArbiter_vftable[];
}

void AutoRegisterFactory_dtor(void* self)
{
    *(void**)self = IBSTCreator_MovementArbiter_vftable;
}

// @f4 0x142539eb0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IBSTCreator_MovementArbiter_vftable[];
}

void AutoRegisterMovementArbiterCreator_MovementPostUpdateArbiter_dtor(void* self)
{
    *(void**)self = IBSTCreator_MovementArbiter_vftable;
}

// @f4 0x142539ec0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IBSTCreator_MovementArbiter_vftable[];
}

void BSTDerivedCreator_MovementPostUpdateArbiter_MovementArbiter_dtor(void* self)
{
    *(void**)self = IBSTCreator_MovementArbiter_vftable;
}

// @f4 0x142539ef0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPostUpdateArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementPostUpdateArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterCreator_scalar_deleting_dtor_MovementPostUpdateArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPostUpdateArbiter

// @f4 0x142539f40
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPostUpdateArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementPostUpdateArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterFactory_scalar_deleting_dtor_MovementPostUpdateArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPostUpdateArbiter

// @f4 0x142539f90
namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPostUpdateArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPostUpdateArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPostUpdateArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPostUpdateArbiter

// @f4 0x142539fe0
class MovementArbiter;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementPostUpdateArbiter_MovementArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* object, uint32_t flags)
{
    object->IBSTCreator<MovementArbiter>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x14253a030
namespace ns_IMovementDeltaStore_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementDeltaStore, vtable slot 0 is its scalar deleting destructor)
class IMovementDeltaStore
{
public:
	virtual ~IMovementDeltaStore() { IMovementInterface_dtor(this); }

	void* IMovementDeltaStore_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementDeltaStore::IMovementDeltaStore_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementDeltaStore::~IMovementDeltaStore();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementDeltaStore_scalar_deleting_dtor

// @f4 0x14253a090
namespace ns_IMovementQueryDeltas_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryDeltas, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryDeltas
{
public:
	virtual ~IMovementQueryDeltas() { IMovementInterface_dtor(this); }

	void* IMovementQueryDeltas_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementQueryDeltas::IMovementQueryDeltas_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementQueryDeltas::~IMovementQueryDeltas();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementQueryDeltas_scalar_deleting_dtor

// @f4 0x14253a0f0
namespace ns_MovementPostUpdateArbiter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementPostUpdateArbiter_dtor(void*, int);

void* MovementPostUpdateArbiter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementPostUpdateArbiter_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementPostUpdateArbiter_scalar_deleting_dtor

// @f4 0x14253a1b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementPostUpdateArbiter_MovementArbiter_Create {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementArbiter;

class MovementPostUpdateArbiter;


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* MovementPostUpdateArbiter_ctor(void* memory);  // MovementPostUpdateArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementPostUpdateArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (memory) {
        return MovementPostUpdateArbiter_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementPostUpdateArbiter_MovementArbiter_Create

// @f4 0x14253a200  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_MovementPostUpdateArbiter_MovementArbiter_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementPostUpdateArbiter_MovementArbiter_Destroy(void*, MovementArbiter* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_MovementPostUpdateArbiter_MovementArbiter_Destroy
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x142b3c8c0  bspathfinding/MovementPostUpdateArbiter.cpp:41
class BSFixedString;

extern BSFixedString IMovementDeltaStore_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementDeltaStore_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementDeltaStoreFixedString()
{
    BSFixedString_ctor_char(&IMovementDeltaStore_TypeString, "IMovementDeltaStore");
    atexit_atonexit(atexit_IMovementDeltaStore_TypeString);
}

// @f4 0x142b3c8f0  bspathfinding/MovementPostUpdateArbiter.cpp:38
namespace ns_init_IMovementQueryDeltas_TypeString {
class BSFixedString;

extern BSFixedString IMovementQueryDeltas_TypeString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementQueryDeltas_TypeString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementQueryDeltas_TypeString()
{
    BSFixedString_ctor_char(&IMovementQueryDeltas_TypeString, "IMovementQueryDeltas");
    atexit_atonexit(atexit_IMovementQueryDeltas_TypeString);
}
}   // namespace ns_init_IMovementQueryDeltas_TypeString

// @f4 0x142b3c920  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementPostUpdateArbiter {
extern float DEG_1_MovementPostUpdateArbiter;
extern float real_41700000;
extern float DEG_15_MovementPostUpdateArbiter;

void init_DEG_15_MovementPostUpdateArbiter()
{
	DEG_15_MovementPostUpdateArbiter = real_41700000 * DEG_1_MovementPostUpdateArbiter;
}
}   // namespace ns_init_DEG_15_MovementPostUpdateArbiter

// @f4 0x142b3c940  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementPostUpdateArbiter {
extern float DEG_TO_RAD_MovementPostUpdateArbiter;
extern float DEG_1_MovementPostUpdateArbiter;

void init_DEG_1_MovementPostUpdateArbiter()
{
    DEG_1_MovementPostUpdateArbiter = DEG_TO_RAD_MovementPostUpdateArbiter;
}
}   // namespace ns_init_DEG_1_MovementPostUpdateArbiter

// @f4 0x142b3ca80  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPostUpdateArbiter {
extern float DEG_15_MovementPostUpdateArbiter;
extern float fMaxAngleToConsiderForwardC_MovementPostUpdateArbiter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPostUpdateArbiter()
{
    fMaxAngleToConsiderForwardC_MovementPostUpdateArbiter = DEG_15_MovementPostUpdateArbiter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPostUpdateArbiter

// @f4 0x142b3caa0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementPostUpdateArbiter {
extern float DEG_1_MovementPostUpdateArbiter;
extern float fSmallAngleS_MovementPostUpdateArbiter;

void init_Movement_Constants_fSmallAngleS_MovementPostUpdateArbiter()
{
    fSmallAngleS_MovementPostUpdateArbiter = DEG_1_MovementPostUpdateArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementPostUpdateArbiter

// @f4 0x142b3cac0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPostUpdateArbiter {
extern float DEG_1_MovementPostUpdateArbiter;
extern float fSmallAngleSpeedS_MovementPostUpdateArbiter;

void init_Movement_Constants_fSmallAngleSpeedS_MovementPostUpdateArbiter()
{
    fSmallAngleSpeedS_MovementPostUpdateArbiter = DEG_1_MovementPostUpdateArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPostUpdateArbiter

// @f4 0x142c03250
namespace ns_atexit_IMovementDeltaStore_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementDeltaStore_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementDeltaStore_TypeString() { BSFixedString_dtor(&IMovementDeltaStore_TypeString); }
}   // namespace ns_atexit_IMovementDeltaStore_TypeString

// @f4 0x142c03260
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryDeltas_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementQueryDeltas_TypeString() { BSFixedString_dtor(&IMovementQueryDeltas_TypeString); }

// @f4 0x142c03270
namespace ns_atexit_autoRegisterMovementPostUpdateArbiter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementArbiter_vftable;
extern void* autoRegisterMovementPostUpdateArbiter;

void atexit_autoRegisterMovementPostUpdateArbiter()
{
    autoRegisterMovementPostUpdateArbiter = &IBSTCreator_MovementArbiter_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementPostUpdateArbiter

// @f4 0x142c03280
namespace ns_atexit_MovementPostUpdateArbiter_QClassArbiterType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementPostUpdateArbiter;
void BSFixedString_dtor(void *object);

void atexit_MovementPostUpdateArbiter_QClassArbiterType_typeString() { BSFixedString_dtor(&typeString_MovementPostUpdateArbiter); }
}   // namespace ns_atexit_MovementPostUpdateArbiter_QClassArbiterType_typeString
