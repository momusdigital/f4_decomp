// Functions of gamebryo/corelibs/niparticle/NiPSysVortexFieldModifier in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <math.h>
#include <xmmintrin.h>
#include "NiPointer.h"
#include "NiRefObject.h"
#include <cmath>
#include "shared/NiColorA.h"
#include "types/NiPSysModifier.h"
#include "types/NiParticleSystem.h"
#include "types/NiParticleInfo.h"

// @f4 0x141c7bce0  gamebryo/corelibs/niparticle/NiPSysVortexFieldModifier.cpp:267
namespace ns_NiPSysVortexFieldModifier_IsEqual {
// NiPSysVortexFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysVortexFieldModifier fields are the same.

struct NiPSysVortexFieldModifier
{
	char pad00[0x50];
	float m_kDirection_x;  // +0x50
	float m_kDirection_y;  // +0x54
	float m_kDirection_z;  // +0x58
};

bool NiPSysFieldModifier_IsEqual(NiPSysVortexFieldModifier* self, NiPSysVortexFieldModifier* other);

bool NiPSysVortexFieldModifier_IsEqual(NiPSysVortexFieldModifier* self, NiPSysVortexFieldModifier* pkObject)
{
	return NiPSysFieldModifier_IsEqual(self, pkObject) && pkObject->m_kDirection_x == self->m_kDirection_x && pkObject->m_kDirection_y == self->m_kDirection_y && pkObject->m_kDirection_z == self->m_kDirection_z;
}
}   // namespace ns_NiPSysVortexFieldModifier_IsEqual

// @f4 0x141c7be80  gamebryo/corelibs/niparticle/NiPSysVortexFieldModifier.cpp:47
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysVortexFieldModifier_Update {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMIdentityR3;
extern const __m128 DirectX_g_XMOne;

static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y, __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                             _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                                        _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}

static __forceinline void InvertTransform(const NiTransform &source, NiTransform &kInvPSys) {
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = DirectX_g_XMIdentityR3;
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(kInvPSys.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(kInvPSys.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(kInvPSys.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&kInvPSys.m_Translate.x, inv);
}

static inline void CopyTransform(NiTransform &dest, const NiTransform &source) {
    __m128 pX = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 pY = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, pX);
    __m128 pZ = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, pY);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, pZ);
    __m128 pW = _mm_load_ps(&source.m_Translate.x);
    _mm_store_ps(&dest.m_Translate.x, pW);
}

// The scale starts at one before the packed row overwrites translation and scale together.
struct ParticleTransform : NiTransform {
    ParticleTransform() { m_fScale = 1.0f; }
};



class NiPSysFieldModifier : public NiPSysModifier {
public:
    NiPointer<NiAVObject> m_spFieldObj;
    float m_fMagnitude;
    float m_fAttenuation;
    bool m_bUseMaxDistance;
    float m_fMaxDistance;
    float m_fMaxDistanceSqr;
};

// Particle records are 32 bytes apart. Only velocity and last update time enter the force calculation.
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

class NiPSysVortexFieldModifier : public NiPSysFieldModifier {
public:
    virtual bool Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *apNormals, NiColorA *apColors);

protected:
    void UpdateNoAttenuation(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);
    void UpdateNoAttenuationNoDist(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);

    NiPoint3 m_kDirection;
};

static inline NiPoint3 Impulse(NiPoint3 kVec, float fForce) {
    kVec.x *= fForce;
    kVec.z *= fForce;
    kVec.y *= fForce;
    return kVec;
}

