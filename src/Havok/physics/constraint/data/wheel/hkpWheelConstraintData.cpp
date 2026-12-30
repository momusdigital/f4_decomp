// Functions of Havok/physics/constraint/data/wheel/hkpWheelConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "types/hkp2dAngConstraintAtom.h"
#include "types/hkpConstraintData.h"

// @f4 0x14192d7a0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1199
namespace ns_hkMath_quadSin_hkpWheelConstraintData {
// src: PC_PDB_2019 0x14192d7a0
// Source: the shared hkPlanarPrelude.h in the f4check kit defines hkMath::quadSin; this is
// that body with its hkSse_* tables replaced by the game's own data symbols.

extern "C" {
extern const __m128 hkMath_hkSse_sinCoeff0;   // hkSse_sinCoeff0
extern const __m128 hkMath_hkSse_sinCoeff1;   // hkSse_sinCoeff1
extern const __m128 hkMath_hkSse_sinCoeff2;   // hkSse_sinCoeff2
extern const __m128 hkMath_hkSse_cosCoeff0;   // hkSse_cosCoeff0
extern const __m128 hkMath_hkSse_cosCoeff1;   // hkSse_cosCoeff1
extern const __m128 hkMath_hkSse_cosCoeff2;   // hkSse_cosCoeff2
extern const __m128 hkMath_hkSse_signMask;   // hkSse_signMask
extern const __m128 hkMath_hkSse_fourOverPi;   // hkSse_fourOverPi
extern const __m128 hkMath_hkSse_DP1;   // hkSse_DP1
extern const __m128 hkMath_hkSse_DP2;   // hkSse_DP2
extern const __m128 hkMath_hkSse_DP3;   // hkSse_DP3
extern const __m128 hkMath_hkSse_floatOne;   // hkSse_floatOne
extern const __m128 hkMath_hkSse_floatHalf;   // hkSse_floatHalf
extern const __m128i hkMath_hkSse_intOne;  // hkSse_intOne
}

namespace hkMath {

__m128 quadSin(const __m128& inX)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);

    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);
    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    sign_bit = _mm_xor_ps(sign_bit, swap_sign_bit);

    __m128 xmm1 = hkMath_hkSse_DP1;
    __m128 xmm2 = hkMath_hkSse_DP2;
    __m128 xmm3 = hkMath_hkSse_DP3;
    xmm1 = _mm_mul_ps(y, xmm1);
    xmm2 = _mm_mul_ps(y, xmm2);
    xmm3 = _mm_mul_ps(y, xmm3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    y = hkMath_hkSse_cosCoeff0;
    __m128 z = _mm_mul_ps(x, x);

    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y = _mm_sub_ps(y, tmp);
    y = _mm_add_ps(y, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    y2 = _mm_and_ps(poly_mask, y2);
    y = _mm_andnot_ps(poly_mask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, hkMath_hkSse_floatOne);

    y = _mm_xor_ps(y, sign_bit);

    return y;
}
}  // namespace hkMath
}   // namespace ns_hkMath_quadSin_hkpWheelConstraintData

// @f4 0x14192d8f0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2110
namespace ns_hkMath_sin_hkpWheelConstraintData {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadSinInl(const __m128& inX) {
    __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    sign_bit = _mm_xor_ps(swap_sign_bit, sign_bit);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

// src: PC_PDB_2019 0x14192d8f0
float sin(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadSinInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_sin_hkpWheelConstraintData

// @f4 0x14192da40  Havok/physics/constraint/data/wheel/hkpWheelConstraintData.cpp:16
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkpWheelConstraintData_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline


// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;

class hkpConstraintMotor;

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct __declspec(align(16)) hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_SET_LOCAL_ROTATIONS = 4,
        TYPE_LIN = 7,
        TYPE_LIN_SOFT = 8,
        TYPE_LIN_LIMIT = 9,
        TYPE_2D_ANG = 12
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalRotationsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_ROTATIONS) {}
    hkRotationf m_rotationA;         // +10
    hkRotationf m_rotationB;         // +40
};
struct hkpLinConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinConstraintAtom() : hkpConstraintAtom(TYPE_LIN) {}
    unsigned char m_axisIndex;       // +02
};
struct hkpLinSoftConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinSoftConstraintAtom() : hkpConstraintAtom(TYPE_LIN_SOFT) {}
    unsigned char m_axisIndex;       // +02
    float m_tau;                     // +04
    float m_damping;                 // +08
};
struct hkpLinLimitConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinLimitConstraintAtom() : hkpConstraintAtom(TYPE_LIN_LIMIT) {}
    unsigned char m_axisIndex;       // +02
    float m_min;                     // +04
    float m_max;                     // +08
};
struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkp2dAngConstraintAtom() : hkpConstraintAtom(TYPE_2D_ANG) {}
    unsigned char m_freeRotationAxis;  // +02
};

