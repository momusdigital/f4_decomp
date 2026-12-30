// Functions of gamebryo/corelibs/niparticle/NiPSysAirFieldModifier in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include <math.h>
#include <float.h>
#include <cfloat>
#include <cmath>
#include "NiPoint3.h"
#include "types/NiParticleSystem.h"
#include "types/NiPSysModifier.h"
#include "types/NiParticleInfo.h"
#include "shared/NiColorA.h"

// @f4 0x141c685b0  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:411
namespace ns_NiPSysAirFieldModifier_IsEqual {
// NiPSysAirFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysAirFieldModifier fields are the same.

struct NiPSysAirFieldModifier
{
	char pad00[0x60];
	float m_kDirection_x;  // +0x60
	float m_kDirection_y;  // +0x64
	float m_kDirection_z;  // +0x68
};

bool NiPSysFieldModifier_IsEqual(NiPSysAirFieldModifier* self, NiPSysAirFieldModifier* other);

bool NiPSysAirFieldModifier_IsEqual(NiPSysAirFieldModifier* self, NiPSysAirFieldModifier* pkObject)
{
	return NiPSysFieldModifier_IsEqual(self, pkObject) && pkObject->m_kDirection_x == self->m_kDirection_x && pkObject->m_kDirection_y == self->m_kDirection_y && pkObject->m_kDirection_z == self->m_kDirection_z;
}
}   // namespace ns_NiPSysAirFieldModifier_IsEqual

// @f4 0x141c687d0  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:66
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysAirFieldModifier_Update {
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

    NiPoint3 transformDirection(const NiPoint3 &axis) const {
        return NiPoint3(row[0].cells[0] * axis.x + row[1].cells[0] * axis.y + row[2].cells[0] * axis.z,
                        row[0].cells[1] * axis.x + row[1].cells[1] * axis.y + row[2].cells[1] * axis.z,
                        row[0].cells[2] * axis.x + row[1].cells[2] * axis.y + row[2].cells[2] * axis.z);
    }

    RotationRows transpose() const {
        PackedVector first = static_cast<__m128>(row[0]);
        PackedVector second = static_cast<__m128>(row[1]);
        PackedVector third = static_cast<__m128>(row[2]);
        const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
        PackedVector lowXY = _mm_shuffle_ps(first, second, 0x44);
        PackedVector highXY = _mm_shuffle_ps(first, second, 0xee);
        PackedVector lowZW = _mm_shuffle_ps(third, fourth, 0x44);
        PackedVector highZW = _mm_shuffle_ps(third, fourth, 0xee);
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
};

// The inverse and product operate on four aligned vectors from the world transform.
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
        PackedVector position = _mm_load_ps(&src.m_Translate.x);
        setVector(position);
    }
    void store(const AffineMatrix &value) {
        rotation = value.rotation;
        setVector(value.vector());
    }
    void Invert(PackedTransform &result) const {
        result.rotation = rotation.transpose();
        __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
        __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(vector(), vector(), 0xff));
        __m128 offset = result.rotation.rotate(negative);
        offset = _mm_mul_ps(offset, reciprocal);
        offset = _mm_shuffle_ps(offset, offset, 0x27);
        offset = _mm_move_ss(offset, reciprocal);
        result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
    }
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

extern const NiPoint3 NiPSysAirFieldModifier_m_ckUninitializePosition;
// Half a turn spans 256 entries in the sine table.
extern const float NI_HALF_PI_NiPSysAirFieldModifier;
extern const float NI_TWO_PI_NiPSysAirFieldModifier;
// The index wraps after one turn.
extern const float s_fCosTableA[512];


class NiPSysAirFieldModifier : public NiPSysFieldModifier {
public:
    virtual bool Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *apNormals, NiColorA *apColors);

protected:
    void UpdateNoAttenuationNoInheritNoSpread(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);
    void UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(float fTime, NiPSysData *pkData);

    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

