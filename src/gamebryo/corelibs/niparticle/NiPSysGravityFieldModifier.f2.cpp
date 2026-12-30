// Functions of gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <math.h>
#include <xmmintrin.h>
#include <cmath>
#include "types/NiParticleInfo.h"
#include "shared/NiColorA.h"

// @f4 0x141c72920  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:233
namespace ns_NiPSysGravityFieldModifier_IsEqual {
// NiPSysGravityFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysGravityFieldModifier fields are the same.

struct NiPSysGravityFieldModifier
{
	char pad00[0x50];
	float m_kDirection_x;  // +0x50
	float m_kDirection_y;  // +0x54
	float m_kDirection_z;  // +0x58
};

bool NiPSysFieldModifier_IsEqual(NiPSysGravityFieldModifier* self, NiPSysGravityFieldModifier* other);

bool NiPSysGravityFieldModifier_IsEqual(NiPSysGravityFieldModifier* self, NiPSysGravityFieldModifier* pkObject)
{
	return NiPSysFieldModifier_IsEqual(self, pkObject) && pkObject->m_kDirection_x == self->m_kDirection_x && pkObject->m_kDirection_y == self->m_kDirection_y && pkObject->m_kDirection_z == self->m_kDirection_z;
}
}   // namespace ns_NiPSysGravityFieldModifier_IsEqual

// @f4 0x141c72a70  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:47
namespace ns_NiPSysGravityFieldModifier_Update {
using namespace DirectX;


class NiPSysData {
public:
    char unknown00[0x14];
    unsigned short m_usActive;         // 0x14, count of live particles
    char unknown16[0x7a];
    NiParticleInfo* m_pkParticleInfo;  // 0x90
};


class NiPSysGravityFieldModifier {
public:
    virtual ~NiPSysGravityFieldModifier();
    virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA*);

protected:
    void UpdateNoAttenuationNoDist(float fTime, NiPSysData* pkData);

    char unknown08[0x18];
    NiAVObject* m_pkTarget;      // 0x20
    char unknown28[8];
    NiAVObject* m_pkFieldObj;    // 0x30
    float m_fMagnitude;          // 0x38
    float m_fAttenuation;        // 0x3c
    bool m_bUseMaxDistance;      // 0x40
    float m_fMaxDistance;        // 0x44
    float m_fMaxDistanceSqr;     // 0x48
    char unknown4C[4];
    NiPoint3 m_kDirection;       // 0x50
    NiPoint3 m_kUnitDirection;   // 0x5c
};

static_assert(sizeof(NiTransform) == 0x40, "transform size");
static_assert(offsetof(NiAVObject, m_kWorld) == 0x70, "world transform");
static_assert(sizeof(NiParticleInfo) == 0x20, "particle size");
static_assert(offsetof(NiPSysData, m_pkParticleInfo) == 0x90, "particle array");

inline XMVECTOR LoadRow(const NiPoint4& arRow) { return _mm_load_ps(arRow.m_pt); }
inline XMVECTOR LoadPoint(const NiPoint3& arPoint) { return _mm_load_ps(&arPoint.x); }

inline void CopyRotation(NiMatrix3& arDest, const NiMatrix3* __restrict apSource)
{
    _mm_store_ps(arDest.m_pEntry[0].m_pt, LoadRow(apSource->m_pEntry[0]));
    _mm_store_ps(arDest.m_pEntry[1].m_pt, LoadRow(apSource->m_pEntry[1]));
    _mm_store_ps(arDest.m_pEntry[2].m_pt, LoadRow(apSource->m_pEntry[2]));
}

// A transform that starts at scale one.
struct Transform : NiTransform {
    Transform() { m_fScale = 1.0f; }
    Transform& operator=(const NiTransform& arOther)
    {
        m_Rotate = arOther.m_Rotate;
        _mm_store_ps(&m_Translate.x, LoadPoint(arOther.m_Translate));
        return *this;
    }
    void Set(const NiTransform& arOther)
    {
        for (int r = 0; r < 3; r++)
        {
            const float* pfSource = arOther.m_Rotate.m_pEntry[r].m_pt;
            float* pfDest = m_Rotate.m_pEntry[r].m_pt;
            pfDest[0] = pfSource[0];
            pfDest[1] = pfSource[1];
            pfDest[2] = pfSource[2];
            pfDest[3] = pfSource[3];
        }
        m_Translate = arOther.m_Translate;
        m_fScale = arOther.m_fScale;
    }
};

// Puts the scale into the fourth lane, beside the translation.
inline XMVECTOR SetW(FXMVECTOR aVector, FXMVECTOR aScale)
{
    XMVECTOR result = _mm_shuffle_ps(aVector, aVector, 0x27);
    result = _mm_move_ss(result, aScale);
    result = _mm_shuffle_ps(result, result, 0x27);
    return result;
}

