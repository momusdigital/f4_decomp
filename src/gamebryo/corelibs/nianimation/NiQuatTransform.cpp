// Functions of gamebryo/corelibs/nianimation/NiQuatTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include <cmath>

// @f4 0x141c1b8e0  gamebryo/corelibs/nianimation/NiQuatTransform.cpp:137
namespace ns_NiQuatTransform_operator_mul {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
};

class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion &operator*=(const NiQuaternion &q);
  void Normalize() {
    float fLength = m_fX * m_fX + m_fW * m_fW + m_fY * m_fY + m_fZ * m_fZ;
    float fInvLength = 1.0f / sqrtf(fLength);
    m_fW *= fInvLength;
    m_fX *= fInvLength;
    m_fY *= fInvLength;
    m_fZ *= fInvLength;
  }
  NiQuaternion operator*(const NiQuaternion &q) const {
    NiQuaternion kResult = *this;
    return kResult *= q;
  }
};

extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;     // NiQuatTransform::INVALID_TRANSLATE
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE; // NiQuatTransform::INVALID_ROTATE

class NiQuatTransform {
public:
  NiQuatTransform() : m_kTranslate(NiQuatTransform_INVALID_TRANSLATE), m_kRotate(NiQuatTransform_INVALID_ROTATE), m_fScale(-FLT_MAX) {}
  NiQuatTransform operator*(const NiQuatTransform &kTransform) const;

  bool IsTranslateValid() const { return m_kTranslate.x != -FLT_MAX; }
  bool IsRotateValid() const { return m_kRotate.m_fX != -FLT_MAX; }
  bool IsScaleValid() const { return m_fScale != -FLT_MAX; }
  void MakeTranslateInvalid() { m_kTranslate.x = -FLT_MAX; }
  void MakeRotateInvalid() { m_kRotate.m_fX = -FLT_MAX; }
  void MakeScaleInvalid() { m_fScale = -FLT_MAX; }
  void SetTranslate(const NiPoint3 &kTranslate) { m_kTranslate = kTranslate; }
  void SetRotate(const NiQuaternion &kRotate) { m_kRotate = kRotate; }
  void SetScale(float fScale) { m_fScale = fScale; }

  NiPoint3 m_kTranslate;
  NiQuaternion m_kRotate;
  float m_fScale;
};

// src: PC_PDB_2019 0x141c1b8e0
NiQuatTransform NiQuatTransform::operator*(const NiQuatTransform &kTransform) const {
  NiQuatTransform kResult;
  if (IsScaleValid() && kTransform.IsScaleValid())
    kResult.SetScale(m_fScale * kTransform.m_fScale);
  else
    kResult.MakeScaleInvalid();
  if (IsRotateValid() && kTransform.IsRotateValid()) {
    NiQuaternion kRotate = m_kRotate * kTransform.m_kRotate;
    kRotate.Normalize();
    kResult.SetRotate(kRotate);
  } else
    kResult.MakeRotateInvalid();
  if (IsTranslateValid() && kTransform.IsTranslateValid())
    kResult.SetTranslate(m_kTranslate + kTransform.m_kTranslate);
  else
    kResult.MakeTranslateInvalid();
  return kResult;
}
}   // namespace ns_NiQuatTransform_operator_mul

// @f4 0x141c1baa0  gamebryo/corelibs/nianimation/NiQuatTransform.cpp:30
namespace ns_NiQuatTransform_Invert {
// src: PC_PDB_2019 0x141c1baa0 (Gamebryo/CoreLibs/NiAnimation/NiQuatTransform.cpp)

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (NiQuaternion)
class NiQuaternion
{
public:
    float GetX() const { return m_fX; }
    void SetX(float fX) { m_fX = fX; }
    static NiQuaternion UnitInverse(const NiQuaternion& kQuat);

    float m_fW, m_fX, m_fY, m_fZ;
};

// NiQuatTransform::INVALID_FLOAT (-FLT_MAX): marks a part of the transform as unset.
extern const float real_ff7fffff;

// src: PC_PDB_2019 (NiQuatTransform)
class NiQuatTransform
{
public:
    bool IsTranslateValid() const { return m_kTranslate.x != real_ff7fffff; }
    bool IsRotateValid() const { return m_kRotate.GetX() != real_ff7fffff; }
    bool IsScaleValid() const { return m_fScale != real_ff7fffff; }