// The base of constraint data.  src: modding community (Buffout 4 PDB)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};

// A wheel: a soft limited suspension along one axis and free spin about another.  src: PC_PDB_2019 (class name)
class hkpWheelConstraintData : public hkpConstraintData {
public:
    // The atoms of the wheel, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community
    // (Havok headers)
    struct __declspec(align(16)) Atoms {
        hkpSetLocalTransformsConstraintAtom m_suspensionBase;   // +00
        hkpLinLimitConstraintAtom m_lin0Limit;                  // +90
        hkpLinSoftConstraintAtom m_lin0Soft;                    // +A0
        hkpLinConstraintAtom m_lin1;                            // +B0
        hkpLinConstraintAtom m_lin2;                            // +C0
        hkpSetLocalRotationsConstraintAtom m_steeringBase;      // +D0
        hkp2dAngConstraintAtom m_2dAng;                         // +140
    };

    hkpWheelConstraintData();

    Atoms m_atoms;                        // +20
    hkVector4f m_initialAxleInB;          // +170
    hkVector4f m_initialSteeringAxisInB;  // +180
};

// Sets the default wheel: suspension travel of half a unit each way, no softness, identity frames.
// src: PC_PDB_2019 0x14192da40
hkpWheelConstraintData::hkpWheelConstraintData()
{
    m_atoms.m_lin0Limit.m_axisIndex = 0;
    m_atoms.m_lin0Soft.m_axisIndex = 0;
    m_atoms.m_lin1.m_axisIndex = 1;
    m_atoms.m_lin2.m_axisIndex = 2;
    m_atoms.m_lin0Limit.m_min = -0.5f;
    m_atoms.m_lin0Limit.m_max = 0.5f;
    m_atoms.m_lin0Soft.m_tau = 0.0f;
    m_atoms.m_lin0Soft.m_damping = 0.0f;
    m_atoms.m_steeringBase.m_rotationA.setIdentity();
    m_atoms.m_steeringBase.m_rotationB.setIdentity();
    m_atoms.m_suspensionBase.m_transformA.setIdentity();
    m_atoms.m_suspensionBase.m_transformB.setIdentity();
    m_atoms.m_2dAng.m_freeRotationAxis = 0;
}
}   // namespace ns_hkpWheelConstraintData_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14192dba0  Havok/physics/constraint/data/wheel/hkpWheelConstraintData.cpp:40
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpWheelConstraintData_setInWorldSpace {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkpConstraintData : public hkReferencedObject {
    hkUlong m_userData;
};
class hkpWheelConstraintData : public hkpConstraintData {
    struct Atoms {
        struct SuspensionBase {
            unsigned short m_type;
            hkTransformf m_transformA, m_transformB;
        } m_suspensionBase;
        char m_lin0Limit[16], m_lin0Soft[16], m_lin1[16], m_lin2[16];
        struct SteeringBase {
            unsigned short m_type;
            hkRotationf m_rotationA, m_rotationB;
        } m_steeringBase;
        char m_2dAng[16];
    } m_atoms;
    hkVector4f m_initialAxleInB, m_initialSteeringAxisInB;
public:
    void setInWorldSpace(const hkTransformf&, const hkTransformf&, const hkVector4f&,
                         const hkVector4f&, const hkVector4f&, const hkVector4f&);
};

// src: PC_PDB_2019 0x14192dba0
void hkpWheelConstraintData::setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform,
    const hkVector4f& pivot, const hkVector4f& axleTmp, const hkVector4f& suspensionAxis, const hkVector4f& steeringAxisTmp)
{
    hkVector4f axle = axleTmp;
    axle.normalize<3>();
    hkVector4f steeringAxis = steeringAxisTmp;
    steeringAxis.normalize<3>();
    hkVector4f pivotAinW;
    pivotAinW.setSub(pivot, bodyATransform.getTranslation());
    m_atoms.m_suspensionBase.m_transformA.getTranslation().setRotatedInverseDir(bodyATransform.getRotation(), pivotAinW);
    hkVector4f pivotBinW;
    pivotBinW.setSub(pivot, bodyBTransform.getTranslation());
    m_atoms.m_suspensionBase.m_transformB.getTranslation().setRotatedInverseDir(bodyBTransform.getRotation(), pivotBinW);
    m_atoms.m_suspensionBase.m_transformA.getRotation().setIdentity();
    m_atoms.m_suspensionBase.m_transformB.getColumn(0).setRotatedInverseDir(bodyBTransform.getRotation(), suspensionAxis);
    hkVector4Util::calculatePerpendicularVector(m_atoms.m_suspensionBase.m_transformB.getColumn(0), m_atoms.m_suspensionBase.m_transformB.getColumn(1));
    m_atoms.m_suspensionBase.m_transformB.getColumn(1).normalize<3>();
    m_atoms.m_suspensionBase.m_transformB.getColumn(2).setCross(m_atoms.m_suspensionBase.m_transformB.getColumn(0), m_atoms.m_suspensionBase.m_transformB.getColumn(1));

    hkRotationf& rotationA = m_atoms.m_steeringBase.m_rotationA;
    hkRotationf& rotationB = m_atoms.m_steeringBase.m_rotationB;
    rotationA.getColumn<0>().setRotatedInverseDir(bodyATransform.getRotation(), axle);
    rotationB.getColumn<0>().setRotatedInverseDir(bodyBTransform.getRotation(), axle);
    m_initialAxleInB = rotationB.getColumn<0>();
    rotationA.getColumn<1>().setRotatedInverseDir(bodyATransform.getRotation(), steeringAxis);
    rotationB.getColumn<1>().setRotatedInverseDir(bodyBTransform.getRotation(), steeringAxis);
    m_initialSteeringAxisInB = rotationB.getColumn<1>();
    rotationA.getColumn<2>().setCross(rotationA.getColumn<0>(), rotationA.getColumn<1>());
    rotationB.getColumn<2>().setCross(rotationB.getColumn<0>(), rotationB.getColumn<1>());
}
}   // namespace ns_hkpWheelConstraintData_setInWorldSpace
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192dee0  Havok/physics/constraint/data/wheel/hkpWheelConstraintData.cpp:85
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace ns_hkpWheelConstraintData_setInBodySpace {
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x14192dee0
// Havok/Physics/Constraint/Data/Wheel/hkpWheelConstraintData.cpp

extern const __m128 hkMath_hkSse_floatThree;   // hkMath::hkSse_floatThree
extern const __m128 hkMath_hkSse_floatHalf;   // hkMath::hkSse_floatHalf

class hkpWheelConstraintData
{
public:
	struct Atoms
	{
		unsigned short m_transformsAtomType;      // +0x00 (0x20)
		unsigned short m_transformsAtomPad;       // +0x02
		unsigned int m_transformsAtomFlags[3];    // +0x04

		hkTransformf m_transformA;                // +0x10 (0x30)
		hkTransformf m_transformB;                // +0x50 (0x70)

		unsigned char m_opaqueAtoms[0x50];        // +0x90 (0xb0)

		hkRotationf m_axleFrameA;                 // +0xe0 (0x100)
		hkRotationf m_axleFrameB;                 // +0x110 (0x130)
		unsigned char m_tail[0x10];               // +0x140 (0x160)
	};

	void setInBodySpace(hkVector4f const& pivotA, hkVector4f const& pivotB, hkVector4f const& axleA,
	                    hkVector4f const& axleB, hkVector4f const& suspensionAxisB,
	                    hkVector4f const& steeringAxisB);

	void* m_vtable;                               // +0x00
	int m_userData;                               // +0x08
	int m_unk0c;                                  // +0x0c
	int m_unk10;                                  // +0x10
	int m_unk14;                                  // +0x14
	int m_unk18;                                  // +0x18
	int m_unk1c;                                  // +0x1c
	Atoms m_atoms;                                // +0x20

	hkVector4f m_initialAxleInB;                  // +0x170
	hkVector4f m_initialSteeringAxisInB;          // +0x180
};

static __forceinline __m128 hkNormalize3f(hkVector4fParameter v, __m128 vZero)
{
	__m128 sq = _mm_mul_ps(v.m_quad, v.m_quad);
	__m128 sum = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0x00));
	sum = _mm_add_ps(sum, _mm_shuffle_ps(sq, sq, 0xaa));

	__m128 inv = _mm_rsqrt_ps(sum);
	__m128 mask = _mm_cmple_ps(sum, vZero);
	__m128 t = _mm_mul_ps(_mm_mul_ps(inv, sum), inv);
	__m128 half = _mm_mul_ps(inv, hkMath_hkSse_floatHalf);
	__m128 n = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatThree, t), half);
	n = _mm_andnot_ps(mask, n);
	return _mm_mul_ps(n, v.m_quad);
}