// src: PC_PDB_2019 0x141c687d0
bool NiPSysAirFieldModifier::Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *, NiColorA *) {
    if (pkData->m_usActiveCount == 0 || !m_spFieldObj)
        return true;
    if (m_fAttenuation == 0.0f && m_fInheritVelocity == 0.0f && !m_bEnableSpread) {
        if (m_bUseMaxDistance)
            UpdateNoAttenuationNoInheritNoSpread(fTime, pkData, apVerts);
        else
            UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(fTime, pkData);
        return true;
    }

    PackedTransform kAir(m_spFieldObj->m_kWorld);
    PackedTransform kPSys(m_pkTarget->m_kWorld);
    PackedTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    PackedTransform kAirToPSys = kInvPSys * kAir;

    NiPoint3 kDirection;
    if (m_bInheritRotation)
        kDirection = kAirToPSys.rotation.transformDirection(m_kUnitDirection);
    else
        kDirection = m_kUnitDirection;

    NiPoint3 kFieldVelocity = NiPoint3::ZERO;
    if (m_kLastFieldPosition != NiPSysAirFieldModifier_m_ckUninitializePosition) {
        if (m_fLastUpdateTime != FLT_MAX && m_fLastUpdateTime != fTime) {
            kFieldVelocity = kAirToPSys.translation - m_kLastFieldPosition;
            kFieldVelocity *= m_fInheritVelocity / (fTime - m_fLastUpdateTime);
        }
    }
    m_kLastFieldPosition = kAirToPSys.translation;
    m_fLastUpdateTime = fTime;

    NiPoint3 kAirVelocity = kFieldVelocity + kDirection * m_fMagnitude;
    float fSqrSpeed = kAirVelocity.Dot(kAirVelocity);
    if (fSqrSpeed == 0.0f)
        return true;

    NiPoint3 kAirDirection = kAirVelocity;
    float fAirSpeed = kAirDirection.UnitizeGetLength();

    float fCosSpread = 0.0f;
    if (m_bEnableSpread)
        fCosSpread = s_fCosTableA[(int)(NI_HALF_PI_NiPSysAirFieldModifier * m_fSpread * (512.0f / NI_TWO_PI_NiPSysAirFieldModifier)) & 0x1ff];

    for (unsigned short i = 0; i < pkData->m_usActiveCount; i++) {
        NiParticleInfo &kParticle = pkData->m_pkParticleInfo[i];
        float fDelta = fTime - kParticle.m_fLastUpdate;
        if (fDelta < 0.0f)
            fDelta = 0.0f;
        if (fDelta != 0.0f) {
            NiPoint3 kPoint = apVerts[i];
            NiPoint3 kVec = kPoint - kAirToPSys.translation;
            float fSqrDist = kVec.Dot(kVec);
            if (m_bUseMaxDistance && fSqrDist > m_fMaxDistanceSqr)
                continue;
            NiPoint3 kDir = kAirVelocity;
            if (m_bEnableSpread) {
                NiPoint3 kUnit = kVec;
                kUnit.Unitize();
                float fDot = kUnit.Dot(kAirDirection);
                if (fDot < fCosSpread)
                    continue;
                kDir = kUnit * fAirSpeed;
            }
            NiPoint3 kVelocity = kParticle.m_kVelocity;
            float fAlong = kDir.Dot(kVelocity - kDir);
            if (fAlong < 0.0f) {
                float fScale = fDelta;
                if (m_bUseMaxDistance && m_fAttenuation != 0.0f)
                    fScale *= powf(1.0f - sqrtf(fSqrDist) / m_fMaxDistance, m_fAttenuation);
                fScale *= m_fAirFriction;
                kVelocity += kDir * fScale;
                kParticle.m_kVelocity = kVelocity;
            }
        }
    }
    return true;
}
}   // namespace ns_NiPSysAirFieldModifier_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c69090  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:49
namespace ns_NiPSysAirFieldModifier_ctor {

extern const NiPoint3 NiPoint3_UNIT_X;
extern const NiPoint3 NiPoint3_ZERO;
extern const NiPoint3 NiPSysAirFieldModifier_m_ckUninitializePosition;

class NiPSysFieldModifier {
protected:
    NiPSysFieldModifier();

public:
    virtual void VFunc0();

