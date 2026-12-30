// Functions of gamebryo/corelibs/niparticle/NiPSysBombModifier in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include <cmath>
#include <math.h>
#include "shared/NiColorA.h"

// @f4 0x141c6a9c0  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:225
namespace ns_NiPSysBombModifier_IsEqual {
// NiPSysBombModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the bomb object, axis, decay, strength and decay/symmetry types are the same.

struct NiPSysBombModifier
{
	char pad00[0x30];
	NiObject* m_pkBombObj;  // +0x30
	float m_kBombAxis_x;  // +0x38
	float m_kBombAxis_y;  // +0x3C
	float m_kBombAxis_z;  // +0x40
	float m_fDecay;  // +0x44
	float m_fDeltaV;  // +0x48
	uint32_t m_eDecayType;  // +0x4C
	uint32_t m_eSymmType;  // +0x50
};

bool NiPSysModifier_IsEqual(NiPSysBombModifier* self, NiPSysBombModifier* other);

bool NiPSysBombModifier_IsEqual(NiPSysBombModifier* self, NiPSysBombModifier* pkObject)
{
	return NiPSysModifier_IsEqual(self, pkObject) && !(self->m_pkBombObj && !pkObject->m_pkBombObj || !self->m_pkBombObj && pkObject->m_pkBombObj) && (!self->m_pkBombObj || !pkObject->m_pkBombObj || self->m_pkBombObj->IsEqual(pkObject->m_pkBombObj))
		&& self->m_kBombAxis_x == pkObject->m_kBombAxis_x
		&& self->m_kBombAxis_y == pkObject->m_kBombAxis_y
		&& self->m_kBombAxis_z == pkObject->m_kBombAxis_z
		&& self->m_fDecay == pkObject->m_fDecay
		&& self->m_fDeltaV == pkObject->m_fDeltaV
		&& self->m_eDecayType == pkObject->m_eDecayType
		&& self->m_eSymmType == pkObject->m_eSymmType;
}
}   // namespace ns_NiPSysBombModifier_IsEqual

// @f4 0x141c6ac00  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:46
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysBombModifier_Update {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
    PackedVector &operator+=(PackedVector rhs) {
        _mm_store_ps(cells, _mm_add_ps(*this, rhs));
        return *this;
    }
};

struct RotationRows {
    struct __declspec(align(16)) Row {
        float cells[4];
        operator __m128() const { return _mm_load_ps(cells); }
        Row &operator=(__m128 v) {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    Row row[3];

    RotationRows transpose() const {
        const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
        PackedVector lowXY = _mm_shuffle_ps(row[0], row[1], 0x44);
        PackedVector highXY = _mm_shuffle_ps(row[0], row[1], 0xee);
        PackedVector lowZW = _mm_shuffle_ps(row[2], fourth, 0x44);
        PackedVector highZW = _mm_shuffle_ps(row[2], fourth, 0xee);
        RotationRows result;
        result.row[0] = _mm_shuffle_ps(lowXY, lowZW, 0x88);
        result.row[1] = _mm_shuffle_ps(lowXY, lowZW, 0xdd);
        result.row[2] = _mm_shuffle_ps(highXY, highZW, 0x88);
        return result;
    }

    PackedVector rotate(__m128 v) const {
        RotationRows weighted;
        weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
        weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
        weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
        return _mm_add_ps(
            _mm_add_ps(static_cast<__m128>(weighted.row[0]), static_cast<__m128>(weighted.row[1])),
            static_cast<__m128>(weighted.row[2]));
    }

    __m128 rotateRow(__m128 v) const {
        PackedVector x = _mm_mul_ps(static_cast<__m128>(row[0]), _mm_shuffle_ps(v, v, 0));
        __m128 y = _mm_mul_ps(static_cast<__m128>(row[1]), _mm_shuffle_ps(v, v, 0x55));
        __m128 z = _mm_mul_ps(static_cast<__m128>(row[2]), _mm_shuffle_ps(v, v, 0xaa));
        return _mm_add_ps(_mm_add_ps(x, y), z);
    }
};

struct AffineMatrix {
    RotationRows rotation;
    __m128 origin;
    __m128 vector() const { return origin; }
    void setVector(__m128 v) { origin = v; }
    AffineMatrix inverse() const {
        AffineMatrix result;
        result.rotation = rotation.transpose();
        __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
        __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(vector(), vector(), 0xff));
        __m128 offset = result.rotation.rotate(negative);
        offset = _mm_mul_ps(offset, reciprocal);
        offset = _mm_shuffle_ps(offset, offset, 0x27);
        offset = _mm_move_ss(offset, reciprocal);
        result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
        return result;
    }
};

struct PackedTransform {
    RotationRows rotation;
    // Translation and scale share one aligned vector.
    NiPoint3 translation;
    float scale;

    __m128 vector() const { return _mm_load_ps(&translation.x); }
    void setVector(__m128 v) { _mm_store_ps(&translation.x, v); }

    PackedTransform() : scale(1.0f) {}

