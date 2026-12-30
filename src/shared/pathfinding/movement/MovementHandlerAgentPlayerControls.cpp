// Functions of shared/pathfinding/movement/MovementHandlerAgentPlayerControls in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/PolymorphicObject.h"
#include "shared/IMovementHandlerAgent.h"
#include "shared/IMovementTweenerAgent.h"
#include "BSReadWriteLock.h"
#include "shared/MovementAgent.h"
#include "Setting.h"
#include "fields/MovementHandlerAgentPlayerControls.h"
#include "types/DesiredMovementData.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "IMovementState.h"

// @f4 0x1402835a0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:39
namespace ns_PlayerControlsMovementData_ctor_MovementHandlerAgentPlayerControls {
extern float NiPoint3_ZERO;      // NiPoint3::ZERO.x
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct NiPoint3
{
    NiPoint3() throw() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
    float x, y, z;
};

struct MovementData
{
    MovementData() throw() : Pad20(0) {}

    NiPoint3 Position;      // 0x00
    float pad0c;
    NiPoint3 Velocity;      // 0x10
    float pad1c;
    int Pad20;              // 0x20
    float pad24[3];
};

struct PlayerControlsMovementData : MovementData
{
    PlayerControlsMovementData() throw();
    NiPoint3 TargetAngle_WS;    // 0x30
    float pad3c;
};

// src: PC_PDB_2019 0x1402835a0
PlayerControlsMovementData::PlayerControlsMovementData() throw()
{
}
}   // namespace ns_PlayerControlsMovementData_ctor_MovementHandlerAgentPlayerControls

// @f4 0x140283630  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:43
struct Blk40 { __m128 a, b; uint32_t c; uint32_t pad[3]; __m128 d; };
Blk40* CopyVectorBlock(Blk40* dst, const Blk40* src) { _mm_store_ps((float*)&dst->a, _mm_load_ps((const float*)&src->a)); _mm_store_ps((float*)&dst->b, _mm_load_ps((const float*)&src->b)); dst->c = src->c; _mm_store_ps((float*)&dst->d, _mm_load_ps((const float*)&src->d)); return dst; }

// @f4 0x140283660  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:48
struct PlayerControlsMovementData_operator_assign_Struct {
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint8_t unk24[0x0c];
    __m128 unk30;
};

extern "C" PlayerControlsMovementData_operator_assign_Struct* PlayerControlsMovementData_operator_assign(PlayerControlsMovementData_operator_assign_Struct* self, PlayerControlsMovementData_operator_assign_Struct* src) {
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(&src->unk00));
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(&src->unk10));
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v1);
    self->unk20 = src->unk20;
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(&src->unk30));
    _mm_store_ps(reinterpret_cast<float*>(&self->unk30), v2);
    return self;
}

