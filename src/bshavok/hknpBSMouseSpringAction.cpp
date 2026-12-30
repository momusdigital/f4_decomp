// Functions of bshavok/hknpBSMouseSpringAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "havok_base.h"

// @f4 0x141dc1f50  bshavok/hknpBSMouseSpringAction.cpp:37
namespace ns_hknpBSMouseSpringAction_ctor {
struct Cinfo;
struct hknpBSMouseSpringAction;

struct Cinfo
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    int m_bodyId; // +0x90
    int m_maxRelativeForce; // +0x94
    int m_springElasticity; // +0x98
    int m_springDamping; // +0x9c
    int m_objectDamping; // +0xa0
    int m_collisionFlags; // +0xa4
};

struct hknpBSMouseSpringAction
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_userData; // +0x10
    int m_bodyId; // +0x18
    uint8_t pad1c[0x4];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    int m_maxRelativeForce; // +0xc0
    int m_springElasticity; // +0xc4
    int m_springDamping; // +0xc8
    int m_objectDamping; // +0xcc
    int m_collisionFlags; // +0xd0
};


extern __m128 g_vectorfConstants_34_m128_f32_0;
extern unsigned char hknpBSMouseSpringAction_vftable[];

hknpBSMouseSpringAction* hknpBSMouseSpringAction_ctor(hknpBSMouseSpringAction* apArg1, Cinfo* cInfo)
{
    int value = cInfo->m_bodyId;
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_userData = 0;
    apArg1->m_bodyId = value;
    apArg1->m0 = hknpBSMouseSpringAction_vftable;
    __m128 value2 = cInfo->m10;
    __m128 value3 = cInfo->m20;
    __m128 value4 = cInfo->m30;
    apArg1->m20 = cInfo->m0;
    apArg1->m30 = value2;
    apArg1->m40 = value3;
    apArg1->m50 = value4;
    apArg1->m60 = cInfo->m40;
    apArg1->m70 = cInfo->m50;
    apArg1->m80 = cInfo->m60;
    apArg1->m90 = cInfo->m70;
    apArg1->ma0 = cInfo->m80;
    apArg1->m_maxRelativeForce = cInfo->m_maxRelativeForce;
    apArg1->m_springElasticity = cInfo->m_springElasticity;
    apArg1->m_springDamping = cInfo->m_springDamping;
    apArg1->m_objectDamping = cInfo->m_objectDamping;
    apArg1->m_collisionFlags = cInfo->m_collisionFlags;
    apArg1->mb0 = g_vectorfConstants_34_m128_f32_0;
    return apArg1;
}
}   // namespace ns_hknpBSMouseSpringAction_ctor

// @f4 0x141dc2020  bshavok/hknpBSMouseSpringAction.cpp:160
void hknpBSMouseSpringAction_applyAction_bool(void*, void*, void*, unsigned char);

int hknpBSMouseSpringAction_applyAction(void* apArg1, void* apArg2, void* apArg3)
{
    hknpBSMouseSpringAction_applyAction_bool(apArg1, apArg2, apArg3, 1);
    return 0;
}

// @f4 0x141dc2040  bshavok/hknpBSMouseSpringAction.cpp:148
void hknpBSMouseSpringAction_applyAction_bool(void*, void*, void*, int);

int hknpBSMouseSpringAction_applyActionForPhysicsUpdate(void* apArg1, void* apArg2, void* apArg3)
{
    hknpBSMouseSpringAction_applyAction_bool(apArg1, apArg2, apArg3, 0);
    return 0;
}

// @f4 0x141dc2060  bshavok/hknpBSMouseSpringAction.cpp:170
namespace ns_hknpBSMouseSpringAction_setWorldPosition {
struct hknpBSMouseSpringAction
{
    uint8_t unk00[0x90];
    __m128 value;
    void setWorldPosition(const __m128* value);
};

void hknpBSMouseSpringAction::setWorldPosition(const __m128* worldPosition)
{
    this->value = *worldPosition;
}
}   // namespace ns_hknpBSMouseSpringAction_setWorldPosition

