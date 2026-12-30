// Functions of gamebryo/corelibs/nicollision/NiIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>
#include "types/NiIntersector.h"

// @f4 0x141bfbc10  gamebryo/corelibs/nicollision/NiIntersector.cpp:24
namespace ns_NiIntersector_ctor {
struct NiIntersector;

struct NiIntersector
{
    void* m0; // +0x0
    float m_fMaxTime; // +0x8
    float m_fDerivativeTimeStep; // +0xc
    float m_fInvDerivativeTimeStep; // +0x10
    float m_fPseudodistanceThreshold; // +0x14
    int m_iMaxIterations; // +0x18
    int m_eIntersectionType; // +0x1c
    int m_fContactTime; // +0x20
    int m_kContactPoint_x; // +0x24
    int m_kContactPoint_y; // +0x28
    int m_kContactPoint_z; // +0x2c
    int m_kContactNormal_x; // +0x30
    int m_kContactNormal_y; // +0x34
    int m_kContactNormal_z; // +0x38
};

extern unsigned char NiIntersector_vftable[];

NiIntersector* NiIntersector_ctor(NiIntersector* apArg1, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations)
{
    apArg1->m0 = NiIntersector_vftable;
    (&apArg1->m_kContactPoint_x)[0] = 0x7f7fffff;
    apArg1->m_kContactPoint_y = 0x7f7fffff;
    apArg1->m_kContactPoint_z = 0x7f7fffff;
    apArg1->m_kContactNormal_x = 0x7f7fffff;
    apArg1->m_kContactNormal_y = 0x7f7fffff;
    apArg1->m_kContactNormal_z = 0x7f7fffff;
    (&apArg1->m_iMaxIterations)[0] = iMaxIterations;
    apArg1->m_fInvDerivativeTimeStep = 1.0f / fDerivativeTimeStep;
    apArg1->m_fMaxTime = fMaxTime;
    apArg1->m_fDerivativeTimeStep = fDerivativeTimeStep;
    apArg1->m_eIntersectionType = ::NiIntersector::IT_INVALID;
    apArg1->m_fContactTime = 0x7f7fffff;
    apArg1->m_fPseudodistanceThreshold = fPseudodistanceThreshold;
    return apArg1;
}
}   // namespace ns_NiIntersector_ctor

// @f4 0x141bfbc90  gamebryo/corelibs/nicollision/NiIntersector.cpp:37
// The destructor of NiIntersector: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)


NiIntersector::~NiIntersector()
{
}

// @f4 0x141bfbcb0  gamebryo/corelibs/nicollision/NiIntersector.cpp:43
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void NiIntersector_Test(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s2();
    return;
}

// @f4 0x141bfbf10  gamebryo/corelibs/nicollision/NiIntersector.cpp:160
namespace ns_NiIntersector_GetIntersectionType {
struct NiIntersector
{
    uint8_t unk00[0x1C];
    uint32_t m_eIntersectionType; // 0x1C
    uint32_t GetIntersectionType() const;
};

// Returns the 32-bit field at offset 0x1C.
uint32_t NiIntersector::GetIntersectionType() const
{
    return m_eIntersectionType;
}
}   // namespace ns_NiIntersector_GetIntersectionType

// @f4 0x141bfbf20  gamebryo/corelibs/nicollision/NiIntersector.cpp:165
struct Self {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - float accessor at offset 0x20
float NiIntersector_GetContactTime(Self* self)
{
    return self->value;
}

// @f4 0x141bfbf30  gamebryo/corelibs/nicollision/NiIntersector.cpp:170
namespace ns_NiIntersector_GetContactPoint {
struct NiIntersector {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t m_fContactTime;
    uint8_t unk24;
    void* GetContactPoint();
};

void* NiIntersector::GetContactPoint() {
    return &unk24;
}
}   // namespace ns_NiIntersector_GetContactPoint

// @f4 0x141bfbf40  gamebryo/corelibs/nicollision/NiIntersector.cpp:175
namespace ns_NiIntersector_GetContactNormal {
struct NiIntersector {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    void* GetContactNormal();
};

void* NiIntersector::GetContactNormal() {
    return &unk30;
}
}   // namespace ns_NiIntersector_GetContactNormal

// @f4 0x141bfbf50
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (slot 0 of NiIntersector's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiIntersector* object, unsigned int flags)
{
    object->NiIntersector::~NiIntersector();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