    void SetTranslateValid(bool bValid) { if (!bValid) m_kTranslate.x = -FLT_MAX; }
    void SetRotateValid(bool bValid) { if (!bValid) m_kRotate.SetX(-FLT_MAX); }
    void SetScaleValid(bool bValid) { if (!bValid) m_fScale = -FLT_MAX; }

    const NiPoint3& GetTranslate() const { return m_kTranslate; }
    const NiQuaternion& GetRotate() const { return m_kRotate; }
    float GetScale() const { return m_fScale; }
    void SetTranslate(const NiPoint3& kTranslate) { m_kTranslate = kTranslate; }
    void SetRotate(const NiQuaternion& kRotate) { m_kRotate = kRotate; }
    void SetScale(float fScale) { m_fScale = fScale; }

    void Invert(NiQuatTransform& kDest) const;

    NiPoint3 m_kTranslate;      // 00
    NiQuaternion m_kRotate;     // 0C
    float m_fScale;             // 1C
};


void NiQuatTransform::Invert(NiQuatTransform& kDest) const
{
    const float fInvalid = real_ff7fffff;

    if (m_fScale == fInvalid)
        kDest.SetScaleValid(false);
    else
        kDest.SetScale(1.0f / GetScale());

    if (m_kRotate.GetX() == fInvalid)
        kDest.SetRotateValid(false);
    else
        kDest.SetRotate(NiQuaternion::UnitInverse(GetRotate()));

    if (m_kTranslate.x == fInvalid)
        kDest.SetTranslateValid(false);
    else
        kDest.SetTranslate(-GetTranslate());
}
}   // namespace ns_NiQuatTransform_Invert

// @f4 0x141c1bb80  gamebryo/corelibs/nianimation/NiQuatTransform.cpp:60
// src: PC_PDB_2019 0x141c1bb80 (Gamebryo/CoreLibs/NiAnimation/NiQuatTransform.cpp)
// NiQuatTransform::HierInvert: the inverse transform; invalid components (-FLT_MAX) stay invalid.

// src: Gamebryo (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3 operator-() const { NiPoint3 r; r.x = -x; r.y = -y; r.z = -z; return r; }

    float x;
    float y;
    float z;
};

// src: Gamebryo (NiMatrix3; the game's rows are padded to four floats)
class __declspec(align(16)) NiMatrix3
{
public:
    float m_pEntry[3][4];
};

// NiMatrix3::IDENTITY
extern const NiMatrix3 NiMatrix3_IDENTITY;

// point * matrix (row vector times matrix)
inline NiPoint3 operator*(const NiPoint3& kPt, const NiMatrix3& kMat)
{
    return NiPoint3(
        kMat.m_pEntry[0][0] * kPt.x + kMat.m_pEntry[1][0] * kPt.y + kMat.m_pEntry[2][0] * kPt.z,
        kMat.m_pEntry[0][1] * kPt.x + kMat.m_pEntry[1][1] * kPt.y + kMat.m_pEntry[2][1] * kPt.z,
        kMat.m_pEntry[0][2] * kPt.x + kMat.m_pEntry[1][2] * kPt.y + kMat.m_pEntry[2][2] * kPt.z);
}

// src: Gamebryo (NiQuaternion)
class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& kRot) const;
    static NiQuaternion UnitInverse(const NiQuaternion& kQ);

    NiQuaternion& operator=(const NiQuaternion& kQ)
    {
        m_fW = kQ.m_fW;
        m_fX = kQ.m_fX;
        m_fY = kQ.m_fY;
        m_fZ = kQ.m_fZ;
        return *this;
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PC_PDB_2019 (NiQuatTransform)
class NiQuatTransform
{
public:
    void HierInvert(NiQuatTransform& kDest) const;

    NiPoint3 m_kTranslate;      // 00
    NiQuaternion m_kRotate;     // 0c
    float m_fScale;             // 1c
};

void NiQuatTransform::HierInvert(NiQuatTransform& kDest) const
{
    float fInvScale = 1.0f;
    if (m_fScale == -FLT_MAX)
    {
        kDest.m_fScale = -FLT_MAX;
    }
    else
    {
        fInvScale = fInvScale / m_fScale;
        kDest.m_fScale = fInvScale;
    }

    NiMatrix3 kInvRotate = NiMatrix3_IDENTITY;
    if (m_kRotate.m_fX == -FLT_MAX)
    {
        kDest.m_kRotate.m_fX = -FLT_MAX;
    }
    else
    {
        kDest.m_kRotate = NiQuaternion::UnitInverse(m_kRotate);
        kDest.m_kRotate.ToRotation(kInvRotate);
    }

    if (m_kTranslate.x == -FLT_MAX)
    {
        kDest.m_kTranslate.x = -FLT_MAX;
    }
    else
    {
        __declspec(align(16)) NiPoint3 kTranslate = -m_kTranslate * kInvRotate;
        __m128 v = _mm_mul_ps(_mm_load_ps(&kTranslate.x), _mm_set1_ps(fInvScale));
        kDest.m_kTranslate.x = _mm_cvtss_f32(v);
        kDest.m_kTranslate.y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
        kDest.m_kTranslate.z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xaa));
    }
}

