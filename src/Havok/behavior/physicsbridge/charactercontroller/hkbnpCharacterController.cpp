// Functions of Havok/behavior/physicsbridge/charactercontroller/hkbnpCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkbCharacterController.h"

// @f4 0x141a6b740  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkbnpCharacterController(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x141a6b760  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

__m128 hkMath_quadReciprocalSquareRoot_hkbnpCharacterController(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(hkMath_hkSse_floatThree, he);
    __m128 scaledE = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    return _mm_mul_ps(ree, scaledE);
}

// @f4 0x141a6b790  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 hkMath_quadFabs_hkbnpCharacterController(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}

// @f4 0x141a6b7b0  Havok/common/base/math/functions/hkmathfuncs.h:871
bool hkMath_isFinite(float value)
{
    unsigned int bits;
    unsigned int* p = (unsigned int*)&value;
    bits = *p;
    return (bits & 0x7f800000) != 0x7f800000;
}

// @f4 0x141a6b7d0  Havok/behavior/physicsbridge/charactercontroller/hkbnpCharacterController.cpp:27
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141a6b7d0 (symbol map: hkbnpCharacterController::hkbnpCharacterController(hkbnpPhysicsInterface const&);
//      m_surfaceInfo at +0x20 is the hknpCharacterSurfaceInfo passed to hknpCharacterProxy::checkSupportWithCollector)

class hkbnpPhysicsInterface;

struct hknpCharacterSurfaceInfo
{
    enum SupportedState
    {
        UNSUPPORTED = 0,
        SLIDING = 1,
        SUPPORTED = 2
    };

    hknpCharacterSurfaceInfo()
        : m_isSurfaceDynamic(false)
        , m_supportedState(SUPPORTED)
        , m_surfaceDistanceExcess(0.0f)
    {
        m_surfaceNormal = hkVector4::getConstant<HK_QUADREAL_0010>();
        m_surfaceVelocity.setZero();
    }

    hkBool m_isSurfaceDynamic;                          // 00
    hkEnum<SupportedState, hkUint8> m_supportedState;   // 01
    hkReal m_surfaceDistanceExcess;                     // 04
    hkVector4 m_surfaceNormal;                          // 10
    hkVector4 m_surfaceVelocity;                        // 20
};


class hkbnpCharacterController : public hkbCharacterController
{
public:
    hkbnpCharacterController(const hkbnpPhysicsInterface& physicsInterface);
    virtual ~hkbnpCharacterController();

protected:
    const hkbnpPhysicsInterface* m_physicsInterface;   // 10
    hknpCharacterSurfaceInfo m_surfaceInfo;            // 20
};

hkbnpCharacterController::hkbnpCharacterController(const hkbnpPhysicsInterface& physicsInterface)
    : m_physicsInterface(&physicsInterface)
{
    m_surfaceInfo.m_surfaceNormal.setAll(5.0f);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a6b810  Havok/behavior/physicsbridge/charactercontroller/hkbnpCharacterController.cpp:33
namespace ns_hkbnpCharacterController_dtor {
struct hkbnpCharacterController;

struct hkbnpCharacterController
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbnpCharacterController_dtor(hkbnpCharacterController* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbnpCharacterController_dtor

// @f4 0x141a6bcc0  Havok/behavior/physicsbridge/charactercontroller/hkbnpCharacterController.cpp:184
namespace ns_hkbnpCharacterController_setCollisionFilterInfo {
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hknpWorld_setBodyCollisionFilterInfo(uint64_t, uint32_t, uint32_t, uint64_t);

void hkbnpCharacterController_setCollisionFilterInfo(int64_t *self,uint32_t filterInfo)
{
  uint64_t value1;
  uint32_t buffer8 [2];

  ((Callback2V)(*(uint64_t *)(*self + 0x68)))((uint64_t)(self), (uint64_t)(buffer8));
  value1 = ((Callback1R)(*(uint64_t *)(*self + 0x60)))((uint64_t)(self));
  hknpWorld_setBodyCollisionFilterInfo((uint64_t)(value1), (uint32_t)(buffer8[0]), (uint32_t)(filterInfo), (uint64_t)(0));
  return;
}
}   // namespace ns_hkbnpCharacterController_setCollisionFilterInfo

// @f4 0x141a6be90  Havok/behavior/utilities/physics/interface/hkbCharacterController.h:20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCharacterController_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a6bee0  Havok/behavior/physicsbridge/charactercontroller/hkbnpCharacterController.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbnpCharacterController_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a6bf60
namespace ns_hkbCharacterController_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterController_scalar_deleting_dtor

// @f4 0x141a6bfc0
namespace ns_hkbnpCharacterController_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbnpCharacterController_dtor(void* self);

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
    hkbnpCharacterController_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpCharacterController_scalar_deleting_dtor