static __forceinline NiTransform ToParticleSpace(NiAVObject *field, NiAVObject *modifierTarget) {
    ParticleTransform kVortex;
    const NiTransform &kWorld = field->m_kWorld;
    __m128 vX = _mm_load_ps(kWorld.m_Rotate.m_pEntry[0].m_pt);
    __m128 vY = _mm_load_ps(kWorld.m_Rotate.m_pEntry[1].m_pt);
    _mm_store_ps(kVortex.m_Rotate.m_pEntry[0].m_pt, vX);
    __m128 vZ = _mm_load_ps(kWorld.m_Rotate.m_pEntry[2].m_pt);
    _mm_store_ps(kVortex.m_Rotate.m_pEntry[1].m_pt, vY);
    _mm_store_ps(kVortex.m_Rotate.m_pEntry[2].m_pt, vZ);
    __m128 vW = _mm_load_ps(&kWorld.m_Translate.x);
    ParticleTransform kPSys;
    _mm_store_ps(&kVortex.m_Translate.x, vW);
    CopyTransform(kPSys, modifierTarget->m_kWorld);
    ParticleTransform kInvPSys;
    InvertTransform(kPSys, kInvPSys);

    return kInvPSys * kVortex;
}

// src: PC_PDB_2019 0x141c7be80
bool NiPSysVortexFieldModifier::Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *, NiColorA *) {
    if (m_fMagnitude == 0.0f || pkData->m_usActiveCount == 0 || m_kDirection == NiPoint3::ZERO || !m_spFieldObj)
        return true;
    if (m_fAttenuation == 0.0f) {
        if (m_bUseMaxDistance)
            UpdateNoAttenuation(fTime, pkData, apVerts);
        else
            UpdateNoAttenuationNoDist(fTime, pkData, apVerts);
        return true;
    }

    NiTransform kVortexToPSys = ToParticleSpace(m_spFieldObj, m_pkTarget);
    NiPoint3 kDirection;
    kDirection = kVortexToPSys.m_Rotate * m_kDirection;
    kDirection.Unitize();

    unsigned short i = 0;
    if (i < pkData->m_usActiveCount) {
        // Only the origin's Z coordinate stays in a register across the attenuation call.
        const NiPoint3 &origin = kVortexToPSys.m_Translate;
        const float fOriginZ = origin.z;
        do {
            NiPSysData::Particle &kParticle = pkData->m_pkParticleInfo[i];
            float fDelta = fTime - kParticle.m_fLastUpdate;
            if (fDelta < 0.0f || fDelta == 0.0f)
                continue;
            NiPoint3 kVec = apVerts[i] - NiPoint3(origin.x, origin.y, fOriginZ);
            float fDist = kVec.Length();
            if (fDist == 0.0f || (m_bUseMaxDistance && fDist > m_fMaxDistance))
                continue;
            kVec -= kDirection * kVec.Dot(kDirection);
            if (kVec != NiPoint3::ZERO)
                kVec = kDirection.UnitCross(kVec);

            float fForce = fDelta * m_fMagnitude;
            if (m_fAttenuation != 0.0f)
                fForce /= powf(fDist, m_fAttenuation);
            kParticle.m_kVelocity += Impulse(kVec, fForce);
        } while (++i < pkData->m_usActiveCount);
    }
    return true;
}
}   // namespace ns_NiPSysVortexFieldModifier_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c7c510  gamebryo/corelibs/niparticle/NiPSysVortexFieldModifier.cpp:118
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysVortexFieldModifier_UpdateNoAttenuation {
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
    struct Row {
        float cells[4];
        operator __m128() const { return _mm_load_ps(cells); }
        Row &operator=(__m128 v) {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];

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
        result.rotation.row[1] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[1]));
        result.rotation.row[2] = rotation.rotateRow(static_cast<__m128>(rhs.rotation.row[2]));
        PackedVector y = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55),
                                    static_cast<__m128>(rotation.row[1]));
        PackedVector z = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa),
                                    static_cast<__m128>(rotation.row[2]));
        PackedVector x = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0),
                                    static_cast<__m128>(rotation.row[0]));
        x += y;
        z += x;
        __m128 rotated = z;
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



class NiPSysFieldModifier : public NiPSysModifier {
  public:
    NiPointer<NiAVObject> m_spFieldObj;
    float m_fMagnitude;
    float m_fAttenuation;
    bool m_bUseMaxDistance;
    float m_fMaxDistance;
    float m_fMaxDistanceSqr;
};