// @f4 0x141c1bd40  gamebryo/corelibs/nianimation/NiQuatTransform.cpp:95
namespace ns_NiQuatTransform_HierApply {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
struct NiMatrix3 {
  __m128 rows[3];
  void rotate(const NiPoint3 &point, __m128 &out) const {
    out.m128_f32[0] = point.x * rows[0].m128_f32[0] +
                      point.y * rows[1].m128_f32[0] +
                      point.z * rows[2].m128_f32[0];
    out.m128_f32[1] = point.x * rows[0].m128_f32[1] +
                      point.y * rows[1].m128_f32[1] +
                      point.z * rows[2].m128_f32[1];
    out.m128_f32[2] = point.x * rows[0].m128_f32[2] +
                      point.y * rows[1].m128_f32[2] +
                      point.z * rows[2].m128_f32[2];
  }
};
struct NiQuaternion {
  float w, x, y, z;
  NiQuaternion &NiQuaternion_operator_mul_assign(const NiQuaternion &);
  void ToRotation(NiMatrix3 &) const;
};
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const NiMatrix3 NiMatrix3_IDENTITY;
struct NiQuatTransform {
  NiPoint3 translation;
  NiQuaternion rotation;
  float scale;
  NiQuatTransform() {
    translation = NiQuatTransform_INVALID_TRANSLATE;
    rotation = NiQuatTransform_INVALID_ROTATE;
    scale = -FLT_MAX;
  }
  NiQuatTransform HierApply(const NiQuatTransform &) const;
};
NiQuatTransform
NiQuatTransform::HierApply(const NiQuatTransform &kTransform) const {
  NiQuatTransform result;
  float factor = 1.0f;
  if (scale != -FLT_MAX && kTransform.scale != -FLT_MAX) {
    factor = scale * kTransform.scale;
    result.scale = factor;
  } else
    result.scale = -FLT_MAX;

  NiMatrix3 kRotate = NiMatrix3_IDENTITY;
  if (rotation.x != -FLT_MAX && kTransform.rotation.x != -FLT_MAX) {
    NiQuaternion product = rotation;
    NiQuaternion q = product.NiQuaternion_operator_mul_assign(kTransform.rotation);
    float inverse = 1.0f / sqrtf(q.x * q.x + q.w * q.w + q.y * q.y + q.z * q.z);
    result.rotation.w = q.w * inverse;
    result.rotation.x = q.x * inverse;
    result.rotation.y = q.y * inverse;
    result.rotation.z = q.z * inverse;
    rotation.ToRotation(kRotate);
  } else
    result.rotation.x = -FLT_MAX;

  if (translation.x != -FLT_MAX && kTransform.translation.x != -FLT_MAX) {
    __m128 rotated;
    kRotate.rotate(kTransform.translation, rotated);
    __m128 scaled =
        _mm_mul_ps(_mm_load_ps(rotated.m128_f32), _mm_set1_ps(factor));
    NiPoint3 translated = {translation.x + scaled.m128_f32[0],
                           translation.y + scaled.m128_f32[1],
                           translation.z + scaled.m128_f32[2]};
    result.translation = translated;
  } else
    result.translation.x = -FLT_MAX;
  return result;
}
}   // namespace ns_NiQuatTransform_HierApply

// @f4 0x142af0960  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiQuatTransform;

void init_ISQRT_ADDITIVE_CONSTANT_NiQuatTransform()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiQuatTransform = result;
}

// @f4 0x142af0980  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiQuatTransform;

void init_ISQRT_FACTOR_NiQuatTransform()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiQuatTransform = result;
}