void hkpWheelConstraintData::setInBodySpace(hkVector4f const& pivotA, hkVector4f const& pivotB,
                                            hkVector4f const& axleA, hkVector4f const& axleB,
                                            hkVector4f const& suspensionAxisB,
                                            hkVector4f const& steeringAxisB)
{
	const __m128 vZero = _mm_setzero_ps();

	m_atoms.m_transformA.getTranslation() = pivotA;
	m_atoms.m_transformB.getTranslation() = pivotB;

	m_atoms.m_transformA.getRotation().setIdentity();

	m_atoms.m_transformB.getColumn(0) = suspensionAxisB;
	hkVector4Util::calculatePerpendicularVector(m_atoms.m_transformB.getColumn(0),
	                                           m_atoms.m_transformB.getColumn(1));
	m_atoms.m_transformB.getColumn(1).normalize3();
	m_atoms.m_transformB.getColumn(2).setCross(m_atoms.m_transformB.getColumn(0),
	                                           m_atoms.m_transformB.getColumn(1));

	hkRotationf& axleFrameA = m_atoms.m_axleFrameA;
	axleFrameA.getColumn(0) = axleA;
	axleFrameA.getColumn(0).normalize3();

	hkRotationf& axleFrameB = m_atoms.m_axleFrameB;
	axleFrameB.getColumn(0) = axleB;
	axleFrameB.getColumn(0).normalize3();
	m_initialAxleInB = axleFrameB.getColumn(0);

	hkVector4Util::calculatePerpendicularVector(axleFrameA.getColumn(0), axleFrameA.getColumn(1));
	axleFrameA.getColumn(1).normalize3();

	axleFrameB.getColumn(1) = steeringAxisB;
	axleFrameB.getColumn(1).normalize3();
	m_initialSteeringAxisInB = axleFrameB.getColumn(1);

	axleFrameA.getColumn(2).setCross(axleFrameA.getColumn(0), axleFrameA.getColumn(1));
	axleFrameB.getColumn(2).setCross(axleFrameB.getColumn(0), axleFrameB.getColumn(1));
}
}   // namespace ns_hkpWheelConstraintData_setInBodySpace
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")

