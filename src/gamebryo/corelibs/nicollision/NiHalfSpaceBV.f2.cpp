// Functions of gamebryo/corelibs/nicollision/NiHalfSpaceBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "NiTransform.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiStream.h"
#include "types/NiSphere.h"

// @f4 0x141bee5c0  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:30
struct PlaneComponents
{
    float x;
    float y;
    float z;
    float distance;
};

struct NormalizedPlaneStorage
{
    void* vtable;
    PlaneComponents plane;
};

// src: reasoned name; normalizes a plane's normal and scales its distance by the same length.
void NormalizePlaneComponents(NormalizedPlaneStorage* output, const PlaneComponents* input)
{
    float x = input->x;
    float y = input->y;
    float z = input->z;
    float distance = input->distance;
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 0.000001f) {
        float reciprocal = 1.0f / length;
        x *= reciprocal;
        y *= reciprocal;
        z *= reciprocal;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        length = 0.0f;
    }
    output->plane.x = x;
    output->plane.y = y;
    output->plane.z = z;
    output->plane.distance = distance / length;
}

// @f4 0x141bee7e0  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:48
namespace ns_NiHalfSpaceBV_operator_eq {
// src: modding community (NiPlane: normal and constant)
struct NiPlane {
    NiPoint3 normal;
    float constant;
};

// src: RTTI (.?AVNiHalfSpaceBV@@) and the modding community (Gamebryo NiBoundingVolume: Type() is slot 3, 5 is the
// half-space type)
class NiHalfSpaceBV {
public:
    virtual ~NiHalfSpaceBV();
    virtual void SaveBinary();
    virtual void Unk02();
    virtual int Type() const;

    NiPlane plane;  // 08
};

// src: modding community (NiBoundingVolume::operator==, slot 9, here NiHalfSpaceBV's) and RTTI. Equal when the other
// volume is a half space with the same plane.
bool IsEqual(NiHalfSpaceBV* bv, NiHalfSpaceBV* kABV)
{
    if (kABV->Type() != 5) {
        return false;
    }
    if (kABV->plane.normal.x != bv->plane.normal.x || kABV->plane.normal.y != bv->plane.normal.y ||
        kABV->plane.normal.z != bv->plane.normal.z || kABV->plane.constant != bv->plane.constant) {
        return false;
    }
    return true;
}
}   // namespace ns_NiHalfSpaceBV_operator_eq

// @f4 0x141bee870  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:88
namespace ns_NiHalfSpaceBV_HalfSpaceSphereTestIntersect {
// src: PC_PDB_2019 0x141bee870 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, constructors, Dot, the difference, operator-=)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, GetNormal, Distance)
class NiPlane
{
public:
    const NiPoint3& GetNormal() const { return m_kNormal; }
    // the signed distance of the point from the plane, positive on the side the normal points to
    float Distance(const NiPoint3& kPoint) const { return m_kNormal.Dot(kPoint) - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PDB 1.10.155 (members)
class NiSphere
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};


// src: PDB 1.10.155 (base, member, GetSphere, GetCenter)
class NiSphereBV : public NiBoundingVolume
{
public:
    const NiSphere& GetSphere() const { return m_kSphere; }
    const NiPoint3& GetCenter() const { return m_kSphere.m_kCenter; }

private:
    NiSphere m_kSphere;
};

// src: PDB 1.10.155 (base, members, HalfSpaceSphereTestIntersect and its parameters)
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    static bool HalfSpaceSphereTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                             const NiBoundingVolume& kABV1, const NiPoint3& kV1);

private:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

// Whether the sphere kABV1, moving at kV1, meets the half space kABV0, moving at kV0, within fTime: at once when it
// already touches the half space, otherwise when it moves towards the plane and reaches it in time.
bool NiHalfSpaceBV::HalfSpaceSphereTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                                 const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    const NiHalfSpaceBV& halfSpace = static_cast<const NiHalfSpaceBV&>(kABV0);
    const NiSphereBV& sphere = static_cast<const NiSphereBV&>(kABV1);
    const NiPlane& plane = halfSpace.m_kPlane;

