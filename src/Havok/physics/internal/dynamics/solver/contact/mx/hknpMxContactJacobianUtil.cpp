// Functions of Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactJacobianUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include "hknpCollisionTypes.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"

// @f4 0x141997c10  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

__m128 hkMath_quadReciprocalSquareRoot_hknpMxContactJacobianUtil(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(hkMath_hkSse_floatThree, he);
    __m128 scaledE = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    return _mm_mul_ps(ree, scaledE);
}

// @f4 0x141997c40  Havok/common/base/math/vector/sse/hkssehalf8futil.inl:139

// addr: 0x141997c40
// src: reasoned from instruction sequence matching
void hkHalf8Util_unpackInterleaved_hknpMxContactJacobianUtil(const hkIntVector& v, hkVector4f& hi, hkVector4f& lo) {
    __m128i t1 = _mm_srli_epi32(v.m_quad, 16);
    __m128i t0 = _mm_slli_epi32(v.m_quad, 16);
    t1 = _mm_slli_epi32(t1, 16);
    lo.m_quad = _mm_castsi128_ps(t0);
    hi.m_quad = _mm_castsi128_ps(t1);
}

// @f4 0x141997c70  Havok/common/base/math/vector/sse/hkssehalf8futil.inl:129
void hkHalf8Util_unpackFirstInterleaved_hknpMxContactJacobianUtil(const __m128i* src, __m128i* dst)
{
    __m128i value = _mm_load_si128(src);
    value = _mm_srli_epi32(value, 16);
    value = _mm_slli_epi32(value, 16);
    _mm_store_ps((float*)dst, _mm_castsi128_ps(value));
}

// @f4 0x141997c90  Havok/common/base/math/vector/sse/hkssehalf8futil.inl:134
namespace ns_hkHalf8Util_unpackSecondInterleaved_hknpMxContactJacobianUtil {
// src: PC_PDB_2019 0x141997c90

struct hkVector4f
{
    // Moves the second half of every packed half pair to the low half of its slot.
    static void unpackSecondInterleaved(const __m128& packedHalf8, __m128& v1);
};

void hkVector4f::unpackSecondInterleaved(const __m128& packedHalf8, __m128& v1)
{
    v1 = _mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(packedHalf8), 16));
}
}   // namespace ns_hkHalf8Util_unpackSecondInterleaved_hknpMxContactJacobianUtil

// @f4 0x141997cb0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactJacobianUtil.cpp:19
void hknpMxContactJacobianUtil_disableContacts(int64_t mxJac,int mxIdx)
{
  int64_t value1;

  value1 = (int64_t)mxIdx;
  *(uint32_t *)(mxJac + 0x70 + value1 * 4) = 0;
  *(uint32_t *)(mxJac + 0x90 + value1 * 4) = 0;
  *(uint32_t *)(mxJac + 0xb0 + value1 * 4) = 0;
  *(uint32_t *)(mxJac + 0xd0 + value1 * 4) = 0;
  *(uint32_t *)(value1 * 0x70 + 0xfc + mxJac) = 0;
  return;
}

// @f4 0x141997ce0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactJacobianUtil.cpp:37
struct FloatArray
{
    uint8_t unk00[0x34];
    float values[1];
};

void hknpMxContactJacobianUtil_setMaxImpulse(FloatArray* self, int index, float value)
{
    self->values[index] = value;
}

// @f4 0x141997cf0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactJacobianUtil.cpp:120
struct Object
{
    uint8_t unk00[0xfc];
    float value;
};

void hknpMxContactJacobianUtil_setMaxFrictionImpulse(uint8_t* base, int index, float value)
{
    Object* entry = (Object*)(base + (int64_t)index * 0x70);
    entry->value = value;
}

// @f4 0x141997d10  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactJacobianUtil.cpp:29
struct FogData {
    char pad[0x70];
    float row0[8];
    float row1[8];
    float row2[8];
    float row3[8];
};