    uint64_t m_field08;
    uint64_t m_field10;
    uint64_t m_field18;
    uint64_t m_field20;
    uint64_t m_field28;
    uint64_t m_field30;
    uint64_t m_field38;
    uint64_t m_field40;
    uint64_t m_field48;
};

class NiPSysAirFieldModifier : public NiPSysFieldModifier {
protected:
    NiPSysAirFieldModifier();

public:
    void SetDirection(const NiPoint3& kDirection) {
        m_kDirection = kDirection;
        m_kUnitDirection = kDirection;
        m_kUnitDirection.Unitize();
        if (m_kUnitDirection == NiPoint3_ZERO) {
            m_kUnitDirection = NiPoint3_UNIT_X;
        }
    }

    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

// src: PC_PDB_2019 0x141c69090
NiPSysAirFieldModifier::NiPSysAirFieldModifier() :
    m_bInheritRotation(false),
    m_bComponentOnly(false),
    m_bEnableSpread(false)
{
    SetDirection(-NiPoint3_UNIT_X);
    m_fAirFriction = 0.0f;
    m_fInheritVelocity = 0.0f;
    m_fSpread = 0.0f;
    m_kLastFieldPosition = NiPSysAirFieldModifier_m_ckUninitializePosition;
    m_fLastUpdateTime = FLT_MAX;
}
}   // namespace ns_NiPSysAirFieldModifier_ctor

// @f4 0x141c691b0  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:198
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysAirFieldModifier_UpdateNoAttenuationNoInheritNoSpread {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace DirectX {
struct __declspec(align(16)) XMVECTORF32 {
    union {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
struct __declspec(align(16)) XMVECTORI32 {
    union {
        int i[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
extern const XMVECTORF32 g_XMIdentityR3;
extern const XMVECTORF32 g_XMOne;
extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORI32 g_XMMaskW;
}

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
    PackedVector &operator+=(PackedVector rhs) {
        _mm_store_ps(cells, _mm_add_ps(*this, rhs));
        return *this;
    }
};

struct PackedRotation {
    struct Row {
        float cells[4];
        operator __m128() const { return _mm_load_ps(cells); }
        Row &operator=(__m128 v) {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];

    PackedRotation transpose() const {
        const PackedVector rowX = static_cast<__m128>(row[0]);
        const PackedVector rowY = static_cast<__m128>(row[1]);
        const PackedVector rowZ = static_cast<__m128>(row[2]);
        const __m128 fourth = DirectX::g_XMIdentityR3;
        PackedVector ab = _mm_shuffle_ps(rowX, rowY, 0x44);
        PackedVector abHigh = _mm_shuffle_ps(rowX, rowY, 0xee);
        PackedVector cd = _mm_shuffle_ps(rowZ, fourth, 0x44);
        PackedVector cdHigh = _mm_shuffle_ps(rowZ, fourth, 0xee);
        PackedRotation result;
        result.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
        result.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
        result.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
        return result;
    }

    __m128 rotateDirection(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), static_cast<__m128>(row[0]));
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), static_cast<__m128>(row[1]));
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), static_cast<__m128>(row[2]));
        return _mm_add_ps(_mm_add_ps(y, x), z);
    }

    PackedVector rotateRow(__m128 v) const {
        PackedVector x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), static_cast<__m128>(row[0]));
        __m128 xy =
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), static_cast<__m128>(row[1])), x);
        return _mm_add_ps(xy, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), static_cast<__m128>(row[2])));
    }
};

struct AffineMatrix {
    PackedRotation rotation;
    __m128 origin;
    __m128 vector() const { return origin; }
    void setVector(__m128 v) { origin = v; }
    AffineMatrix inverse() const {
        AffineMatrix result;
        result.rotation = rotation.transpose();
        __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
        __m128 reciprocal = _mm_div_ps(DirectX::g_XMOne, _mm_shuffle_ps(vector(), vector(), 0xff));
        __m128 offset = result.rotation.rotateDirection(negative);
        offset = _mm_mul_ps(offset, reciprocal);
        // Replace W with the inverse scale and restore XYZ.
        offset = _mm_shuffle_ps(offset, offset, 0x27);
        offset = _mm_move_ss(offset, reciprocal);
        result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
        return result;
    }

    AffineMatrix operator*(const AffineMatrix &rhs) const {
        AffineMatrix result;
        result.rotation.row[0] = rotation.rotateRow(static_cast<__m128>(rhs.rotation.row[0]));
        result.rotation.row[1] = rotation.rotateRow(static_cast<__m128>(rhs.rotation.row[1]));
        result.rotation.row[2] = rotation.rotateRow(static_cast<__m128>(rhs.rotation.row[2]));
        PackedVector y = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55),
                                    static_cast<__m128>(rotation.row[1]));
        PackedVector z = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa),
                                    static_cast<__m128>(rotation.row[2]));
        PackedVector xy = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0),
                                     static_cast<__m128>(rotation.row[0]));
        xy += y;
        __m128 rotated = _mm_add_ps(xy, z);
        __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
        __m128 translation = _mm_and_ps(vector(), DirectX::g_XMMask3);
        __m128 w = _mm_and_ps(rhs.vector(), DirectX::g_XMMaskW);
        __m128 xyz = _mm_and_ps(rotated, DirectX::g_XMMask3);
        __m128 composed = _mm_or_ps(w, xyz);
        result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
        return result;
    }
};