// @f4 0x14192e490  Havok/physics/constraint/data/wheel/hkpWheelConstraintData.cpp:168
struct Obj
{
    int hkpWheelConstraintData_getType();
};

int Obj::hkpWheelConstraintData_getType()
{
    return 9;
}

// @f4 0x14192e4a0  Havok/physics/constraint/data/wheel/hkpWheelConstraintData.cpp:157
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkpWheelConstraintData_isValid {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline


// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
// The zero entry of Havok's vector constant table.  src: reasoned (four zeros read from the game's data)
extern const __m128 g_vectorfConstants_2_m128_f32_0;

// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    HK_FORCE_INLINE hkTransformf() {}
    HK_FORCE_INLINE hkTransformf(const hkRotationf& r, const hkVector4f& t) : m_rotation(r), m_translation(t) {}
    HK_FORCE_INLINE void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
class hkpConstraintMotor;

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct __declspec(align(16)) hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_SET_LOCAL_ROTATIONS = 4,
        TYPE_LIN = 7,
        TYPE_LIN_SOFT = 8,
        TYPE_LIN_LIMIT = 9,
        TYPE_2D_ANG = 12
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalRotationsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_ROTATIONS) {}
    hkRotationf m_rotationA;         // +10
    hkRotationf m_rotationB;         // +40
};
struct hkpLinConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinConstraintAtom() : hkpConstraintAtom(TYPE_LIN) {}
    unsigned char m_axisIndex;       // +02
};
struct hkpLinSoftConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinSoftConstraintAtom() : hkpConstraintAtom(TYPE_LIN_SOFT) {}
    unsigned char m_axisIndex;       // +02
    float m_tau;                     // +04
    float m_damping;                 // +08
};
struct hkpLinLimitConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinLimitConstraintAtom() : hkpConstraintAtom(TYPE_LIN_LIMIT) {}
    unsigned char m_axisIndex;       // +02
    float m_min;                     // +04
    float m_max;                     // +08
};