inline XMVECTOR Rotate(FXMVECTOR aVector, FXMVECTOR aRow0, FXMVECTOR aRow1, FXMVECTOR aRow2)
{
    XMVECTOR x = XMVectorSplatX(aVector);
    XMVECTOR y = XMVectorSplatY(aVector);
    XMVECTOR z = XMVectorSplatZ(aVector);
    x = _mm_mul_ps(x, aRow0);
    y = _mm_mul_ps(y, aRow1);
    z = _mm_mul_ps(z, aRow2);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

// NiTransform::Invert
inline void Invert(const NiTransform& arSource, NiTransform& arDest)
{
    XMVECTOR r0 = LoadRow(arSource.m_Rotate.m_pEntry[0]);
    XMVECTOR r1 = LoadRow(arSource.m_Rotate.m_pEntry[1]);
    XMVECTOR r2 = LoadRow(arSource.m_Rotate.m_pEntry[2]);
    XMVECTOR r3 = g_XMIdentityR3;
    const XMVECTOR translate = LoadPoint(arSource.m_Translate);
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);

    const XMVECTOR scale = XMVectorReciprocal(XMVectorSplatW(translate));
    const XMVECTOR moved = Rotate(XMVectorNegate(translate), r0, r1, r2);
    const XMVECTOR result = SetW(_mm_mul_ps(moved, scale), scale);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, r0);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, r1);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, r2);
    _mm_store_ps(&arDest.m_Translate.x, result);
}

inline XMFLOAT3 RotatePoint(const NiMatrix3& m, const NiPoint3& p)
{
    return XMFLOAT3(m.m_pEntry[0].m_pt[0] * p.x + m.m_pEntry[1].m_pt[0] * p.y + m.m_pEntry[2].m_pt[0] * p.z,
                    m.m_pEntry[0].m_pt[1] * p.x + m.m_pEntry[1].m_pt[1] * p.y + m.m_pEntry[2].m_pt[1] * p.z,
                    m.m_pEntry[0].m_pt[2] * p.x + m.m_pEntry[1].m_pt[2] * p.y + m.m_pEntry[2].m_pt[2] * p.z);
}

// Pulls each particle that has aged since its last update along the field direction, weaker with distance.
// src: PC_PDB_2019 0x141c72a70
bool NiPSysGravityFieldModifier::Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA*)
{
    if (m_fMagnitude == 0.0f || pkData->m_usActive == 0 || !m_pkFieldObj)
        return true;

    if (!m_bUseMaxDistance && m_fAttenuation == 0.0f)
    {
        UpdateNoAttenuationNoDist(fTime, pkData);
        return true;
    }

    Transform kGravity;
    const NiTransform* __restrict pkWorld = &m_pkFieldObj->m_kWorld;
    CopyRotation(kGravity.m_Rotate, &pkWorld->m_Rotate);
    const XMVECTOR gravityTranslate = LoadPoint(pkWorld->m_Translate);

    Transform kPSys;
    Transform kInvPSys;
    _mm_store_ps(&kGravity.m_Translate.x, gravityTranslate);
    const NiTransform* __restrict pkTargetWorld = &m_pkTarget->m_kWorld;
    kPSys = *pkTargetWorld;
    Invert(kPSys, kInvPSys);

    Transform kGravityToPSys;
    {
        const NiTransform& kProduct = kInvPSys * kGravity;
        kGravityToPSys.Set(kProduct);
    }
    const float fHalfAttenuation = m_fAttenuation * 0.5f;
    const XMFLOAT3 kDirection = RotatePoint(kGravityToPSys.m_Rotate, m_kUnitDirection);

    for (unsigned short us = 0; us < pkData->m_usActive; us++)
    {
        NiParticleInfo& kInfo = pkData->m_pkParticleInfo[us];
        NiPoint3& kVel = kInfo.m_kVelocity;

        float fDelta = fTime - kInfo.m_fLastUpdate;
        if (fDelta < 0.0f || fDelta == 0.0f)
            continue;

        const NiPoint3& kCenter = kGravityToPSys.m_Translate;
        XMFLOAT3 kOffset(apVerts[us].x, apVerts[us].y, apVerts[us].z);
        kOffset.x -= kCenter.x;
        kOffset.y -= kCenter.y;
        kOffset.z -= kCenter.z;
        const float fDistanceSqr = kOffset.x * kOffset.x + kOffset.y * kOffset.y + kOffset.z * kOffset.z;
        if (m_bUseMaxDistance && fDistanceSqr > m_fMaxDistanceSqr)
            continue;

        float fStrength;
        NiPoint3 kPush;
        if (m_fAttenuation != 0.0f && fDistanceSqr != 0.0f)
        {
            float fFalloff = powf(fDistanceSqr, fHalfAttenuation);
            if (fFalloff < 1.0f)
                fFalloff = 1.0f;
            fStrength = fDelta * m_fMagnitude / fFalloff;
            kPush.y = kDirection.y * fStrength;
            kPush.z = kDirection.z * fStrength;
            kPush.x = kDirection.x * fStrength;
        }
        else
        {
            fStrength = fDelta * m_fMagnitude;
            kPush.y = kDirection.y * fStrength;
            kPush.z = kDirection.z * fStrength;
            kPush.x = kDirection.x * fStrength;
        }

        NiPoint3 kSum;
        kVel.x += kPush.x;
        kSum.y = kVel.y + kPush.y;
        kSum.z = kVel.z + kPush.z;
        kVel.y = kSum.y;
        kVel.z = kSum.z;
    }
    return true;
}
}   // namespace ns_NiPSysGravityFieldModifier_Update

