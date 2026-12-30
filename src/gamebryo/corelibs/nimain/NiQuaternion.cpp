// Functions of gamebryo/corelibs/nimain/NiQuaternion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141ba8a70  gamebryo/corelibs/nimain/NiQuaternion.cpp:27
struct Type { float x,y,z,w; Type(float a,float b,float c,float d); }; Type::Type(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}

// @f4 0x141ba8aa0  gamebryo/corelibs/nimain/NiQuaternion.cpp:31
namespace ns_NiQuaternion_ctor_NiPoint3 {
class NiQuaternion
{
public:
    NiQuaternion(float fAngle, const NiPoint3& axis);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PC_PDB_2019 0x141ba8aa0
NiQuaternion::NiQuaternion(float fAngle, const NiPoint3& axis)
{
    float halfAngle = fAngle * 0.5f;
    float s = sinf(halfAngle);
    m_fW = cosf(halfAngle);
    m_fX = s * axis.x;
    m_fY = s * axis.y;
    m_fZ = s * axis.z;
}
}   // namespace ns_NiQuaternion_ctor_NiPoint3

// @f4 0x141ba8b20  gamebryo/corelibs/nimain/NiQuaternion.cpp:36
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4 NiQuaternion_operator_add(const Vector4& right) const;
};

Vector4 Vector4::NiQuaternion_operator_add(const Vector4& right) const
{
    Vector4 sum = {
        right.x + x,
        right.y + y,
        right.z + z,
        right.w + w
    };
    return sum;
}

// @f4 0x141ba8b70  gamebryo/corelibs/nimain/NiQuaternion.cpp:42
struct Float4 { float x, y, z, w; Float4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} Float4 operator-(const Float4& o) const; };
Float4 Float4::operator-(const Float4& o) const { return Float4(x - o.x, y - o.y, z - o.z, w - o.w); }

// @f4 0x141ba8bc0  gamebryo/corelibs/nimain/NiQuaternion.cpp:48
namespace ns_NiQuaternion_operator_sub_2 {
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}

    NiQuaternion NiQuaternion_operator_sub() const;

    float w;  // 00
    float x;  // 04
    float y;  // 08
    float z;  // 0C
};

// Returns the quaternion with every component negated.
NiQuaternion NiQuaternion::NiQuaternion_operator_sub() const
{
    return NiQuaternion(-w, -x, -y, -z);
}
}   // namespace ns_NiQuaternion_operator_sub_2