// A wheel: a soft limited suspension along one axis and free spin about another.  src: PC_PDB_2019 (class name)
class hkpWheelConstraintData : public hkpConstraintData {
public:
    // The atoms of the wheel, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community
    // (Havok headers)
    struct __declspec(align(16)) Atoms {
        hkpSetLocalTransformsConstraintAtom m_suspensionBase;   // +00
        hkpLinLimitConstraintAtom m_lin0Limit;                  // +90
        hkpLinSoftConstraintAtom m_lin0Soft;                    // +A0
        hkpLinConstraintAtom m_lin1;                            // +B0
        hkpLinConstraintAtom m_lin2;                            // +C0
        hkpSetLocalRotationsConstraintAtom m_steeringBase;      // +D0
        hkp2dAngConstraintAtom m_2dAng;                         // +140
    };

    hkpWheelConstraintData();

    // src: PC_PDB_2019 (bound name)
    virtual hkBool isValid() const;

    Atoms m_atoms;                        // +20
    hkVector4f m_initialAxleInB;          // +170
    hkVector4f m_initialSteeringAxisInB;  // +180
};

// The wheel is usable when all four frames are rotations and the suspension limits are ordered.
// src: PC_PDB_2019 0x14192e4a0
hkBool hkpWheelConstraintData::isValid() const
{
    const hkTransformf steeringTransformA(m_atoms.m_steeringBase.m_rotationA, hkVector4f::getZero());
    const hkTransformf steeringTransformB(m_atoms.m_steeringBase.m_rotationB, hkVector4f::getZero());

    return m_atoms.m_suspensionBase.m_transformA.m_rotation.isOrthonormal()
        && m_atoms.m_suspensionBase.m_transformB.m_rotation.isOrthonormal()
        && steeringTransformA.m_rotation.isOrthonormal()
        && steeringTransformB.m_rotation.isOrthonormal()
        && m_atoms.m_lin0Limit.m_max >= m_atoms.m_lin0Limit.m_min;
}
}   // namespace ns_hkpWheelConstraintData_isValid
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14192e5a0  Havok/physics/constraint/data/wheel/hkpWheelConstraintData.cpp:137
namespace ns_hkpWheelConstraintData_getConstraintInfo {
struct hkpWheelConstraintData;

struct hkpWheelConstraintData
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpWheelConstraintData_getConstraintInfo(hkpWheelConstraintData* apArg1, void* infoOut)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0x150, infoOut);
}
}   // namespace ns_hkpWheelConstraintData_getConstraintInfo

// @f4 0x14192e5c0  Havok/physics/constraint/data/wheel/hkpWheelConstraintData.cpp:142
struct Result
{
    uint32_t unk00;
    uint32_t unk04;
};