// @f4 0x141dc2080  bshavok/hknpBSMouseSpringAction.cpp:196
struct Float4
{
    __m128 v;
};

struct Float3x4
{
    Float4 r0;
    Float4 r1;
    Float4 r2;
};

struct Float4x4
{
    Float3x4 rows;
    Float4 r3;
};

struct OutputObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Float4x4 source;
    Float3x4 result;
};

void hkTransformf_setMul(Float4x4* out, void* third, Float4x4* source);
void hkMatrix3f_mul(Float4x4* out, void* second);

void hknpBSMouseSpringAction_setGoalRotation(OutputObject* output, void* second, void* third)
{
    Float4x4 local;
    hkTransformf_setMul(&local, third, &output->source);
    hkMatrix3f_mul(&local, second);
    output->result = local.rows;
}

// @f4 0x141dc20e0  bshavok/hknpBSMouseSpringAction.cpp:178
namespace ns_hknpBSMouseSpringAction_getWorldPosition {
struct hknpBSMouseSpringAction;

struct hknpBSMouseSpringAction
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
    void* getWorldPosition();
};


void* hknpBSMouseSpringAction::getWorldPosition()
{
    return &m90;
}
}   // namespace ns_hknpBSMouseSpringAction_getWorldPosition

// @f4 0x141dc20f0  bshavok/hknpBSMouseSpringAction.cpp:186
namespace ns_hknpBSMouseSpringAction_getLocalPosition {
struct hknpBSMouseSpringAction;

struct hknpBSMouseSpringAction
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
    void* getLocalPosition();
};


void* hknpBSMouseSpringAction::getLocalPosition()
{
    return &ma0;
}
}   // namespace ns_hknpBSMouseSpringAction_getLocalPosition

// @f4 0x141dc2640  bshavok/hknpBSMouseSpringAction.h:59
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpBSMouseSpringAction_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141dc2690
namespace ns_hknpBSMouseSpringAction_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hknpBSMouseSpringAction;
struct hkMemoryRouter;

struct hknpBSMouseSpringAction
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short m_memSize; // +0xa, upper half of m_memSizeAndRefCount
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};


extern int hkMemoryRouter_s_memoryRouter;
// hkBaseObject's vtable
extern unsigned char hkBaseObject_vftable[];
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141dc2690 (hknpBSMouseSpringAction scalar deleting destructor)
void* hknpBSMouseSpringAction_ScalarDeletingDestructor(hknpBSMouseSpringAction* self, unsigned char flags)
{
    self->m0 = hkBaseObject_vftable;
    if ((flags & 1) != 0)
    {
        int value = 0xe0;
        if (self->m_memSize != 0xffff)
        {
            value = self->m_memSize;
        }
        hkMemoryRouter* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result->m_heap->blockFree(self, value);
    }
    return self;
}
}   // namespace ns_hknpBSMouseSpringAction_scalar_deleting_dtor

// @f4 0x142af8bc0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_hknpBSMouseSpringAction;
extern float fBS2HkScaleSC_hknpBSMouseSpringAction;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_hknpBSMouseSpringAction()
{
    fBS2HkScaleSC_hknpBSMouseSpringAction = 1.0f / fHk2BSScaleSC_hknpBSMouseSpringAction;
}

// @f4 0x142af8be0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_hknpBSMouseSpringAction;
extern float vBS2HkScaleSC_hknpBSMouseSpringAction;
extern float vBS2HkScaleSC_m128_f32_1_hknpBSMouseSpringAction;
extern float vBS2HkScaleSC_m128_f32_2_hknpBSMouseSpringAction;

void init_bhkConvert_vBS2HkScaleSC_hknpBSMouseSpringAction()
{
	vBS2HkScaleSC_hknpBSMouseSpringAction = fBS2HkScaleSC_hknpBSMouseSpringAction;
	vBS2HkScaleSC_m128_f32_1_hknpBSMouseSpringAction = fBS2HkScaleSC_hknpBSMouseSpringAction;
	vBS2HkScaleSC_m128_f32_2_hknpBSMouseSpringAction = fBS2HkScaleSC_hknpBSMouseSpringAction;
}