void hknpMxContactJacobianUtil_scaleEffectiveMass(FogData* __restrict obj, int index, const float* __restrict scale)
{
    obj->row0[index] *= scale[0];
    obj->row1[index] *= scale[1];
    obj->row2[index] *= scale[2];
    obj->row3[index] *= scale[3];
}

// @f4 0x141997d80  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactJacobianUtil.cpp:42
namespace ns_hknpMxContactJacobianUtil_scalePenetrations {
// src: PC_PDB_2019 0x141997d80

struct hkVector4fComparison { __m128 m_quad; };

struct hkSimdFloat32 {
    __m128 m_quad;
    __forceinline void store(float* p) const { _mm_store_ss(p, m_quad); }
};

class hkVector4f {
public:
    __m128 m_quad;
    __forceinline void set(float x, float y, float z, float w) {
        m_quad = _mm_set_ps(w, z, y, x);
    }
    __forceinline hkVector4fComparison lessZero() const {
        hkVector4fComparison c;
        c.m_quad = _mm_cmplt_ps(m_quad, _mm_setzero_ps());
        return c;
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setSelect(hkVector4fComparison c, const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_or_ps(_mm_and_ps(c.m_quad, a.m_quad), _mm_andnot_ps(c.m_quad, b.m_quad));
    }
    template <int I>
    __forceinline hkSimdFloat32 getComponent() const {
        hkSimdFloat32 r; r.m_quad = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I,I,I,I)); return r;
    }
};

template <int N>
struct hknpMxContactJacobianBase {
    char m_pad0[0x74];
    float m_x[8];
    float m_y[8];
    float m_z[8];
    float m_w[8];
};

namespace hknpMxContactJacobianUtil {
void scalePenetrations(hknpMxContactJacobianBase<1>* mxJac, int mxJacIdx, const hkVector4f& scale)
{
    hkVector4f rhs;
    rhs.set(mxJac->m_x[mxJacIdx], mxJac->m_y[mxJacIdx], mxJac->m_z[mxJacIdx], mxJac->m_w[mxJacIdx]);
    hkVector4fComparison isNeg = rhs.lessZero();
    hkVector4f scaledRhs;
    scaledRhs.setMul(scale, rhs);
    rhs.setSelect(isNeg, rhs, scaledRhs);
    rhs.getComponent<0>().store(&mxJac->m_x[mxJacIdx]);
    rhs.getComponent<1>().store(&mxJac->m_y[mxJacIdx]);
    rhs.getComponent<2>().store(&mxJac->m_z[mxJacIdx]);
    rhs.getComponent<3>().store(&mxJac->m_w[mxJacIdx]);
}
}
}   // namespace ns_hknpMxContactJacobianUtil_scalePenetrations

// @f4 0x141997e10  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactJacobianUtil.cpp:63
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace ns_hknpMxContactJacobianUtil_scaleAngularPart {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS



namespace hknpContactJacobianTypes
{
    // Per-manifold header of a contact jacobian.
    struct HeaderData
    {
        unsigned int m_solverVelIdA;
        unsigned int m_solverVelIdB;
        unsigned int m_bodyIdA;
        unsigned int m_bodyIdB;
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned char m_cellIndexA;
        unsigned char m_cellIndexB;
        unsigned char m_manifoldType;
        unsigned char m_isLinkFlipped;
        unsigned char m_numContactPoints;
        unsigned char m_frictionEnabled;
        unsigned char m_fractionOfClippedImpulseToApply;
        unsigned char m_padding[1];
        unsigned int m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    };

    // One contact point: eight halves of angular jacobian for each body, the
    // effective mass and the right hand side.
    template <int M>
    struct __declspec(align(16)) ContactPointData
    {
        hkHalf m_angular[M][8];
        float m_effectiveMass[M];
        float m_rhs[M];
    };
}

// Friction part of a manifold: angular and linear jacobian halves of the two
// friction directions, plus the friction impulse and mass data.
struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius[1];
    float m_frictionRhs[3];
    float m_maxFrictionImpulse[1];
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    __declspec(align(16)) hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

// Contact jacobian of a manifold of M contact points.
template <int M>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[M];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[M];
    __declspec(align(16)) float m_massChangerData[M];
    hkVector4f m_linear0[M];
    hknpContactJacobianTypes::ContactPointData<M> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[M];
};