// @f4 0x141ba8dd0  gamebryo/corelibs/nimain/NiQuaternion.cpp:98
namespace ns_NiQuaternion_FromAngleAxis {
struct NiQuaternion {
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct NiPoint3 {
    float x;
    float y;
    float z;
};

void NiQuaternion_FromAngleAxis(NiQuaternion* out, float angle, const NiPoint3* axis)
{
    float half = angle * 0.5f;
    float sinHalf = sinf(half);
    float cosHalf = cosf(half);
    out->m_fW = cosHalf;
    out->m_fX = sinHalf * axis->x;
    out->m_fY = sinHalf * axis->y;
    out->m_fZ = sinHalf * axis->z;
}
}   // namespace ns_NiQuaternion_FromAngleAxis

// @f4 0x141ba8e50  gamebryo/corelibs/nimain/NiQuaternion.cpp:54
namespace ns_NiQuaternion_UnitInverse {
struct NiQuaternion { float w,x,y,z; };
// Preserves the scalar component and negates the vector part.
NiQuaternion NiQuaternion_UnitInverse(const NiQuaternion& p) {
 NiQuaternion result; result.w=p.w; result.x=-p.x; result.y=-p.y; result.z=-p.z; return result;
}
}   // namespace ns_NiQuaternion_UnitInverse

// @f4 0x141ba9200  gamebryo/corelibs/nimain/NiQuaternion.cpp:88
void NiQuaternion_Slerp(void*, float, void*, void*);

void NiQuaternion_Squad(void* apArg1, float apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    unsigned char tmp[16];
    unsigned char tmp2[16];
    NiQuaternion_Slerp(tmp, apArg2, apArg3, apArg6);
    NiQuaternion_Slerp(tmp2, apArg2, apArg4, apArg5);
    NiQuaternion_Slerp(apArg1, (1.0f - apArg2) * (apArg2 * 2.0f), tmp, tmp2);
}

// @f4 0x141ba9370  gamebryo/corelibs/nimain/NiQuaternion.cpp:239
namespace ns_NiQuaternion_FromEulerAnglesXYZ {
struct NiQuaternion{float x,y,z,w;void NiQuaternion_FromEulerAnglesXYZ(float,float,float);};void NiQuaternion::NiQuaternion_FromEulerAnglesXYZ(float afXAngle,float afYAngle,float afZAngle){afXAngle=afXAngle*-0.5f;float cx=cosf(afXAngle);afYAngle=afYAngle*0.5f;float cy=cosf(afYAngle);afZAngle=afZAngle*-0.5f;float cz=cosf(afZAngle);float sx=sinf(afXAngle);float sy=sinf(afYAngle);float sz=sinf(afZAngle);float cycz=cy*cz;float sysz=sy*sz;x=cx*cycz+sx*sysz;y=sx*cycz-cx*sysz;z=cx*sy*cz+sx*cy*sz;w=cx*cy*sz-sx*sy*cz;}
}   // namespace ns_NiQuaternion_FromEulerAnglesXYZ

// @f4 0x141ba9660  gamebryo/corelibs/nimain/NiQuaternion.cpp:174
namespace ns_NiQuaternion_Snap {
extern const float real_322bcc77;
extern const float xmm_7fffffff7fffffff7fffffff7fffffff;

struct NiQuaternion
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    void NiQuaternion_Snap();
};

inline void ClearSmallComponent(float& component, __m128 mask, __m128 threshold, __m128 zero)
{
    const __m128 value = _mm_load_ss(&component);
    if (!_mm_comigt_ss(_mm_and_ps(value, mask), threshold) && _mm_ucomineq_ss(value, zero))
        component = 0.0f;
}

void NiQuaternion::NiQuaternion_Snap()
{
    const __m128 mask = _mm_load_ss(&xmm_7fffffff7fffffff7fffffff7fffffff);
    const __m128 threshold = _mm_load_ss(&real_322bcc77);
    const __m128 zero = _mm_setzero_ps();
    ClearSmallComponent(m_fX, mask, threshold, zero);
    ClearSmallComponent(m_fY, mask, threshold, zero);
    ClearSmallComponent(m_fZ, mask, threshold, zero);
    ClearSmallComponent(m_fW, mask, threshold, zero);
}
}   // namespace ns_NiQuaternion_Snap

// @f4 0x141ba96e0  gamebryo/corelibs/nimain/NiQuaternion.cpp:202
class Stream_141ba96e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141ba96e0 {
    uint8_t unk00[0x398];
    Stream_141ba96e0* stream;
};

struct Values_141ba96e0 {
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

void NiQuaternion_LoadBinary(Values_141ba96e0* values, Loader_141ba96e0* loader)
{
    Stream_141ba96e0* stream = loader->stream;
    stream->position += stream->Read(&values->first, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->second, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->third, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->fourth, 4);
}

// @f4 0x141ba9790  gamebryo/corelibs/nimain/NiQuaternion.cpp:210
namespace ns_NiQuaternion_SaveBinary {
// NiQuaternion // src: PDB 1.10.155
struct NiQuaternion
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void *vtbl;
    uint64_t m_uiAbsoluteCurrentPos; // offset 0x8
};

// NiStream // src: PDB 1.10.155
struct NiStream
{
    char pad[0x3a0];
    NiBinaryStream *m_pkOstr; // offset 0x3a0
};

// NiQuaternion::Snap // src: PDB 1.10.155
void __fastcall NiQuaternion_Snap(NiQuaternion *quaternion);

// NiQuaternion::SaveBinary // src: PDB 1.10.155
void __fastcall NiQuaternion_SaveBinary(NiQuaternion *quaternion, NiStream& stream)
{
    NiQuaternion_Snap(quaternion);
    NiBinaryStream *m_pkOstr = stream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, quaternion, 4u);
    m_pkOstr = stream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fX, 4u);
    m_pkOstr = stream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fY, 4u);
    m_pkOstr = stream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fZ, 4u);
}
}   // namespace ns_NiQuaternion_SaveBinary
