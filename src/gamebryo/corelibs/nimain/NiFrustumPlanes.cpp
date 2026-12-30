// Functions of gamebryo/corelibs/nimain/NiFrustumPlanes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x141bab570  gamebryo/corelibs/nimain/NiFrustumPlanes.cpp:25
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3() {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator*(float scale) const
    {
        NiPoint3 product;
        product.x = scale * x;
        product.y = scale * y;
        product.z = scale * z;
        return product;
    }
    NiPoint3 operator+(const NiPoint3& other) const
    {
        NiPoint3 sum;
        sum.y = y + other.y;
        sum.z = z + other.z;
        sum.x = x + other.x;
        return sum;
    }
};

inline void SetPointOnAxis(NiPoint3& point, const NiPoint3& axis, float distance, const NiPoint3& origin)
{
    point.x = axis.x * distance;
    point.y = axis.y * distance;
    point.z = axis.z * distance;
    point.x += origin.x;
    point.y += origin.y;
    point.z += origin.z;
}

class NiMatrix3 {
public:
    float entry[3][4];

    void GetCol(unsigned int col, NiPoint3& point) const
    {
        point.x = entry[col][0];
        point.y = entry[col][1];
        point.z = entry[col][2];
    }
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiFrustum {
public:
    float left;
    float right;
    float top;
    float bottom;
    float nearDist;
    float farDist;
    bool ortho;
};

class NiPlane {
public:
    NiPlane(const NiPoint3& normal, const NiPoint3& point);

    NiPoint3 normal;
    float constant;
};

class NiFrustumPlanes {
public:
    void Set(const NiFrustum& frustum, const NiTransform& world);

private:
    enum Plane { kNear, kFar, kLeft, kRight, kTop, kBottom, kPlaneCount };
    NiPlane planes[kPlaneCount];
};

// src: PC_PDB_2019 0x141bab570
void NiFrustumPlanes::Set(const NiFrustum& kFrust, const NiTransform& kXform)
{
    NiPoint3 kPoint;
    const NiPoint3 kLoc = kXform.translate;
    NiPoint3 kDVector, kUVector, kRVector;
    kXform.rotate.GetCol(0, kDVector);
    kXform.rotate.GetCol(1, kUVector);
    kXform.rotate.GetCol(2, kRVector);

    SetPointOnAxis(kPoint, kDVector, kFrust.nearDist, kLoc);
    planes[kNear] = NiPlane(kDVector, kPoint);
    SetPointOnAxis(kPoint, kDVector, kFrust.farDist, kLoc);
    planes[kFar] = NiPlane(-kDVector, kPoint);
    if (kFrust.ortho) {
        SetPointOnAxis(kPoint, kRVector, kFrust.left, kLoc);
        planes[kLeft] = NiPlane(kRVector, kPoint);
        SetPointOnAxis(kPoint, kRVector, kFrust.right, kLoc);
        planes[kRight] = NiPlane(-kRVector, kPoint);
        SetPointOnAxis(kPoint, kUVector, kFrust.top, kLoc);
        planes[kTop] = NiPlane(-kUVector, kPoint);
        SetPointOnAxis(kPoint, kUVector, kFrust.bottom, kLoc);
        planes[kBottom] = NiPlane(kUVector, kPoint);
    } else {
        NiPoint3 kNormal;
        float invLength = 1.0f / sqrtf(kFrust.left * kFrust.left + 1.0f);
        float axial = kFrust.left * invLength;
        const NiPoint3 leftSide = kRVector * invLength;
        SetPointOnAxis(kNormal, kDVector, -axial, leftSide);
        planes[kLeft] = NiPlane(kNormal, kLoc);

        invLength = 1.0f / sqrtf(kFrust.right * kFrust.right + 1.0f);
        axial = kFrust.right * invLength;
        const NiPoint3 rightSide = kRVector * -invLength;
        SetPointOnAxis(kNormal, kDVector, axial, rightSide);
        planes[kRight] = NiPlane(kNormal, kLoc);

        invLength = 1.0f / sqrtf(kFrust.top * kFrust.top + 1.0f);
        axial = kFrust.top * invLength;
        const NiPoint3 topSide = kUVector * -invLength;
        SetPointOnAxis(kNormal, kDVector, axial, topSide);
        planes[kTop] = NiPlane(kNormal, kLoc);

        invLength = 1.0f / sqrtf(kFrust.bottom * kFrust.bottom + 1.0f);
        axial = kFrust.bottom * invLength;
        const NiPoint3 bottomSide = kUVector * invLength;
        SetPointOnAxis(kNormal, kDVector, -axial, bottomSide);
        planes[kBottom] = NiPlane(kNormal, kLoc);
    }
}

// @f4 0x142aeeff0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_NiFrustumPlanes;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_NiFrustumPlanes()
{
    float divisor = real_3f758559;
    float factor = real_3f800a31;
    ISQRT_ADDITIVE_CONSTANT_NiFrustumPlanes = factor / sqrtf(divisor);
}

// @f4 0x142aef010  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiFrustumPlanes;

void init_ISQRT_FACTOR_NiFrustumPlanes()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiFrustumPlanes = result;
}