namespace hknpMxContactJacobianUtil
{
    void scaleAngularPart(hknpMxContactJacobianBase<1>* mxJac, int mxId, hknpBodyId bodyId,
        const hkVector4f& scale, float frictionScale);
}

// Scales the angular jacobian of contact point mxId of a one point manifold, and
// the friction jacobian of the same point, by the friction scale. The angular
// jacobian halves of the body the point is written for (bodyB, else bodyA) are
// scaled, the other body's halves are stored back unscaled.
// src: PC_PDB_2019 0x141997e10
void hknpMxContactJacobianUtil::scaleAngularPart(hknpMxContactJacobianBase<1>* mxJac, int mxId,
    hknpBodyId bodyId, const hkVector4f& scale, float frictionScale)
{
    hkMxVectorf<4> angA;
    hkMxVectorf<4> angB;
    hkMxRealf<4> scaleAng;
    hknpContactFrictionJacobian* fj;
    hkSimdFloat32 fs;
    hkVector4f ang0;
    hkVector4f ang1;
    hkVector4f ang2;
    hkHalf* angularOut;
    hkMxHalf8<4> packedAngular;
    int offset = 0;
    hkMxVectorf<4>* ang = &angA;
    if (mxJac->m_manifoldData[mxId].m_bodyIdB == bodyId.m_value)
    {
        offset = 4;
        ang = &angB;
    }

    // Unpack the eight halves of each of the four contact points into the two
    // bodies' angular jacobians.
    angularOut = mxJac->m_contactPointData[0].m_angular[mxId];
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(
        angularOut + 0, &angA.m_vec.v[0], &angB.m_vec.v[0]);
    angularOut = mxJac->m_contactPointData[0].m_angular[mxId];
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(
        angularOut + 16, &angA.m_vec.v[1], &angB.m_vec.v[1]);
    angularOut = mxJac->m_contactPointData[0].m_angular[mxId];
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(
        angularOut + 32, &angA.m_vec.v[2], &angB.m_vec.v[2]);
    angularOut = mxJac->m_contactPointData[0].m_angular[mxId];
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(
        angularOut + 48, &angA.m_vec.v[3], &angB.m_vec.v[3]);

    // Scale every row of the jacobian of the body the point is stored for.
    scaleAng.setBroadcast(scale);
    ang->mul(scaleAng);

    // Pack both bodies' rows back into the eight halves per contact point.
    angularOut = mxJac->m_contactPointData[0].m_angular[mxId];
    packedAngular.pack(angA, angB);
    packedAngular.scatter<sizeof(hknpContactJacobianTypes::ContactPointData<1>)>(angularOut);

    // Scale the two friction directions' angular jacobians as well.
    fj = &mxJac->m_friction[mxId];
    ang2.load<4, HK_IO_SIMD_ALIGNED>(&fj->m_frictionAngularAng01[offset]);
    ang0.load<4, HK_IO_SIMD_ALIGNED>(&fj->m_friction0Ang01[offset]);
    ang1.load<4, HK_IO_SIMD_ALIGNED>(&fj->m_friction1Ang01[offset]);
    fs.setFromFloat(frictionScale);
    ang2.mul(fs);
    ang1.mul(fs);
    ang0.mul(fs);
    ang2.store<4, HK_IO_SIMD_ALIGNED, HK_ROUND_NEAREST>(&fj->m_frictionAngularAng01[offset]);
    ang0.store<4, HK_IO_SIMD_ALIGNED, HK_ROUND_NEAREST>(&fj->m_friction0Ang01[offset]);
    ang1.store<4, HK_IO_SIMD_ALIGNED, HK_ROUND_NEAREST>(&fj->m_friction1Ang01[offset]);
}
}   // namespace ns_hknpMxContactJacobianUtil_scaleAngularPart
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

