// Functions of Havok/cloth/cloth/collide/hclCollidable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/HkReferencedObject.h"

// @f4 0x141ec3320  Havok/cloth/cloth/collide/hclCollidable.cpp:31
namespace ns_hclCollidable_createCopy {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hclCollidable_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x90);
    return mem ? hclCollidable_ctor(mem, arg) : 0;
}
}   // namespace ns_hclCollidable_createCopy

// @f4 0x141ec3370  Havok/cloth/cloth/collide/hclCollidable.cpp:39
namespace ns_hclCollidable_implicitSet_hkVector4f {
class hclShape;

class hclCollidable : public hkReferencedObject
{
public:
    void implicitSet(const hkTransformf& goal, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity, float timeStep);

    hkStringPtr m_name;                         // 10
    hkTransformf m_transform;                   // 20
    hkVector4f m_linearVelocity;                // 60
    hkVector4f m_angularVelocity;               // 70
    hkBool m_pinchDetectionEnabled;             // 80
    char m_pinchDetectionPriority;              // 81
    float m_pinchDetectionRadius;               // 84
    const hclShape* m_shape;                    // 88
};

// src: PC_PDB_2019 0x141ec3370
void hclCollidable::implicitSet(const hkTransformf& goal, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity, float timeStep)
{
    // Step the goal back by one time step to get the current transform.
    m_transform.getTranslation().setAddMul(goal.getTranslation(), linearVelocity, -timeStep);

    const hkReal angularSpeed = angularVelocity.length<3>().getReal();
    if (angularSpeed > 0.0f)
    {
        hkVector4f axis;
        axis.setMul(angularVelocity, 1.0f / angularSpeed);

        hkQuaternionf goalRot;
        goalRot.set(goal.getRotation());

        hkQuaternionf backwardRot;
        backwardRot.setAxisAngle(axis, -(angularSpeed * timeStep));

        hkQuaternionf currentRot;
        currentRot.setMul(backwardRot, goalRot);
        m_transform.getRotation().set(currentRot);
    }
    else
    {
        m_transform.setRotation(goal.getRotation());
    }

    m_linearVelocity = linearVelocity;
    m_angularVelocity = angularVelocity;
}
}   // namespace ns_hclCollidable_implicitSet_hkVector4f

// @f4 0x141ec3520  Havok/cloth/cloth/collide/hclCollidable.cpp:68
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hclCollidable : public hkReferencedObject {
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
public:
    void implicitSet(const hkTransformf& goal, const hkTransformf& transform, float timeStep, bool normalize);
};

// src: PC_PDB_2019 0x141ec3520
void hclCollidable::implicitSet(const hkTransformf& goal, const hkTransformf& transform, float timeStep, bool normalize)
{
    m_transform = transform;
    m_linearVelocity.setSub(goal.getTranslation(), transform.getTranslation());
    hkQuaternionf goalRot(goal.getRotation());
    hkQuaternionf currentRot(m_transform.getRotation());
    goalRot.normalize();
    currentRot.normalize();
    hkQuaternionf diff;
    diff.setMulInverse(goalRot, currentRot);
    const float angle = diff.getAngle();
    if (angle > 0.0f && diff.m_vec.lengthSquared<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        diff.getAxis(m_angularVelocity);
        hkVector4f angularSpeed;
        angularSpeed.setAll(angle / timeStep);
        m_angularVelocity.mul(angularSpeed);
    } else {
        m_angularVelocity.setZero();
    }
    hkVector4f inverseTimeStep;
    inverseTimeStep.setAll(1.0f / timeStep);
    m_linearVelocity.mul(inverseTimeStep);
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ec3770  Havok/cloth/cloth/collide/hclCollidable.cpp:16
namespace ns_hclCollidable_ctor {
struct hclCollidable;
struct Object2;

class hclShape;
struct hclCollidable
{
    void* m0;
    unsigned int m_memSizeAndRefCount;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    __m128 m20;
    __m128 m30;
    __m128 m40;
    __m128 m50;
    __m128 m60;
    __m128 m70;
    unsigned char m_pinchDetectionEnabled;
    unsigned char m_pinchDetectionPriority;
    uint8_t pad82[0x2];
    int m_pinchDetectionRadius;
    void* m_shape;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0xf];
    __m128 m20;
    __m128 m30;
    __m128 m40;
    __m128 m50;
    __m128 m60;
    __m128 m70;
    unsigned char m80;
    unsigned char m81;
    uint8_t pad82[0x2];
    int m84;
    void* m88;
};

extern unsigned char hclCollidable_vftable[];
void hkStringPtr_ctor(void*);
void hkStringPtr_operator_assign(void*, void*);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hclCollidable_ctor(hclCollidable* apArg1, Object2* other)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hclCollidable_vftable;
    hkStringPtr_ctor(&apArg1->m10);
    void* handle = other->m88;
    apArg1->m_shape = handle;
    HkAddReference(handle);
    apArg1->m20 = other->m20;
    apArg1->m30 = other->m30;
    apArg1->m40 = other->m40;
    apArg1->m50 = other->m50;
    apArg1->m60 = other->m60;
    apArg1->m70 = other->m70;
    hkStringPtr_operator_assign(&apArg1->m10, &other->m10);
    apArg1->m_pinchDetectionEnabled = other->m80;
    apArg1->m_pinchDetectionPriority = other->m81;
    apArg1->m_pinchDetectionRadius = other->m84;
    return apArg1;
}
}   // namespace ns_hclCollidable_ctor
