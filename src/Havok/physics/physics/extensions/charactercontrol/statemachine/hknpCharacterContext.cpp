// Functions of Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterContext in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "types/hknpCharacterStateManager.h"

// @f4 0x1416a5fe0  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterContext.cpp:25
namespace ns_hknpCharacterContext_ctor {
class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING,
        HK_CHARACTER_IN_AIR,
        HK_CHARACTER_CLIMBING,
        HK_CHARACTER_FLYING
    };
};


class hknpCharacterContext : public hkReferencedObject
{
public:
    enum CharacterType
    {
        HK_CHARACTER_PROXY = 0,
        HK_CHARACTER_RIGIDBODY = 1
    };

    hknpCharacterContext(hknpCharacterStateManager const* Manager, hknpCharacterState::hknpCharacterStateType initialState);

    CharacterType m_characterType;
    const hknpCharacterStateManager* m_stateManager;
    hknpCharacterState::hknpCharacterStateType m_currentState;
    hknpCharacterState::hknpCharacterStateType m_previousState;
    hkBool m_filterEnable;
    hkReal m_maxLinearAcceleration;
    hkReal m_maxLinearSpeed;
    hkReal m_gain;
    hkVector4 m_previousSurfaceVelocity;
    int m_numUpdatesInCurrentState;
};

// src: PC_PDB_2019 0x1416a5fe0
hknpCharacterContext::hknpCharacterContext(hknpCharacterStateManager const* Manager, hknpCharacterState::hknpCharacterStateType initialState)
    : m_characterType(HK_CHARACTER_PROXY)
    , m_stateManager(Manager)
    , m_currentState(initialState)
    , m_previousState(initialState)
    , m_filterEnable(true)
    , m_maxLinearAcceleration(625.0f)
    , m_maxLinearSpeed(20.0f)
    , m_gain(1.0f)
{
    m_previousSurfaceVelocity.setZero();
    m_numUpdatesInCurrentState = 0;
    m_stateManager->addReference();
}
}   // namespace ns_hknpCharacterContext_ctor

// @f4 0x1416a6060  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterContext.cpp:31



class hknpCharacterContext : public hkReferencedObject
{
public:
    ~hknpCharacterContext() throw();

    int m_characterType;
    hknpCharacterStateManager* m_stateManager;
};

// src: RTTI (hknpCharacterContext vtable); releases the state manager reference, as in the Havok character context
hknpCharacterContext::~hknpCharacterContext() throw()
{
    m_stateManager->removeReference();
}

// @f4 0x1416a60d0  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterContext.cpp:36
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int hknpCharacterContext_getState(const UnknownRecord* record)
{
    return record->unk20;
}

// @f4 0x1416a60e0  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterContext.cpp:41
extern "C" void* hknpCharacterStateManager_getState(void* self, uint32_t index);

struct Cls {
    uint8_t unk00[0x18];
    void* unk18;
    uint32_t unk20;
    uint8_t unk24[0x2c];
    uint32_t unk50;
};

extern "C" void hknpCharacterContext_setState(Cls* self, uint32_t a, void* b, void* c)
{
    uint32_t edi = self->unk20;
    void* rax = hknpCharacterStateManager_getState(self->unk18, edi);
    void** vtbl = *reinterpret_cast<void***>(rax);
    reinterpret_cast<void(*)(void*, Cls*, uint32_t, void*, void*)>(vtbl[8])(rax, self, a, b, c);
    self->unk20 = a;
    self->unk50 = 0;
    void* rax2 = hknpCharacterStateManager_getState(self->unk18, a);
    void** vtbl2 = *reinterpret_cast<void***>(rax2);
    reinterpret_cast<void(*)(void*, Cls*, uint32_t, void*, void*)>(vtbl2[7])(rax2, self, edi, b, c);
}

// @f4 0x1416a6180  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterContext.cpp:60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCharacterContext_update {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (struct hknpCharacterSurfaceInfo: the member m_surfaceVelocity at 0x20, the size, 0x30; the range before it is a gap)
struct hknpCharacterSurfaceInfo
{
    uint8_t unknown000[0x20];
    hkVector4f m_surfaceVelocity;
};

// src: PDB 1.10.155 (class hkStepInfo: m_deltaTime at 0x8 and m_invDeltaTime at 0xc; the range before them is a gap)
struct hkStepInfo
{
    uint8_t unknown000[0x8];
    hkPadSpu<hkReal> m_deltaTime;
    hkPadSpu<hkReal> m_invDeltaTime;
};

// src: PDB 1.10.155 (struct hknpCharacterInput: the members at their offsets, the size, 0xc0)
struct hknpCharacterInput
{
    float m_inputLR;
    float m_inputUD;
    hkBool m_wantJump;
    hkVector4f m_up;
    hkVector4f m_forward;
    hkBool m_atLadder;
    hknpCharacterSurfaceInfo m_surfaceInfo;
    hkStepInfo m_stepInfo;
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_characterGravity;
    unsigned __int64 m_userData;
};

// src: PDB 1.10.155 (struct hknpCharacterOutput: the members, the size, 0x20)
struct hknpCharacterOutput
{
    hkVector4f m_velocity;
    hkVector4f m_inputVelocity;
};

class hknpCharacterContext;

class hknpCharacterStateManager;