void hkpWheelConstraintData_getRuntimeInfo(void* unused, uint8_t flag, Result* result)
{
    if (flag)
    {
        result->unk04 = 6;
        result->unk00 = 0x30;
    }
    else
    {
        result->unk00 = 0;
        result->unk04 = 0;
    }
}

// @f4 0x14192e5e0  Havok/physics/constraint/data/wheel/hkpWheelConstraintData.h:57
namespace ns_hkpWheelConstraintData_Atoms_ctor {
struct Atoms;

struct Atoms
{
    unsigned short m_suspensionBase_m_type; // +0x0
    uint8_t pad2[0x8e];
    unsigned short m_lin0Limit_m_type; // +0x90
    uint8_t pad92[0xe];
    unsigned short m_lin0Soft_m_type; // +0xa0
    uint8_t pada2[0xe];
    unsigned short m_lin1_m_type; // +0xb0
    uint8_t padb2[0xe];
    unsigned short m_lin2_m_type; // +0xc0
    uint8_t padc2[0xe];
    unsigned short m_steeringBase_m_type; // +0xd0
    uint8_t padd2[0x6e];
    unsigned short m_2dAng_m_type; // +0x140
};


Atoms* hkpWheelConstraintData_Atoms_ctor(Atoms* apArg1)
{
    apArg1->m_suspensionBase_m_type = 2;
    apArg1->m_lin0Limit_m_type = 9;
    apArg1->m_lin0Soft_m_type = 8;
    apArg1->m_lin1_m_type = 7;
    apArg1->m_lin2_m_type = 7;
    apArg1->m_steeringBase_m_type = 4;
    apArg1->m_2dAng_m_type = 0xc;
    return apArg1;
}
}   // namespace ns_hkpWheelConstraintData_Atoms_ctor

// @f4 0x14192e630  Havok/physics/constraint/atom/hkpConstraintAtom.h:612
namespace ns_hkpLinConstraintAtom_ctor_hkpWheelConstraintData {
struct hkpLinConstraintAtom;

struct hkpLinConstraintAtom
{
    unsigned short m_type; // +0x0
};


hkpLinConstraintAtom* hkpLinConstraintAtom_ctor_hkpWheelConstraintData(hkpLinConstraintAtom* apArg1)
{
    apArg1->m_type = 7;
    return apArg1;
}
}   // namespace ns_hkpLinConstraintAtom_ctor_hkpWheelConstraintData

// @f4 0x14192e640  Havok/physics/constraint/atom/hkpConstraintAtom.h:672
namespace ns_hkpLinLimitConstraintAtom_ctor_hkpWheelConstraintData {
struct hkpLinLimitConstraintAtom;

struct hkpLinLimitConstraintAtom
{
    unsigned short m_type; // +0x0
};


hkpLinLimitConstraintAtom* hkpLinLimitConstraintAtom_ctor_hkpWheelConstraintData(hkpLinLimitConstraintAtom* apArg1)
{
    apArg1->m_type = 9;
    return apArg1;
}
}   // namespace ns_hkpLinLimitConstraintAtom_ctor_hkpWheelConstraintData

// @f4 0x14192e650  Havok/physics/constraint/atom/hkpConstraintAtom.h:641
namespace ns_hkpLinSoftConstraintAtom_ctor {
struct hkpLinSoftConstraintAtom;

struct hkpLinSoftConstraintAtom
{
    unsigned short m_type; // +0x0
};


hkpLinSoftConstraintAtom* hkpLinSoftConstraintAtom_ctor(hkpLinSoftConstraintAtom* apArg1)
{
    apArg1->m_type = 8;
    return apArg1;
}
}   // namespace ns_hkpLinSoftConstraintAtom_ctor

// @f4 0x14192e660
namespace ns_hkpWheelConstraintData_dtor {
struct hkpWheelConstraintData;

struct hkpWheelConstraintData
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpWheelConstraintData_dtor(hkpWheelConstraintData* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpWheelConstraintData_dtor

// @f4 0x14192e670  Havok/physics/constraint/data/wheel/hkpWheelConstraintData.h:81
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpWheelConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14192e6c0
namespace ns_hkpWheelConstraintData_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x190 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpWheelConstraintData_scalar_deleting_dtor
