// Functions of gamebryo/corelibs/niparticle/NiPSysDragFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <cmath>
#include <math.h>

// @f4 0x141c6e2f0  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:296
namespace ns_NiPSysDragFieldModifier_IsEqual {
// NiPSysDragFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysDragFieldModifier fields are the same.

struct NiPSysDragFieldModifier
{
	char pad00[0x50];
	bool m_bUseDirection;  // +0x50
	char pad51[0x3];
	float m_kDirection_x;  // +0x54
	float m_kDirection_y;  // +0x58
	float m_kDirection_z;  // +0x5C
};

bool NiPSysFieldModifier_IsEqual(NiPSysDragFieldModifier* self, NiPSysDragFieldModifier* other);

bool NiPSysDragFieldModifier_IsEqual(NiPSysDragFieldModifier* self, NiPSysDragFieldModifier* pkObject)
{
	return NiPSysFieldModifier_IsEqual(self, pkObject) && pkObject->m_bUseDirection == self->m_bUseDirection && pkObject->m_kDirection_x == self->m_kDirection_x && pkObject->m_kDirection_y == self->m_kDirection_y && pkObject->m_kDirection_z == self->m_kDirection_z;
}
}   // namespace ns_NiPSysDragFieldModifier_IsEqual

// @f4 0x141c6eb80  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:168
namespace ns_NiPSysDragFieldModifier_UpdateNoAttenuationNoDir {
extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct NiPoint3 {
    float x, y, z;
    NiPoint3 &operator=(const NiPoint3 &rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    NiPoint3 displacementTo(NiPoint3 point) const {
        return NiPoint3(point.x - x, point.y - y, point.z - z);
    }
    float lengthSquared() const { return x * x + y * y + z * z; }
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
};

extern const NiPoint3 NiPoint3_ZERO;

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
    PackedVector &operator+=(PackedVector rhs) {
        _mm_store_ps(cells, _mm_add_ps(*this, rhs));
        return *this;
    }
};

struct NiMatrix3 {
    struct Row {
        float cells[4];
        operator __m128() const { return _mm_load_ps(cells); }
        Row &operator=(__m128 v) {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];

    NiMatrix3 transpose() const {
        const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
        PackedVector ab = _mm_shuffle_ps(row[0], row[1], 0x44);
        PackedVector abHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
        PackedVector cd = _mm_shuffle_ps(row[2], fourth, 0x44);
        PackedVector cdHigh = _mm_shuffle_ps(row[2], fourth, 0xee);
        NiMatrix3 result;
        result.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
        result.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
        result.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
        return result;
    }

    PackedVector rotate(__m128 v) const {
        NiMatrix3 weighted;
        weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
        weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
        weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
        return _mm_add_ps(
            _mm_add_ps(static_cast<__m128>(weighted.row[0]), static_cast<__m128>(weighted.row[1])),
            static_cast<__m128>(weighted.row[2]));
    }
};

struct AffineMatrix {
    NiMatrix3 rotation;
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

    AffineMatrix operator*(const AffineMatrix &rhs) const {
        AffineMatrix result;
        result.rotation.row[0] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[0]));
        result.rotation.row[1] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[1]));
        result.rotation.row[2] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[2]));
        PackedVector x(_mm_mul_ps(static_cast<__m128>(rotation.row[0]),
                                  _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0)));
        PackedVector z(_mm_mul_ps(static_cast<__m128>(rotation.row[2]),
                                  _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa)));
        PackedVector y(_mm_mul_ps(static_cast<__m128>(rotation.row[1]),
                                  _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55)));
        x += y;
        z += x;
        __m128 rotated = z;
        __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
        __m128 translation = _mm_and_ps(vector(), DirectX_g_XMMask3);
        __m128 w = _mm_and_ps(rhs.vector(), DirectX_g_XMMaskW);
        __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
        __m128 composed = _mm_or_ps(w, xyz);
        result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
        return result;
    }
};

struct NiTransform {
    NiMatrix3 rotation;
    union {
        float packed[4];
        struct {
            NiPoint3 translation;
            float scale;
        };
    };

    __m128 vector() const { return _mm_load_ps(packed); }
    void setVector(__m128 v) { _mm_store_ps(packed, v); }

    NiTransform() : scale(1.0f) {}

    NiTransform &operator=(const NiTransform &src) {
        rotation.row[0] = static_cast<__m128>(src.rotation.row[0]);
        rotation.row[1] = static_cast<__m128>(src.rotation.row[1]);
        rotation.row[2] = static_cast<__m128>(src.rotation.row[2]);
        setVector(src.vector());
        return *this;
    }
    NiTransform(const NiTransform &src) { *this = src; }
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
    NiTransform inverse() const {
        NiTransform result;
        result.store(load().inverse());
        return result;
    }
    NiTransform operator*(const NiTransform &rhs) const {
        NiTransform result;
        result.store(load() * rhs.load());
        return result;
    }
};

struct SceneObject {
    unsigned char objectState[0x30];
    NiTransform local;
    NiTransform world;
};

struct NiPSysDragFieldModifier {
    unsigned char modifierState[0x20];
    SceneObject *target;
    unsigned char modifierFlags[8];
    SceneObject *field;
    float magnitude;
    float attenuation;
    unsigned int fieldFlags;
    float maximumDistance;
    float maximumDistanceSquared;
};

struct NiParticleInfo {
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned char particleState[8];
};

struct NiPSysData {
    unsigned char geometryState[0x14];
    unsigned short activeCount;
    unsigned char particleState[0x7a];
    NiParticleInfo *particles;
};

void NiPSysDragFieldModifier_UpdateNoAttenuationNoDir(const NiPSysDragFieldModifier &modifier, float fTime, NiPSysData &pkData,
                   NiPoint3* apVerts) {
    NiTransform field = modifier.field->world;
    const NiTransform &target = modifier.target->world;
    NiTransform inverse;
    inverse = target.inverse();
    NiTransform relative;
    relative = inverse * field;
    for (unsigned short i = 0; i < pkData.activeCount; ++i) {
        NiParticleInfo &particle = pkData.particles[i];
        float delta = fTime - particle.m_fLastUpdate;
        if (delta < 0.0f)
            delta = 0.0f;
        float strength = delta * modifier.magnitude;
        if (strength == 0.0f)
            continue;
        if (relative.translation.displacementTo(apVerts[i]).lengthSquared() <=
            modifier.maximumDistanceSquared) {
            if (strength < 1.0f) {
                float factor = 1.0f - strength;
                NiPoint3 slowed(particle.m_kVelocity.x * factor, particle.m_kVelocity.y * factor,
                                particle.m_kVelocity.z * factor);
                particle.m_kVelocity = slowed;
            } else {
                particle.m_kVelocity = NiPoint3_ZERO;
            }
        }
    }
}
}   // namespace ns_NiPSysDragFieldModifier_UpdateNoAttenuationNoDir

// @f4 0x142af31d0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysDragFieldModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysDragFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysDragFieldModifier = result;
}

// @f4 0x142af31f0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysDragFieldModifier;

void init_ISQRT_FACTOR_NiPSysDragFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysDragFieldModifier = result;
}
