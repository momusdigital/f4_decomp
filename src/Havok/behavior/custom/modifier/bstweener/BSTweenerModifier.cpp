// Functions of Havok/behavior/custom/modifier/bstweener/BSTweenerModifier in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/BSTweenerModifier.h"

// @f4 0x141f762e0  Havok/behavior/custom/modifier/bstweener/BSTweenerModifier.cpp:34
namespace ns_BSTweenerModifier_ctor {
struct BSTweenerModifier;

struct BSTweenerModifier
{
    void* m0;
    uint8_t pad8[0x48];
    unsigned char m_enable;
    uint8_t pad51[0x7];
    unsigned char m_tweenPosition;
    unsigned char m_tweenRotation;
    unsigned char m_useTweenDuration;
    uint8_t pad5b[0x1];
    volatile int m5c;
    __m128 m60;
    __m128 m70;
    int m_duration;
    uint8_t pad84[0xc];
    __m128 m90;
    __m128 ma0;
    __m128 mb0;
    unsigned int m_time;
    BSTweenerModifier& operator=(const BSTweenerModifier& rhs_) { m0 = (&rhs_.m0)[0]; m_enable = rhs_.m_enable; m_tweenRotation = rhs_.m_tweenRotation; m_tweenPosition = (&rhs_.m_tweenPosition)[0]; m_useTweenDuration = rhs_.m_useTweenDuration; m5c = rhs_.m5c; m60 = rhs_.m60; m70 = rhs_.m70; m_duration = rhs_.m_duration; m90 = rhs_.m90; ma0 = rhs_.ma0; mb0 = rhs_.mb0; m_time = rhs_.m_time; memcpy(pad8, rhs_.pad8, sizeof(pad8)); memcpy(pad51, rhs_.pad51, sizeof(pad51)); memcpy(pad5b, rhs_.pad5b, sizeof(pad5b)); memcpy(pad84, rhs_.pad84, sizeof(pad84)); return *this; }
};

extern "C" unsigned char BSTweenerModifier_vftable[];
extern "C" __m128 xmm_3f800000000000000000000000000000;
void hkbNode_ctor_hkbNodeType(void*, int);

void* BSTweenerModifier_ctor(BSTweenerModifier* apArg1)
{


    hkbNode_ctor_hkbNodeType(apArg1, 0x7c);
    apArg1->m_enable = 1;
    int zeroInt;
    {
      __m128 rotation;
      rotation = xmm_3f800000000000000000000000000000;
      apArg1->m0 = BSTweenerModifier_vftable;

      {
        __m128 zero = _mm_setzero_ps();
        apArg1->m_tweenPosition = 1;
        apArg1->m_tweenRotation = 1;
        __m128 rw_a = zero; apArg1->m_useTweenDuration = 0;

        zeroInt = 0;
        (&apArg1->m5c)[0] = zeroInt;
        apArg1->m60 = rw_a;
        apArg1->m70 = rotation;
        (&apArg1->m_duration)[0] = zeroInt;
        (&apArg1->m90)[0] = rw_a;
        (&apArg1->ma0)[0] = rw_a;
        apArg1->mb0 = rw_a;
      }
    }
    (&apArg1->m_time)[0] = zeroInt;
    return apArg1;
}
}   // namespace ns_BSTweenerModifier_ctor

// @f4 0x141f76360  Havok/behavior/custom/modifier/bstweener/BSTweenerModifier.cpp:41
namespace ns_BSTweenerModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f76360

struct hkbNode { void* __ptr64 __pvtbl; };
struct hkbModifier : hkbNode {
    char pad_0x08[0x38];
    struct { char pad[3]; uint8_t m_storage; } m_type;
};
struct __declspec(align(16)) BSTweenerModifier : hkbModifier {
    char pad_0x48[0x50];
    BSTweenerModifier(hkFinishLoadedObjectFlag flag);
};
extern void __fastcall hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* thisPtr, hkFinishLoadedObjectFlag flag);
extern const unsigned char BSTweenerModifier_vftable[];

__fastcall BSTweenerModifier::BSTweenerModifier(hkFinishLoadedObjectFlag flag) {
    hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag);
    __pvtbl = const_cast<void*>(reinterpret_cast<const void*>(BSTweenerModifier_vftable));
    if (flag.m_finishing != 0) m_type.m_storage = 0x7c;
}
}   // namespace ns_BSTweenerModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f763a0  Havok/behavior/custom/modifier/bstweener/BSTweenerModifier.cpp:177
class BSTweenerModifier;

bool BSTweenerModifier_isValid(const BSTweenerModifier*)
{
    return true;
}

// @f4 0x141f763b0  Havok/behavior/custom/modifier/bstweener/BSTweenerModifier.cpp:68
namespace ns_BSTweenerModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSTweenerModifier_ctor_2(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xd0);
    return mem ? BSTweenerModifier_ctor_2(mem, arg) : 0;
}
}   // namespace ns_BSTweenerModifier_cloneNode

// @f4 0x141f76400  Havok/behavior/custom/modifier/bstweener/BSTweenerModifier.cpp:75
struct BSTweenerModifier_activate_Inner {
    uint8_t unk00[0x14];
    int16_t offset;
};

struct BSTweenerModifier_activate_Mid {
    BSTweenerModifier_activate_Inner* inner;
};