// @f4 0x141998050  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactJacobianUtil.cpp:132
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpMxContactJacobianUtil_setSurfaceVelocity {
// src: rebuilt from the listing, PDB layouts and PDB line map; inlined hkVector4f/hkSimdFloat32/hkVector4UtilImpl members are the SDK's (prelude); no Mx bodies in 2014 SDK
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setSurfaceVelocity@hknpMxContactJacobianUtil@@YAXAEBUhknpSolverInfo@@PEIAUhknpManifoldCollisionCache@@PEIAU?$hknpMxContactJacobianBase@$00@@HAEBVhkVector4f@@3@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactJacobianUtil.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
template<int V0> struct hknpMxContactJacobianBase;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkcdGsk {
	struct Cache;
}
struct hknpContactFrictionJacobian;
struct hknpContactJacobianTypes;
namespace hkcdGsk {
	struct Cache
	{
		unsigned char m_vertexIds[4];
		unsigned char m_dimAb;
	};
}
struct hknpContactFrictionJacobian
{
	float m_frictionEffMass[3];
	float m_frictionRadius[1];
	float m_frictionRhs[3];
	float m_maxFrictionImpulse[1];
	hkHalf m_deltaFictionRhs[3];
	hkHalf m_padding;
	unsigned char pad_0028[0x8];
	hkHalf m_friction01Lin0[8];
	hkHalf m_friction0Ang01[8];
	hkHalf m_friction1Ang01[8];
	hkHalf m_frictionAngularAng01[8];
};
struct hknpContactJacobianTypes
{
	struct HeaderData;
	struct HeaderData
	{
		unsigned int m_solverVelIdA;
		unsigned int m_solverVelIdB;
		hknpBodyId m_bodyIdA;
		hknpBodyId m_bodyIdB;
		unsigned int m_shapeKeyA;
		unsigned int m_shapeKeyB;
		unsigned char m_cellIndexA;
		unsigned char m_cellIndexB;
		unsigned char m_manifoldType;
		unsigned char m_isLinkFlipped;
		unsigned char m_numContactPoints;
		unsigned char m_frictionEnabled;
		unsigned char m_fractionOfClippedImpulseToApply;
		unsigned char m_padding[1];
		hknpCollisionFlags m_enabledModifiers;
		float m_contactPointMinusComA_DotNormal;
		hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
	};
	template<int V0> struct ContactPointData
	{
		hkHalf m_angular[1][8];
		float m_effectiveMass[1];
		float m_rhs[1];
		unsigned char pad_0018[0x8];
	};
};
template<> struct hknpMxContactJacobianBase<1>
{
	hknpContactJacobianTypes::HeaderData m_manifoldData[1];
	unsigned char m_disableNegImpulseClip;
	unsigned char m_useIncreasedIterations;
	unsigned char m_maxNumContactPoints;
	unsigned char m_executeLastIterationOnly;
	float m_maxImpulsePerStep[1];
	unsigned char pad_0038[0x8];
	float m_massChangerData[1];
	hkVector4f m_linear0[1];
	hknpContactJacobianTypes::ContactPointData<1> m_contactPointData[4];
	hknpContactFrictionJacobian m_friction[1];
};
namespace hknpMxContactJacobianUtil {
	void setSurfaceVelocity(hknpSolverInfo const & solverInfo, hknpManifoldCollisionCache * __restrict cache, hknpMxContactJacobianBase<1> * __restrict mxJac, int mxJacIdx, hkVector4f const & linVel4, hkVector4f const & angVel4);
}
namespace hknpMxContactJacobianUtil {
void setSurfaceVelocity(const hknpSolverInfo& solverInfo, hknpManifoldCollisionCache* __restrict cache, hknpMxContactJacobianBase<1>* __restrict mxJac, int mxJacIdx, const hkVector4f& linVel4, const hkVector4f& angVel4)
{
    const hkVector4f normalInWorld = mxJac->m_linear0[mxJacIdx];
    const hkSimdFloat32 angVel = normalInWorld.dot<3>(angVel4);

    if (cache)
    {
        hkVector4f vel;
        vel.setXYZ_W(linVel4, angVel);
        hkSimdFloat32 frictionRhsMultiplier;
        frictionRhsMultiplier.setFromHalf(cache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
        hkVector4f rhs4 = cache->m_integratedFrictionRhs;
        rhs4.addMul(frictionRhsMultiplier * solverInfo.m_deltaTime, vel);
        rhs4.store<4>((hkFloat32*)&cache->m_integratedFrictionRhs);
    }

    hkVector4f friction0Lin0, friction1Lin0;
    hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(normalInWorld, friction0Lin0, friction1Lin0);
    const hkSimdFloat32 linVel0 = friction0Lin0.dot<3>(linVel4);
    const hkSimdFloat32 linVel1 = friction1Lin0.dot<3>(linVel4);

    hknpContactFrictionJacobian* fj = &mxJac->m_friction[mxJacIdx];
    {
        const hkSimdFloat32 rhsFactor = -hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        hkSimdFloat32 dRhs0; dRhs0.load<1>(&fj->m_deltaFictionRhs[0]);
        hkSimdFloat32 dRhs1; dRhs1.load<1>(&fj->m_deltaFictionRhs[1]);
        hkSimdFloat32 dRhs;  dRhs.load<1>(&fj->m_deltaFictionRhs[2]);
        dRhs0.addMul(rhsFactor, linVel0);
        dRhs1.addMul(rhsFactor, linVel1);
        dRhs.addMul(rhsFactor, angVel);
        dRhs0.store<1>(&fj->m_deltaFictionRhs[0]);
        dRhs1.store<1>(&fj->m_deltaFictionRhs[1]);
        dRhs.store<1>(&fj->m_deltaFictionRhs[2]);
    }

    if (cache)
    {
        hkSimdFloat32 frictionRhsMultiplier;
        frictionRhsMultiplier.setFromHalf(cache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
        const hkSimdFloat32 rhsFactor = solverInfo.m_frictionRhsFactor * solverInfo.m_deltaTime * frictionRhsMultiplier;
        hkSimdFloat32 dRhs0; dRhs0.load<1>(&fj->m_frictionRhs[0]);
        hkSimdFloat32 dRhs1; dRhs1.load<1>(&fj->m_frictionRhs[1]);
        hkSimdFloat32 dRhs;  dRhs.load<1>(&fj->m_frictionRhs[2]);
        dRhs0.addMul(rhsFactor, linVel0);
        dRhs1.addMul(rhsFactor, linVel1);
        dRhs.addMul(rhsFactor, angVel);
        dRhs0.store<1>(&fj->m_frictionRhs[0]);
        dRhs1.store<1>(&fj->m_frictionRhs[1]);
        dRhs.store<1>(&fj->m_frictionRhs[2]);
    }
}
}
}   // namespace ns_hknpMxContactJacobianUtil_setSurfaceVelocity
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419982e0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactJacobianUtil.cpp:238
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace ns_hknpMxContactJacobianUtil_calculateContactPointsPosition {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS


namespace hknpContactJacobianTypes
{
    struct HeaderData
    {
        unsigned int m_solverVelIdA;
        unsigned int m_solverVelIdB;
        unsigned int m_bodyIdA;
        unsigned int m_bodyIdB;
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned char m_cellIndexA;
        unsigned char m_cellIndexB;
        unsigned char m_manifoldType;
        unsigned char m_isLinkFlipped;
        unsigned char m_numContactPoints;
        unsigned char m_frictionEnabled;
        unsigned char m_fractionOfClippedImpulseToApply;
        unsigned int m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    };

    template <int M>
    struct __declspec(align(16)) ContactPointData
    {
        hkHalf m_angular[M][8];
        float m_effectiveMass[M];
        float m_rhs[M];
    };
}

template <int M>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[M];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[M];
    __declspec(align(16)) float m_massChangerData[M];
    hkVector4f m_linear0[M];
    hknpContactJacobianTypes::ContactPointData<M> m_contactPointData[4];
};



namespace hknpMxContactJacobianUtil
{
    void calculateContactPointsPosition(const hknpSolverInfo& solverInfo,
        const hknpMxContactJacobianBase<1>* mxJac, const hknpMotion& motionA,
        const hknpMotion& motionB, hkcdManifold4* __restrict manifoldOut);
}

// src: PC_PDB_2019 0x1419982e0
void hknpMxContactJacobianUtil::calculateContactPointsPosition(
    const hknpSolverInfo& solverInfo, const hknpMxContactJacobianBase<1>* mxJac,
    const hknpMotion& motionA, const hknpMotion& motionB, hkcdManifold4* __restrict manifoldOut)
{
    typedef hknpContactJacobianTypes::ContactPointData<1> ContactPointData;
    const int numContactPoints = mxJac->m_manifoldData[0].m_numContactPoints;
    int indexOfSmallerBody = 1;
    manifoldOut->m_numPoints = numContactPoints;

    hkMxVectorf<2> squaredAngularJacobian;
    squaredAngularJacobian.setZero();
    for (int point = 0; point < numContactPoints; ++point)
    {
        hkMxVectorf<2> angularJacobian;
        angularJacobian.loadUnpack<4 * sizeof(hkHalf), 4, HK_IO_NATIVE_ALIGNED>(
            mxJac->m_contactPointData[point].m_angular[0]);
        squaredAngularJacobian.addMul(angularJacobian, angularJacobian);
    }

    const hkVector4f normal = mxJac->m_linear0[0];
    hkSimdFloat32 contactPointMinusComA_DotNormal;
    contactPointMinusComA_DotNormal.setFromFloat(
        mxJac->m_manifoldData[0].m_contactPointMinusComA_DotNormal);
    hkVector4f dots;
    squaredAngularJacobian.horizontalAdd<3>(dots);
    if (dots.getComponent<0>() < dots.getComponent<1>())
        indexOfSmallerBody = 0;
    manifoldOut->m_normal = normal;

    const hknpMotion& motion = indexOfSmallerBody == 1 ? motionB : motionA;
    hkVector4f comMinusComA;
    comMinusComA.setSub(motion.m_centerOfMassAndMassFactor, motionA.m_centerOfMassAndMassFactor);
    const hkSimdFloat32 contactPointMinusCom_DotNormal =
        contactPointMinusComA_DotNormal - comMinusComA.dot<3>(normal);
    hkVector4f shift;
    shift.setAddMul(motion.m_centerOfMassAndMassFactor, normal, contactPointMinusCom_DotNormal);

    hkMxVectorf<4> allAngJac;
    if (indexOfSmallerBody == 0)
        hkMxVectorUtil::gatherUnpackFirst<4, sizeof(ContactPointData)>(
            mxJac->m_contactPointData[0].m_angular[0], allAngJac);
    else
        hkMxVectorUtil::gatherUnpackSecond<4, sizeof(ContactPointData)>(
            mxJac->m_contactPointData[0].m_angular[0], allAngJac);

    hkMxQuaternionf<4> rotation;
    rotation.gather<0>(&motion.m_orientation);
    hkMxVectorf<4> allAngJacWs;
    allAngJacWs.setRotatedDir(rotation, allAngJac);

    hkVector4f sign;
    sign.m_quad = g_vectorfConstants[HK_QUADREAL_0 - indexOfSmallerBody];
    hkVector4f signedNormal;
    signedNormal.setFlipSign(normal, sign);
    hkMxSinglef<4> mxNormal;
    mxNormal.setVector(signedNormal);
    hkMxSinglef<4> mxShift;
    mxShift.setVector(shift);
    hkMxVectorf<4> positions;
    positions.setCross(mxNormal, allAngJacWs);
    positions.setAdd(positions, mxShift);
    positions.store<sizeof(hkVector4f), 4, HK_IO_SIMD_ALIGNED>(
        manifoldOut->m_positions[0].m_quad.m128_f32);

    hkSimdFloat32 dampDivTau;
    dampDivTau.setFromFloat(solverInfo.m_dampDivTau);
    hkSimdFloat32 rhsFactorInv;
    rhsFactorInv.setZero();
    rhsFactorInv = rhsFactorInv - dampDivTau * solverInfo.m_subStepDeltaTime;

    hkVector4f rhs;
    rhs.set(mxJac->m_contactPointData[0].m_rhs[0], mxJac->m_contactPointData[1].m_rhs[0],
        mxJac->m_contactPointData[2].m_rhs[0], mxJac->m_contactPointData[3].m_rhs[0]);
    hkVector4f distances;
    distances.setMul(rhsFactorInv, rhs);
    distances.store<4, HK_IO_SIMD_ALIGNED>(manifoldOut->m_distances);
}
}   // namespace ns_hknpMxContactJacobianUtil_calculateContactPointsPosition
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

// @f4 0x141998a40  Havok/common/base/math/vector/mx/hkmxvectorfutil.inl:1514
extern const __m128 g_vectorfConstants_18_m128_f32_0;

void hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirH_1(const __m128* a, const __m128* b, __m128* out)
{
    __m128 va = *a;
    __m128 vb = *b;

    __m128 vaShuf = _mm_shuffle_ps(va, va, 0xc9);
    __m128 prod = _mm_mul_ps(vb, va);
    __m128 vbShuf = _mm_shuffle_ps(vb, vb, 0xc9);

    __m128 prodHi = _mm_shuffle_ps(prod, prod, 0x55);
    __m128 vaW = _mm_shuffle_ps(va, va, 0xff);
    __m128 cross = _mm_mul_ps(vbShuf, va);
    cross = _mm_sub_ps(cross, _mm_mul_ps(vaShuf, vb));

    __m128 prodLo = _mm_shuffle_ps(prod, prod, 0);
    __m128 prodZ = _mm_shuffle_ps(prod, prod, 0xaa);
    prodHi = _mm_add_ps(prodHi, prodLo);

    __m128 wSq = _mm_mul_ps(vaW, vaW);
    cross = _mm_shuffle_ps(cross, cross, 0xc9);
    prodHi = _mm_add_ps(prodHi, prodZ);
    wSq = _mm_sub_ps(wSq, g_vectorfConstants_18_m128_f32_0);

    prodHi = _mm_mul_ps(prodHi, va);
    cross = _mm_mul_ps(cross, vaW);
    wSq = _mm_mul_ps(wSq, vb);

    prodHi = _mm_add_ps(prodHi, wSq);
    prodHi = _mm_add_ps(prodHi, cross);
    prodHi = _mm_add_ps(prodHi, prodHi);

    *out = prodHi;
}

// @f4 0x141998ac0  Havok/common/base/math/vector/mx/hkmxvectorfutil.inl:1508
// src: PC_PDB_2019 0x141998ac0
// hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateDirH<2>: rotate two directions by two quaternions
// (v' = 2 * ((q.v . d) q.v + (w*w - 1/2) d + w (q.v x d))).

extern const __m128 g_vectorfConstants_18_m128_f32_0;   // g_vectorfConstants[HK_QUADREAL_INV_2]

static __forceinline __m128 RotateDirection(const __m128 q, const __m128 d)
{
	const __m128 w = _mm_shuffle_ps(q, q, _MM_SHUFFLE(3, 3, 3, 3));
	const __m128 x2 = _mm_mul_ps(d, q);
	const __m128 xySum = _mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1)), _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(0, 0, 0, 0)));
	const __m128 imagDotDir = _mm_add_ps(xySum, _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2)));
	const __m128 q2minus1 = _mm_sub_ps(_mm_mul_ps(w, w), g_vectorfConstants_18_m128_f32_0);
	const __m128 cross0 = _mm_mul_ps(_mm_shuffle_ps(d, d, _MM_SHUFFLE(3, 0, 2, 1)), q);
	const __m128 cross1 = _mm_mul_ps(_mm_shuffle_ps(q, q, _MM_SHUFFLE(3, 0, 2, 1)), d);
	const __m128 diff = _mm_sub_ps(cross0, cross1);
	const __m128 imagCrossDir = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
	__m128 ret = _mm_mul_ps(imagDotDir, q);
	ret = _mm_add_ps(ret, _mm_mul_ps(q2minus1, d));
	ret = _mm_add_ps(ret, _mm_mul_ps(imagCrossDir, w));
	return _mm_add_ps(ret, ret);
}

void hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirH_2(const hkQuaternionf* mat, const hkVector4f* vIn, hkVector4f* vOut)
{
	vOut[0].m_quad = RotateDirection(mat[0].m_vec.m_quad, vIn[0].m_quad);
	vOut[1].m_quad = RotateDirection(mat[1].m_vec.m_quad, vIn[1].m_quad);
}

// @f4 0x141998ed0  Havok/common/base/math/vector/mx/hkmxvectorfutil.inl:1520
namespace ns_hkMxVectorUtil_rotateDirection_4_hkMxQuaternionf {
// src: PC_PDB_2019 0x141998ed0
// Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactJacobianUtil.cpp

extern const __m128 g_vectorfConstants_18_m128_f32_0;

namespace hkMxVectorUtil
{

__forceinline void RotDir(hkVector4f& out, const hkVector4f& quat, const hkVector4f& direction)
{
	const __m128 q = quat.m_quad;
	const __m128 d = direction.m_quad;

	const __m128 qreal = _mm_shuffle_ps(q, q, 0xff);
	const __m128 q2minus1 = _mm_sub_ps(_mm_mul_ps(qreal, qreal), g_vectorfConstants_18_m128_f32_0);

	const __m128 prod = _mm_mul_ps(d, q);
	const __m128 imagDotDir = _mm_add_ps(
		_mm_add_ps(_mm_shuffle_ps(prod, prod, 0x55), _mm_shuffle_ps(prod, prod, 0x00)),
		_mm_shuffle_ps(prod, prod, 0xaa));

	__m128 ret = _mm_mul_ps(d, q2minus1);
	ret = _mm_add_ps(ret, _mm_mul_ps(q, imagDotDir));

	__m128 cross = _mm_sub_ps(
		_mm_mul_ps(_mm_shuffle_ps(d, d, 0xc9), q),
		_mm_mul_ps(_mm_shuffle_ps(q, q, 0xc9), d));
	cross = _mm_shuffle_ps(cross, cross, 0xc9);

	ret = _mm_add_ps(ret, _mm_mul_ps(cross, qreal));
	out.m_quad = _mm_add_ps(ret, ret);
}

template <int N>
void rotateDirection(const hkMxQuaternionf<N>& mat, const hkMxVectorf<N>& vIn, hkMxVectorf<N>& vOut);

template <>
void rotateDirection<4>(const hkMxQuaternionf<4>& mat, const hkMxVectorf<4>& vIn, hkMxVectorf<4>& vOut)
{
	const hkVector4f* quat = reinterpret_cast<const hkVector4f*>(&mat);
	const hkVector4f* dir = vIn.m_vec.v;
	hkVector4f* out = vOut.m_vec.v;

	RotDir(out[0], quat[0], dir[0]);
	RotDir(out[1], quat[1], dir[1]);
	RotDir(out[2], quat[2], dir[2]);
	RotDir(out[3], quat[3], dir[3]);
}

}
}   // namespace ns_hkMxVectorUtil_rotateDirection_4_hkMxQuaternionf