    float signedDistance = plane.Distance(sphere.GetCenter());
    if (signedDistance >= -sphere.GetSphere().m_fRadius)
    {
        return true;
    }

    // in the plane's frame: the plane stands still and the sphere moves at the difference of the velocities
    NiPoint3 relativeVelocity = kV1 - kV0;
    float approach = plane.GetNormal().Dot(relativeVelocity);

    if (approach <= 0.0f)
    {
        return false;
    }

    return signedDistance + fTime * approach >= -sphere.GetSphere().m_fRadius;
}
}   // namespace ns_NiHalfSpaceBV_HalfSpaceSphereTestIntersect

// @f4 0x141bee970  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:121
namespace ns_NiHalfSpaceBV_HalfSpaceBoxTestIntersect {
// src: PC_PDB_2019 0x141bee970 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, constructors, Dot, the difference, operator-=)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, GetNormal, Distance)
class NiPlane
{
public:
    const NiPoint3& GetNormal() const { return m_kNormal; }
    // the signed distance of the point from the plane, positive on the side the normal points to
    float Distance(const NiPoint3& kPoint) const { return m_kNormal.Dot(kPoint) - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};



// src: PDB 1.10.155 (members)
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// src: PDB 1.10.155 (base, member, GetBox, GetCenter)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiBox& GetBox() const { return m_kBox; }
    const NiPoint3& GetCenter() const { return m_kBox.m_kCenter; }

private:
    NiBox m_kBox;
};

// src: PDB 1.10.155 (function name and parameter)
inline float NiAbs(float fValue)
{
    return fabsf(fValue);
}

// src: PDB 1.10.155 (base, members, HalfSpaceBoxTestIntersect and its parameters)
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    static bool HalfSpaceBoxTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                          const NiBoundingVolume& kABV1, const NiPoint3& kV1);

private:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

// Whether the box kABV1, moving at kV1, meets the half space kABV0, moving at kV0, within fTime. The box reaches as
// far towards the plane as the sum of its extents projected on the normal; it meets the half space at once when its
// centre is that close already, otherwise when it moves towards the plane and gets that close in time.
bool NiHalfSpaceBV::HalfSpaceBoxTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                              const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    const NiHalfSpaceBV& halfSpace = static_cast<const NiHalfSpaceBV&>(kABV0);
    const NiBoxBV& boxVolume = static_cast<const NiBoxBV&>(kABV1);
    const NiPlane& plane = halfSpace.m_kPlane;
    const NiBox& box = boxVolume.GetBox();

    float projected[3] = {box.m_afExtent[0] * plane.GetNormal().Dot(box.m_akAxis[0]),
                          box.m_afExtent[1] * plane.GetNormal().Dot(box.m_akAxis[1]),
                          box.m_afExtent[2] * plane.GetNormal().Dot(box.m_akAxis[2])};

    float reach = NiAbs(projected[0]) + NiAbs(projected[1]) + NiAbs(projected[2]);

    float signedDistance = plane.Distance(boxVolume.GetCenter());
    if (signedDistance >= -reach)
    {
        return true;
    }

    // in the plane's frame: the plane stands still and the box moves at the difference of the velocities
    NiPoint3 relativeVelocity = kV1 - kV0;
    float approach = plane.GetNormal().Dot(relativeVelocity);

    if (approach <= 0.0f)
    {
        return false;
    }

    return signedDistance + fTime * approach >= -reach;
}
}   // namespace ns_NiHalfSpaceBV_HalfSpaceBoxTestIntersect

