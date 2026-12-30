// Functions of gamebryo/corelibs/nimain/NiBound in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3A.h"
#include <xmmintrin.h>
#include <cmath>
#include "NiBound.h"

// @f4 0x141bb1a90  gamebryo/corelibs/nimain/NiBound.cpp:189
namespace ns_NiBound_ComputeFromData_NiPoint3 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& other) const {
        NiPoint3 sum(x + other.x, y + other.y, z + other.z);
        return sum;
    }
    NiPoint3 operator*(float factor) const {
        NiPoint3 product(x * factor, y * factor, z * factor);
        return product;
    }
    float DistanceSquared(const NiPoint3& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return dx * dx + dy * dy + dz * dz;
    }
};

extern const NiPoint3 NiPoint3_ZERO;
struct NiBound {
    NiPoint3 center;
    float radius;
    void ComputeFromData(int count, const NiPoint3* points);
};

// src: reasoned from the Gamebryo bounding sphere layout and point-cloud calculation.
void NiBound::ComputeFromData(int iQuantity, const NiPoint3* pkData)
{
    if (iQuantity <= 0) {
        center = NiPoint3_ZERO;
        radius = 0.0f;
        return;
    }
    NiPoint3 low = pkData[0];
    NiPoint3 high = low;
    for (int i = 1; i < iQuantity; ++i) {
        if (low.x > pkData[i].x) low.x = pkData[i].x;
        if (low.y > pkData[i].y) low.y = pkData[i].y;
        if (low.z > pkData[i].z) low.z = pkData[i].z;
        if (high.x < pkData[i].x) high.x = pkData[i].x;
        if (high.y < pkData[i].y) high.y = pkData[i].y;
        if (high.z < pkData[i].z) high.z = pkData[i].z;
    }
    center = (high + low) * 0.5f;
    float maxSquared = 0.0f;
    for (int i = 0; i < iQuantity; ++i) {
        const float squared = pkData[i].DistanceSquared(center);
        if (squared > maxSquared)
            maxSquared = squared;
    }
    radius = sqrtf(maxSquared);
}
}   // namespace ns_NiBound_ComputeFromData_NiPoint3

