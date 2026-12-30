// src/f4staging/f4blk_141c70000_b_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include "NiAVObject.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "NiRefObject.h"

// @f4 0x141c7be80
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c7be80 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern const __m128 DAT_142c48f50;
extern const __m128 DAT_142c48f60;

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
    __m128 w = DAT_142c48f50;
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale = _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(translation, translation, 0xff));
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

class NiColorA;

class NiPSysModifier {
public:
    virtual ~NiPSysModifier();
    unsigned char modifierState[0x18];
    NiAVObject *m_pkTarget;
    unsigned char modifierFlags[8];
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
}   // namespace f4m_141c7be80
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
