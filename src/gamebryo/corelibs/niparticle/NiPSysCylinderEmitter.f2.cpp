// Functions of gamebryo/corelibs/niparticle/NiPSysCylinderEmitter in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <intrin.h>
#include <cmath>
#include <math.h>
#include "types/NiPSysCylinderEmitter.h"
#include "types/NiPSysVolumeEmitter.h"

// @f4 0x141c623b0  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.cpp:118
// NiPSysCylinderEmitter::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysCylinderEmitter fields are the same.


bool NiPSysVolumeEmitter_IsEqual(NiPSysCylinderEmitter* self, NiPSysCylinderEmitter* other);

bool NiPSysCylinderEmitter_IsEqual(NiPSysCylinderEmitter* self, NiPSysCylinderEmitter* other)
{
	return NiPSysVolumeEmitter_IsEqual(self, other) && self->m_fEmitterRadius == other->m_fEmitterRadius && self->m_fEmitterHeight == other->m_fEmitterHeight;
}

// @f4 0x141c625f0  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.cpp:44
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_NiPSysCylinderEmitter_ComputeVolumeInitialPositionAndVelocity {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141c625f0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names and layouts of the stand-in types)

// src: PDB 1.10.155 (namespace, member)
namespace BSRandom
{
    float Float0To1();
}

// src: PDB 1.10.155 (the conversion to __m128, the constructor from __m128, the three-float constructor,
// operator* and operator+ with their bodies as the game's kept copies have them;
// the fourth lane is not used)
class __declspec(align(16)) NiPoint3A : public NiPoint3 // the packed operations on it assume 16-byte alignment
{
public:
    NiPoint3A() {}
    NiPoint3A(float fX, float fY, float fZ)
    {
        x = fX;
        y = fY;
        z = fZ;
    }
    NiPoint3A(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
    }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }
    NiPoint3A(const NiPoint3A& arRhs) { _mm_store_ps(&x, arRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }

    float unknown00c;
};

// src: PDB 1.10.155 (member, operator* with its parameter pt)
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        float fX = m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z;
        float fY = m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z;
        float fZ = m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z;
        return NiPoint3A(fX, fY, fZ);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, operator* with its parameter arPoint)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& arPoint) const
    {
        return m_Rotate * arPoint * m_fScale + m_Translate;
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


extern const float NI_TWO_PI_NiPSysCylinderEmitter;  // NI_TWO_PI (src: PDB 1.10.155)

// src: PDB 1.10.155 (the two tables at their offsets from the image base)
struct ImageLayout
{
    uint8_t unknown000[0x5c09030];
    float s_fSinTableA[512];
    float s_fCosTableA[512];
};

extern ImageLayout lambda_1472f570_operator_call_helper;

// src: PDB 1.10.155 (parameters afRadians, arSin and arCos)
inline void NiSinCosQ(float afRadians, float& arSin, float& arCos)
{
    int32_t iIndex = (int32_t)(512.0f / NI_TWO_PI_NiPSysCylinderEmitter * afRadians) & 0x1ff;
    arSin = lambda_1472f570_operator_call_helper.s_fSinTableA[iIndex];
    arCos = lambda_1472f570_operator_call_helper.s_fCosTableA[iIndex];
}

// src: PDB 1.10.155 (base, members, the virtual function)
class NiPSysCylinderEmitter : public NiPSysVolumeEmitter
{
protected:
    virtual void ComputeVolumeInitialPositionAndVelocity(NiTransform& kEmitterToPSys, NiPoint3& kPosition, NiPoint3& kVelocity);

public:
    float m_fEmitterRadius;
    float m_fEmitterHeight;
};

void NiPSysCylinderEmitter::ComputeVolumeInitialPositionAndVelocity(NiTransform& kEmitterToPSys, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    float fRadius = BSRandom::Float0To1() * m_fEmitterRadius;
    float fRandAngle = BSRandom::Float0To1();
    float fSin;
    float fCos;
    NiSinCosQ(NI_TWO_PI_NiPSysCylinderEmitter * fRandAngle, fSin, fCos);
    kPosition.x = fRadius * fCos;
    kPosition.y = fRadius * fSin;
    kPosition.z = (BSRandom::Float0To1() - 0.5f) * m_fEmitterHeight;

    kPosition = kEmitterToPSys * kPosition;
    kVelocity = kEmitterToPSys.m_Rotate * kVelocity;
}
}   // namespace ns_NiPSysCylinderEmitter_ComputeVolumeInitialPositionAndVelocity
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x142af2740  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysCylinderEmitter;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysCylinderEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysCylinderEmitter = result;
}

// @f4 0x142af2760  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysCylinderEmitter;

void init_ISQRT_FACTOR_NiPSysCylinderEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysCylinderEmitter = result;
}