class NiPSysData {
  public:
    unsigned char geometryState[0x14];
    unsigned short m_usActiveCount;
    unsigned char particleState[0x7a];
    NiParticleInfo *m_pkParticleInfo;
};

class NiPSysVortexFieldModifier : public NiPSysFieldModifier {
public:
    NiPoint3 m_kDirection;
protected:
    void UpdateNoAttenuation(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);
};

// src: PC_PDB_2019 0x141c7c510
void NiPSysVortexFieldModifier::UpdateNoAttenuation(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts) {
    PackedTransform kVortex(m_spFieldObj->m_kWorld);
    PackedTransform kPSys(m_pkTarget->m_kWorld);
    PackedTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    PackedTransform kVortexToPSys = kInvPSys * kVortex;
    const RotationRows rotation = kVortexToPSys.rotation;
    const NiPoint3 &axis = m_kDirection;
    const float &axisY = axis.y;
    NiPoint3 kDirection(axis.x * rotation.row[0].cells[0] + axisY * rotation.row[1].cells[0] +
                            axis.z * rotation.row[2].cells[0],
                        axis.x * rotation.row[0].cells[1] + axisY * rotation.row[1].cells[1] +
                            axis.z * rotation.row[2].cells[1],
                        axis.x * rotation.row[0].cells[2] + axisY * rotation.row[1].cells[2] +
                            axis.z * rotation.row[2].cells[2]);
    kDirection.Unitize();

    const float fMaxDistSqr = m_fMaxDistance * m_fMaxDistance;
    for (unsigned short i = 0; i < pkData->m_usActiveCount; ++i) {
        NiParticleInfo &particle = pkData->m_pkParticleInfo[i];
        float fDelta = fTime - particle.m_fLastUpdate;
        if (fDelta >= 0.0f && fDelta != 0.0f) {
            NiPoint3 kOffset = apVerts[i] - kVortexToPSys.translation;
            const float fDist = kOffset.Length();
            if (fDist != 0.0f && fDist <= fMaxDistSqr) {
                const float fAlong = kDirection.Dot(kOffset);
                NiPoint3 kProjection;
                kProjection.x = kDirection.x * fAlong;
                kProjection.y = kDirection.y * fAlong;
                kProjection.z = kDirection.z * fAlong;
                kOffset -= kProjection;
                if (kOffset != NiPoint3::ZERO)
                    kOffset = kDirection.UnitCross(kOffset);
                fDelta *= m_fMagnitude;
                particle.m_kVelocity += fDelta * kOffset;
            }
        }
    }
}
}   // namespace ns_NiPSysVortexFieldModifier_UpdateNoAttenuation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c7ca20  gamebryo/corelibs/niparticle/NiPSysVortexFieldModifier.cpp:161
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysVortexFieldModifier_UpdateNoAttenuationNoDist {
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
    struct Row {
        float cells[4];
        operator __m128() const { return _mm_load_ps(cells); }
        Row &operator=(__m128 v) {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];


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
        result.rotation.row[1] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[1]));
        result.rotation.row[2] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[2]));
        PackedVector y = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55),
                                    static_cast<__m128>(rotation.row[1]));
        PackedVector z = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa),
                                    static_cast<__m128>(rotation.row[2]));
        PackedVector x = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0),
                                    static_cast<__m128>(rotation.row[0]));
        x += y;
        z += x;
        __m128 rotated = z;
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



class NiPSysFieldModifier : public NiPSysModifier {
  public:
    NiAVObject *m_spFieldObj;
    float m_fMagnitude;
    float m_fAttenuation;
    bool m_bUseMaxDistance;
    float m_fMaxDistance;
    float m_fMaxDistanceSqr;
};


class NiPSysData {
  public:
    unsigned char geometryState[0x14];
    unsigned short m_usActiveCount;
    unsigned char particleState[0x7a];
    NiParticleInfo *m_pkParticleInfo;
};

class NiPSysVortexFieldModifier : public NiPSysFieldModifier {
public:
    NiPoint3 m_kDirection;
protected:
    void UpdateNoAttenuationNoDist(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);
};