struct BSTweenerModifier_activate_Outer {
    uint8_t unk00[0x30];
    BSTweenerModifier_activate_Mid* mid;
};

struct BSTweenerModifier_activate_Src {
    BSTweenerModifier_activate_Outer* outer;
};

extern "C" void BSTweenerModifier_activate(void* self, BSTweenerModifier_activate_Src* src)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTweenerModifier_activate_Outer* outer = src->outer;
    BSTweenerModifier_activate_Mid* mid = outer->mid;
    BSTweenerModifier_activate_Inner* inner = mid->inner;
    int16_t off = inner->offset;
    uint8_t* base = reinterpret_cast<uint8_t*>(inner) + off;
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(base));
    _mm_store_ps(reinterpret_cast<float*>(p + 0x90), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(base + 0x10));
    std::atomic_signal_fence(std::memory_order_seq_cst);
    _mm_store_ps(reinterpret_cast<float*>(p + 0xA0), v1);
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(base + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(p + 0xB0), v2);
    *reinterpret_cast<uint32_t*>(p + 0xC0) = 0;
    *reinterpret_cast<uint32_t*>(p + 0x80) = 0;
}

// @f4 0x141f76450  Havok/behavior/custom/modifier/bstweener/BSTweenerModifier.cpp:88
// Adds the delta to the float stored at offset 0xC0 of the modifier.
void BSTweenerModifier_update(uint8_t* self, int unused, float delta) {
    ((fields::BSTweenerModifier *)self)->m_time = delta + ((fields::BSTweenerModifier *)self)->m_time;
}

// @f4 0x141f765f0  Havok/behavior/custom/modifier/bstweener/BSTweenerModifier.cpp:152
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BSTweenerModifier_InterpolateRotation {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


class BSTweenerModifier {
protected:
    void InterpolateRotation(const hkQuaternionf& q0, const hkQuaternionf& q1, float t, hkQuaternionf& result);
};

// src: PC_PDB_2019 0x141f765f0
void BSTweenerModifier::InterpolateRotation(const hkQuaternionf& q0, const hkQuaternionf& q1, float t, hkQuaternionf& result)
{
    float sign = 1.0f;
    if (!(q1.m_vec.dot<4>(q0.m_vec).getReal() >= 0.0f))
        sign = -1.0f;
    hkVector4f r;
    r.setMul(hkSimdFloat32(sign * t), q1.m_vec);
    r.addMul(hkSimdFloat32(1.0f - t), q0.m_vec);
    r.normalize<4>();
    result.m_vec.set(r(0), r(1), r(2), r(3));
}
}   // namespace ns_BSTweenerModifier_InterpolateRotation
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f766f0  Havok/behavior/custom/modifier/bstweener/BSTweenerModifier.cpp:61
namespace ns_BSTweenerModifier_ctor_2 {
typedef __m128 hkVector4;

// Stand-in for hkbNode (src: RTTI); its copy constructor is hkbNode_ctor.
class hkbNode_ctor_
{
public:
    hkbNode_ctor_(const hkbNode_ctor_& other);
    virtual ~hkbNode_ctor_();

    char pad08[0x50 - 0x8];
};

// src: RTTI (class name)
class hkbModifier : public hkbNode_ctor_
{
public:
    virtual ~hkbModifier();

    bool m_enable;                  // 0x50
};

// src: RTTI (class name); member names are descriptive guesses.
class BSTweenerModifier : public hkbModifier
{
public:
    BSTweenerModifier(const BSTweenerModifier& other);
    virtual ~BSTweenerModifier();

    bool tweenPosition;             // 0x58
    bool tweenRotation;             // 0x59
    bool useTweenDuration;          // 0x5A
    float tweenDuration;            // 0x5C
    hkVector4 targetPosition;       // 0x60
    hkVector4 targetRotation;       // 0x70
    float duration;                 // 0x80
    hkVector4 startPosition;        // 0x90
    hkVector4 startRotation;        // 0xA0
    hkVector4 lastPosition;         // 0xB0
    float time;                     // 0xC0
};

BSTweenerModifier::BSTweenerModifier(const BSTweenerModifier& mod)
    : hkbModifier(mod),
      tweenPosition(mod.tweenPosition),
      tweenRotation(mod.tweenRotation),
      useTweenDuration(mod.useTweenDuration),
      tweenDuration(mod.tweenDuration),
      targetPosition(mod.targetPosition),
      targetRotation(mod.targetRotation),
      duration(mod.duration),
      startPosition(mod.startPosition),
      startRotation(mod.startRotation),
      lastPosition(mod.lastPosition),
      time(mod.time)
{
}
}   // namespace ns_BSTweenerModifier_ctor_2

// @f4 0x141f767b0  Havok/behavior/custom/modifier/bstweener/BSTweenerModifier.h:25
namespace ns_BSTweenerModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSTweenerModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSTweenerModifier_operator_new

// @f4 0x141f767e0  Havok/behavior/custom/modifier/bstweener/BSTweenerModifier.h:25
namespace ns_BSTweenerModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSTweenerModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSTweenerModifier_operator_delete

// @f4 0x141f76830
namespace ns_BSTweenerModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSTweenerModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTweenerModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 208 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSTweenerModifier_scalar_deleting_dtor
