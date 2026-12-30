// Functions of Havok/physics/physics/classes/reflections/hknpWorldCinfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0a490  Havok/physics/physics/classes/reflections/hknpWorldCinfoReflection.cpp:203
void hknpWorldCinfo_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthknpWorldCinfo(void* object)
{
    if (object != 0)
        hknpWorldCinfo_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141e0a4b0  Havok/physics/physics/classes/reflections/hknpWorldCinfoReflection.cpp:209
void hknpWorldCinfo_dtor();

void cleanupLoadedObjecthknpWorldCinfo(void)
{
    hknpWorldCinfo_dtor();
    return;
}

// @f4 0x141e0a4c0  Havok/physics/physics/dynamics/world/hknpWorldCinfo.h:88
namespace ns_hknpWorldCinfo_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

struct TaskContext
{
    uint8_t unk00[0x58];
    void* dispatcher;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void submit(void* task, uint32_t flags) = 0;
};

void hknpWorldCinfo_operator_delete(void* p)
{
    if (p == 0)
        return;

    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    TaskContext* context = (TaskContext*)tls;
    hkMemoryAllocator* dispatcher = (hkMemoryAllocator*)context->dispatcher;
    dispatcher->submit(p, 0x100);
}
}   // namespace ns_hknpWorldCinfo_operator_delete

// @f4 0x141e0a500
namespace ns_hknpWorldCinfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpWorldCinfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpWorldCinfo_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x100);
    }
    return self;
}
}   // namespace ns_hknpWorldCinfo_scalar_deleting_dtor

// @f4 0x142b13350  Havok/physics/physics/classes/reflections/hknpWorldCinfoReflection.cpp:193
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;
struct WorldDefaults;

extern hkClass hknpWorldCinfoClass;
extern const hkClassEnum hknpWorldCinfoEnums;
extern const hkClassMember hknpWorldCinfoClass_Members;
extern const WorldDefaults hknpWorldCinfo_Default;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hknpWorldCinfoClass()
{
    hkClass_ctor(&hknpWorldCinfoClass, "hknpWorldCinfo", 0, 0x100,
        0, 0, &hknpWorldCinfoEnums, 3, &hknpWorldCinfoClass_Members, 37, &hknpWorldCinfo_Default, 0, 0, 5);
}

// @f4 0x142b133d0  Havok/physics/physics/classes/reflections/hknpWorldCinfoReflection.cpp:108
extern uint64_t hknpWorldCinfoSimulationTypeEnum;
extern uint64_t hknpWorldCinfoClass_Members_10_m_enum;
extern uint64_t hknpWorldCinfoLeavingBroadPhaseBehaviorEnum;
extern uint64_t hknpWorldCinfoClass_Members_15_m_enum;

// src: REASONED; Copies two static values in order.
void init_hknpWorldCinfoClass_Members() {
    hknpWorldCinfoClass_Members_10_m_enum = hknpWorldCinfoSimulationTypeEnum;
    hknpWorldCinfoClass_Members_15_m_enum = hknpWorldCinfoLeavingBroadPhaseBehaviorEnum;
}