// @f4 0x141c73070  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:120
namespace ns_NiPSysGravityFieldModifier_UpdateNoAttenuationNoDist {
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
    void operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
    }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    float lengthSquared() const { return x * x + y * y + z * z; }
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
};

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
        PackedVector x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), static_cast<__m128>(row[0]));
        __m128 xy =
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), static_cast<__m128>(row[1])), x);
        return _mm_add_ps(xy, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), static_cast<__m128>(row[2])));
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
        PackedVector y = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55),
                                    static_cast<__m128>(rotation.row[1]));
        PackedVector z = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa),
                                    static_cast<__m128>(rotation.row[2]));
        PackedVector xy = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0),
                                     static_cast<__m128>(rotation.row[0]));
        xy += y;
        __m128 rotated = _mm_add_ps(xy, z);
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

struct NiPSysFieldModifier {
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
struct NiPSysGravityFieldModifier : NiPSysFieldModifier {
    NiPoint3 direction;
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

// src: reasoned from the NiPSysGravityFieldModifier update caller
void ApplyUniformParticleGravity(const NiPSysGravityFieldModifier &modifier, float fTime,
                                 NiPSysData &pkData) {
    NiTransform field = modifier.field->world;
    const NiTransform &target = modifier.target->world;
    NiTransform inverse;
    inverse = target.inverse();
    NiTransform relative;
    relative = inverse * field;
    const NiMatrix3 &rotation = relative.rotation;
    const NiPoint3 &axis = modifier.direction;
    NiPoint3 force(rotation.row[0].cells[0] * axis.x + rotation.row[1].cells[0] * axis.y +
                       rotation.row[2].cells[0] * axis.z,
                   rotation.row[0].cells[1] * axis.x + rotation.row[1].cells[1] * axis.y +
                       rotation.row[2].cells[1] * axis.z,
                   rotation.row[0].cells[2] * axis.x + rotation.row[1].cells[2] * axis.y +
                       rotation.row[2].cells[2] * axis.z);
    const float length = sqrtf(force.lengthSquared());
    if (length > 1e-6f) {
        force *= 1.0f / length;
    } else {
        force = NiPoint3(0.0f, 0.0f, 0.0f);
    }
    force *= modifier.magnitude;
    for (unsigned short i = 0; i < pkData.activeCount; ++i) {
        NiParticleInfo &particle = pkData.particles[i];
        float delta = fTime - particle.m_fLastUpdate;
        if (delta < 0.0f)
            delta = 0.0f;
        if (delta != 0.0f) {
            const NiPoint3 impulse = force * delta;
            particle.m_kVelocity =
                NiPoint3(particle.m_kVelocity.x + impulse.x, particle.m_kVelocity.y + impulse.y,
                         particle.m_kVelocity.z + impulse.z);
        }
    }
}
}   // namespace ns_NiPSysGravityFieldModifier_UpdateNoAttenuationNoDist

// @f4 0x141c73470  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.inl:22
namespace ns_NiPSysGravityFieldModifier_SetDirection {
class NiPoint3 {
public:
    void Unitize();

    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO
extern const NiPoint3 NiPoint3_UNIT_Y;   // NiPoint3::UNIT_Z

class NiPSysGravityFieldModifier {
public:
    void SetDirection(const NiPoint3& kDirection);

    void* __vftable;
    char pad08[0x48];
    NiPoint3 m_kDirection;       // 0x50
    NiPoint3 m_kUnitDirection;   // 0x5c
};

// src: PC_PDB_2019 0x141c73470
void NiPSysGravityFieldModifier::SetDirection(const NiPoint3& kDirection)
{
    m_kDirection = kDirection;
    m_kUnitDirection = kDirection;
    m_kUnitDirection.Unitize();
    if (NiPoint3_ZERO == m_kUnitDirection)
        m_kUnitDirection = -NiPoint3_UNIT_Y;
}
}   // namespace ns_NiPSysGravityFieldModifier_SetDirection

// @f4 0x142af3730  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysGravityFieldModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysGravityFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysGravityFieldModifier = result;
}

// @f4 0x142af3750  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysGravityFieldModifier;

void init_ISQRT_FACTOR_NiPSysGravityFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysGravityFieldModifier = result;
}