// src: PC_PDB_2019 0x141c7ca20
void NiPSysVortexFieldModifier::UpdateNoAttenuationNoDist(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts) {
    PackedTransform kVortex(m_spFieldObj->m_kWorld);
    PackedTransform kPSys(m_pkTarget->m_kWorld);
    PackedTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    PackedTransform kVortexToPSys = kInvPSys * kVortex;
    const RotationRows &rotation = kVortexToPSys.rotation;
    const NiPoint3 &axis = m_kDirection;
    NiPoint3 kDirection(axis.x * rotation.row[0].cells[0] + axis.y * rotation.row[1].cells[0] +
                            axis.z * rotation.row[2].cells[0],
                        axis.x * rotation.row[0].cells[1] + axis.y * rotation.row[1].cells[1] +
                            axis.z * rotation.row[2].cells[1],
                        axis.x * rotation.row[0].cells[2] + axis.y * rotation.row[1].cells[2] +
                            axis.z * rotation.row[2].cells[2]);
    kDirection.Unitize();

    for (unsigned short i = 0; i < pkData->m_usActiveCount; ++i) {
        NiParticleInfo &particle = pkData->m_pkParticleInfo[i];
        float fDelta = fTime - particle.m_fLastUpdate;
        if (fDelta < 0.0f)
            fDelta = 0.0f;
        if (fDelta != 0.0f) {
            NiPoint3 kOffset = apVerts[i] - kVortexToPSys.translation;
            const float fAlong = kDirection.x * kOffset.x + kDirection.y * kOffset.y + kDirection.z * kOffset.z;
            NiPoint3 kProjection;
            kProjection.x = kDirection.x * fAlong;
            kProjection.y = kDirection.y * fAlong;
            const float magnitude = m_fMagnitude;
            kProjection.z = kDirection.z * fAlong;
            NiPoint3 kRadial;
            kRadial.y = kOffset.y - kProjection.y;
            kRadial.z = kOffset.z - kProjection.z;
            kRadial.x = kOffset.x - kProjection.x;
            if (kRadial != NiPoint3::ZERO)
                kRadial = kDirection.UnitCross(kRadial);
            fDelta *= magnitude;
            particle.m_kVelocity += fDelta * kRadial;
        }
    }
}
}   // namespace ns_NiPSysVortexFieldModifier_UpdateNoAttenuationNoDist
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c7cf80  gamebryo/corelibs/niparticle/NiPSysVortexFieldModifier.inl:27
namespace ns_NiPSysVortexFieldModifier_VortexDirection {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    NiPoint3 UnitCross(const NiPoint3& pt) const;

    float x, y, z;
};

// NiPoint3::ZERO
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x141c7cf80 (Gamebryo/CoreLibs/NiParticle/NiPSysVortexFieldModifier.cpp)
class NiPSysVortexFieldModifier
{
public:
    NiPoint3 VortexDirection(NiPoint3& kVortexPos, NiPoint3& kDirection, NiPoint3& kParticle);
};

// The direction a particle is pushed around the vortex axis: perpendicular to both the axis and the
// particle's offset from it (no push for a particle on the axis).
NiPoint3 NiPSysVortexFieldModifier::VortexDirection(NiPoint3& kVortexPos, NiPoint3& kDirection, NiPoint3& kParticle)
{
    NiPoint3 kOffset = kParticle - kVortexPos;
    NiPoint3 kDiff = kOffset - kDirection * (kDirection * kOffset);
    if (kDiff == NiPoint3_ZERO)
        return kDiff;
    return kDirection.UnitCross(kDiff);
}
}   // namespace ns_NiPSysVortexFieldModifier_VortexDirection

// @f4 0x142af3ea0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysVortexFieldModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysVortexFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysVortexFieldModifier = result;
}

// @f4 0x142af3ec0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysVortexFieldModifier;

void init_ISQRT_FACTOR_NiPSysVortexFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysVortexFieldModifier = result;
}