// @f4 0x140283690  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:54
namespace ns_PlayerControlsMovementData_Clear {
struct NiPoint3A {
    float x, y, z;
    NiPoint3A &operator=(const NiPoint3A &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
extern const NiPoint3A NiPoint3_ZERO;

struct PlayerControlsMovementData {
    NiPoint3A MovementRotation;           // 0x00
    float pad0c;
    NiPoint3A RotationSpeed;           // 0x10
    float pad1c;
    uint32_t fMovementSpeed;     // 0x20
    char pad24[0xc];
    NiPoint3A TargetAngle_WS;           // 0x30
    void PlayerControlsMovementData_Clear();
};

void PlayerControlsMovementData::PlayerControlsMovementData_Clear() {
    MovementRotation = NiPoint3_ZERO;
    RotationSpeed = NiPoint3_ZERO;
    fMovementSpeed = 0;
    TargetAngle_WS = NiPoint3_ZERO;
}
}   // namespace ns_PlayerControlsMovementData_Clear

// @f4 0x140283720  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:120
namespace ns_MovementHandlerAgentPlayerControls_ctor {
class __declspec(novtable) MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};


class __declspec(novtable) IMovementSetPlayerControls {
public:
    virtual void SetControls() = 0;
};

class __declspec(novtable) IMovementQueryDesiredDeltas {
public:
    virtual void QueryDeltas() = 0;
};


class __declspec(novtable) HandlerBase_MovementHandlerAgent_ctor
    : public MovementAgent, public IMovementHandlerAgent, public IMovementSetPlayerControls,
      public IMovementQueryDesiredDeltas, public IMovementTweenerAgent {
public:
    HandlerBase_MovementHandlerAgent_ctor() throw();
};

struct BSReadWriteLock : BSSpinLock {
    BSReadWriteLock() throw();
};

struct Slots {
    Slots() throw() : slot38(0), slot40(0), slot48(0), slot50(0), slot58(0) {}
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
};

extern const float fLockToWalkTimeSC_uValue_str, fLockCooldownFromRunTimeSC_uValue_str;

class MovementHandlerAgentPlayerControls : public HandlerBase_MovementHandlerAgent_ctor { // src: named vtables
public:
    MovementHandlerAgentPlayerControls();
    virtual void Update();
    virtual void Handle();
    virtual void SetControls();
    virtual void QueryDeltas();
    virtual void Tween();

private:
    Slots slots;
    BSReadWriteLock lock;
    void* pointer68;
    uint8_t flag70;
    float scale74;
    float zero78;
    float zero7c;
    float zero80;
    float value84;
    float value88;
    uint16_t word8c;
};

MovementHandlerAgentPlayerControls::MovementHandlerAgentPlayerControls() {
    pointer68 = 0;
    flag70 = 0;
    scale74 = 1.0f;
    zero78 = 0.0f;
    zero7c = 0.0f;
    zero80 = 0.0f;
    value84 = fLockToWalkTimeSC_uValue_str;
    value88 = fLockCooldownFromRunTimeSC_uValue_str;
    word8c = 0;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_ctor

// @f4 0x1402837e0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:126
namespace ns_MovementHandlerAgentPlayerControls_dtor {
uint64_t IPipelineStageInterface_dtor(uint64_t);
uint64_t IMovementQueryDesiredDeltas_dtor(uint64_t);
uint64_t IMovementInterface_dtor(uint64_t);
uint64_t MovementHandlerAgent_dtor(uint64_t);
class IMovementControllerRegisterInterface {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t UnregisterInterface(uint64_t) = 0;
};
class DispatchInterface_72 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t UnregisterInterface(uint64_t) = 0;
};

extern unsigned char MovementHandlerAgentPlayerControls_vftable_MovementAgent[];
extern unsigned char MovementHandlerAgentPlayerControls_vftable_IMovementHandlerAgent[];
extern unsigned char MovementHandlerAgentPlayerControls_vftable_IMovementSetPlayerControls[];
extern unsigned char MovementHandlerAgentPlayerControls_vftable_IMovementQueryDesiredDeltas[];
extern unsigned char MovementHandlerAgentPlayerControls_vftable_IMovementTweenerAgent[];
extern unsigned char IMovementSetPlayerControls_TypeString[];
extern unsigned char IMovementQueryDesiredDeltas_TypeString[];

uint64_t MovementHandlerAgentPlayerControls_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(MovementHandlerAgentPlayerControls_vftable_MovementAgent);
    *reinterpret_cast<uint64_t*>(self + 0x18) = reinterpret_cast<uintptr_t>(MovementHandlerAgentPlayerControls_vftable_IMovementHandlerAgent);
    *reinterpret_cast<uint64_t*>(self + 0x20) = reinterpret_cast<uintptr_t>(MovementHandlerAgentPlayerControls_vftable_IMovementSetPlayerControls);
    *reinterpret_cast<uint64_t*>(self + 0x28) = reinterpret_cast<uintptr_t>(MovementHandlerAgentPlayerControls_vftable_IMovementQueryDesiredDeltas);
    *reinterpret_cast<uint64_t*>(self + 0x30) = reinterpret_cast<uintptr_t>(MovementHandlerAgentPlayerControls_vftable_IMovementTweenerAgent);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    if (value6 == 0) {
        const uint64_t callResult1 = IPipelineStageInterface_dtor(self + 0x30);
        const uint64_t callResult2 = IMovementQueryDesiredDeltas_dtor(self + 0x28);
        const uint64_t callResult3 = IMovementInterface_dtor(self + 0x20);
        return MovementHandlerAgent_dtor(self);
    }
    const uint64_t callResult1 = reinterpret_cast<IMovementControllerRegisterInterface*>(value6)->UnregisterInterface(reinterpret_cast<uintptr_t>(IMovementSetPlayerControls_TypeString));
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_72*>(value9)->UnregisterInterface(reinterpret_cast<uintptr_t>(IMovementQueryDesiredDeltas_TypeString));
    *reinterpret_cast<uint64_t*>(self + 0x58) = 0;
    const uint64_t callResult3 = IPipelineStageInterface_dtor(self + 0x30);
    IMovementQueryDesiredDeltas_dtor(self + 0x28);
    IMovementInterface_dtor(self + 0x20);
    return MovementHandlerAgent_dtor(self);
}
}   // namespace ns_MovementHandlerAgentPlayerControls_dtor

// @f4 0x1402838a0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:135
namespace ns_MovementHandlerAgentPlayerControls_RegisterWithController {
extern "C" void* IMovementSetPlayerControls_TypeString;
extern "C" void* IMovementQueryDesiredDeltas_TypeString;

struct Vtbl {
    void* unk00;
    void (*func08)(void* self, void* a, void* b);
};

struct MovementHandlerAgentPlayerControls {
    uint8_t unk00[0x20];
    uint8_t unk20[0x08];
    uint8_t unk28[0x30];
    void* pRegisterInterface;
};

extern "C" void MovementHandlerAgentPlayerControls_RegisterWithController(MovementHandlerAgentPlayerControls* self, void* arRegisterInterface)
{
    self->pRegisterInterface = arRegisterInterface;
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(arRegisterInterface);
    vtbl->func08(arRegisterInterface, &IMovementSetPlayerControls_TypeString, self->unk20);
    void* p = self->pRegisterInterface;
    Vtbl* vtbl2 = *reinterpret_cast<Vtbl**>(p);
    vtbl2->func08(p, &IMovementQueryDesiredDeltas_TypeString, self->unk28);
}
}   // namespace ns_MovementHandlerAgentPlayerControls_RegisterWithController

// @f4 0x1402838f0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:150
namespace ns_MovementHandlerAgentPlayerControls_UnregisterWithController {
extern "C" void* IMovementSetPlayerControls_TypeString;
extern "C" void* IMovementQueryDesiredDeltas_TypeString;

struct MovementHandlerAgentPlayerControls {
    uint64_t unk00[11];
    IMovementControllerRegisterInterface* pRegisterInterface;
};

extern "C" void MovementHandlerAgentPlayerControls_UnregisterWithController(MovementHandlerAgentPlayerControls* self)
{
    void* p = self->pRegisterInterface;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, void*);
        reinterpret_cast<Fn>(vtable[4])(p, &IMovementSetPlayerControls_TypeString);
        void* q = self->pRegisterInterface;
        void** vtable2 = *reinterpret_cast<void***>(q);
        reinterpret_cast<Fn>(vtable2[4])(q, &IMovementQueryDesiredDeltas_TypeString);
        self->pRegisterInterface = nullptr;
    }
}
}   // namespace ns_MovementHandlerAgentPlayerControls_UnregisterWithController

// @f4 0x140283940  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:167
namespace ns_MovementHandlerAgentPlayerControls_Activate {
extern float fLockToWalkTimeSC_uValue_str;
extern float fLockCooldownFromRunTimeSC_uValue_str;

struct MovementHandlerAgentPlayerControls
{
    uint8_t unk00[0x10];
    IMovementState* pMovementState;
    uint8_t unk18[0x84 - 0x18];
    float TimeUntilRun;
    float TimeSinceRun;
};

bool IMovementState_RequestedMoving(void* handle);

void MovementHandlerAgentPlayerControls_Activate(MovementHandlerAgentPlayerControls* object)
{
    object->TimeUntilRun = IMovementState_RequestedMoving(object->pMovementState) ? 0.0f : fLockToWalkTimeSC_uValue_str;
    object->TimeSinceRun = IMovementState_RequestedMoving(object->pMovementState) ? 0.0f : fLockCooldownFromRunTimeSC_uValue_str;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_Activate

// @f4 0x1402839c0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:177
namespace ns_MovementHandlerAgentPlayerControls_Init {

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class BSPathingStreamRead
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void Read(uint32_t* out);      // 0x20
};

// Value read from the save stream on construction.
struct LoadedValue
{
    explicit LoadedValue(BSPathingStreamRead* stream) { stream->Read(&value); }

    uint32_t value;
};

class MovementHandlerAgentPlayerControls
{
public:
    virtual void v00();
    virtual void GetAgentType();
    virtual void GetAgentSaveType();
    virtual void GetPipelineStageInterface();
    virtual void RegisterWithController();
    virtual void GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead& stream);     // 0x38

    void CheckIdleState();

    void SetValue(const LoadedValue& loaded)
    {
        BSAutoWriteLock guard(&lock);
        value = loaded.value;
    }

    char pad08[0x58];
    BSReadWriteLock lock;           // 0x60
    uint32_t value;                 // 0x68
};

void MovementHandlerAgentPlayerControls::Init(BSPathingStreamRead& arInitStream)
{
    SetValue(LoadedValue(&arInitStream));
    CheckIdleState();
}
}   // namespace ns_MovementHandlerAgentPlayerControls_Init