inline NiPoint3 operator*(const NiPoint3 &kPoint, const PackedRotation &kMat) {
    return NiPoint3(kPoint.x * kMat.row[0].cells[0] + kPoint.y * kMat.row[1].cells[0] + kPoint.z * kMat.row[2].cells[0],
                    kPoint.x * kMat.row[0].cells[1] + kPoint.y * kMat.row[1].cells[1] + kPoint.z * kMat.row[2].cells[1],
                    kPoint.x * kMat.row[0].cells[2] + kPoint.y * kMat.row[1].cells[2] + kPoint.z * kMat.row[2].cells[2]);
}

// The three scale initializations precede the packed transform copies.
struct FieldTransform {
    PackedRotation rotation;
    union {
        float packed[4];
        struct {
            NiPoint3 translation;
            float scale;
        };
    };

    __m128 vector() const { return _mm_load_ps(packed); }
    void setVector(__m128 v) { _mm_store_ps(packed, v); }

    FieldTransform() : scale(1.0f) {}

    FieldTransform(const NiTransform &src) {
        rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
        rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
        rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
        setVector(_mm_load_ps(&src.m_Translate.x));
    }
    FieldTransform &operator=(const FieldTransform &src) {
        rotation.row[0] = static_cast<__m128>(src.rotation.row[0]);
        rotation.row[1] = static_cast<__m128>(src.rotation.row[1]);
        rotation.row[2] = static_cast<__m128>(src.rotation.row[2]);
        setVector(src.vector());
        return *this;
    }
    FieldTransform(const FieldTransform &src) { *this = src; }

    // Both views hold three rotation rows and a packed translation with scale in W.
    const AffineMatrix &load() const {
        static_assert(sizeof(FieldTransform) == sizeof(AffineMatrix), "Incompatible transform size");
        return *reinterpret_cast<const AffineMatrix *>(this);
    }
    void store(const AffineMatrix &value) {
        rotation = value.rotation;
        setVector(value.vector());
    }
    FieldTransform inverse() const {
        FieldTransform result;
        result.store(load().inverse());
        return result;
    }
    FieldTransform operator*(const FieldTransform &rhs) const {
        FieldTransform result;
        result.store(load() * rhs.load());
        return result;
    }
};

class NiPSysModifier {
public:
    unsigned char modifierState[0x20];
    NiAVObject *m_pkTarget;
    unsigned char modifierFlags[8];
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
    struct Particle {
        NiPoint3 m_kVelocity;
        float m_fAge;
        float m_fLifeSpan;
        float m_fLastUpdate;
        unsigned char particleState[8];
    } *m_pkParticleInfo;
};