// @f4 0x141bb1e80  gamebryo/corelibs/nimain/NiBound.cpp:238
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: reasoned (the unit's zero point, a dynamically set global NiPoint3)
extern const NiPoint3 NiPoint3_ZERO;


// Q14: the vector helpers take const references; by-value helpers or bare intrinsics leave the count in the other spare register
// src: reasoned (lane-wise minimum)
static inline __m128 VecMin(const __m128& a, const __m128& b) { return _mm_min_ps(a, b); }
// src: reasoned (lane-wise maximum)
static inline __m128 VecMax(const __m128& a, const __m128& b) { return _mm_max_ps(a, b); }
// src: reasoned (lane-wise sum)
static inline __m128 VecAdd(const __m128& a, const __m128& b) { return _mm_add_ps(a, b); }
// src: reasoned (lane-wise difference)
static inline __m128 VecSub(const __m128& a, const __m128& b) { return _mm_sub_ps(a, b); }
// src: reasoned (lane-wise product)
static inline __m128 VecMul(const __m128& a, const __m128& b) { return _mm_mul_ps(a, b); }

// src: reasoned (squared length of the x, y and z lanes)
static inline __m128 VecLengthSqr3(const __m128& v)
{
    __m128 vDot = _mm_mul_ps(v, v);
    __m128 vTemp = _mm_shuffle_ps(vDot, vDot, 0x99);
    vDot = _mm_add_ss(vDot, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
    vDot = _mm_add_ss(vDot, vTemp);
    return _mm_shuffle_ps(vDot, vDot, 0);
}

// src: PC_PDB_2019 0x141bb1e80
void NiBound::ComputeFromData(int iQuantity, const NiPoint3A* pkData)
{
    if (iQuantity <= 0) {
        m_kCenter = NiPoint3_ZERO;
        m_fRadius = 0.0f;
        return;
    }

    __m128 vMin = _mm_load_ps(&pkData[0].x);   // src: reasoned
    __m128 vMax = vMin;   // src: reasoned
    for (int i = 1; i < iQuantity; i++) {   // src: reasoned
        vMin = VecMin(vMin, _mm_load_ps(&pkData[i].x));
        vMax = VecMax(vMax, _mm_load_ps(&pkData[i].x));
    }

    __m128 center = VecMul(VecAdd(vMax, vMin), _mm_set_ps1(0.5f));   // src: PC_PDB_2019 local

    float fMaxSqr = 0.0f;   // src: reasoned
    for (int i = 0; i < iQuantity; i++) {   // src: reasoned
        float fSqr = _mm_cvtss_f32(VecLengthSqr3(VecSub(_mm_load_ps(&pkData[i].x), center)));   // src: reasoned
        if (fSqr > fMaxSqr)
            fMaxSqr = fSqr;
    }

    m_kCenter.x = center.m128_f32[0];
    m_kCenter.y = center.m128_f32[1];
    m_kCenter.z = center.m128_f32[2];
    m_fRadius = sqrtf(fMaxSqr);
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141bb2000  gamebryo/corelibs/nimain/NiBound.cpp:46
namespace ns_NiBound_TestIntersect {
// src: PC_PDB_2019 0x141bb2000 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, constructors, assignment and the operators used here, with their parameters)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, GetCenter, GetRadius, TestIntersect and its parameters)
class NiBound
{
public:
    const NiPoint3& GetCenter() const { return m_kCenter; }
    float GetRadius() const { return m_fRadius; }

    static bool TestIntersect(float fTime, const NiBound& kB0, const NiPoint3& kV0, const NiBound& kB1,
                              const NiPoint3& kV1);

private:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// Whether the spheres kB0 and kB1, moving at kV0 and kV1, meet within fTime. In the first sphere's frame the second
// moves at the difference of the velocities; the test takes the closest approach when it falls within fTime, the end
// of the interval when it falls after it, and the start when the spheres do not come closer at all.
bool NiBound::TestIntersect(float fTime, const NiBound& kB0, const NiPoint3& kV0, const NiBound& kB1,
                            const NiPoint3& kV1)
{
    NiPoint3 relativeVelocity = kV1 - kV0;
    float speedSquared = relativeVelocity.SqrLength();
    NiPoint3 offset = kB1.GetCenter() - kB0.GetCenter();
    float distanceSquared = offset.SqrLength();
    float radiusSum = kB0.GetRadius() + kB1.GetRadius();
    float radiusSumSquared = radiusSum * radiusSum;

    if (speedSquared > 0.0f)
    {
        float approach = offset.Dot(relativeVelocity);
        if (approach <= 0.0f)
        {
            if (-fTime * speedSquared <= approach)
            {
                return speedSquared * distanceSquared - approach * approach <= speedSquared * radiusSumSquared;
            }
            else
            {
                return fTime * (fTime * speedSquared + 2.0f * approach) + distanceSquared <= radiusSumSquared;
            }
        }
    }

    return distanceSquared <= radiusSumSquared;
}
}   // namespace ns_NiBound_TestIntersect

// @f4 0x141bb2160  gamebryo/corelibs/nimain/NiBound.cpp:78
namespace ns_NiBound_FindIntersect {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
    NiPoint3& operator+=(const NiPoint3& p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3& operator*=(float factor) {
        x *= factor;
        y *= factor;
        z *= factor;
        return *this;
    }
    float dot(const NiPoint3& p) const { return x * p.x + y * p.y + z * p.z; }
};

struct NiBound {
    NiPoint3 center;
    float radius;
};
extern float NiPoint3_Unitize(NiPoint3*);

// src: REASONED from the moving-sphere intersection time, contact point and paired normals
bool FindMovingSphereContact(float fTime, const NiBound& kB0, const NiPoint3& kV0,
                             const NiBound& kB1, const NiPoint3& kV1,
                             float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
                             NiPoint3& kNormal0, NiPoint3& kNormal1) {
    NiPoint3 velocity = kV1;
    velocity -= kV0;
    float speedSquared = velocity.dot(velocity);
    NiPoint3 offset = kB1.center;
    offset -= kB0.center;
    float distanceSquared = offset.dot(offset);
    float radii = kB1.radius + kB0.radius;
    float radiusSquared = radii * radii;
    if (speedSquared > 0.0f) {
        float approach = offset.dot(velocity);
        if (approach <= 0.0f) {
            float travel = fTime * speedSquared;
            if (-travel <= approach || fTime * (travel + 2.0f * approach) + distanceSquared <= radiusSquared) {
                float separation = distanceSquared - radiusSquared;
                float discriminant = approach * approach - speedSquared * separation;
                if (discriminant >= 0.0f) {
                    if (separation <= 0.0f) {
                        fIntrTime = 0.0f;
                        kIntrPt = kB1.center;
                        kIntrPt += kB0.center;
                        kIntrPt *= 0.5f;
                        if (bCalcNormals) {
                            kNormal0 = NiPoint3(offset);
                            NiPoint3_Unitize(&kNormal0);
                            kNormal1 = kNormal0;
                            kNormal1 *= -1.0f;
                        }
                    } else {
                        fIntrTime = -(approach + sqrtf(discriminant)) / speedSquared;
                        if (fIntrTime < 0.0f)
                            fIntrTime = 0.0f;
                        else if (fIntrTime > fTime)
                            fIntrTime = fTime;
                        NiPoint3 direction = velocity;
                        direction *= fIntrTime;
                        direction += offset;
                        NiPoint3 displacement = kV0;
                        displacement *= fIntrTime;
                        kIntrPt = direction;
                        kIntrPt *= kB0.radius / radii;
                        kIntrPt += displacement;
                        kIntrPt += kB0.center;
                        if (bCalcNormals) {
                            kNormal0 = direction;
                            NiPoint3_Unitize(&kNormal0);
                            kNormal1 = kNormal0;
                            kNormal1 *= -1.0f;
                        }
                    }
                    return true;
                }
            }
            return false;
        }
    }
    if (distanceSquared <= radiusSquared) {
        fIntrTime = 0.0f;
        kIntrPt = kB1.center;
        kIntrPt += kB0.center;
        kIntrPt *= 0.5f;
        if (bCalcNormals) {
            kNormal0 = offset;
            NiPoint3_Unitize(&kNormal0);
            kNormal1 = kNormal0;
            kNormal1 *= -1.0f;
        }
        return true;
    }
    return false;
}
}   // namespace ns_NiBound_FindIntersect

// @f4 0x142aef140  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_NiBound;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_NiBound()
{
    float divisor = real_3f758559;
    float factor = real_3f800a31;
    ISQRT_ADDITIVE_CONSTANT_NiBound = factor / sqrtf(divisor);
}

// @f4 0x142aef160  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiBound;

void init_ISQRT_FACTOR_NiBound()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBound = result;
}