// @f4 0x140283a20  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:191
namespace ns_MovementHandlerAgentPlayerControls_GetAgentType {
extern int S5_MovementHandlerAgentPlayerControls;
extern unsigned char typeString_MovementHandlerAgentPlayerControls[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentPlayerControls_QClassAgentType_typeString();

void* MovementHandlerAgentPlayerControls_GetAgentType()
{
    if ((S5_MovementHandlerAgentPlayerControls & 1) == 0)
    {
        S5_MovementHandlerAgentPlayerControls = S5_MovementHandlerAgentPlayerControls | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentPlayerControls, "Player Controls");
        atexit_atonexit(atexit_MovementHandlerAgentPlayerControls_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentPlayerControls;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_GetAgentType

// @f4 0x140283a80  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:199
namespace ns_MovementHandlerAgentPlayerControls_QClassAgentType {
extern int S5_MovementHandlerAgentPlayerControls;
extern unsigned char typeString_MovementHandlerAgentPlayerControls[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentPlayerControls_QClassAgentType_typeString();

void* MovementHandlerAgentPlayerControls_QClassAgentType()
{
    if ((S5_MovementHandlerAgentPlayerControls & 1) == 0)
    {
        S5_MovementHandlerAgentPlayerControls = S5_MovementHandlerAgentPlayerControls | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentPlayerControls, "Player Controls");
        atexit_atonexit(atexit_MovementHandlerAgentPlayerControls_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentPlayerControls;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_QClassAgentType

// @f4 0x140283ae0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:208
// MovementHandlerAgentPlayerControls, virtual slot 2 (RTTI): returns a fixed flag byte.
unsigned char MovementHandlerAgentPlayerControls_GetAgentSaveType()
{
    return 0x80;
}

// @f4 0x140283af0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:216
// MovementHandlerAgentPlayerControls_QClassAgentSaveType: 3 bytes.
unsigned char MovementHandlerAgentPlayerControls_QClassAgentSaveType() { return 0x80; }

// @f4 0x1402845b0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:582
// Does nothing (an empty override or callback).
void MovementHandlerAgentPlayerControls_UpdateLargeDelta()
{
}

// @f4 0x1402845c0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:605
namespace ns_MovementHandlerAgentPlayerControls_SaveGame {
struct VTable {
    void* pTraits;
    void* VTMethods_Data_Data;
    void* VTMethods_Data_Size;
    void* VTMethods_Data_Policy_Capacity;
    void (*unk20)(void*, uint32_t);
};

struct MovementHandlerAgentPlayerControls {
    uint8_t pTraits[0x68];
    uint32_t eInputType;
    uint8_t unk6c[0x8];
    float DampenAccelerationMultiplier;
};

extern "C" void MovementHandlerAgentPlayerControls_SaveGame(const MovementHandlerAgentPlayerControls* self, VTable** arStream)
{
    VTable* vtable = *arStream;
    vtable->unk20(arStream, self->eInputType);
    VTable* vtable2 = *arStream;
    float value = self->DampenAccelerationMultiplier;
    typedef void (*Func08)(void*, float);
    Func08 func = reinterpret_cast<Func08>(vtable2->VTMethods_Data_Data);
    func(arStream, value);
}
}   // namespace ns_MovementHandlerAgentPlayerControls_SaveGame

// @f4 0x140284600  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:612
class DispatchInterface_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_38 {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_55 {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_74 {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_8a {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_6b {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t MovementHandlerAgentPlayerControls_LoadGame(uint64_t self, uint64_t arStream)
{
    uint8_t outputValue1;
    uint32_t outputValue2;
    reinterpret_cast<DispatchInterface_1b*>(arStream)->Invoke(reinterpret_cast<uintptr_t>(&outputValue2));
    const uint32_t value301 = outputValue2;
    *reinterpret_cast<uint32_t*>(self + 0x68) = value301;
    reinterpret_cast<DispatchInterface_2f*>(arStream)->Invoke(self + 0x74);
    const uint64_t callResult561 = reinterpret_cast<DispatchInterface_38*>(arStream)->Invoke();
    if (!(static_cast<uint32_t>(callResult561) >= 9)) {
        *reinterpret_cast<uint32_t*>(self + 0x74) = 0x3f800000;
    }
    outputValue1 = 0;
    const uint64_t callResult851 = reinterpret_cast<DispatchInterface_55*>(arStream)->Invoke();
    if (!(static_cast<uint32_t>(callResult851) >= 0x21)) {
        const uint64_t value961 = *reinterpret_cast<const uint64_t*>(arStream);
        reinterpret_cast<DispatchInterface_6b*>(arStream)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    }
    const uint64_t callResult1161 = reinterpret_cast<DispatchInterface_74*>(arStream)->Invoke();
    if (static_cast<uint32_t>(callResult1161) >= 2) {
        return callResult1161;
    } else {
        const uint64_t value1271 = *reinterpret_cast<const uint64_t*>(arStream);
        const uint64_t callResult1381 = reinterpret_cast<DispatchInterface_8a*>(arStream)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult1381;
    }
}

// @f4 0x1402846a0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:590
// Stores a float in the object's field at offset 0x54.
void MovementHandlerAgentPlayerControls_SetDampenAccelerationMultiplier(void* self, float value)
{
    ((fields::MovementHandlerAgentPlayerControls *)self)->DisableLargeDeltaTimer = value;
}

// @f4 0x1402846b0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:598
void BSReadWriteLock_LockForWrite(void* object);
void BSReadWriteLock_UnlockWrite(void* object);

// Takes the lock on construction and releases it on destruction.
struct ScopedLock
{
    ScopedLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~ScopedLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct Owner
{
    char pad00[0x60];
    void* unk60;        // 0x60 lock taken around the write
    int unk68;          // 0x68 value written under the lock
};

// Stores a value under the object's lock.
void MovementHandlerAgentPlayerControls_SetInputType(Owner* self, int value)
{
    ScopedLock lock((void*)&self->unk60);

    self->unk68 = value;
}

// @f4 0x140284700  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:650
// The object the outer record points to (virtual 0x28).
class MovementHandlerAgentPlayerControls_GetDesiredMovementSpeed_Target
{
public:
    virtual void  Unk00();
    virtual void  Unk01();
    virtual void  Unk02();
    virtual void  Unk03();
    virtual void  Unk04();
    virtual void* Get(); // 0x28
};

struct MovementHandlerAgentPlayerControls_GetDesiredMovementSpeed_Inner;

// Reasoned: a record whose part at 0x18 forwards to the target the record holds.
struct MovementHandlerAgentPlayerControls_GetDesiredMovementSpeed_Outer
{
    MovementHandlerAgentPlayerControls_GetDesiredMovementSpeed_Target* target; // 0x00
    uint8_t               unk08[0x10];
};

struct MovementHandlerAgentPlayerControls_GetDesiredMovementSpeed_Inner
{
    void* MovementHandlerAgentPlayerControls_GetDesiredMovementSpeed();
};

void* MovementHandlerAgentPlayerControls_GetDesiredMovementSpeed_Inner::MovementHandlerAgentPlayerControls_GetDesiredMovementSpeed()
{
    MovementHandlerAgentPlayerControls_GetDesiredMovementSpeed_Outer* outer = reinterpret_cast<MovementHandlerAgentPlayerControls_GetDesiredMovementSpeed_Outer*>(reinterpret_cast<char*>(this) - 0x18);
    return outer->target->Get();
}

// @f4 0x140284720  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:656
namespace ns_MovementHandlerAgentPlayerControls_GetDesiredMovementAngle {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
// src: RTTI MovementHandlerAgentPlayerControls; reasoned movement-vector query.
void QueryDefaultPlayerMovementVector(const void *component, NiPoint3 *arOutEuler) {
  void *controller = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(component) - 0x18);
  arOutEuler->x = NiPoint3_ZERO;
  arOutEuler->y = NiPoint3_ZERO_y;
  arOutEuler->z = NiPoint3_ZERO_z;
  typedef void (*Query)(void *, NiPoint3 *);
  reinterpret_cast<Query>((*static_cast<void ***>(controller))[9])(controller,
                                                                  arOutEuler);
}
}   // namespace ns_MovementHandlerAgentPlayerControls_GetDesiredMovementAngle

// @f4 0x140284760  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:663
namespace ns_MovementHandlerAgentPlayerControls_GetDesiredAngle {
struct Arg1;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void MovementHandlerAgentPlayerControls_GetDesiredAngle(void*, Arg1* arOutEuler)
{
	arOutEuler->f0 = NiPoint3_ZERO;
	arOutEuler->f4 = NiPoint3_ZERO_y;
	float v0 = NiPoint3_ZERO_z;
	arOutEuler->f8 = v0;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_GetDesiredAngle

// @f4 0x140284cb0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:670
namespace ns_MovementHandlerAgentPlayerControls_CheckIdleState {
class IMovementSelectIdle
{
public:
    virtual ~IMovementSelectIdle();
    virtual void SelectIdle();
    virtual void RetrieveIdleData();
    virtual void PlayIdle();
    virtual void StopIdle();
    virtual void ResetIdleState();      // 0x28
    virtual bool IsIdlePlaying();       // 0x30
    virtual bool TrySelectIdle();       // 0x38
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void Unk_02();
    virtual IMovementSelectIdle* QueryInterface(const void* id);   // 0x18
};

extern const char IMovementSelectIdle_TypeString[];

class MovementHandlerAgentPlayerControls
{
public:
    bool CheckIdleState();

    char pad00[0x50];
    float NewIdleSelectionDelay;                                   // 0x50
    float DisableLargeDeltaTimer;                                  // 0x54
    IMovementControllerRegisterInterface* pRegisterInterface;      // 0x58
    char pad60[0x8c - 0x60];
    bool WaitingForAnimation;                                      // 0x8c
    bool LargeDeltaAnimFailed;                                     // 0x8d
};

template <class T> inline T* QueryMovementInterface(IMovementControllerRegisterInterface* reg)
{
    return reg->QueryInterface(IMovementSelectIdle_TypeString);
}
// src: PC_PDB_2019 0x140284cb0
bool MovementHandlerAgentPlayerControls::CheckIdleState()
{
    bool result = false;
    if (pRegisterInterface)
    {
        IMovementSelectIdle* idle = QueryMovementInterface<IMovementSelectIdle>(pRegisterInterface);
        if (idle)
        {
            if (WaitingForAnimation && !idle->IsIdlePlaying())
            {
                WaitingForAnimation = false;
                idle->ResetIdleState();
                result = idle->TrySelectIdle();
                if (!result)
                {
                    NewIdleSelectionDelay = 0.01f;
                    LargeDeltaAnimFailed = true;
                }
            }
            else
            {
                result = idle->TrySelectIdle();
            }
        }
    }
    return result;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_CheckIdleState

// @f4 0x140284d60  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:261
namespace ns_MovementHandlerAgentPlayerControls_GetPipelineStageInterface {
// Type tags for the two control schemes this handler recognises.
extern uint64_t IMovementHandlerAgent_StageString;
extern uint64_t IMovementTweenerAgent_StageString;

struct BSFixedString {
    uint64_t pData;
};

struct MovementHandlerAgentPlayerControls {
    uint8_t pad00[0x18];
    uint8_t field18[0x18];
    uint8_t field30[1];
};

// Returns the sub-controller matching the descriptor's type tag, or null.
void* MovementHandlerAgentPlayerControls_GetPipelineStageInterface(MovementHandlerAgentPlayerControls* self, const BSFixedString& arStage)
{
    uint64_t type = arStage.pData;
    if (type == IMovementHandlerAgent_StageString) {
        if (!self) return nullptr;
        return &self->field18;
    }
    if (type == IMovementTweenerAgent_StageString) {
        if (!self) return nullptr;
        return &self->field30;
    }
    return nullptr;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_GetPipelineStageInterface

// @f4 0x140284da0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:223
// An object with at least two virtual functions.
struct VirtualOwner {
    virtual void unk00();
    virtual void unk08();
};

// MovementHandlerAgentPlayerControls_GetTweenerAgentType: forwards to the object that contains this sub-object, 0x30 bytes before it.  src: reasoned name (placeholder kept)
void MovementHandlerAgentPlayerControls_GetTweenerAgentType(char* self)
{
    VirtualOwner* owner = (VirtualOwner*)(self - 0x30);
    owner->unk08();
}

// @f4 0x140284f80  bspathfinding/bspathingstream.h:142
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_IMovementSetPlayerControls(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}

// @f4 0x140284fb0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentPlayerControls {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const AutoRegisterFactory_vftable_MovementHandlerAgentPlayerControls;
// vtable of AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const AutoRegisterCreator_vftable_MovementHandlerAgentPlayerControls;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_MovementAgent();
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the MovementAgent
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_MovementHandlerAgentPlayerControls(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_MovementHandlerAgentPlayerControls;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_MovementAgent(static_cast<char*>(BSTSingletonImplicit_QInstance_MovementAgent()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_MovementHandlerAgentPlayerControls;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentPlayerControls

// @f4 0x140285000  bssystem/bstfactory.h:205
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const AutoRegisterFactory_vftable_MovementHandlerAgentPlayerControls;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_MovementAgent();
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): registers the creator under its key with the MovementAgent factory manager.
const void** AutoRegisterFactory_MovementHandlerAgentPlayerControls(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_MovementHandlerAgentPlayerControls;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_MovementAgent(static_cast<char*>(BSTSingletonImplicit_QInstance_MovementAgent()) + 8, key, &self);
    return creator;
}

// @f4 0x140285050  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_MovementHandlerAgentPlayerControls_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementHandlerAgentPlayerControls;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentPlayerControls;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementHandlerAgentPlayerControls_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementHandlerAgentPlayerControls;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentPlayerControls;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementHandlerAgentPlayerControls_ctor

// @f4 0x140285250  bspathfinding/IdleSelectionMovementData.h:71
namespace ns_IdleSelectionMovementData_ctor {
extern "C" {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
}

enum MOVEMENT_IDLE_TYPE : int32_t {
    MOVEMENT_IDLE_INVALID = -1
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
};

struct CurrentMovementData {
    NiPoint3A MovementSpeed;
    NiPoint3A RotationSpeed;
};


namespace Movement {
struct MaxSpeeds {
    float Speeds[7][4];
};
}

struct IdleSelectionMovementData {
    MOVEMENT_IDLE_TYPE eType;
    CurrentMovementData CurrentMovement;
    DesiredMovementData DesiredMovement;
    Movement::MaxSpeeds Speeds;
    bool bRequestQuickTurn;
};

// IdleSelectionMovementData::IdleSelectionMovementData  // src: PDB 1.10.155
IdleSelectionMovementData* __fastcall IdleSelectionMovementData_ctor(IdleSelectionMovementData* thisPtr) {
    thisPtr->eType = MOVEMENT_IDLE_INVALID;
    thisPtr->CurrentMovement.MovementSpeed.x = NiPoint3_ZERO;
    thisPtr->CurrentMovement.MovementSpeed.y = NiPoint3_ZERO_y;
    thisPtr->CurrentMovement.MovementSpeed.z = NiPoint3_ZERO_z;
    thisPtr->CurrentMovement.RotationSpeed.x = NiPoint3_ZERO;
    thisPtr->CurrentMovement.RotationSpeed.y = NiPoint3_ZERO_y;
    thisPtr->CurrentMovement.RotationSpeed.z = NiPoint3_ZERO_z;
    thisPtr->DesiredMovement.Position.x = NiPoint3_ZERO;
    thisPtr->DesiredMovement.Position.y = NiPoint3_ZERO_y;
    thisPtr->DesiredMovement.Position.z = NiPoint3_ZERO_z;
    thisPtr->DesiredMovement.Orientation.x = NiPoint3_ZERO;
    thisPtr->DesiredMovement.Orientation.y = NiPoint3_ZERO_y;
    thisPtr->DesiredMovement.Orientation.z = NiPoint3_ZERO_z;
    thisPtr->DesiredMovement.MovementSpeed.x = NiPoint3_ZERO;
    thisPtr->DesiredMovement.MovementSpeed.y = NiPoint3_ZERO_y;
    thisPtr->DesiredMovement.MovementSpeed.z = NiPoint3_ZERO_z;
    thisPtr->DesiredMovement.RotationSpeed.x = NiPoint3_ZERO;
    thisPtr->DesiredMovement.RotationSpeed.y = NiPoint3_ZERO_y;
    thisPtr->DesiredMovement.RotationSpeed.z = NiPoint3_ZERO_z;
    float* p_Speeds = &thisPtr->Speeds.Speeds[0][0];
    for (int i = 28; i != 0; --i) {
        *p_Speeds++ = 0.0f;
    }
    thisPtr->bRequestQuickTurn = false;
    return thisPtr;
}
}   // namespace ns_IdleSelectionMovementData_ctor

// @f4 0x140285370  bspathfinding/MovementDefines.h:87
struct Block
{
    uint32_t words[28];
};

Block* Movement_MaxSpeeds_ctor(Block* self)
{
    for (int i = 0; i < 28; ++i) self->words[i] = 0;
    return self;
}

// @f4 0x140285560
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControls {

// Interface for factory creators producing objects of type T.
template <class T>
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
//   AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentPlayerControls_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControls

// @f4 0x1402855b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentPlayerControls {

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
//   AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterFactory_BSTDerivedCreator_MovementHandlerAgentPlayerControls_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentPlayerControls

// @f4 0x140285600
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControls {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_MovementAgent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControls(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_MovementAgent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControls

// @f4 0x140285650
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControls {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentPlayerControls_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControls

// @f4 0x1402856a0
namespace ns_IMovementInterface_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void IMovementInterface_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* IMovementInterface_scalar_deleting_dtor(void* object, uint32_t flags)
{
    IMovementInterface_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_IMovementInterface_scalar_deleting_dtor

// @f4 0x140285700
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void IMovementQueryDesiredDeltas_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* IMovementQueryDesiredDeltas_scalar_deleting_dtor(void* object, uint32_t flags)
{
    IMovementQueryDesiredDeltas_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x140285760
namespace ns_IMovementSetPlayerControls_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void IMovementInterface_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* IMovementSetPlayerControls_scalar_deleting_dtor(void* object, uint32_t flags)
{
    IMovementInterface_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_IMovementSetPlayerControls_scalar_deleting_dtor

// @f4 0x1402857c0
namespace ns_IMovementTweenerAgent_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void IPipelineStageInterface_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* IMovementTweenerAgent_scalar_deleting_dtor(void* object, uint32_t flags)
{
    IPipelineStageInterface_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_IMovementTweenerAgent_scalar_deleting_dtor

// @f4 0x140285820
namespace ns_IPipelineStageInterface_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void IPipelineStageInterface_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* IPipelineStageInterface_scalar_deleting_dtor(void* object, uint32_t flags)
{
    IPipelineStageInterface_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_IPipelineStageInterface_scalar_deleting_dtor

// @f4 0x140285880
namespace ns_MovementHandlerAgentPlayerControls_scalar_deleting_dtor {
// src: RTTI (??_7MovementHandlerAgentPlayerControls@@6B@), virtual function slot 0:
// the deleting destructor of MovementHandlerAgentPlayerControls. It releases the
// controller's engine side through the agent base, then, when asked to, detaches
// the object from the manager that owns it before reporting it as freed.
class MovementHandlerAgentPlayerControls {
public:
    MovementHandlerAgentPlayerControls* MovementHandlerAgentPlayerControls_scalar_deleting_dtor(int flags);
};

// The manager that owns the controller, and the state word of its one-time setup.
extern char MemoryManager_Instance_cbuffer[];
extern int32_t MemoryManager_Instance_uiinitFence;

// Tears down the agent half of the controller (vtable and owned members).
void MovementHandlerAgentPlayerControls_dtor(void* self);
// Takes the manager's setup guard once before it is used.
void MemoryManager_UpdateInitState(void* manager, int32_t* guardState);
// Detaches an object from the manager.
void MemoryManager_Deallocate(void* manager, void* object, bool remove);

MovementHandlerAgentPlayerControls* MovementHandlerAgentPlayerControls::MovementHandlerAgentPlayerControls_scalar_deleting_dtor(int flags)
{
    MovementHandlerAgentPlayerControls_dtor(this);
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_scalar_deleting_dtor

// @f4 0x140285940  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentPlayerControls {
class MovementAgent;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
MovementAgent* MovementHandlerAgentPlayerControls_ctor(void* memory);

class PlayerControlsAgentCreator
{
public:
    MovementAgent* BSTDerivedCreator_Create_MovementHandlerAgentPlayerControls() const;
};

MovementAgent* PlayerControlsAgentCreator::BSTDerivedCreator_Create_MovementHandlerAgentPlayerControls() const
{
    const size_t playerControlsAgentSize = 0x90;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, playerControlsAgentSize, 0, false);
    return memory ? MovementHandlerAgentPlayerControls_ctor(memory) : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentPlayerControls

// @f4 0x140285990  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentPlayerControls {
class MovementHandlerAgentPlayerControls
{
public:
    virtual ~MovementHandlerAgentPlayerControls();
};

class MovementHandlerAgentPlayerControlsCreator
{
public:
    void BSTDerivedCreator_Destroy_MovementHandlerAgentPlayerControls(MovementHandlerAgentPlayerControls* agent);
};

void MovementHandlerAgentPlayerControlsCreator::BSTDerivedCreator_Destroy_MovementHandlerAgentPlayerControls(MovementHandlerAgentPlayerControls* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentPlayerControls

// @f4 0x1402859b0  bspathfinding/IMovementState.h:100
namespace ns_IMovementState_GetCurrentMaxSpeeds {
struct IMovementState {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void IMovementState_GetCurrentMaxSpeeds(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((IMovementState*)((__int64)(self)))->s10();
    return;
}
}   // namespace ns_IMovementState_GetCurrentMaxSpeeds

// @f4 0x1402859c0  bspathfinding/IMovementState.h:94
namespace ns_IMovementState_GetEulerAngles {
struct IMovementState {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void IMovementState_GetEulerAngles(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((IMovementState*)((__int64)(self)))->s4();
    return;
}
}   // namespace ns_IMovementState_GetEulerAngles

// @f4 0x1402859d0  bspathfinding/IMovementState.h:112
namespace ns_IMovementState_GetSprinting {
struct IMovementState;

struct IMovementState
{
    virtual void vf0();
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
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    void GetSprinting();
};


void IMovementState::GetSprinting()
{
    DoGetSprinting();
}
}   // namespace ns_IMovementState_GetSprinting

// @f4 0x1402859e0  bspathfinding/IMovementMessageInterface.h:45
// src: reasoned name

extern unsigned char IMovementMessageInterface_TypeString[];

void* IMovementMessageInterface_QClassType()
{
    return IMovementMessageInterface_TypeString;
}

// @f4 0x1402859f0  shared/pathfinding/movement/IMovementPlayerControls.h:49
namespace ns_IMovementPlayerControls_QClassType {
// src: reasoned name

extern unsigned char IMovementPlayerControls_TypeString[];

void* IMovementPlayerControls_QClassType()
{
    return IMovementPlayerControls_TypeString;
}
}   // namespace ns_IMovementPlayerControls_QClassType

// @f4 0x140285a00  shared/pathfinding/movement/IMovementPlayerControls.h:62
namespace ns_IMovementPlayerControlsFilter_QClassType {
// src: reasoned name

extern unsigned char IMovementPlayerControlsFilter_TypeString[];

void* IMovementPlayerControlsFilter_QClassType()
{
    return IMovementPlayerControlsFilter_TypeString;
}
}   // namespace ns_IMovementPlayerControlsFilter_QClassType

// @f4 0x140285a10  bspathfinding/IMovementQueryDesiredDeltas.h:44
namespace ns_IMovementQueryDesiredDeltas_QClassType {
// src: reasoned name

extern unsigned char IMovementQueryDesiredDeltas_TypeString[];

void* IMovementQueryDesiredDeltas_QClassType()
{
    return IMovementQueryDesiredDeltas_TypeString;
}
}   // namespace ns_IMovementQueryDesiredDeltas_QClassType

// @f4 0x140285a20  bspathfinding/IMovementSelectIdle.h:126
// src: reasoned name

extern unsigned char IMovementSelectIdle_TypeString[];

void* IMovementSelectIdle_QClassType()
{
    return IMovementSelectIdle_TypeString;
}

// @f4 0x140285a30  shared/pathfinding/movement/IMovementPlayerControls.h:102
namespace ns_IMovementSetPlayerControls_QClassType {
// src: reasoned name

extern unsigned char IMovementSetPlayerControls_TypeString[];

void* IMovementSetPlayerControls_QClassType()
{
    return IMovementSetPlayerControls_TypeString;
}
}   // namespace ns_IMovementSetPlayerControls_QClassType

// @f4 0x140285a40  bspathfinding/MovementLargeDelta.h:211
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" bool MovementLargeDelta_IdleSelectionData_QHasChange(TargetStruct* self)
{
    if (self->unk00 == self->unk08)
    {
        if (self->unk04 == self->unk0c)
        {
            return false;
        }
    }

    return true;
}

// @f4 0x140285a60  bspathfinding/IMovementHandlerAgent.h:51
namespace ns_IMovementHandlerAgent_QPipelineStage {
extern char IMovementHandlerAgent_StageString;

void *IMovementHandlerAgent_QPipelineStage()
{
    return &IMovementHandlerAgent_StageString;
}
}   // namespace ns_IMovementHandlerAgent_QPipelineStage

// @f4 0x140285a70  bspathfinding/IMovementTweenerAgent.h:47
namespace ns_IMovementTweenerAgent_QPipelineStage {
// src: reasoned name

extern unsigned char IMovementTweenerAgent_StageString[];

void* IMovementTweenerAgent_QPipelineStage()
{
    return IMovementTweenerAgent_StageString;
}
}   // namespace ns_IMovementTweenerAgent_QPipelineStage

// @f4 0x140285a80  bspathfinding/bspathingstream.h:260
namespace ns_BSPathingStream_Trait_bool_Read {
struct BSPathingStreamRead {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void BSPathingStream_Trait_bool_Read(__int64 arStream)
{
    (*(__int64*)((char*)((__int64)(arStream))));
    ((BSPathingStreamRead*)((__int64)(arStream)))->s10();
    return;
}
}   // namespace ns_BSPathingStream_Trait_bool_Read

// @f4 0x1429beba0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:35
class BSFixedString;

extern BSFixedString IMovementPlayerControls_TypeString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementPlayerControls_TypeString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementPlayerControls_TypeString()
{
    BSFixedString_ctor_char(&IMovementPlayerControls_TypeString, "IMovementPlayerControls");
    atexit_atonexit(atexit_IMovementPlayerControls_TypeString);
}

// @f4 0x1429bebd0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:36
namespace ns_init_IMovementPlayerControlsFilter_TypeString {
class BSFixedString;

extern BSFixedString IMovementPlayerControlsFilter_TypeString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementPlayerControlsFilter_TypeString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementPlayerControlsFilter_TypeString()
{
    BSFixedString_ctor_char(&IMovementPlayerControlsFilter_TypeString, "IMovementPlayerControlsFilter");
    atexit_atonexit(atexit_IMovementPlayerControlsFilter_TypeString);
}
}   // namespace ns_init_IMovementPlayerControlsFilter_TypeString

// @f4 0x1429bec00  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:91
namespace ns_init_IMovementSetPlayerControls_TypeString {
class BSFixedString;

extern BSFixedString IMovementSetPlayerControls_TypeString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementSetPlayerControls_TypeString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementSetPlayerControls_TypeString()
{
    BSFixedString_ctor_char(&IMovementSetPlayerControls_TypeString, "Set Player Controls");
    atexit_atonexit(atexit_IMovementSetPlayerControls_TypeString);
}
}   // namespace ns_init_IMovementSetPlayerControls_TypeString

// @f4 0x1429bec30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementHandlerAgentPlayerControls {
extern float DEG_1_MovementHandlerAgentPlayerControls;
extern float DEG_15_MovementHandlerAgentPlayerControls;

void init_DEG_15_MovementHandlerAgentPlayerControls()
{
    DEG_15_MovementHandlerAgentPlayerControls = DEG_1_MovementHandlerAgentPlayerControls * 15.0f;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentPlayerControls

// @f4 0x1429bec50  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementHandlerAgentPlayerControls;
extern float DEG_1_MovementHandlerAgentPlayerControls;

void init_DEG_1_MovementHandlerAgentPlayerControls()
{
    DEG_1_MovementHandlerAgentPlayerControls = DEG_TO_RAD_MovementHandlerAgentPlayerControls;
}

// @f4 0x1429bec70  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:69
namespace ns_init_ThirdPersonAngularAccelerationMultSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting ThirdPersonAngularAccelerationMultSC;
void DestroyINISetting_fThirdPersonAngularAccelerationMult_Controls();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fThirdPersonAngularAccelerationMult:Controls"
void InitINISetting_fThirdPersonAngularAccelerationMult_Controls()
{
    INISettingCollection::Register(&ThirdPersonAngularAccelerationMultSC, 1.5f);
    atexit_atonexit(DestroyINISetting_fThirdPersonAngularAccelerationMult_Controls);
}
}   // namespace ns_init_ThirdPersonAngularAccelerationMultSC

// @f4 0x1429bece0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:70
namespace ns_init_ThirdPersonTransitionExtraAngularSpeed {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting ThirdPersonTransitionExtraAngularSpeed;
void DestroyINISetting_fThirdPersonTransitionExtraAngularSpeed();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fThirdPersonTransitionExtraAngularSpeed"
void InitINISetting_fThirdPersonTransitionExtraAngularSpeed()
{
    INISettingCollection::Register(&ThirdPersonTransitionExtraAngularSpeed, 90.0f);
    atexit_atonexit(DestroyINISetting_fThirdPersonTransitionExtraAngularSpeed);
}
}   // namespace ns_init_ThirdPersonTransitionExtraAngularSpeed

// @f4 0x1429bee70  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:63
namespace ns_init_bDoPlayerControlsPickIdleSC {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDoPlayerControlsPickIdleSC;   // INISetting "bDoPlayerControlsPickIdle:Controls"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDoPlayerControlsPickIdleSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDoPlayerControlsPickIdle:Controls": registers it with the INISettingCollection.
// src: STRING "bDoPlayerControlsPickIdle:Controls" (the key of the setting at bDoPlayerControlsPickIdleSC)
void InitINISetting_bDoPlayerControlsPickIdle_Controls()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDoPlayerControlsPickIdleSC);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDoPlayerControlsPickIdleSC);
}
}   // namespace ns_init_bDoPlayerControlsPickIdleSC

// @f4 0x1429beed0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:64
namespace ns_init_fDefaultAngleThresholdSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fDefaultAngleThresholdSC;
void DestroyINISetting_fDefaultAngleThreshold_Controls();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDefaultAngleThreshold:Controls"
void InitINISetting_fDefaultAngleThreshold_Controls()
{
    INISettingCollection::Register(&fDefaultAngleThresholdSC, 60.0f);
    atexit_atonexit(DestroyINISetting_fDefaultAngleThreshold_Controls);
}
}   // namespace ns_init_fDefaultAngleThresholdSC

// @f4 0x1429bef40  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:65
namespace ns_init_fDefaultWalkSpeedPercentageThresholdSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fDefaultWalkSpeedPercentageThresholdSC;
void DestroyINISetting_fDefaultWalkSpeedPercentageThreshold_Controls();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDefaultWalkSpeedPercentageThreshold:Controls"
void InitINISetting_fDefaultWalkSpeedPercentageThreshold_Controls()
{
    INISettingCollection::Register(&fDefaultWalkSpeedPercentageThresholdSC, 0.4f);
    atexit_atonexit(DestroyINISetting_fDefaultWalkSpeedPercentageThreshold_Controls);
}
}   // namespace ns_init_fDefaultWalkSpeedPercentageThresholdSC

// @f4 0x1429befb0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:67
namespace ns_init_fLockCooldownFromRunTimeSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fLockCooldownFromRunTimeSC;
void DestroyINISetting_fLockCooldownFromRunTime_Controls();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fLockCooldownFromRunTime:Controls"
void InitINISetting_fLockCooldownFromRunTime_Controls()
{
    INISettingCollection::Register(&fLockCooldownFromRunTimeSC, 0.1f);
    atexit_atonexit(DestroyINISetting_fLockCooldownFromRunTime_Controls);
}
}   // namespace ns_init_fLockCooldownFromRunTimeSC

// @f4 0x1429bf020  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:66
namespace ns_init_fLockToWalkTimeSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fLockToWalkTimeSC;
void DestroyINISetting_fLockToWalkTime_Controls();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fLockToWalkTime:Controls"
void InitINISetting_fLockToWalkTime_Controls()
{
    INISettingCollection::Register(&fLockToWalkTimeSC, 0.5f);
    atexit_atonexit(DestroyINISetting_fLockToWalkTime_Controls);
}
}   // namespace ns_init_fLockToWalkTimeSC

// @f4 0x1429bf090  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:68
namespace ns_init_fLockedWalkAccelerationMultSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fLockedWalkAccelerationMultSC;
void DestroyINISetting_fAccelerationDampeningMult_Controls();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fAccelerationDampeningMult:Controls"
void InitINISetting_fAccelerationDampeningMult_Controls()
{
    INISettingCollection::Register(&fLockedWalkAccelerationMultSC, 1.0f);
    atexit_atonexit(DestroyINISetting_fAccelerationDampeningMult_Controls);
}
}   // namespace ns_init_fLockedWalkAccelerationMultSC

// @f4 0x1429bf100  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentPlayerControls {
extern float DEG_15_MovementHandlerAgentPlayerControls;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentPlayerControls;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentPlayerControls()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentPlayerControls = DEG_15_MovementHandlerAgentPlayerControls;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentPlayerControls

// @f4 0x1429bf120  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentPlayerControls {
extern float DEG_1_MovementHandlerAgentPlayerControls;
extern float fSmallAngleS_MovementHandlerAgentPlayerControls;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentPlayerControls()
{
    fSmallAngleS_MovementHandlerAgentPlayerControls = DEG_1_MovementHandlerAgentPlayerControls;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentPlayerControls

// @f4 0x1429bf140  bspathfinding/MovementDefines.h:208
extern float DEG_1_MovementHandlerAgentPlayerControls;
extern float fSmallAngleSpeedS_MovementHandlerAgentPlayerControls;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentPlayerControls()
{
    fSmallAngleSpeedS_MovementHandlerAgentPlayerControls = DEG_1_MovementHandlerAgentPlayerControls;
}

// @f4 0x142b618b0
namespace ns_atexit_IMovementPlayerControls_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementPlayerControls_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementPlayerControls_TypeString() { BSFixedString_dtor(&IMovementPlayerControls_TypeString); }
}   // namespace ns_atexit_IMovementPlayerControls_TypeString

// @f4 0x142b618c0
namespace ns_atexit_IMovementPlayerControlsFilter_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementPlayerControlsFilter_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementPlayerControlsFilter_TypeString() { BSFixedString_dtor(&IMovementPlayerControlsFilter_TypeString); }
}   // namespace ns_atexit_IMovementPlayerControlsFilter_TypeString

// @f4 0x142b618d0
namespace ns_atexit_IMovementSetPlayerControls_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetPlayerControls_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementSetPlayerControls_TypeString() { BSFixedString_dtor(&IMovementSetPlayerControls_TypeString); }
}   // namespace ns_atexit_IMovementSetPlayerControls_TypeString

// @f4 0x142b618e0
namespace ns_atexit_ThirdPersonAngularAccelerationMultSC {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fThirdPersonAngularAccelerationMult:Controls".
extern SettingT<INISettingCollection> ThirdPersonAngularAccelerationMultSC;

// Exit-time destructor of the INI setting "fThirdPersonAngularAccelerationMult:Controls".  src: STRING "fThirdPersonAngularAccelerationMult:Controls" (the setting's key)
void DestroyINISetting_fThirdPersonAngularAccelerationMult_Controls()
{
    ThirdPersonAngularAccelerationMultSC.~SettingT();
}
}   // namespace ns_atexit_ThirdPersonAngularAccelerationMultSC

// @f4 0x142b61920
namespace ns_atexit_ThirdPersonTransitionExtraAngularSpeed {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fThirdPersonTransitionExtraAngularSpeed".
extern SettingT<INISettingCollection> ThirdPersonTransitionExtraAngularSpeed;

// Exit-time destructor of the INI setting "fThirdPersonTransitionExtraAngularSpeed".  src: STRING "fThirdPersonTransitionExtraAngularSpeed" (the setting's key)
void DestroyINISetting_fThirdPersonTransitionExtraAngularSpeed()
{
    ThirdPersonTransitionExtraAngularSpeed.~SettingT();
}
}   // namespace ns_atexit_ThirdPersonTransitionExtraAngularSpeed

// @f4 0x142b61960
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentPlayerControls;

void atexit_autoRegisterMovementHandlerAgentPlayerControls()
{
    autoRegisterMovementHandlerAgentPlayerControls = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142b61970
namespace ns_atexit_bDoPlayerControlsPickIdleSC {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDoPlayerControlsPickIdle:Controls".
extern SettingT<INISettingCollection> bDoPlayerControlsPickIdleSC;

// Exit-time destructor of the INI setting "bDoPlayerControlsPickIdle:Controls".  src: STRING "bDoPlayerControlsPickIdle:Controls" (the setting's key)
void DestroyINISetting_bDoPlayerControlsPickIdle_Controls()
{
    bDoPlayerControlsPickIdleSC.~SettingT();
}
}   // namespace ns_atexit_bDoPlayerControlsPickIdleSC

// @f4 0x142b619b0
namespace ns_atexit_fDefaultAngleThresholdSC {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDefaultAngleThreshold:Controls".
extern SettingT<INISettingCollection> fDefaultAngleThresholdSC;

// Exit-time destructor of the INI setting "fDefaultAngleThreshold:Controls".  src: STRING "fDefaultAngleThreshold:Controls" (the setting's key)
void DestroyINISetting_fDefaultAngleThreshold_Controls()
{
    fDefaultAngleThresholdSC.~SettingT();
}
}   // namespace ns_atexit_fDefaultAngleThresholdSC

// @f4 0x142b619f0
namespace ns_atexit_fDefaultWalkSpeedPercentageThresholdSC {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDefaultWalkSpeedPercentageThreshold:Controls".
extern SettingT<INISettingCollection> fDefaultWalkSpeedPercentageThresholdSC;

// Exit-time destructor of the INI setting "fDefaultWalkSpeedPercentageThreshold:Controls".  src: STRING "fDefaultWalkSpeedPercentageThreshold:Controls" (the setting's key)
void DestroyINISetting_fDefaultWalkSpeedPercentageThreshold_Controls()
{
    fDefaultWalkSpeedPercentageThresholdSC.~SettingT();
}
}   // namespace ns_atexit_fDefaultWalkSpeedPercentageThresholdSC

// @f4 0x142b61a30
namespace ns_atexit_fLockCooldownFromRunTimeSC {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLockCooldownFromRunTime:Controls".
extern SettingT<INISettingCollection> fLockCooldownFromRunTimeSC;

// Exit-time destructor of the INI setting "fLockCooldownFromRunTime:Controls".  src: STRING "fLockCooldownFromRunTime:Controls" (the setting's key)
void DestroyINISetting_fLockCooldownFromRunTime_Controls()
{
    fLockCooldownFromRunTimeSC.~SettingT();
}
}   // namespace ns_atexit_fLockCooldownFromRunTimeSC

// @f4 0x142b61a70
namespace ns_atexit_fLockToWalkTimeSC {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLockToWalkTime:Controls".
extern SettingT<INISettingCollection> fLockToWalkTimeSC;

// Exit-time destructor of the INI setting "fLockToWalkTime:Controls".  src: STRING "fLockToWalkTime:Controls" (the setting's key)
void DestroyINISetting_fLockToWalkTime_Controls()
{
    fLockToWalkTimeSC.~SettingT();
}
}   // namespace ns_atexit_fLockToWalkTimeSC

// @f4 0x142b61ab0
namespace ns_atexit_fLockedWalkAccelerationMultSC {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fAccelerationDampeningMult:Controls".
extern SettingT<INISettingCollection> fLockedWalkAccelerationMultSC;

// Exit-time destructor of the INI setting "fAccelerationDampeningMult:Controls".  src: STRING "fAccelerationDampeningMult:Controls" (the setting's key)
void DestroyINISetting_fAccelerationDampeningMult_Controls()
{
    fLockedWalkAccelerationMultSC.~SettingT();
}
}   // namespace ns_atexit_fLockedWalkAccelerationMultSC

// @f4 0x142b61af0
namespace ns_atexit_MovementHandlerAgentPlayerControls_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentPlayerControls;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentPlayerControls_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentPlayerControls); }
}   // namespace ns_atexit_MovementHandlerAgentPlayerControls_QClassAgentType_typeString