class NiPSysAirFieldModifier : public NiPSysFieldModifier {
protected:
    void UpdateNoAttenuationNoInheritNoSpread(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);

    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

// src: PC_PDB_2019 0x141c691b0
void NiPSysAirFieldModifier::UpdateNoAttenuationNoInheritNoSpread(float fTime, NiPSysData *pkData,
                                                                  const NiPoint3 *apVerts) {
    if (m_fMagnitude == 0.0f)
        return;
    FieldTransform kInvPSys;
    FieldTransform kAirToPSys;
    FieldTransform kAir = m_spFieldObj->m_kWorld;
    FieldTransform kPSys = m_pkTarget->m_kWorld;
    kInvPSys = kPSys.inverse();
    kAirToPSys = kInvPSys * kAir;

    m_kLastFieldPosition = kAirToPSys.translation;
    float fPosX = kAirToPSys.translation.x;
    float fPosY = kAirToPSys.translation.y;
    float fPosZ = kAirToPSys.translation.z;
    m_fLastUpdateTime = fTime;
    NiPoint3 kDir;
    if (m_bInheritRotation) {
        kDir = m_kUnitDirection * kAirToPSys.rotation;
    } else {
        kDir = m_kUnitDirection;
    }
    kDir *= m_fMagnitude;
    for (unsigned short i = 0; i < pkData->m_usActiveCount; ++i) {
        NiPSysData::Particle &kParticle = pkData->m_pkParticleInfo[i];
        float fDelta = fTime - kParticle.m_fLastUpdate;
        if (fDelta >= 0.0f && fDelta != 0.0f) {
            float fDx = apVerts[i].x - fPosX;
            float fDy = apVerts[i].y - fPosY;
            float fDz = apVerts[i].z - fPosZ;
            if (fDx * fDx + fDy * fDy + fDz * fDz <= m_fMaxDistanceSqr) {
                const NiPoint3 &kVelocity = kParticle.m_kVelocity;
                if ((kVelocity - kDir).Dot(kDir) < 0.0f) {
                    float fScale = fDelta * m_fAirFriction;
                    kParticle.m_kVelocity = kVelocity + kDir * fScale;
                }
            }
        }
    }
}
}   // namespace ns_NiPSysAirFieldModifier_UpdateNoAttenuationNoInheritNoSpread
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c695d0  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:258
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysAirFieldModifier_UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance {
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

    NiPoint3 transformDirection(const NiPoint3 &axis) const {
        return NiPoint3(row[0].cells[0] * axis.x + row[1].cells[0] * axis.y + row[2].cells[0] * axis.z,
                        row[0].cells[1] * axis.x + row[1].cells[1] * axis.y + row[2].cells[1] * axis.z,
                        row[0].cells[2] * axis.x + row[1].cells[2] * axis.y + row[2].cells[2] * axis.z);
    }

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

class NiPSysAirFieldModifier : public NiPSysFieldModifier {
  protected:
    void UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(float fTime, NiPSysData *pkData);

    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

// src: PC_PDB_2019 0x141c695d0
void NiPSysAirFieldModifier::UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(float fTime,
                                                                               NiPSysData *pkData) {
    if (m_fMagnitude == 0.0f)
        return;
    PackedTransform kAir(m_spFieldObj->m_kWorld);
    PackedTransform kPSys(m_pkTarget->m_kWorld);
    PackedTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    PackedTransform kAirToPSys = kInvPSys * kAir;
    m_kLastFieldPosition = kAirToPSys.translation;
    m_fLastUpdateTime = fTime;
    NiPoint3 kDir;
    if (m_bInheritRotation)
        kDir = kAirToPSys.rotation.transformDirection(m_kUnitDirection);
    else
        kDir = m_kUnitDirection;
    kDir *= m_fMagnitude;
    for (unsigned short i = 0; i < pkData->m_usActiveCount; ++i) {
        NiParticleInfo &particle = pkData->m_pkParticleInfo[i];
        float delta = fTime - particle.m_fLastUpdate;
        if (delta < 0.0f)
            delta = 0.0f;
        const NiPoint3 &velocity = particle.m_kVelocity;
        NiPoint3 difference = velocity - kDir;
        if (delta != 0.0f &&
            difference.x * kDir.x + difference.y * kDir.y + difference.z * kDir.z < 0.0f) {
            delta *= m_fAirFriction;
            particle.m_kVelocity = velocity + kDir * delta;
        }
    }
}
}   // namespace ns_NiPSysAirFieldModifier_UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c69a40  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.inl:39
namespace ns_NiPSysAirFieldModifier_SetDirection {
class NiPoint3 {
public:
    void Unitize();

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    bool operator==(const NiPoint3& other) const { return x == other.x && y == other.y && z == other.z; }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO and NiPoint3::UNIT_X.
extern NiPoint3 NiPoint3_ZERO;
extern NiPoint3 NiPoint3_UNIT_X;

class NiPSysAirFieldModifier {
public:
    void SetDirection(const NiPoint3& kDirection);

    uint8_t pad00[0x50];
    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

// src: PC_PDB_2019 0x141c69a40
void NiPSysAirFieldModifier::SetDirection(const NiPoint3& kDirection) {
    m_kDirection = kDirection;
    m_kUnitDirection = kDirection;
    m_kUnitDirection.Unitize();
    if (m_kUnitDirection == NiPoint3_ZERO) {
        m_kUnitDirection = NiPoint3_UNIT_X;
    }
}
}   // namespace ns_NiPSysAirFieldModifier_SetDirection

// @f4 0x142af2e50  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysAirFieldModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysAirFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysAirFieldModifier = result;
}

// @f4 0x142af2e70  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysAirFieldModifier;

void init_ISQRT_FACTOR_NiPSysAirFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysAirFieldModifier = result;
}