// src: PDB 1.10.155 (class hknpCharacterState, base, the virtual functions in the PDB's slot order: getType, update, change, enterState, leaveState; the enumerators are the SDK's, only HK_CHARACTER_JUMPING = 1 is proved by this function)
class hknpCharacterState : public hkReferencedObject
{
public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING = 1,
        HK_CHARACTER_IN_AIR = 2,
        HK_CHARACTER_CLIMBING = 3,
        HK_CHARACTER_FLYING = 4,
        HK_CHARACTER_USER_STATE_0 = 5,
        HK_CHARACTER_USER_STATE_1 = 6,
        HK_CHARACTER_USER_STATE_2 = 7,
        HK_CHARACTER_USER_STATE_3 = 8,
        HK_CHARACTER_USER_STATE_4 = 9,
        HK_CHARACTER_USER_STATE_5 = 10,
        HK_CHARACTER_MAX_STATE_ID = 11
    };

    virtual hknpCharacterStateType getType() const = 0;
    virtual void update(hknpCharacterContext& context, const hknpCharacterInput& input, hknpCharacterOutput& output) = 0;
    virtual void change(hknpCharacterContext& context, const hknpCharacterInput& input, hknpCharacterOutput& output) = 0;
    virtual void enterState(hknpCharacterContext& context, hknpCharacterStateType prevState, const hknpCharacterInput& input, hknpCharacterOutput& output);
    virtual void leaveState(hknpCharacterContext& context, hknpCharacterStateType nextState, const hknpCharacterInput& input, hknpCharacterOutput& output);
};

// src: PDB 1.10.155 (class hknpCharacterStateManager, base, the member m_states at 0x10, the size, 0x68)
class hknpCharacterStateManager : public hkReferencedObject
{
public:
    hknpCharacterState* getState(hknpCharacterState::hknpCharacterStateType state) const;

    hknpCharacterState* m_states[11];
};

// src: PDB 1.10.155 (class hknpCharacterContext, base, the members at their offsets, the size, 0x60)
class hknpCharacterContext : public hkReferencedObject
{
public:
    enum CharacterType
    {
        HK_CHARACTER_PROXY = 0,
        HK_CHARACTER_RIGIDBODY = 1
    };

    void update(const hknpCharacterInput& input, hknpCharacterOutput& output);

    CharacterType m_characterType;
    const hknpCharacterStateManager* m_stateManager;
    hknpCharacterState::hknpCharacterStateType m_currentState;
    hknpCharacterState::hknpCharacterStateType m_previousState;
    hkBool m_filterEnable;
    float m_maxLinearAcceleration;
    float m_maxLinearSpeed;
    float m_gain;
    hkVector4f m_previousSurfaceVelocity;
    int m_numUpdatesInCurrentState;
};

// src: PC_PDB_2019 0x1416a6180
// src: Havok 2013.2.0 SDK, hkpCharacterContext.cpp (adapted to the game's names)
void hknpCharacterContext::update(const hknpCharacterInput& input, hknpCharacterOutput& output)
{
    output.m_velocity = input.m_velocity;
    output.m_inputVelocity = input.m_velocity;

    m_stateManager->getState(m_currentState)->change(*this, input, output);
    if (m_currentState == m_previousState)
    {
        m_stateManager->getState(m_currentState)->update(*this, input, output);
    }

    m_previousState = m_currentState;
    m_previousSurfaceVelocity = input.m_surfaceInfo.m_surfaceVelocity;

    if (m_filterEnable)
    {
        const hkReal currentVel = output.m_velocity.length<3>().getReal();   // Q14: the output speed, kept for the bytes (the PDB lists no such local); 501 B with it, 583 B without
        if (currentVel > m_maxLinearSpeed)
        {
            output.m_velocity.mul(hkSimdFloat32::fromFloat(m_maxLinearSpeed / currentVel));
        }

        hkVector4f currentAcceleration;
        currentAcceleration.setSub(output.m_velocity, output.m_inputVelocity);
        currentAcceleration.mul(hkSimdFloat32::fromFloat(input.m_stepInfo.m_invDeltaTime));

        const hkReal ca = currentAcceleration.length<3>().getReal() / m_maxLinearAcceleration;   // Q14: the scaled acceleration, kept for the bytes (the PDB lists no such local); 501 B with it, 612 B without

        output.m_velocity = output.m_inputVelocity;

        if (ca > 1.0f && !(m_currentState == hknpCharacterState::HK_CHARACTER_JUMPING))
        {
            output.m_velocity.addMul(hkSimdFloat32::fromFloat(m_gain * input.m_stepInfo.m_deltaTime / ca), currentAcceleration);
        }
        else
        {
            output.m_velocity.addMul(hkSimdFloat32::fromFloat(m_gain * input.m_stepInfo.m_deltaTime), currentAcceleration);
        }
    }

    ++m_numUpdatesInCurrentState;
}
}   // namespace ns_hknpCharacterContext_update
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416a6440  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterContext.h:114
namespace ns_hknpCharacterContext_operator_delete {
extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long index);

struct Object
{
    uint64_t field00;
    uint16_t field08;
    uint16_t index;
};

class hkMemoryAllocator
{
public:
    virtual void Method0();
    virtual void blockAlloc();
    virtual void *Process(Object *object, uint32_t index);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void *hknpCharacterContext_operator_delete(Object *p, uint64_t nbytes)
{
    uint64_t index = p->index == 0xffff ? nbytes : p->index;
    void *context = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator *handler = *reinterpret_cast<hkMemoryAllocator **>(static_cast<char *>(context) + 0x58);
    return handler->Process(p, static_cast<uint32_t>(index));
}
}   // namespace ns_hknpCharacterContext_operator_delete

// @f4 0x1416a64a0
namespace ns_hknpCharacterContext_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCharacterContext_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpCharacterContext_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCharacterContext_scalar_deleting_dtor