// @f4 0x141beeb00  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:164
namespace ns_NiHalfSpaceBV_HalfSpaceCapsuleTestIntersect {
// src: PC_PDB_2019 0x141beeb00 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, constructors, Dot, the difference, operator-=)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, GetNormal, Distance)
class NiPlane
{
public:
    const NiPoint3& GetNormal() const { return m_kNormal; }
    // the signed distance of the point from the plane, positive on the side the normal points to
    float Distance(const NiPoint3& kPoint) const { return m_kNormal.Dot(kPoint) - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PDB 1.10.155 (members)
class NiSegment
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};

// src: PDB 1.10.155 (members)
class NiCapsule
{
public:
    NiSegment m_kSegment;
    float m_fRadius;
};

// src: PDB 1.10.155 (base, members, GetCapsule)
class NiCapsuleBV : public NiBoundingVolume
{
public:
    const NiCapsule& GetCapsule() const { return m_kCapsule; }

private:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;
};

// src: PDB 1.10.155 (base, members, HalfSpaceCapsuleTestIntersect and its parameters)
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    static bool HalfSpaceCapsuleTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                              const NiBoundingVolume& kABV1, const NiPoint3& kV1);

private:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

// Whether the capsule kABV1, moving at kV1, meets the half space kABV0, moving at kV0, within fTime: at once when
// either end of its segment already lies within its radius of the half space, otherwise when it moves towards the
// plane and one of the ends reaches it in time.
bool NiHalfSpaceBV::HalfSpaceCapsuleTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                                  const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    const NiHalfSpaceBV& halfSpace = static_cast<const NiHalfSpaceBV&>(kABV0);
    const NiCapsuleBV& capsule = static_cast<const NiCapsuleBV&>(kABV1);
    const NiPlane& plane = halfSpace.m_kPlane;
    const NiCapsule& shape = capsule.GetCapsule();

    float startDistance = plane.Distance(shape.m_kSegment.m_kOrigin);
    if (startDistance >= -shape.m_fRadius)
    {
        return true;
    }

    float endDistance = startDistance + plane.GetNormal().Dot(shape.m_kSegment.m_kDirection);
    if (endDistance >= -shape.m_fRadius)
    {
        return true;
    }

    // in the plane's frame: the plane stands still and the capsule moves at the difference of the velocities
    NiPoint3 relativeVelocity = kV1 - kV0;
    float approach = plane.GetNormal().Dot(relativeVelocity);

    if (approach <= 0.0f)
    {
        return false;
    }

    float reach = -(shape.m_fRadius + fTime * approach);
    return startDistance >= reach || endDistance >= reach;
}
}   // namespace ns_NiHalfSpaceBV_HalfSpaceCapsuleTestIntersect

// @f4 0x141bef1d0  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:370
namespace ns_NiHalfSpaceBV_HalfSpaceBoxFindIntersect {
struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}

    NiPoint3& operator=(const NiPoint3& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    NiPoint3& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    NiPoint3 operator*(float s) const
    {
        return NiPoint3(x * s, y * s, z * s);
    }

    float Dot(const NiPoint3& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
};

struct CollisionPlane
{
    NiPoint3 normal;
    float constant;
    float Distance(const NiPoint3& point) const { return normal.Dot(point) - constant; }
};

struct CollisionVolume
{
    virtual ~CollisionVolume();
};

struct CollisionHalfSpace : CollisionVolume
{
    CollisionPlane plane;
};

struct OrientedBox
{
    NiPoint3 center, axis[3];
    float extent[3];
};

struct CollisionBox : CollisionVolume
{
    OrientedBox bounds;
};

bool NiHalfSpaceBV_HalfSpaceBoxFindIntersect(float fTime, const CollisionHalfSpace& kABV0,
                   const NiPoint3& kV0, const CollisionBox& kABV1,
                   const NiPoint3& kV1, float& fIntrTime,
                   NiPoint3& kIntrPt, bool bCalcNormals,
                   NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    const CollisionPlane& surface = kABV0.plane;
    const OrientedBox& bounds = kABV1.bounds;
    const NiPoint3& center = bounds.center;
    float projection[3];
    for (int i = 0; i < 3; ++i)
        projection[i] = surface.normal.Dot(bounds.axis[i]) * bounds.extent[i];
    const float radius = fabsf(projection[0]) + fabsf(projection[1]) + fabsf(projection[2]);
    const float distance = surface.Distance(center);

    if (distance >= -radius) {
        fIntrTime = 0.0f;
        kIntrPt = surface.normal;
        kIntrPt *= -distance;
        kIntrPt += center;
        if (bCalcNormals) {
            kNormal1 = surface.normal;
            kNormal0 = kNormal1;
            kNormal0 *= -1.0f;
        }

        return true;
    }

    NiPoint3 relative;
    relative = kV1;
    relative -= kV0;
    const float speed = surface.normal.Dot(relative);
    if (speed <= 0.0f || distance + speed * fTime < -radius)
        return false;
    fIntrTime = (distance + radius) * (-1.0f / speed);
    kIntrPt = kV1;
    kIntrPt *= fIntrTime;
    kIntrPt += center;

    for (int i = 0; i < 3; ++i) {
        if (fabsf(projection[i]) > 0.001f) {
            if (projection[i] > 0.0f)
                kIntrPt += bounds.axis[i] * bounds.extent[i];
            else
                kIntrPt -= bounds.axis[i] * bounds.extent[i];
        }

    }
    if (bCalcNormals) {
        kNormal0 = surface.normal;
        kNormal0 *= -1.0f;
        kNormal1 = kIntrPt;
        kNormal1 -= center;
    }

    return true;
}
}   // namespace ns_NiHalfSpaceBV_HalfSpaceBoxFindIntersect

