// Functions of Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "hkPlanarPrelude.h"
#include "fields/hkbCharacterControllerModifier.h"

// @f4 0x141ecda60  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier.cpp:30
namespace ns_hkbCharacterControllerModifier_ctor {
// src: PC_PDB_2019 0x141ecda60 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

extern char hkbCharacterControllerModifier_vftable[];

extern __m128 g_vectorfConstants_2_m128_f32_0;
void* hkbNode_ctor_hkbNodeType(void* self, hkbNodeType);

class hkbCharacterControllerModifier
{
public:
    hkbCharacterControllerModifier();

    uint8_t base00[0x50];   // hkbNode (constructor 0x1418bb520)
    uint8_t m_enable_m_bool;   // 50
    uint8_t pad51[0x7];
    struct { uint32_t unk00; uint32_t unk04; uint32_t unk08; uint32_t unk0C; uint8_t pad10[0x8]; } m_controlData;   // 58 hkbCharacterControllerModifierControlData
    struct { __m128 unk00; } m_initialVelocity;   // 70 hkVector4f
    struct { uint8_t unk00; } m_initialVelocityCoordinates;   // 80 hkEnum<enum hkbCharacterControllerModifier::InitialVelocityCoordinates,signed char>
    struct { uint8_t unk00; } m_motionMode;   // 81 hkEnum<enum hkbCharacterControllerModifier::MotionMode,signed char>
    struct { uint8_t unk00; } m_forceDownwardMomentum;   // 82 hkBool
    struct { uint8_t unk00; } m_applyGravity;   // 83 hkBool
    struct { uint8_t unk00; } m_setInitialVelocity;   // 84 hkBool
    struct { uint8_t unk00; uint8_t pad01[0xa]; } m_isTouchingGround;   // 85 hkBool
    struct { __m128 unk00; } m_gravity;   // 90 hkVector4f
    struct { uint8_t unk00; uint8_t pad01[0xf]; } m_isInitialVelocityAdded;   // A0 hkBool
};

hkbCharacterControllerModifier::hkbCharacterControllerModifier()
{
    hkbNode_ctor_hkbNodeType(this, (hkbNodeType)0x42);
    m_enable_m_bool = (uint8_t)0x1;
    ((void**)this)[0] = hkbCharacterControllerModifier_vftable;
    m_controlData.unk00 = (uint32_t)0x3f800000;
    (&m_controlData.unk04)[0] = (uint32_t)0x3f800000;
    m_controlData.unk08 = 0;
    m_controlData.unk0C = 0;
    (&m_initialVelocity.unk00)[0] = g_vectorfConstants_2_m128_f32_0;
    m_initialVelocityCoordinates.unk00 = 0;
    m_motionMode.unk00 = 0;
    m_forceDownwardMomentum.unk00 = (uint8_t)0x1;
    m_applyGravity.unk00 = (uint8_t)0x1;
    m_setInitialVelocity.unk00 = 0;
    m_isTouchingGround.unk00 = (uint8_t)0x1;
    (&m_gravity.unk00)[0] = g_vectorfConstants_2_m128_f32_0;
    m_isInitialVelocityAdded.unk00 = 0;
}
}   // namespace ns_hkbCharacterControllerModifier_ctor

// @f4 0x141ecdae0  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier.cpp:37
namespace ns_hkbCharacterControllerModifier_ctor_2 {
class hkbNode_ctor_
{
public:
    hkbNode_ctor_(const hkbNode_ctor_& other) throw();
    virtual ~hkbNode_ctor_();

    char pad08[0x50 - 0x08];
};

class hkbModifier : public hkbNode_ctor_
{
public:
    hkbModifier(const hkbModifier& other) : hkbNode_ctor_(other), enable(other.enable) {}
    virtual ~hkbModifier();

    uint8_t enable;                 // 0x50
};

void hkString_memCpy(void* dst, const void* src, int n) throw();
extern __m128 g_vectorfConstants_2_m128_f32_0;

struct hkbCharacterControllerModifierControlData
{
    hkbCharacterControllerModifierControlData() throw()
    {
        m_verticalGain = 1.0f;
        m_horizontalCatchUpGain = 1.0f;
        m_maxVerticalSeparation = 0.0f;
        m_maxHorizontalSeparation = 0.0f;
    }
    float m_verticalGain;
    float m_horizontalCatchUpGain;
    float m_maxVerticalSeparation;
    float m_maxHorizontalSeparation;
    char pad[8];
};

class hkbCharacterControllerModifier : public hkbModifier
{
public:
    hkbCharacterControllerModifier(const hkbCharacterControllerModifier& mod);
    virtual ~hkbCharacterControllerModifier();

