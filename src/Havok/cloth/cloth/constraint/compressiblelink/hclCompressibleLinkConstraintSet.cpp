// Functions of Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "enums/hclConstraintSetType.h"

// @f4 0x141f81470  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSet.cpp:26
namespace ns_hclCompressibleLinkConstraintSet_ctor {
// The class vtable.  src: RTTI (??_7hclCompressibleLinkConstraintSet@@6B@)
extern "C" void* hclCompressibleLinkConstraintSet_vftable[];

// The base constraint-set constructor.  src: traced callee
extern "C" void hclConstraintSet_ctor_hclConstraintSetType(void* self, uint32_t uSize);

// The compressible link constraint set.  src: RTTI (hclCompressibleLinkConstraintSet)
struct hclCompressibleLinkConstraintSet {
    void* m_pVTable;              // +0x00
    uint8_t m_pad08[0x18];
    void* m_pField20;             // +0x20
    uint32_t m_uField28;          // +0x28
    volatile uint32_t m_uField2c; // +0x2c
};

// Initialises the constraint set.  src: RTTI (hclCompressibleLinkConstraintSet)
hclCompressibleLinkConstraintSet* hclCompressibleLinkConstraintSet_ctor(hclCompressibleLinkConstraintSet* self)
{
    hclConstraintSet_ctor_hclConstraintSetType(self, HCL_CONSTRAINTSET_COMPRESSIBLE_LINK);
    self->m_pVTable = hclCompressibleLinkConstraintSet_vftable;
    self->m_uField2c = 0x80000000;
    self->m_pField20 = 0;
    self->m_uField28 = 0;
    return self;
}
}   // namespace ns_hclCompressibleLinkConstraintSet_ctor

// @f4 0x141f814b0  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSet.cpp:30
unsigned char* hclCompressibleLinkConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141f814c0  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSet.cpp:35
class hclCompressibleLinkConstraintSet;

unsigned int hclCompressibleLinkConstraintSet_spuElfsSupported(const hclCompressibleLinkConstraintSet*)
{
    return 0x1u;
}

// @f4 0x141f815c0  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSet.cpp:43
namespace ns_solveCompressibleLinkBatch {
class hclSimClothData
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };
};

// Link member names: the class reflection strings in the executable.
class hclCompressibleLinkConstraintSet
{
public:
    struct Link
    {
        hkUint16 particleA;
        hkUint16 particleB;
        hkReal restLength;
        hkReal compressionLength;
        hkReal stiffness;
    };
};

// src: PC_PDB_2019 0x141f815c0
void solveCompressibleLinkBatch(int batchSize, hkVector4f* positions,
    const hclSimClothData::ParticleData* datas, const void* linkData,
    const hkSimdFloat32& constraintStiffness)
{
    if (batchSize <= 0)
        return;

    const hclCompressibleLinkConstraintSet::Link* link =
        static_cast<const hclCompressibleLinkConstraintSet::Link*>(linkData);
    const __m128 zero = _mm_setzero_ps();
    __int64 remaining = batchSize;  // Q14: Match the 64-bit countdown.
    do
    {
        unsigned int particleA = link->particleA;
        unsigned int particleB = link->particleB;
        __m128 positionB = positions[particleB].m_quad;
        __m128 massB = _mm_load_ss(&datas[particleB].m_invMass);  // Q14: Load B before its broadcast.
        __m128 positionA = positions[particleA].m_quad;
        __m128 invMassA = _mm_set1_ps(datas[particleA].m_invMass);
        __m128 invMassB = _mm_shuffle_ps(massB, massB, 0);  // Q14: Broadcast B after A to match register allocation.
        __m128 stiffness = _mm_set1_ps(link->stiffness);

        __m128 direction = _mm_sub_ps(positionB, positionA);
        __m128 squared = _mm_mul_ps(direction, direction);
        __m128 lengthSquared = _mm_add_ps(
            _mm_add_ps(_mm_shuffle_ps(squared, squared, 0x55), _mm_shuffle_ps(squared, squared, 0)),
            _mm_shuffle_ps(squared, squared, 0xaa));
        __m128 inverseLength =
            _mm_andnot_ps(_mm_cmple_ps(lengthSquared, zero), _mm_rsqrt_ps(lengthSquared));
        direction = _mm_mul_ps(direction, inverseLength);
        __m128 length = _mm_mul_ps(inverseLength, lengthSquared);

        __m128 compressionLength = _mm_set1_ps(link->compressionLength);
        __m128 restLength = _mm_set1_ps(link->restLength);
        bool tooShort = _mm_ucomilt_ss(length, compressionLength) != 0;
        if (_mm_ucomigt_ss(length, restLength) != 0 || tooShort)
        {
            __m128 targetLength;
            if (!tooShort)  // Q14: Keep the original branch order.
                targetLength = restLength;
            else
                targetLength = compressionLength;

            __m128 impulse = _mm_mul_ps(_mm_sub_ps(length, targetLength), stiffness);
            impulse = _mm_mul_ps(impulse, constraintStiffness.m_real);
            impulse = _mm_mul_ps(impulse, direction);
            __m128 impulseA = _mm_mul_ps(impulse, invMassA);
            __m128 impulseB = _mm_mul_ps(impulse, invMassB);
            positions[particleA].m_quad = _mm_add_ps(positionA, impulseA);
            positions[particleB].m_quad = _mm_sub_ps(positions[particleB].m_quad, impulseB);
        }
        ++link;
    } while (--remaining != 0);
}
}   // namespace ns_solveCompressibleLinkBatch