    explicit PackedTransform(const NiTransform &src) : scale(1.0f) {
        rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
        rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
        rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
        setVector(_mm_load_ps(&src.m_Translate.x));
    }
    AffineMatrix load() const {
        AffineMatrix value;
        value.rotation = rotation;
        value.setVector(vector());
        return value;
    }
    void store(const AffineMatrix &value) {
        rotation = value.rotation;
        setVector(value.vector());
    }
    void Invert(PackedTransform &result) const { result.store(load().inverse()); }
    AffineMatrix compose(const PackedTransform &rhs) const {
        AffineMatrix result;
        result.rotation.row[0] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[0]));
        result.rotation.row[1] = rotation.rotateRow(static_cast<__m128>(rhs.rotation.row[1]));
        result.rotation.row[2] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[2]));
        const RotationRows::Row &third = rotation.row[2];
        RotationRows::Row z;
        z = _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa);
        PackedVector y = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55),
                                    static_cast<__m128>(rotation.row[1]));
        PackedVector x = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0),
                                    static_cast<__m128>(rotation.row[0]));
        x += y;
        z = _mm_mul_ps(_mm_load_ps(z.cells), _mm_load_ps(third.cells));
        __m128 rotated = _mm_add_ps(x, z);
        __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
        __m128 offset = _mm_and_ps(vector(), DirectX_g_XMMask3);
        __m128 w = _mm_and_ps(rhs.vector(), DirectX_g_XMMaskW);
        __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
        __m128 composed = _mm_or_ps(w, xyz);
        result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), offset));
        return result;
    }
    PackedTransform operator*(const PackedTransform &rhs) const {
        PackedTransform result;
        result.store(compose(rhs));
        return result;
    }
};

class NiPSysModifier {
public:
    virtual ~NiPSysModifier();
    unsigned char modifierState[0x18];
    NiAVObject *m_pkTarget;
    unsigned char modifierFlags[8];
};

class NiPSysData {
public:
    unsigned char geometryState[0x14];
    unsigned short m_usActiveCount;
    unsigned char particleState[0x7a];
    struct Particle {
        NiPoint3 m_kVelocity;
        float m_fAge;
        float m_fLifeSpan;
        float m_fLastUpdate;
        unsigned char particleState[8];
    } *m_pkParticleInfo;
};


class NiPSysBombModifier : public NiPSysModifier {
public:
    enum DecayType { DECAY_NONE, DECAY_LINEAR, DECAY_EXPONENTIAL };
    enum SymmType { SYMM_SPHERICAL, SYMM_CYLINDRICAL, SYMM_PLANAR };

    virtual bool Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *__formal, NiColorA *kBomb);

    NiAVObject *m_pkBombObj;
    NiPoint3 m_kBombAxis;
    float m_fDecay;
    float m_fDeltaV;
    DecayType m_eDecayType;
    SymmType m_eSymmType;
};

// src: PC_PDB_2019 0x141c6ac00
bool NiPSysBombModifier::Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *__formal,
                                NiColorA *kBomb) {
    const NiPoint3 kLocalAxis = m_kBombAxis;
    NiPoint3 kBombAxis = kLocalAxis;
    NiPoint3 kBombPos = NiPoint3::ZERO;
    if (pkData->m_usActiveCount && m_pkBombObj) {
        PackedTransform kBombWorld(m_pkBombObj->m_kWorld);
        PackedTransform kPSys(m_pkTarget->m_kWorld);
        PackedTransform kInvPSys;
        kPSys.Invert(kInvPSys);
        PackedTransform kBombToPSys = kInvPSys * kBombWorld;
        kBombPos = kBombToPSys.translation;

        const RotationRows &rotation = kBombToPSys.rotation;
        const float &axisY = kLocalAxis.y;
        const float &axisZ = kLocalAxis.z;
        kBombAxis = NiPoint3(
            kBombAxis.x * rotation.row[0].cells[0] + axisY * rotation.row[1].cells[0] + axisZ * rotation.row[2].cells[0],
            kBombAxis.x * rotation.row[0].cells[1] + axisY * rotation.row[1].cells[1] + axisZ * rotation.row[2].cells[1],
            kBombAxis.x * rotation.row[0].cells[2] + axisY * rotation.row[1].cells[2] + axisZ * rotation.row[2].cells[2]);
        kBombAxis.Unitize();
    }

    const float fAxisX = kBombAxis.x;
    const float fAxisY = kBombAxis.y;
    for (unsigned short i = 0; i < pkData->m_usActiveCount; ++i) {
        NiPSysData::Particle &kParticle = pkData->m_pkParticleInfo[i];
        if (fTime > kParticle.m_fLastUpdate) {
            float fDelta = fTime - kParticle.m_fLastUpdate;
            NiPoint3 kDiff = apVerts[i];
            kDiff -= kBombPos;
            float fDist = kDiff.Length();
            if (m_eDecayType != DECAY_NONE && fDist > m_fDecay)
                continue;
            NiPoint3 kForce;
            switch (m_eSymmType) {
            case SYMM_SPHERICAL:
                kForce = kDiff;
                if (fDist != 0.0f)
                    kForce = kForce / fDist;
                break;
            case SYMM_CYLINDRICAL: {
                const float fAlong = -kDiff.Dot(kBombAxis);
                kForce = NiPoint3(fAxisX, fAxisY, kBombAxis.z);
                kForce *= fAlong;
                kForce += kDiff;
                fDist = kForce.Length();
                if (fDist != 0.0f)
                    kForce = kForce / fDist;
                break;
            }
            case SYMM_PLANAR:
                kForce = kBombAxis;
                fDist = kDiff.Dot(kBombAxis);
                if (fDist < 0.0f) {
                    fDist = -fDist;
                    kForce *= -1.0f;
                }
                break;
            }
            float fScale = 1.0f;
            if (m_eDecayType == DECAY_LINEAR)
                fScale = (m_fDecay - fDist) / m_fDecay;
            else if (m_eDecayType == DECAY_EXPONENTIAL)
                fScale = expf(-1.0f / m_fDecay * fDist);
            kForce *= fScale * m_fDeltaV * fDelta;
            kParticle.m_kVelocity = kForce + kParticle.m_kVelocity;
        }
    }
    return true;
}
}   // namespace ns_NiPSysBombModifier_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142af2fa0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysBombModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysBombModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysBombModifier = result;
}

// @f4 0x142af2fc0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysBombModifier;

void init_ISQRT_FACTOR_NiPSysBombModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysBombModifier = result;
}