    hkbCharacterControllerModifierControlData m_controlData;    // 0x58
    char data70[0x86 - 0x70];
    char pad86[0x90 - 0x86];
    __m128 m_gravity;                                           // 0x90
    uint8_t m_isInitialVelocityAdded;                           // 0xa0
    char pada1[0xb0 - 0xa1];
};

// src: PC_PDB_2019 0x141ecdae0
hkbCharacterControllerModifier::hkbCharacterControllerModifier(const hkbCharacterControllerModifier& mod)
    : hkbModifier(mod)
{
    m_gravity = g_vectorfConstants_2_m128_f32_0;
    m_isInitialVelocityAdded = 0;
    hkString_memCpy(&m_controlData, &mod.m_controlData, 0x2e);
}
}   // namespace ns_hkbCharacterControllerModifier_ctor_2

// @f4 0x141ecdb60  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier.cpp:57
typedef void (*Callback1V)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint64_t hkbContext_getPhysicsInterface(uint64_t);

void hkbCharacterControllerModifier_activate(int64_t self,uint64_t context)
{
  int64_t *physicsInterface;

  physicsInterface = (int64_t *)hkbContext_getPhysicsInterface((uint64_t)(context));
  if (physicsInterface != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(physicsInterface[2] + 0x20)))((uint64_t)(physicsInterface + 2));
    ((Callback2V)(*(uint64_t *)(*physicsInterface + 0x48)))((uint64_t)(physicsInterface), (uint64_t)(self + 0x90));
    ((Callback1V)(*(uint64_t *)(physicsInterface[2] + 0x28)))((uint64_t)(physicsInterface + 2));
  }
  *(uint8_t *)&((fields::hkbCharacterControllerModifier *)self)->m_isInitialVelocityAdded_m_bool = 0;
  return;
}

// @f4 0x141ecdbd0  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier.cpp:75
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

struct Object3
{
    uint8_t pad0[0x85];
    unsigned char m85; // +0x85
};

unsigned char hkbCharacterControllerDriver_isSupported(void*, Object*);

void hkbCharacterControllerModifier_update(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0->m50 != 0)
    {
        apArg1->m85 = hkbCharacterControllerDriver_isSupported(apArg2->m0->m50, apArg2);
    }
}

// @f4 0x141ecdc00  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier.cpp:52
namespace ns_hkbCharacterControllerModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbCharacterControllerModifier_ctor(uint64_t, uint64_t);

void hkbCharacterControllerModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xb0));
  if (value1 == 0) {
    return;
  }
  hkbCharacterControllerModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbCharacterControllerModifier_cloneNode

// @f4 0x141ecdc50  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier.cpp:87
namespace ns_hkbCharacterControllerModifier_modify {
// src: PC_PDB_2019 0x141ecdc50
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned int hkMonitorStream_m_instance;  // TLS slot of the thread's monitor stream
extern const char str_Et[];  // "Et" (end timer)

struct hkMonitorStream
{
    struct TimerCommand
    {
        void setTime() { ticks = (unsigned int)__rdtsc(); }
        const char* command;
        unsigned int ticks;
        unsigned int pad0c;
    };
    void* m_start_m_storage;
    char* current; // +0x08
    void* m_capacity_m_storage;
    char* end;     // +0x18

    void Marker(const char* name)
    {
        if (current < end)
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(current);
            h->command = name;
            h->setTime();
            current = reinterpret_cast<char*>(h + 1);
        }
    }
    static hkMonitorStream& getInstance() { return *(hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance); }
};

class hkbCharacterControllerModifier;

class hkbCharacterControllerModifierUtils
{
public:
    static void characterControllersModifierModify(hkbCharacterControllerModifier& modifier, hkbGeneratorOutput& inOut);
};

class hkbModifier
{
public:
    virtual ~hkbModifier();
};

class hkbCharacterControllerModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
};

void hkbCharacterControllerModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkMonitorStream::getInstance().Marker("TtCharacterControllerModifier");
    hkbCharacterControllerModifierUtils::characterControllersModifierModify(*this, inOut);
    hkMonitorStream::getInstance().Marker(str_Et);
}
}   // namespace ns_hkbCharacterControllerModifier_modify

// @f4 0x141ecdcf0  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier.cpp:44
// hkbCharacterControllerModifier's finish-loading constructor.
// src: symbol map (??0hkbCharacterControllerModifier@@QEAA@VhkFinishLoadedObjectFlag@@@Z)


class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    uint8_t unk08[0x43 - 0x08];
    uint8_t m_type;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbCharacterControllerModifier : public hkbModifier
{
public:
    hkbCharacterControllerModifier(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCharacterControllerModifier();
};

hkbCharacterControllerModifier::hkbCharacterControllerModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_type = 0x42;
}

// @f4 0x141ecdd90  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier.h:67
namespace ns_hkbCharacterControllerModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbCharacterControllerModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbCharacterControllerModifier_operator_new

// @f4 0x141ecddc0  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier.h:67
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCharacterControllerModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ecde10
namespace ns_hkbCharacterControllerModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterControllerModifier_scalar_deleting_dtor