// @f4 0x141befda0  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:637
namespace ns_NiHalfSpaceBV_HalfSpaceHalfSpaceFindIntersect {
struct CollisionVector
{
    float x, y, z;
    CollisionVector() {}
    CollisionVector(float a, float b, float c) : x(a), y(b), z(c) {}

    CollisionVector& operator=(const CollisionVector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    CollisionVector& operator+=(const CollisionVector& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    CollisionVector& operator-=(const CollisionVector& v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    CollisionVector& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    CollisionVector operator*(float s) const
    {
        CollisionVector scaled;
        scaled = *this;
        scaled *= s;
        return scaled;
    }

    float Dot(const CollisionVector& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
};

struct CollisionPlane
{
    CollisionVector normal;
    float constant;
    float Distance(const CollisionVector& point) const { return normal.Dot(point) - constant; }
};

struct CollisionVolume
{
    virtual ~CollisionVolume();
};

struct CollisionHalfSpace : CollisionVolume
{
    CollisionPlane plane;
};

// src: reasoned from the moving half-space intersection and contact equations
bool FindHalfSpaceHalfSpaceContact(float fTime, const CollisionHalfSpace& kABV0,
                                   const CollisionVector& kV0, const CollisionHalfSpace& kABV1,
                                   const CollisionVector& kV1, float& fIntrTime,
                                   CollisionVector& kIntrPt, bool bCalcNormals,
                                   CollisionVector& kNormal0, CollisionVector& kNormal1)
{
    const CollisionPlane& a = kABV0.plane;
    const CollisionPlane& b = kABV1.plane;
    float dot = a.normal.Dot(b.normal);
    if (dot > -0.999999f) {
        float inverse = 1.0f / (1.0f - dot * dot);
        float weightA = (a.constant - dot * b.constant) * inverse;
        float weightB = (b.constant - dot * a.constant) * inverse;
        fIntrTime = 0.0f;
        kIntrPt = a.normal;
        kIntrPt *= weightA;
        kIntrPt += b.normal * weightB;
        if (bCalcNormals) {
            kNormal0 = a.normal;
            kNormal0 *= -1.0f;
            kNormal1 = b.normal;
            kNormal1 *= -1.0f;
        }
        return true;
    }
    if (a.constant <= -b.constant) {
        fIntrTime = 0.0f;
        float separation = a.constant - b.constant;
        kIntrPt = a.normal;
        kIntrPt *= separation;
        if (bCalcNormals) {
            kNormal1 = a.normal;
            kNormal0 = b.normal;
        }
        return true;
    }
    CollisionVector relative;
    relative = kV1;
    relative -= kV0;
    float speed = a.normal.Dot(relative);
    if (speed <= 0.0f || a.constant > fTime * speed - b.constant)
        return false;
    fIntrTime = (a.constant + b.constant) / speed;
    kIntrPt = kV0;
    kIntrPt *= fIntrTime;
    kIntrPt += a.normal * a.constant;
    if (bCalcNormals) {
        kNormal1 = a.normal;
        kNormal0 = b.normal;
    }
    return true;
}
}   // namespace ns_NiHalfSpaceBV_HalfSpaceHalfSpaceFindIntersect

// @f4 0x141bf0150  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:745
namespace ns_NiHalfSpaceBV_HalfSpaceTriFindIntersect {
struct CollisionVector
{
    float x, y, z;
    CollisionVector() {}
    CollisionVector(float a, float b, float c) : x(a), y(b), z(c) {}

    CollisionVector& operator=(const CollisionVector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    CollisionVector& operator+=(const CollisionVector& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    CollisionVector& operator-=(const CollisionVector& v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    CollisionVector& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    float Dot(const CollisionVector& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
};

struct CollisionPlane
{
    CollisionVector normal;
    float constant;
    float Distance(const CollisionVector& point) const { return normal.Dot(point) - constant; }
};

struct CollisionVolume
{
    virtual ~CollisionVolume();
};

struct CollisionHalfSpace : CollisionVolume
{
    CollisionPlane plane;
};


// src: reasoned from the half-space and moving triangle contact test
bool FindHalfSpaceTriangleContact(float fTime, const CollisionHalfSpace& kABV0,
                                  const CollisionVector& kV0, const CollisionVector& kVert0,
                                  const CollisionVector& kVert1, const CollisionVector& kVert2,
                                  const CollisionVector& kV1, float& fIntrTime,
                                  CollisionVector& kIntrPt, bool bCalcNormals,
                                  CollisionVector& kNormal0, CollisionVector& kNormal1)
{
    const CollisionPlane& plane = kABV0.plane;
    float distanceA = plane.Distance(kVert0);
    if (distanceA >= 0.0f) {
        fIntrTime = 0.0f;
        kIntrPt = kVert0;
        if (bCalcNormals) {
            kNormal1 = plane.normal;
            kNormal0 = kNormal1;
            kNormal0 *= -1.0f;
        }
        return true;
    }
    float distanceB = plane.Distance(kVert1);
    if (distanceB >= 0.0f) {
        fIntrTime = 0.0f;
        kIntrPt = kVert1;
        if (bCalcNormals) {
            kNormal1 = plane.normal;
            kNormal0 = kNormal1;
            kNormal0 *= -1.0f;
        }
        return true;
    }
    float distanceC = plane.Distance(kVert2);
    if (distanceC >= 0.0f) {
        fIntrTime = 0.0f;
        kIntrPt = kVert2;
        if (bCalcNormals) {
            kNormal1 = plane.normal;
            kNormal0 = kNormal1;
            kNormal0 *= -1.0f;
        }
        return true;
    }

    CollisionVector relative;
    relative = kV1;
    relative -= kV0;
    float speed = plane.normal.Dot(relative);
    if (speed <= 0.0f)
        return false;
    float threshold = -(speed * fTime);
    if (distanceA < threshold && distanceB < threshold && distanceC < threshold)
        return false;

    if (distanceA >= distanceB) {
        if (distanceA >= distanceC) {
            fIntrTime = -distanceA / speed;
            kIntrPt = kV1;
            kIntrPt *= fTime;
            kIntrPt += kVert0;
        } else {
            fIntrTime = -distanceC / speed;
            kIntrPt = kV1;
            kIntrPt *= fTime;
            kIntrPt += kVert2;
        }
    } else if (distanceB >= distanceC) {
        fIntrTime = -distanceB / speed;
        kIntrPt = kV1;
        kIntrPt *= fTime;
        kIntrPt += kVert1;
    } else {
        fIntrTime = -distanceC / speed;
        kIntrPt = kV1;
        kIntrPt *= fTime;
        kIntrPt += kVert2;
    }
    if (bCalcNormals) {
        kNormal1 = plane.normal;
        kNormal0 = kNormal1;
        kNormal0 *= -1.0f;
    }
    return true;
}
}   // namespace ns_NiHalfSpaceBV_HalfSpaceTriFindIntersect
