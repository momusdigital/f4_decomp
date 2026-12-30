// Functions of gamebryo/corelibs/nicollision/NiBoxBV in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <float.h>
#include "NiPoint3.h"
#include "shared/Vector3.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiBox.h"
#include "types/NiStream.h"

// @f4 0x141be2b10  gamebryo/corelibs/nicollision/NiBoxBV.cpp:85
namespace ns_NiBoxBV_BoxSphereTestIntersect {
// A box with a center, three unit axes and the half extent along each axis.
struct NiBox {
    Vector3 center;   // 00
    Vector3 axes[3];  // 0C
    float extents[3]; // 30
};

struct BoxShape {
    void* unk00;      // 00
    NiBox box;  // 08
};

struct Sphere {
    Vector3 center;  // 00
    float radius;    // 0C
};

struct SphereShape {
    void* unk00;    // 00
    Sphere sphere;  // 08
};

// A segment from origin to origin + direction.
struct Segment {
    Vector3 origin;
    Vector3 direction;
};

// The zero vector.
extern Vector3 NiPoint3_ZERO;

// Squared distance from a point to a box; also returns the closest point's box coordinates.
float NiSqrDistance_Compute_NiPoint3_NiBox(const Vector3* point, const NiBox* box, float* boxU, float* boxV, float* boxW);
// Squared distance from a segment to a box; also returns the segment parameter and the box coordinates.
float NiSqrDistance_Compute_NiSegment_NiBox(const Segment* segment, const NiBox* box, float* segmentT, float* boxU, float* boxV,
                    float* boxW);

// Tests a sphere against a box: true when the sphere's center lies inside the box, or when the sphere, moved by
// fraction of the motion from start to end, passes within its radius of the box.
bool NiBoxBV_BoxSphereTestIntersect(float fTime, BoxShape* boxShape, const Vector3* kV0, SphereShape* sphereShape,
                   const Vector3* kV1)
{
    float centerX = sphereShape->sphere.center.x;
    float centerY = sphereShape->sphere.center.y;
    float centerZ = sphereShape->sphere.center.z;
    float dx = centerX - boxShape->box.center.x;
    float dy = centerY - boxShape->box.center.y;
    float dz = centerZ - boxShape->box.center.z;
    // Inside when the offset from the box center projects within the half extent on every axis.
    const NiBox* box = &boxShape->box;
    if (fabsf(dx * box->axes[0].x + dy * box->axes[0].y + dz * box->axes[0].z) <= box->extents[0] &&
        fabsf(dx * box->axes[1].x + dy * box->axes[1].y + dz * box->axes[1].z) <= box->extents[1] &&
        fabsf(dx * box->axes[2].x + dy * box->axes[2].y + dz * box->axes[2].z) <= box->extents[2]) {
        return true;
    }

    // Otherwise compare the squared distance from the box to the center (when not moving) or to the swept segment.
    float fR0;
    float boxV;
    float boxW;
    float distanceSquared;
    float motionX = kV1->x - kV0->x;
    float motionY = kV1->y - kV0->y;
    float motionZ = kV1->z - kV0->z;
    if (motionX == NiPoint3_ZERO.x && motionY == NiPoint3_ZERO.y && motionZ == NiPoint3_ZERO.z) {
        distanceSquared = NiSqrDistance_Compute_NiPoint3_NiBox(&sphereShape->sphere.center, box, &fR0, &boxV, &boxW);
    } else {
        Segment kSeg;
        kSeg.origin.x = centerX;
        kSeg.origin.y = centerY;
        kSeg.origin.z = centerZ;
        kSeg.direction.x = motionX * fTime;
        kSeg.direction.y = motionY * fTime;
        kSeg.direction.z = motionZ * fTime;
        float fS;
        distanceSquared = NiSqrDistance_Compute_NiSegment_NiBox(&kSeg, box, &fS, &fR0, &boxV, &boxW);
    }
    float radius = sphereShape->sphere.radius;
    return radius * radius >= distanceSquared;
}
}   // namespace ns_NiBoxBV_BoxSphereTestIntersect

// @f4 0x141be2d00  gamebryo/corelibs/nicollision/NiBoxBV.cpp:147
namespace ns_NiBoxBV_BoxBoxTestIntersect {
// src: PDB 1.10.155 (function name, parameter name)
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// src: PDB 1.10.155 (members, copy constructor, assignment, compound operators, Dot, Cross)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }

    NiPoint3 Cross(const NiPoint3& other) const
    {
        return NiPoint3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
};

// src: PDB 1.10.155 (members)
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};


// src: PC_PDB_2019 0x141be2d00 (class and function names)
// src: PDB 1.10.155 (base, member, accessors, parameter names)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiPoint3& GetCenter() const { return m_kBox.m_kCenter; }
    const NiPoint3* GetAxes() const { return m_kBox.m_akAxis; }
    const float* GetExtents() const { return m_kBox.m_afExtent; }

    static bool BoxBoxTestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
        const NiBoundingVolume& kBV1, const NiPoint3& kV1);

    NiBox m_kBox;
};

// Do two oriented boxes touch at any time from now to fTime, each moving with its own velocity? False as soon as
// one axis separates them over the whole time, true when none does.
bool NiBoxBV::BoxBoxTestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
    const NiBoundingVolume& kBV1, const NiPoint3& kV1)
{
    const NiBoxBV& box0 = static_cast<const NiBoxBV&>(kBV0);
    const NiBoxBV& box1 = static_cast<const NiBoxBV&>(kBV1);

    const NiPoint3* axes0 = box0.GetAxes();
    const NiPoint3* axes1 = box1.GetAxes();
    const float* extent0 = box0.GetExtents();
    const float* extent1 = box1.GetExtents();

    NiPoint3 relativeVelocity;      // of the second box, seen from the first
    NiPoint3 startOffset;           // from the first centre to the second, now
    NiPoint3 endOffset;             // the same at fTime
    float axisDot[3][3];            // each axis of the first box with each axis of the second
    float absAxisDot[3][3];
    float startAlong[3];            // the start offset along each axis of the first box
    float endAlong[3];              // the end offset along each axis of the first box
    float radius0;
    float radius1;
    float distance;
    float reach;

    relativeVelocity = kV1;
    relativeVelocity -= kV0;
    startOffset = box1.GetCenter();
    startOffset -= box0.GetCenter();
    endOffset = relativeVelocity;
    endOffset *= fTime;
    endOffset += startOffset;

    // The first box's first axis.
    axisDot[0][0] = axes0[0].Dot(axes1[0]);
    axisDot[0][1] = axes0[0].Dot(axes1[1]);
    axisDot[0][2] = axes0[0].Dot(axes1[2]);
    startAlong[0] = axes0[0].Dot(startOffset);
    endAlong[0] = axes0[0].Dot(endOffset);
    absAxisDot[0][0] = NiAbs(axisDot[0][0]);
    absAxisDot[0][1] = NiAbs(axisDot[0][1]);
    absAxisDot[0][2] = NiAbs(axisDot[0][2]);
    radius1 = (extent1[0] * absAxisDot[0][0]) + (extent1[1] * absAxisDot[0][1]) + (extent1[2] * absAxisDot[0][2]);
    reach = extent0[0] + radius1;
    if (startAlong[0] > reach)
    {
        if (endAlong[0] > reach)
            return false;
    }
    else if (startAlong[0] < -reach)
    {
        if (endAlong[0] < -reach)
            return false;
    }

    // The first box's second axis.
    axisDot[1][0] = axes0[1].Dot(axes1[0]);
    axisDot[1][1] = axes0[1].Dot(axes1[1]);
    axisDot[1][2] = axes0[1].Dot(axes1[2]);
    startAlong[1] = axes0[1].Dot(startOffset);
    endAlong[1] = axes0[1].Dot(endOffset);
    absAxisDot[1][0] = NiAbs(axisDot[1][0]);
    absAxisDot[1][1] = NiAbs(axisDot[1][1]);
    absAxisDot[1][2] = NiAbs(axisDot[1][2]);
    radius1 = (extent1[0] * absAxisDot[1][0]) + (extent1[1] * absAxisDot[1][1]) + (extent1[2] * absAxisDot[1][2]);
    reach = extent0[1] + radius1;
    if (startAlong[1] > reach)
    {
        if (endAlong[1] > reach)
            return false;
    }
    else if (startAlong[1] < -reach)
    {
        if (endAlong[1] < -reach)
            return false;
    }

    // The first box's third axis.
    axisDot[2][0] = axes0[2].Dot(axes1[0]);
    axisDot[2][1] = axes0[2].Dot(axes1[1]);
    axisDot[2][2] = axes0[2].Dot(axes1[2]);
    startAlong[2] = axes0[2].Dot(startOffset);
    endAlong[2] = axes0[2].Dot(endOffset);
    absAxisDot[2][0] = NiAbs(axisDot[2][0]);
    absAxisDot[2][1] = NiAbs(axisDot[2][1]);
    absAxisDot[2][2] = NiAbs(axisDot[2][2]);
    radius1 = (extent1[0] * absAxisDot[2][0]) + (extent1[1] * absAxisDot[2][1]) + (extent1[2] * absAxisDot[2][2]);
    reach = extent0[2] + radius1;
    if (startAlong[2] > reach)
    {
        if (endAlong[2] > reach)
            return false;
    }
    else if (startAlong[2] < -reach)
    {
        if (endAlong[2] < -reach)
            return false;
    }

    // The second box's first axis. The end distance is only worked out when the start distance is outside.
    radius0 = (extent0[0] * absAxisDot[0][0]) + (extent0[1] * absAxisDot[1][0]) + (extent0[2] * absAxisDot[2][0]);
    distance = axes1[0].Dot(startOffset);
    reach = radius0 + extent1[0];
    if (distance > reach)
    {
        if (axes1[0].Dot(endOffset) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if (axes1[0].Dot(endOffset) < -reach)
            return false;
    }

    // The second box's second axis.
    radius0 = (extent0[0] * absAxisDot[0][1]) + (extent0[1] * absAxisDot[1][1]) + (extent0[2] * absAxisDot[2][1]);
    distance = axes1[1].Dot(startOffset);
    reach = radius0 + extent1[1];
    if (distance > reach)
    {
        if (axes1[1].Dot(endOffset) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if (axes1[1].Dot(endOffset) < -reach)
            return false;
    }

    // The second box's third axis.
    radius0 = (extent0[0] * absAxisDot[0][2]) + (extent0[1] * absAxisDot[1][2]) + (extent0[2] * absAxisDot[2][2]);
    distance = axes1[2].Dot(startOffset);
    reach = radius0 + extent1[2];
    if (distance > reach)
    {
        if (axes1[2].Dot(endOffset) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if (axes1[2].Dot(endOffset) < -reach)
            return false;
    }

    // The nine cross products of one axis from each box.
    // First axis of the first box with the first axis of the second.
    radius0 = (extent0[1] * absAxisDot[2][0]) + (extent0[2] * absAxisDot[1][0]);
    radius1 = (extent1[1] * absAxisDot[0][2]) + (extent1[2] * absAxisDot[0][1]);
    distance = (startAlong[2] * axisDot[1][0]) - (startAlong[1] * axisDot[2][0]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[2] * axisDot[1][0]) - (endAlong[1] * axisDot[2][0]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[2] * axisDot[1][0]) - (endAlong[1] * axisDot[2][0]) < -reach)
            return false;
    }

    // First with second.
    radius0 = (extent0[1] * absAxisDot[2][1]) + (extent0[2] * absAxisDot[1][1]);
    radius1 = (extent1[0] * absAxisDot[0][2]) + (extent1[2] * absAxisDot[0][0]);
    distance = (startAlong[2] * axisDot[1][1]) - (startAlong[1] * axisDot[2][1]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[2] * axisDot[1][1]) - (endAlong[1] * axisDot[2][1]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[2] * axisDot[1][1]) - (endAlong[1] * axisDot[2][1]) < -reach)
            return false;
    }

    // First with third.
    radius0 = (extent0[1] * absAxisDot[2][2]) + (extent0[2] * absAxisDot[1][2]);
    radius1 = (extent1[0] * absAxisDot[0][1]) + (extent1[1] * absAxisDot[0][0]);
    distance = (startAlong[2] * axisDot[1][2]) - (startAlong[1] * axisDot[2][2]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[2] * axisDot[1][2]) - (endAlong[1] * axisDot[2][2]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[2] * axisDot[1][2]) - (endAlong[1] * axisDot[2][2]) < -reach)
            return false;
    }

    // Second with first.
    radius0 = (extent0[0] * absAxisDot[2][0]) + (extent0[2] * absAxisDot[0][0]);
    radius1 = (extent1[1] * absAxisDot[1][2]) + (extent1[2] * absAxisDot[1][1]);
    distance = (startAlong[0] * axisDot[2][0]) - (startAlong[2] * axisDot[0][0]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[0] * axisDot[2][0]) - (endAlong[2] * axisDot[0][0]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[0] * axisDot[2][0]) - (endAlong[2] * axisDot[0][0]) < -reach)
            return false;
    }

    // Second with second.
    radius0 = (extent0[0] * absAxisDot[2][1]) + (extent0[2] * absAxisDot[0][1]);
    radius1 = (extent1[0] * absAxisDot[1][2]) + (extent1[2] * absAxisDot[1][0]);
    distance = (startAlong[0] * axisDot[2][1]) - (startAlong[2] * axisDot[0][1]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[0] * axisDot[2][1]) - (endAlong[2] * axisDot[0][1]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[0] * axisDot[2][1]) - (endAlong[2] * axisDot[0][1]) < -reach)
            return false;
    }

    // Second with third.
    radius0 = (extent0[0] * absAxisDot[2][2]) + (extent0[2] * absAxisDot[0][2]);
    radius1 = (extent1[0] * absAxisDot[1][1]) + (extent1[1] * absAxisDot[1][0]);
    distance = (startAlong[0] * axisDot[2][2]) - (startAlong[2] * axisDot[0][2]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[0] * axisDot[2][2]) - (endAlong[2] * axisDot[0][2]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[0] * axisDot[2][2]) - (endAlong[2] * axisDot[0][2]) < -reach)
            return false;
    }

    // Third with first.
    radius0 = (extent0[0] * absAxisDot[1][0]) + (extent0[1] * absAxisDot[0][0]);
    radius1 = (extent1[1] * absAxisDot[2][2]) + (extent1[2] * absAxisDot[2][1]);
    distance = (startAlong[1] * axisDot[0][0]) - (startAlong[0] * axisDot[1][0]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[1] * axisDot[0][0]) - (endAlong[0] * axisDot[1][0]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[1] * axisDot[0][0]) - (endAlong[0] * axisDot[1][0]) < -reach)
            return false;
    }

    // Third with second.
    radius0 = (extent0[0] * absAxisDot[1][1]) + (extent0[1] * absAxisDot[0][1]);
    radius1 = (extent1[0] * absAxisDot[2][2]) + (extent1[2] * absAxisDot[2][0]);
    distance = (startAlong[1] * axisDot[0][1]) - (startAlong[0] * axisDot[1][1]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[1] * axisDot[0][1]) - (endAlong[0] * axisDot[1][1]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[1] * axisDot[0][1]) - (endAlong[0] * axisDot[1][1]) < -reach)
            return false;
    }

    // Third with third.
    radius0 = (extent0[0] * absAxisDot[1][2]) + (extent0[1] * absAxisDot[0][2]);
    radius1 = (extent1[0] * absAxisDot[2][1]) + (extent1[1] * absAxisDot[2][0]);
    distance = (startAlong[1] * axisDot[0][2]) - (startAlong[0] * axisDot[1][2]);
    reach = radius0 + radius1;
    if (distance > reach)
    {
        if ((endAlong[1] * axisDot[0][2]) - (endAlong[0] * axisDot[1][2]) > reach)
            return false;
    }
    else if (distance < -reach)
    {
        if ((endAlong[1] * axisDot[0][2]) - (endAlong[0] * axisDot[1][2]) < -reach)
            return false;
    }

    // No fixed axis separates the boxes. Seen along the relative motion they can still pass beside each other,
    // so test the six axes made of the velocity crossed with each box axis.
    NiPoint3 velocityCrossOffset = relativeVelocity.Cross(startOffset);
    float velocityAlong0[3], velocityAlong1[3];

    // The velocity crossed with the first box's first axis.
    velocityAlong0[1] = relativeVelocity.Dot(axes0[1]);
    velocityAlong0[2] = relativeVelocity.Dot(axes0[2]);
    distance = NiAbs(axes0[0].Dot(velocityCrossOffset));
    radius0 = extent0[1] * NiAbs(velocityAlong0[2]) + extent0[2] * NiAbs(velocityAlong0[1]);
    radius1 = extent1[0] * NiAbs(axisDot[1][0] * velocityAlong0[2] - axisDot[2][0] * velocityAlong0[1]) +
        extent1[1] * NiAbs(axisDot[1][1] * velocityAlong0[2] - axisDot[2][1] * velocityAlong0[1]) +
        extent1[2] * NiAbs(axisDot[1][2] * velocityAlong0[2] - axisDot[2][2] * velocityAlong0[1]);
    reach = radius0 + radius1;
    if (distance > reach)
        return false;

    // With the first box's second axis.
    velocityAlong0[0] = relativeVelocity.Dot(axes0[0]);
    distance = NiAbs(axes0[1].Dot(velocityCrossOffset));
    radius0 = extent0[2] * NiAbs(velocityAlong0[0]) + extent0[0] * NiAbs(velocityAlong0[2]);
    radius1 = extent1[0] * NiAbs(axisDot[2][0] * velocityAlong0[0] - axisDot[0][0] * velocityAlong0[2]) +
        extent1[1] * NiAbs(axisDot[2][1] * velocityAlong0[0] - axisDot[0][1] * velocityAlong0[2]) +
        extent1[2] * NiAbs(axisDot[2][2] * velocityAlong0[0] - axisDot[0][2] * velocityAlong0[2]);
    reach = radius0 + radius1;
    if (distance > reach)
        return false;

    // With the first box's third axis.
    distance = NiAbs(axes0[2].Dot(velocityCrossOffset));
    radius0 = extent0[0] * NiAbs(velocityAlong0[1]) + extent0[1] * NiAbs(velocityAlong0[0]);
    radius1 = extent1[0] * NiAbs(axisDot[0][0] * velocityAlong0[1] - axisDot[1][0] * velocityAlong0[0]) +
        extent1[1] * NiAbs(axisDot[0][1] * velocityAlong0[1] - axisDot[1][1] * velocityAlong0[0]) +
        extent1[2] * NiAbs(axisDot[0][2] * velocityAlong0[1] - axisDot[1][2] * velocityAlong0[0]);
    reach = radius0 + radius1;
    if (distance > reach)
        return false;

    // With the second box's first axis.
    velocityAlong1[1] = relativeVelocity.Dot(axes1[1]);
    velocityAlong1[2] = relativeVelocity.Dot(axes1[2]);
    distance = NiAbs(axes1[0].Dot(velocityCrossOffset));
    radius0 = extent0[0] * NiAbs(axisDot[0][1] * velocityAlong1[2] - axisDot[0][2] * velocityAlong1[1]) +
        extent0[1] * NiAbs(axisDot[1][1] * velocityAlong1[2] - axisDot[1][2] * velocityAlong1[1]) +
        extent0[2] * NiAbs(axisDot[2][1] * velocityAlong1[2] - axisDot[2][2] * velocityAlong1[1]);
    radius1 = extent1[1] * NiAbs(velocityAlong1[2]) + extent1[2] * NiAbs(velocityAlong1[1]);
    reach = radius0 + radius1;
    if (distance > reach)
        return false;

    // With the second box's second axis.
    velocityAlong1[0] = relativeVelocity.Dot(axes1[0]);
    distance = NiAbs(axes1[1].Dot(velocityCrossOffset));
    radius0 = extent0[0] * NiAbs(axisDot[0][2] * velocityAlong1[0] - axisDot[0][0] * velocityAlong1[2]) +
        extent0[1] * NiAbs(axisDot[1][2] * velocityAlong1[0] - axisDot[1][0] * velocityAlong1[2]) +
        extent0[2] * NiAbs(axisDot[2][2] * velocityAlong1[0] - axisDot[2][0] * velocityAlong1[2]);
    radius1 = extent1[2] * NiAbs(velocityAlong1[0]) + extent1[0] * NiAbs(velocityAlong1[2]);
    reach = radius0 + radius1;
    if (distance > reach)
        return false;

    // With the second box's third axis.
    distance = NiAbs(axes1[2].Dot(velocityCrossOffset));
    radius0 = extent0[0] * NiAbs(axisDot[0][0] * velocityAlong1[1] - axisDot[0][1] * velocityAlong1[0]) +
        extent0[1] * NiAbs(axisDot[1][0] * velocityAlong1[1] - axisDot[1][1] * velocityAlong1[0]) +
        extent0[2] * NiAbs(axisDot[2][0] * velocityAlong1[1] - axisDot[2][1] * velocityAlong1[0]);
    radius1 = extent1[0] * NiAbs(velocityAlong1[1]) + extent1[1] * NiAbs(velocityAlong1[0]);
    reach = radius0 + radius1;
    if (distance > reach)
        return false;

    return true;
}
}   // namespace ns_NiBoxBV_BoxBoxTestIntersect

// @f4 0x141be40f0  gamebryo/corelibs/nicollision/NiBoxBV.cpp:533
namespace ns_NiBoxBV_BoxCapsuleTestIntersect {
extern float real_38d1b717;
extern float real_3a83126f;

static inline float AbsValue(float value)
{
    return value < 0.0f ? -value : value;
}

// src: PDB 1.10.155
struct NiBoxBV {
    void* vtable;
    float centerX;
    float centerY;
    float centerZ;
    float axis0X;
    float axis0Y;
    float axis0Z;
    float axis1X;
    float axis1Y;
    float axis1Z;
    float axis2X;
    float axis2Y;
    float axis2Z;
    float extent0;
    float extent1;
    float extent2;
};

// src: PDB 1.10.155
struct NiCapsuleBV {
    void* vtable;
    float centerX;
    float centerY;
    float centerZ;
};

struct Intersector {
    unsigned char opaque[0x60];
};

void NiBoxCapsuleIntersector_ctor(Intersector* intersector, NiBoxBV* box,
                   NiCapsuleBV* capsule, float fTime, float f0, float f1,
                   unsigned int flags);
void NiIntersector_Test(Intersector* intersector, void* pointA, void* pointB);
int NiIntersector_GetIntersectionType(Intersector* intersector);
void NiIntersector_dtor(Intersector* intersector);

bool NiBoxBV_BoxCapsuleTestIntersect(float fTime, NiBoxBV* kBV0, void* kV0,
                   NiCapsuleBV* kBV1, void* kV1)
{
    float dx = kBV1->centerX - kBV0->centerX;
    float dy = kBV1->centerY - kBV0->centerY;
    float dz = kBV1->centerZ - kBV0->centerZ;

    if (AbsValue(dy * kBV0->axis0Y + dx * kBV0->axis0X + dz * kBV0->axis0Z) <= kBV0->extent0 &&
        AbsValue(dy * kBV0->axis1Y + dx * kBV0->axis1X + dz * kBV0->axis1Z) <= kBV0->extent1 &&
        AbsValue(dy * kBV0->axis2Y + dx * kBV0->axis2X + dz * kBV0->axis2Z) <= kBV0->extent2)
    {
        return true;
    }

    Intersector kIntersector;
    NiBoxCapsuleIntersector_ctor(&kIntersector, kBV0, kBV1, fTime, real_3a83126f, real_38d1b717, 0x20);
    NiIntersector_Test(&kIntersector, kV0, kV1);
    bool result = NiIntersector_GetIntersectionType(&kIntersector) == 3 || NiIntersector_GetIntersectionType(&kIntersector) == 2;
    NiIntersector_dtor(&kIntersector);
    return result;
}
}   // namespace ns_NiBoxBV_BoxCapsuleTestIntersect

// @f4 0x141be4250  gamebryo/corelibs/nicollision/NiBoxBV.cpp:568
namespace ns_NiBoxBV_BoxTriTestIntersect {
// src: PDB 1.10.155 (function name, parameter name)
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// src: PDB 1.10.155 (members, copy constructor, assignment, compound operators, Dot, Cross)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }

    NiPoint3 Cross(const NiPoint3& other) const
    {
        return NiPoint3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
};

// src: PDB 1.10.155 (members)
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};


// src: PC_PDB_2019 0x141be4250 (class and function names)
// src: PDB 1.10.155 (base, member, accessors, parameter names)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiPoint3& GetCenter() const { return m_kBox.m_kCenter; }
    const NiPoint3* GetAxes() const { return m_kBox.m_akAxis; }
    const float* GetExtents() const { return m_kBox.m_afExtent; }

    static bool BoxTriTestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1);

    NiBox m_kBox;
};

// The tests are the library's test macros expanded in full, written with our own names: every parenthesis and
// block is the expansion's.

// Does the oriented box meet the triangle at any time from now to fTime, each moving with its own velocity? The
// box is held still and the triangle moves at the difference of the velocities; false as soon as one of the
// thirteen axes (the triangle's normal, the box's three axes, and each box axis crossed with each triangle edge)
// separates them over the whole time, true when none does.
bool NiBoxBV::BoxTriTestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
    const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1)
{
    const NiBoxBV& box = static_cast<const NiBoxBV&>(kBV0);

    const NiPoint3* axes = box.GetAxes();
    const float* extents = box.GetExtents();

    // the triangle's velocity as seen from the box
    NiPoint3 relativeVelocity = kV1;
    relativeVelocity -= kV0;

    // two edges from the first corner, their normal, and the first corner seen from the box's centre
    NiPoint3 offset;
    NiPoint3 edges[2];
    NiPoint3 normal;
    edges[0] = kVert1;
    edges[0] -= kVert0;
    edges[1] = kVert2;
    edges[1] -= kVert0;
    normal = edges[0].Cross(edges[1]);
    offset = kVert0;
    offset -= box.GetCenter();

    // the triangle's normal
    float axis0Normal = axes[0].Dot(normal);
    float axis1Normal = axes[1].Dot(normal);
    float axis2Normal = axes[2].Dot(normal);
    float radius = NiAbs(extents[0] * axis0Normal) + NiAbs(extents[1] * axis1Normal) + NiAbs(extents[2] * axis2Normal);
    float normalOffset = normal.Dot(offset);
    {
        if ((normalOffset) > (radius))
        {
            if ((normalOffset) + ((fTime) * (normal).Dot(relativeVelocity)) > (radius))
                return false;
        }
        else if ((normalOffset) < -(radius))
        {
            if ((normalOffset) + ((fTime) * (normal).Dot(relativeVelocity)) < -(radius))
                return false;
        }
    }

    // the box's axis 0
    float axis0Offset = axes[0].Dot(offset);
    float axis0Edge0 = axes[0].Dot(edges[0]);
    float axis0Edge1 = axes[0].Dot(edges[1]);
    float axis0Velocity = axes[0].Dot(relativeVelocity);
    {
        if ((axis0Offset) > (extents[0]))
        {
            float lowest;
            if ((axis0Edge0) > 0.0f)
            {
                if ((axis0Edge1) >= 0.0f)
                {
                    if ((axis0Offset) + ((fTime) * (axis0Velocity)) > (extents[0]))
                        return false;
                }
                else
                {
                    lowest = (axis0Offset) + (axis0Edge1);
                    if ((lowest > (extents[0])) && (lowest + ((fTime) * (axis0Velocity)) > (extents[0])))
                        return false;
                }
            }
            else if ((axis0Edge1) <= (axis0Edge0))
            {
                lowest = (axis0Offset) + (axis0Edge1);
                if ((lowest > (extents[0])) && (lowest + ((fTime) * (axis0Velocity)) > (extents[0])))
                    return false;
            }
            else
            {
                lowest = (axis0Offset) + (axis0Edge0);
                if ((lowest > (extents[0])) && (lowest + ((fTime) * (axis0Velocity)) > (extents[0])))
                    return false;
            }
        }
        else if ((axis0Offset) < -(extents[0]))
        {
            float highest;
            if ((axis0Edge0) <= 0.0f)
            {
                if ((axis0Edge1) <= 0.0f)
                {
                    if ((axis0Offset) + ((fTime) * (axis0Velocity)) < -(extents[0]))
                        return false;
                }
                else
                {
                    highest = (axis0Offset) + (axis0Edge1);
                    if ((highest < -(extents[0])) && (highest + ((fTime) * (axis0Velocity)) < -(extents[0])))
                        return false;
                }
            }
            else if ((axis0Edge1) >= (axis0Edge0))
            {
                highest = (axis0Offset) + (axis0Edge1);
                if ((highest < -(extents[0])) && (highest + ((fTime) * (axis0Velocity)) < -(extents[0])))
                    return false;
            }
            else
            {
                highest = (axis0Offset) + (axis0Edge0);
                if ((highest < -(extents[0])) && (highest + ((fTime) * (axis0Velocity)) < -(extents[0])))
                    return false;
            }
        }
    }

    // the box's axis 1
    float axis1Offset = axes[1].Dot(offset);
    float axis1Edge0 = axes[1].Dot(edges[0]);
    float axis1Edge1 = axes[1].Dot(edges[1]);
    float axis1Velocity = axes[1].Dot(relativeVelocity);
    {
        if ((axis1Offset) > (extents[1]))
        {
            float lowest;
            if ((axis1Edge0) > 0.0f)
            {
                if ((axis1Edge1) >= 0.0f)
                {
                    if ((axis1Offset) + ((fTime) * (axis1Velocity)) > (extents[1]))
                        return false;
                }
                else
                {
                    lowest = (axis1Offset) + (axis1Edge1);
                    if ((lowest > (extents[1])) && (lowest + ((fTime) * (axis1Velocity)) > (extents[1])))
                        return false;
                }
            }
            else if ((axis1Edge1) <= (axis1Edge0))
            {
                lowest = (axis1Offset) + (axis1Edge1);
                if ((lowest > (extents[1])) && (lowest + ((fTime) * (axis1Velocity)) > (extents[1])))
                    return false;
            }
            else
            {
                lowest = (axis1Offset) + (axis1Edge0);
                if ((lowest > (extents[1])) && (lowest + ((fTime) * (axis1Velocity)) > (extents[1])))
                    return false;
            }
        }
        else if ((axis1Offset) < -(extents[1]))
        {
            float highest;
            if ((axis1Edge0) <= 0.0f)
            {
                if ((axis1Edge1) <= 0.0f)
                {
                    if ((axis1Offset) + ((fTime) * (axis1Velocity)) < -(extents[1]))
                        return false;
                }
                else
                {
                    highest = (axis1Offset) + (axis1Edge1);
                    if ((highest < -(extents[1])) && (highest + ((fTime) * (axis1Velocity)) < -(extents[1])))
                        return false;
                }
            }
            else if ((axis1Edge1) >= (axis1Edge0))
            {
                highest = (axis1Offset) + (axis1Edge1);
                if ((highest < -(extents[1])) && (highest + ((fTime) * (axis1Velocity)) < -(extents[1])))
                    return false;
            }
            else
            {
                highest = (axis1Offset) + (axis1Edge0);
                if ((highest < -(extents[1])) && (highest + ((fTime) * (axis1Velocity)) < -(extents[1])))
                    return false;
            }
        }
    }

    // the box's axis 2
    float axis2Offset = axes[2].Dot(offset);
    float axis2Edge0 = axes[2].Dot(edges[0]);
    float axis2Edge1 = axes[2].Dot(edges[1]);
    float axis2Velocity = axes[2].Dot(relativeVelocity);
    {
        if ((axis2Offset) > (extents[2]))
        {
            float lowest;
            if ((axis2Edge0) > 0.0f)
            {
                if ((axis2Edge1) >= 0.0f)
                {
                    if ((axis2Offset) + ((fTime) * (axis2Velocity)) > (extents[2]))
                        return false;
                }
                else
                {
                    lowest = (axis2Offset) + (axis2Edge1);
                    if ((lowest > (extents[2])) && (lowest + ((fTime) * (axis2Velocity)) > (extents[2])))
                        return false;
                }
            }
            else if ((axis2Edge1) <= (axis2Edge0))
            {
                lowest = (axis2Offset) + (axis2Edge1);
                if ((lowest > (extents[2])) && (lowest + ((fTime) * (axis2Velocity)) > (extents[2])))
                    return false;
            }
            else
            {
                lowest = (axis2Offset) + (axis2Edge0);
                if ((lowest > (extents[2])) && (lowest + ((fTime) * (axis2Velocity)) > (extents[2])))
                    return false;
            }
        }
        else if ((axis2Offset) < -(extents[2]))
        {
            float highest;
            if ((axis2Edge0) <= 0.0f)
            {
                if ((axis2Edge1) <= 0.0f)
                {
                    if ((axis2Offset) + ((fTime) * (axis2Velocity)) < -(extents[2]))
                        return false;
                }
                else
                {
                    highest = (axis2Offset) + (axis2Edge1);
                    if ((highest < -(extents[2])) && (highest + ((fTime) * (axis2Velocity)) < -(extents[2])))
                        return false;
                }
            }
            else if ((axis2Edge1) >= (axis2Edge0))
            {
                highest = (axis2Offset) + (axis2Edge1);
                if ((highest < -(extents[2])) && (highest + ((fTime) * (axis2Velocity)) < -(extents[2])))
                    return false;
            }
            else
            {
                highest = (axis2Offset) + (axis2Edge0);
                if ((highest < -(extents[2])) && (highest + ((fTime) * (axis2Velocity)) < -(extents[2])))
                    return false;
            }
        }
    }

    // the box's axis 0 crossed with edge 0
    NiPoint3 cross00;
    cross00 = axes[0].Cross(edges[0]);
    float cross00Offset = cross00.Dot(offset);
    float cross00Velocity = cross00.Dot(relativeVelocity);
    radius = NiAbs(extents[1] * axis2Edge0) + NiAbs(extents[2] * axis1Edge0);
    {
        if ((cross00Offset) > (radius))
        {
            if ((axis0Normal) >= 0.0f)
            {
                if ((cross00Offset) + ((fTime) * (cross00Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross00Offset) + (axis0Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross00Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross00Offset) < -(radius))
        {
            if ((axis0Normal) <= 0.0f)
            {
                if ((cross00Offset) + ((fTime) * (cross00Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross00Offset) + (axis0Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross00Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 0 crossed with edge 1
    NiPoint3 cross01;
    cross01 = axes[0].Cross(edges[1]);
    float cross01Offset = cross01.Dot(offset);
    float cross01Velocity = cross01.Dot(relativeVelocity);
    radius = NiAbs(extents[1] * axis2Edge1) + NiAbs(extents[2] * axis1Edge1);
    {
        if ((cross01Offset) > (radius))
        {
            if ((-axis0Normal) >= 0.0f)
            {
                if ((cross01Offset) + ((fTime) * (cross01Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross01Offset) + (-axis0Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross01Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross01Offset) < -(radius))
        {
            if ((-axis0Normal) <= 0.0f)
            {
                if ((cross01Offset) + ((fTime) * (cross01Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross01Offset) + (-axis0Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross01Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 0 crossed with the third edge (edge 1 minus edge 0)
    float axis1Edge2 = axis1Edge1 - axis1Edge0;
    float axis2Edge2 = axis2Edge1 - axis2Edge0;
    float cross02Offset = cross01Offset - cross00Offset;
    float cross02Velocity = cross01Velocity - cross00Velocity;
    radius = NiAbs(extents[1] * axis2Edge2) + NiAbs(extents[2] * axis1Edge2);
    {
        if ((cross02Offset) > (radius))
        {
            if ((-axis0Normal) >= 0.0f)
            {
                if ((cross02Offset) + ((fTime) * (cross02Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross02Offset) + (-axis0Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross02Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross02Offset) < -(radius))
        {
            if ((-axis0Normal) <= 0.0f)
            {
                if ((cross02Offset) + ((fTime) * (cross02Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross02Offset) + (-axis0Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross02Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 1 crossed with edge 0
    NiPoint3 cross10;
    cross10 = axes[1].Cross(edges[0]);
    float cross10Offset = cross10.Dot(offset);
    float cross10Velocity = cross10.Dot(relativeVelocity);
    radius = NiAbs(extents[0] * axis2Edge0) + NiAbs(extents[2] * axis0Edge0);
    {
        if ((cross10Offset) > (radius))
        {
            if ((axis1Normal) >= 0.0f)
            {
                if ((cross10Offset) + ((fTime) * (cross10Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross10Offset) + (axis1Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross10Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross10Offset) < -(radius))
        {
            if ((axis1Normal) <= 0.0f)
            {
                if ((cross10Offset) + ((fTime) * (cross10Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross10Offset) + (axis1Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross10Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 1 crossed with edge 1
    NiPoint3 cross11;
    cross11 = axes[1].Cross(edges[1]);
    float cross11Offset = cross11.Dot(offset);
    float cross11Velocity = cross11.Dot(relativeVelocity);
    radius = NiAbs(extents[0] * axis2Edge1) + NiAbs(extents[2] * axis0Edge1);
    {
        if ((cross11Offset) > (radius))
        {
            if ((-axis1Normal) >= 0.0f)
            {
                if ((cross11Offset) + ((fTime) * (cross11Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross11Offset) + (-axis1Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross11Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross11Offset) < -(radius))
        {
            if ((-axis1Normal) <= 0.0f)
            {
                if ((cross11Offset) + ((fTime) * (cross11Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross11Offset) + (-axis1Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross11Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 1 crossed with the third edge (edge 1 minus edge 0)
    float axis0Edge2 = axis0Edge1 - axis0Edge0;
    float cross12Offset = cross11Offset - cross10Offset;
    float cross12Velocity = cross11Velocity - cross10Velocity;
    radius = NiAbs(extents[0] * axis2Edge2) + NiAbs(extents[2] * axis0Edge2);
    {
        if ((cross12Offset) > (radius))
        {
            if ((-axis1Normal) >= 0.0f)
            {
                if ((cross12Offset) + ((fTime) * (cross12Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross12Offset) + (-axis1Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross12Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross12Offset) < -(radius))
        {
            if ((-axis1Normal) <= 0.0f)
            {
                if ((cross12Offset) + ((fTime) * (cross12Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross12Offset) + (-axis1Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross12Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 2 crossed with edge 0
    NiPoint3 cross20;
    cross20 = axes[2].Cross(edges[0]);
    float cross20Offset = cross20.Dot(offset);
    float cross20Velocity = cross20.Dot(relativeVelocity);
    radius = NiAbs(extents[0] * axis1Edge0) + NiAbs(extents[1] * axis0Edge0);
    {
        if ((cross20Offset) > (radius))
        {
            if ((axis2Normal) >= 0.0f)
            {
                if ((cross20Offset) + ((fTime) * (cross20Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross20Offset) + (axis2Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross20Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross20Offset) < -(radius))
        {
            if ((axis2Normal) <= 0.0f)
            {
                if ((cross20Offset) + ((fTime) * (cross20Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross20Offset) + (axis2Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross20Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 2 crossed with edge 1
    NiPoint3 cross21;
    cross21 = axes[2].Cross(edges[1]);
    float cross21Offset = cross21.Dot(offset);
    float cross21Velocity = cross21.Dot(relativeVelocity);
    radius = NiAbs(extents[0] * axis1Edge1) + NiAbs(extents[1] * axis0Edge1);
    {
        if ((cross21Offset) > (radius))
        {
            if ((-axis2Normal) >= 0.0f)
            {
                if ((cross21Offset) + ((fTime) * (cross21Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross21Offset) + (-axis2Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross21Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross21Offset) < -(radius))
        {
            if ((-axis2Normal) <= 0.0f)
            {
                if ((cross21Offset) + ((fTime) * (cross21Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross21Offset) + (-axis2Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross21Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    // the box's axis 2 crossed with the third edge (edge 1 minus edge 0)
    float cross22Offset = cross21Offset - cross20Offset;
    float cross22Velocity = cross21Velocity - cross20Velocity;
    radius = NiAbs(extents[0] * axis1Edge2) + NiAbs(extents[1] * axis0Edge2);
    {
        if ((cross22Offset) > (radius))
        {
            if ((-axis2Normal) >= 0.0f)
            {
                if ((cross22Offset) + ((fTime) * (cross22Velocity)) > (radius))
                    return false;
            }
            else
            {
                float lowest = (cross22Offset) + (-axis2Normal);
                if ((lowest > (radius)) && (lowest + ((fTime) * (cross22Velocity)) > (radius)))
                    return false;
            }
        }
        else if ((cross22Offset) < -(radius))
        {
            if ((-axis2Normal) <= 0.0f)
            {
                if ((cross22Offset) + ((fTime) * (cross22Velocity)) < -(radius))
                    return false;
            }
            else
            {
                float highest = (cross22Offset) + (-axis2Normal);
                if ((highest < -(radius)) && (highest + ((fTime) * (cross22Velocity)) < -(radius)))
                    return false;
            }
        }
    }

    return true;
}
}   // namespace ns_NiBoxBV_BoxTriTestIntersect

// @f4 0x141be5540  gamebryo/corelibs/nicollision/NiBoxBV.cpp:737
namespace ns_NiBoxBV_BoxBoxFindIntersect {
// src: PDB 1.10.155 (function name, parameter name)
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// src: PDB 1.10.155 (members, constructors, assignment, operators, Dot, Cross, SqrLength, Unitize, the index operator
// and its parameter)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    // the coordinates in order, x first
    float& operator[](int i)
    {
        float* first = &x;
        return first[i];
    }

    const float& operator[](int i) const
    {
        const float* first = &x;
        return first[i];
    }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const
    {
        NiPoint3 sum(*this);
        sum += other;
        return sum;
    }

    NiPoint3 operator-(const NiPoint3& other) const
    {
        NiPoint3 difference(*this);
        difference -= other;
        return difference;
    }

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
    float SqrLength() const { return x * x + y * y + z * z; }
    void Unitize();

    NiPoint3 Cross(const NiPoint3& other) const
    {
        return NiPoint3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
};

inline NiPoint3 operator*(float scale, const NiPoint3& point)
{
    NiPoint3 scaled(point);
    scaled *= scale;
    return scaled;
}

// NiPoint3::UNIT_X (src: PDB 1.10.155), a static member the shared map does not name
extern const NiPoint3 NiPoint3_UNIT_X;

// src: PDB 1.10.155 (members)
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};


// src: PC_PDB_2019 0x141be5540 (class and function names); the shared symbol map (RefinePoint)
// src: PDB 1.10.155 (base, member, accessors, RefinePoint's and this function's parameter names)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiPoint3& GetCenter() const { return m_kBox.m_kCenter; }
    const NiPoint3& GetAxis(int iWhich) const { return m_kBox.m_akAxis[iWhich]; }
    const NiPoint3* GetAxes() const { return m_kBox.m_akAxis; }
    const float* GetExtents() const { return m_kBox.m_afExtent; }

    static bool BoxBoxFindIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
        const NiBoundingVolume& kBV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

protected:
    static void RefinePoint(float fTime, const NiBoxBV* pkBBV0, const NiPoint3* pkV0, const NiBoxBV* pkBBV1,
        const NiPoint3* pkV1, float& fIntrTime, NiPoint3& kIntrPt0);

    NiBox m_kBox;
};

// The tests and the contact-point steps are the library's test macros expanded in full, written with our
// own names: every parenthesis and block is the expansion's.

// When do two oriented boxes, each moving with its own velocity, first touch between now and fTime, where, and with
// which normals? The latest time any of the fifteen separating axes stops separating them is the contact time;
// false when one axis separates them for the whole time. The contact point is then built on the face, edge or
// corner that axis names, and refined onto the other box.
bool NiBoxBV::BoxBoxFindIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
    const NiBoundingVolume& kBV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
    NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    const float tolerance = 1e-06f;
    const NiBoxBV& box0 = static_cast<const NiBoxBV&>(kBV0);
    const NiBoxBV& box1 = static_cast<const NiBoxBV&>(kBV1);

    const NiPoint3* axes0 = box0.GetAxes();
    const NiPoint3* axes1 = box1.GetAxes();
    const float* extent0 = box0.GetExtents();
    const float* extent1 = box1.GetExtents();

    NiPoint3 relativeVelocity;      // of the second box, seen from the first
    NiPoint3 startOffset;           // from the first centre to the second, now
    NiPoint3 endOffset;             // the same at fTime
    float AB[3][3];            // each axis of the first box with each axis of the second
    float absAxisDot[3][3];
    float startAlong0[3];           // the start offset along each axis of the first box
    float endAlong0[3];             // the end offset along each axis of the first box
    float startAlong1[3];           // the same along the second box's axes
    float endAlong1[3];
    float radius1Along0[3];         // the second box's radius along each axis of the first
    float radius0Along1[3];         // the first box's radius along each axis of the second
    float radius0;
    float radius1;
    float distance;
    float reach;

    relativeVelocity = kV1;
    relativeVelocity -= kV0;
    startOffset = box1.GetCenter();
    startOffset -= box0.GetCenter();
    endOffset = relativeVelocity;
    endOffset *= fTime;
    endOffset += startOffset;

    // the axis that stops separating the boxes last, and on which side
    unsigned int hitAxis = 0;
    int hitSide = 0;
    fIntrTime = 0.0f;

    // the first box's first axis
    AB[0][0] = axes0[0].Dot(axes1[0]);
    AB[0][1] = axes0[0].Dot(axes1[1]);
    AB[0][2] = axes0[0].Dot(axes1[2]);
    startAlong0[0] = axes0[0].Dot(startOffset);
    endAlong0[0] = axes0[0].Dot(endOffset);
    absAxisDot[0][0] = NiAbs(AB[0][0]);
    absAxisDot[0][1] = NiAbs(AB[0][1]);
    absAxisDot[0][2] = NiAbs(AB[0][2]);
    radius1Along0[0] = (extent1[0] * absAxisDot[0][0]) + (extent1[1] * absAxisDot[0][1]) + (extent1[2] * absAxisDot[0][2]);
    reach = extent0[0] + radius1Along0[0];
    {
        float crossing;
        if ((startAlong0[0]) > (reach))
        {
            if ((endAlong0[0]) > (reach))
                return false;
            crossing = (fTime) * ((reach) - (startAlong0[0])) / ((endAlong0[0]) - (startAlong0[0]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (1);
                (hitSide) = 1;
            }
        }
        else if ((startAlong0[0]) < -(reach))
        {
            if ((endAlong0[0]) < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (startAlong0[0])) / ((endAlong0[0]) - (startAlong0[0]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (1);
                (hitSide) = -1;
            }
        }
    }

    // the first box's second axis
    AB[1][0] = axes0[1].Dot(axes1[0]);
    AB[1][1] = axes0[1].Dot(axes1[1]);
    AB[1][2] = axes0[1].Dot(axes1[2]);
    startAlong0[1] = axes0[1].Dot(startOffset);
    endAlong0[1] = axes0[1].Dot(endOffset);
    absAxisDot[1][0] = NiAbs(AB[1][0]);
    absAxisDot[1][1] = NiAbs(AB[1][1]);
    absAxisDot[1][2] = NiAbs(AB[1][2]);
    radius1Along0[1] = (extent1[0] * absAxisDot[1][0]) + (extent1[1] * absAxisDot[1][1]) + (extent1[2] * absAxisDot[1][2]);
    reach = extent0[1] + radius1Along0[1];
    {
        float crossing;
        if ((startAlong0[1]) > (reach))
        {
            if ((endAlong0[1]) > (reach))
                return false;
            crossing = (fTime) * ((reach) - (startAlong0[1])) / ((endAlong0[1]) - (startAlong0[1]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (2);
                (hitSide) = 1;
            }
        }
        else if ((startAlong0[1]) < -(reach))
        {
            if ((endAlong0[1]) < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (startAlong0[1])) / ((endAlong0[1]) - (startAlong0[1]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (2);
                (hitSide) = -1;
            }
        }
    }

    // the first box's third axis
    AB[2][0] = axes0[2].Dot(axes1[0]);
    AB[2][1] = axes0[2].Dot(axes1[1]);
    AB[2][2] = axes0[2].Dot(axes1[2]);
    startAlong0[2] = axes0[2].Dot(startOffset);
    endAlong0[2] = axes0[2].Dot(endOffset);
    absAxisDot[2][0] = NiAbs(AB[2][0]);
    absAxisDot[2][1] = NiAbs(AB[2][1]);
    absAxisDot[2][2] = NiAbs(AB[2][2]);
    radius1Along0[2] = (extent1[0] * absAxisDot[2][0]) + (extent1[1] * absAxisDot[2][1]) + (extent1[2] * absAxisDot[2][2]);
    reach = extent0[2] + radius1Along0[2];
    {
        float crossing;
        if ((startAlong0[2]) > (reach))
        {
            if ((endAlong0[2]) > (reach))
                return false;
            crossing = (fTime) * ((reach) - (startAlong0[2])) / ((endAlong0[2]) - (startAlong0[2]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (3);
                (hitSide) = 1;
            }
        }
        else if ((startAlong0[2]) < -(reach))
        {
            if ((endAlong0[2]) < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (startAlong0[2])) / ((endAlong0[2]) - (startAlong0[2]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (3);
                (hitSide) = -1;
            }
        }
    }

    // the second box's first axis
    startAlong1[0] = axes1[0].Dot(startOffset);
    endAlong1[0] = axes1[0].Dot(endOffset);
    radius0Along1[0] = (extent0[0] * absAxisDot[0][0]) + (extent0[1] * absAxisDot[1][0]) + (extent0[2] * absAxisDot[2][0]);
    reach = radius0Along1[0] + extent1[0];
    {
        float crossing;
        if ((startAlong1[0]) > (reach))
        {
            if ((endAlong1[0]) > (reach))
                return false;
            crossing = (fTime) * ((reach) - (startAlong1[0])) / ((endAlong1[0]) - (startAlong1[0]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (4);
                (hitSide) = 1;
            }
        }
        else if ((startAlong1[0]) < -(reach))
        {
            if ((endAlong1[0]) < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (startAlong1[0])) / ((endAlong1[0]) - (startAlong1[0]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (4);
                (hitSide) = -1;
            }
        }
    }

    // the second box's second axis
    startAlong1[1] = axes1[1].Dot(startOffset);
    endAlong1[1] = axes1[1].Dot(endOffset);
    radius0Along1[1] = (extent0[0] * absAxisDot[0][1]) + (extent0[1] * absAxisDot[1][1]) + (extent0[2] * absAxisDot[2][1]);
    reach = radius0Along1[1] + extent1[1];
    {
        float crossing;
        if ((startAlong1[1]) > (reach))
        {
            if ((endAlong1[1]) > (reach))
                return false;
            crossing = (fTime) * ((reach) - (startAlong1[1])) / ((endAlong1[1]) - (startAlong1[1]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (5);
                (hitSide) = 1;
            }
        }
        else if ((startAlong1[1]) < -(reach))
        {
            if ((endAlong1[1]) < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (startAlong1[1])) / ((endAlong1[1]) - (startAlong1[1]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (5);
                (hitSide) = -1;
            }
        }
    }

    // the second box's third axis
    startAlong1[2] = axes1[2].Dot(startOffset);
    endAlong1[2] = axes1[2].Dot(endOffset);
    radius0Along1[2] = (extent0[0] * absAxisDot[0][2]) + ((extent0[1] * absAxisDot[1][2])) + (extent0[2] * absAxisDot[2][2]);
    reach = radius0Along1[2] + extent1[2];
    {
        float crossing;
        if ((startAlong1[2]) > (reach))
        {
            if ((endAlong1[2]) > (reach))
                return false;
            crossing = (fTime) * ((reach) - (startAlong1[2])) / ((endAlong1[2]) - (startAlong1[2]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (6);
                (hitSide) = 1;
            }
        }
        else if ((startAlong1[2]) < -(reach))
        {
            if ((endAlong1[2]) < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (startAlong1[2])) / ((endAlong1[2]) - (startAlong1[2]));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (6);
                (hitSide) = -1;
            }
        }
    }

    // the first box's first axis crossed with the second box's first
    radius0 = (extent0[1] * absAxisDot[2][0]) + (extent0[2] * absAxisDot[1][0]);
    radius1 = (extent1[1] * absAxisDot[0][2]) + (extent1[2] * absAxisDot[0][1]);
    distance = (startAlong0[2] * AB[1][0]) - (startAlong0[1] * AB[2][0]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[2]) * (AB[1][0])) - ((endAlong0[1]) * (AB[2][0]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (7);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[2]) * (AB[1][0])) - ((endAlong0[1]) * (AB[2][0]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (7);
                (hitSide) = -1;
            }
        }
    }

    // the first box's first axis crossed with the second box's second
    radius0 = (extent0[1] * absAxisDot[2][1]) + (extent0[2] * absAxisDot[1][1]);
    radius1 = (extent1[0] * absAxisDot[0][2]) + (extent1[2] * absAxisDot[0][0]);
    distance = (startAlong0[2] * AB[1][1]) - (startAlong0[1] * AB[2][1]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[2]) * (AB[1][1])) - ((endAlong0[1]) * (AB[2][1]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (8);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[2]) * (AB[1][1])) - ((endAlong0[1]) * (AB[2][1]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (8);
                (hitSide) = -1;
            }
        }
    }

    // the first box's first axis crossed with the second box's third
    radius0 = (extent0[1] * absAxisDot[2][2]) + (extent0[2] * absAxisDot[1][2]);
    radius1 = (extent1[0] * absAxisDot[0][1]) + (extent1[1] * absAxisDot[0][0]);
    distance = (startAlong0[2] * AB[1][2]) - (startAlong0[1] * AB[2][2]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[2]) * (AB[1][2])) - ((endAlong0[1]) * (AB[2][2]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (9);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[2]) * (AB[1][2])) - ((endAlong0[1]) * (AB[2][2]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (9);
                (hitSide) = -1;
            }
        }
    }

    // the first box's second axis crossed with the second box's first
    radius0 = (extent0[0] * absAxisDot[2][0]) + (extent0[2] * absAxisDot[0][0]);
    radius1 = (extent1[1] * absAxisDot[1][2]) + (extent1[2] * absAxisDot[1][1]);
    distance = (startAlong0[0] * AB[2][0]) - (startAlong0[2] * AB[0][0]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[0]) * (AB[2][0])) - ((endAlong0[2]) * (AB[0][0]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (10);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[0]) * (AB[2][0])) - ((endAlong0[2]) * (AB[0][0]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (10);
                (hitSide) = -1;
            }
        }
    }

    // the first box's second axis crossed with the second box's second
    radius0 = (extent0[0] * absAxisDot[2][1]) + (extent0[2] * absAxisDot[0][1]);
    radius1 = (extent1[0] * absAxisDot[1][2]) + (extent1[2] * absAxisDot[1][0]);
    distance = (startAlong0[0] * AB[2][1]) - (startAlong0[2] * AB[0][1]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[0]) * (AB[2][1])) - ((endAlong0[2]) * (AB[0][1]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (11);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[0]) * (AB[2][1])) - ((endAlong0[2]) * (AB[0][1]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (11);
                (hitSide) = -1;
            }
        }
    }

    // the first box's second axis crossed with the second box's third
    radius0 = (extent0[0] * absAxisDot[2][2]) + (extent0[2] * absAxisDot[0][2]);
    radius1 = (extent1[0] * absAxisDot[1][1]) + (extent1[1] * absAxisDot[1][0]);
    distance = (startAlong0[0] * AB[2][2]) - (startAlong0[2] * AB[0][2]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[0]) * (AB[2][2])) - ((endAlong0[2]) * (AB[0][2]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (12);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[0]) * (AB[2][2])) - ((endAlong0[2]) * (AB[0][2]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (12);
                (hitSide) = -1;
            }
        }
    }

    // the first box's third axis crossed with the second box's first
    radius0 = (extent0[0] * absAxisDot[1][0]) + (extent0[1] * absAxisDot[0][0]);
    radius1 = (extent1[1] * absAxisDot[2][2]) + (extent1[2] * absAxisDot[2][1]);
    distance = (startAlong0[1] * AB[0][0]) - (startAlong0[0] * AB[1][0]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[1]) * (AB[0][0])) - ((endAlong0[0]) * (AB[1][0]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (13);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[1]) * (AB[0][0])) - ((endAlong0[0]) * (AB[1][0]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (13);
                (hitSide) = -1;
            }
        }
    }

    // the first box's third axis crossed with the second box's second
    radius0 = (extent0[0] * absAxisDot[1][1]) + (extent0[1] * absAxisDot[0][1]);
    radius1 = (extent1[0] * absAxisDot[2][2]) + (extent1[2] * absAxisDot[2][0]);
    distance = (startAlong0[1] * AB[0][1]) - (startAlong0[0] * AB[1][1]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[1]) * (AB[0][1])) - ((endAlong0[0]) * (AB[1][1]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (14);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[1]) * (AB[0][1])) - ((endAlong0[0]) * (AB[1][1]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (14);
                (hitSide) = -1;
            }
        }
    }

    // the first box's third axis crossed with the second box's third
    radius0 = (extent0[0] * absAxisDot[1][2]) + (extent0[1] * absAxisDot[0][2]);
    radius1 = (extent1[0] * absAxisDot[2][1]) + (extent1[1] * absAxisDot[2][0]);
    distance = (startAlong0[1] * AB[0][2]) - (startAlong0[0] * AB[1][2]);
    reach = radius0 + radius1;
    {
        float endValue, crossing;
        if ((distance) > (reach))
        {
            endValue = ((endAlong0[1]) * (AB[0][2])) - ((endAlong0[0]) * (AB[1][2]));
            if (endValue > (reach))
                return false;
            crossing = (fTime) * ((reach) - (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (15);
                (hitSide) = 1;
            }
        }
        else if ((distance) < -(reach))
        {
            endValue = ((endAlong0[1]) * (AB[0][2])) - ((endAlong0[0]) * (AB[1][2]));
            if (endValue < -(reach))
                return false;
            crossing = -(fTime) * ((reach) + (distance)) / (endValue - (distance));
            if (crossing > (fIntrTime) + FLT_EPSILON)
            {
                (fIntrTime) = crossing;
                (hitAxis) = (15);
                (hitSide) = -1;
            }
        }
    }

    // the contact point, on the feature the last separating axis names
    int row, column;
    float coefficient0[3], coefficient1[3], along0, along1, denominator, term;
    NiPoint3 offsetAtHit;

    switch (hitAxis)
    {
        case 0:  // already touching: the middle of the centres
        {
            kIntrPt = box0.GetCenter();
            kIntrPt += box1.GetCenter();
            kIntrPt *= 0.5f;

            if (bCalcNormals)
            {
                kNormal0 = kIntrPt;
                kNormal0 -= box0.GetCenter();
            }

            break;
        }
        case 1:  // a face of the first box
        case 2:
        case 3:
        {
            row = hitAxis - 1;

            {
                if ((AB[row][0]) > 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else if ((AB[row][0]) < 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((AB[row][1]) > 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else if ((AB[row][1]) < 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            {
                if ((AB[row][2]) > 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else if ((AB[row][2]) < 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }

            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box1).GetCenter()[k] + ((fIntrTime) * (kV1)[k]) + (coefficient1)[0] * (box1).GetAxis(0)[k] + (coefficient1)[1] * (box1).GetAxis(1)[k] + (coefficient1)[2] * (box1).GetAxis(2)[k];
                }
            }

            // the point lies on the second box; bring it onto the first too
            RefinePoint(fTime, &box1, &kV1, &box0, &kV0, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[row];
                else
                    kNormal0 = axes0[row];
                kNormal1 = -kNormal0;
            }

            return true;
        }
        case 4:  // a face of the second box
        case 5:
        case 6:
        {
            column = hitAxis - 4;

            {
                if ((AB[0][column]) > 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else if ((AB[0][column]) < 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((AB[1][column]) > 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else if ((AB[1][column]) < 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((AB[2][column]) > 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else if ((AB[2][column]) < 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }

            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes1[column];
                else
                    kNormal0 = axes1[column];
                kNormal1 = -kNormal0;
            }

            return true;
        }
        case 7:  // the first box's first axis crossed with the second box's first: an edge of each
        {
            {
                if ((AB[2][0]) > 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else if ((AB[2][0]) < 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((AB[1][0]) > 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else if ((AB[1][0]) < 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }
            {
                if ((AB[0][2]) > 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else if ((AB[0][2]) < 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            {
                if ((AB[0][1]) > 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else if ((AB[0][1]) < 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }
            denominator = 1.0f - (AB[0][0] * AB[0][0]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[0].Dot(offsetAtHit);
                along1 = axes1[0].Dot(offsetAtHit);
                term = (AB[1][0] * coefficient0[1]) + (AB[2][0] * coefficient0[2]) - along1;
                coefficient0[0] = (along0 + (AB[0][0] * term) + (AB[0][1] * coefficient1[1]) + (AB[0][2] * coefficient1[2])) / denominator;
            }
            else
            {
                coefficient0[0] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[0].Cross(axes1[0]);
                else
                    kNormal0 = axes0[0].Cross(axes1[0]);
            }

            break;
        }
        case 8:  // the first box's first axis crossed with the second box's second: an edge of each
        {
            {
                if ((AB[2][1]) > 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else if ((AB[2][1]) < 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((AB[1][1]) > 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else if ((AB[1][1]) < 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }
            {
                if ((AB[0][2]) > 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else if ((AB[0][2]) < 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((AB[0][0]) > 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else if ((AB[0][0]) < 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }
            denominator = 1.0f - (AB[0][1] * AB[0][1]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[0].Dot(offsetAtHit);
                along1 = axes1[1].Dot(offsetAtHit);
                term = (AB[1][1] * coefficient0[1]) + (AB[2][1] * coefficient0[2]) - along1;
                coefficient0[0] = (along0 + (AB[0][1] * term) + (AB[0][0] * coefficient1[0]) + (AB[0][2] * coefficient1[2])) / denominator;
            }
            else
            {
                coefficient0[0] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[0].Cross(axes1[1]);
                else
                    kNormal0 = axes0[0].Cross(axes1[1]);
            }

            break;
        }
        case 9:  // the first box's first axis crossed with the second box's third: an edge of each
        {
            {
                if ((AB[2][2]) > 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else if ((AB[2][2]) < 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((AB[1][2]) > 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else if ((AB[1][2]) < 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }
            {
                if ((AB[0][1]) > 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else if ((AB[0][1]) < 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((AB[0][0]) > 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else if ((AB[0][0]) < 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            denominator = 1.0f - (AB[0][2] * AB[0][2]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[0].Dot(offsetAtHit);
                along1 = axes1[2].Dot(offsetAtHit);
                term = (AB[1][2] * coefficient0[1]) + (AB[2][2] * coefficient0[2]) - along1;
                coefficient0[0] = (along0 + (AB[0][2] * term) + (AB[0][0] * coefficient1[0]) + (AB[0][1] * coefficient1[1])) / denominator;
            }
            else
            {
                coefficient0[0] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[0].Cross(axes1[2]);
                else
                    kNormal0 = axes0[0].Cross(axes1[2]);
            }

            break;
        }
        case 10:  // the first box's second axis crossed with the second box's first: an edge of each
        {
            {
                if ((AB[2][0]) > 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else if ((AB[2][0]) < 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((AB[0][0]) > 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else if ((AB[0][0]) < 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }
            {
                if ((AB[1][2]) > 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else if ((AB[1][2]) < 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            {
                if ((AB[1][1]) > 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else if ((AB[1][1]) < 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }
            denominator = 1.0f - (AB[1][0] * AB[1][0]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[1].Dot(offsetAtHit);
                along1 = axes1[0].Dot(offsetAtHit);
                term = (AB[0][0] * coefficient0[0]) + (AB[2][0] * coefficient0[2]) - along1;
                coefficient0[1] = (along0 + (AB[1][0] * term) + (AB[1][1] * coefficient1[1]) + (AB[1][2] * coefficient1[2])) / denominator;
            }
            else
            {
                coefficient0[1] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[1].Cross(axes1[0]);
                else
                    kNormal0 = axes0[1].Cross(axes1[0]);
            }

            break;
        }
        case 11:  // the first box's second axis crossed with the second box's second: an edge of each
        {
            {
                if ((AB[2][1]) > 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else if ((AB[2][1]) < 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((AB[0][1]) > 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else if ((AB[0][1]) < 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }
            {
                if ((AB[1][2]) > 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else if ((AB[1][2]) < 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((AB[1][0]) > 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else if ((AB[1][0]) < 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }
            denominator = 1.0f - (AB[1][1] * AB[1][1]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[1].Dot(offsetAtHit);
                along1 = axes1[1].Dot(offsetAtHit);
                term = (AB[0][1] * coefficient0[0]) + (AB[2][1] * coefficient0[2]) - along1;
                coefficient0[1] = (along0 + (AB[1][1] * term) + (AB[1][0] * coefficient1[0]) + (AB[1][2] * coefficient1[2])) / denominator;
            }
            else
            {
                coefficient0[1] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[1].Cross(axes1[1]);
                else
                    kNormal0 = axes0[1].Cross(axes1[1]);
            }

            break;
        }
        case 12:  // the first box's second axis crossed with the second box's third: an edge of each
        {
            {
                if ((AB[2][2]) > 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else if ((AB[2][2]) < 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((AB[0][2]) > 0.0f)
                    (coefficient0[2]) = -(hitSide) * (extent0[2]);
                else if ((AB[0][2]) < 0.0f)
                    (coefficient0[2]) = (hitSide) * (extent0[2]);
                else
                    (coefficient0[2]) = 0.0f;
            }
            {
                if ((AB[1][1]) > 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else if ((AB[1][1]) < 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((AB[1][0]) > 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else if ((AB[1][0]) < 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            denominator = 1.0f - (AB[1][2] * AB[1][2]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[1].Dot(offsetAtHit);
                along1 = axes1[2].Dot(offsetAtHit);
                term = (AB[0][2] * coefficient0[0]) + (AB[2][2] * coefficient0[2]) - along1;
                coefficient0[1] = (along0 + (AB[1][2] * term) + (AB[1][0] * coefficient1[0]) + (AB[1][1] * coefficient1[1])) / denominator;
            }
            else
            {
                coefficient0[1] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[1].Cross(axes1[2]);
                else
                    kNormal0 = axes0[1].Cross(axes1[2]);
            }

            break;
        }
        case 13:  // the first box's third axis crossed with the second box's first: an edge of each
        {
            {
                if ((AB[1][0]) > 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else if ((AB[1][0]) < 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((AB[0][0]) > 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else if ((AB[0][0]) < 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((AB[2][2]) > 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else if ((AB[2][2]) < 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            {
                if ((AB[2][1]) > 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else if ((AB[2][1]) < 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }
            denominator = 1.0f - (AB[2][0] * AB[2][0]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[2].Dot(offsetAtHit);
                along1 = axes1[0].Dot(offsetAtHit);
                term = (AB[0][0] * coefficient0[0]) + (AB[1][0] * coefficient0[1]) - along1;
                coefficient0[2] = (along0 + (AB[2][0] * term) + (AB[2][1] * coefficient1[1]) + (AB[2][2] * coefficient1[2])) / denominator;
            }
            else
            {
                coefficient0[2] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[2].Cross(axes1[0]);
                else
                    kNormal0 = axes0[2].Cross(axes1[0]);
            }

            break;
        }
        case 14:  // the first box's third axis crossed with the second box's second: an edge of each
        {
            {
                if ((AB[1][1]) > 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else if ((AB[1][1]) < 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((AB[0][1]) > 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else if ((AB[0][1]) < 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((AB[2][2]) > 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else if ((AB[2][2]) < 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((AB[2][0]) > 0.0f)
                    (coefficient1[2]) = -(hitSide) * (extent1[2]);
                else if ((AB[2][0]) < 0.0f)
                    (coefficient1[2]) = (hitSide) * (extent1[2]);
                else
                    (coefficient1[2]) = 0.0f;
            }
            denominator = 1.0f - (AB[2][1] * AB[2][1]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[2].Dot(offsetAtHit);
                along1 = axes1[1].Dot(offsetAtHit);
                term = (AB[0][1] * coefficient0[0]) + (AB[1][1] * coefficient0[1]) - along1;
                coefficient0[2] = (along0 + (AB[2][1] * term) + (AB[2][0] * coefficient1[0]) + (AB[2][2] * coefficient1[2])) / denominator;
            }
            else
            {
                coefficient0[2] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[2].Cross(axes1[1]);
                else
                    kNormal0 = axes0[2].Cross(axes1[1]);
            }

            break;
        }
        case 15:  // the first box's third axis crossed with the second box's third: an edge of each
        {
            {
                if ((AB[1][2]) > 0.0f)
                    (coefficient0[0]) = -(hitSide) * (extent0[0]);
                else if ((AB[1][2]) < 0.0f)
                    (coefficient0[0]) = (hitSide) * (extent0[0]);
                else
                    (coefficient0[0]) = 0.0f;
            }
            {
                if ((AB[0][2]) > 0.0f)
                    (coefficient0[1]) = (hitSide) * (extent0[1]);
                else if ((AB[0][2]) < 0.0f)
                    (coefficient0[1]) = -(hitSide) * (extent0[1]);
                else
                    (coefficient0[1]) = 0.0f;
            }
            {
                if ((AB[2][1]) > 0.0f)
                    (coefficient1[0]) = -(hitSide) * (extent1[0]);
                else if ((AB[2][1]) < 0.0f)
                    (coefficient1[0]) = (hitSide) * (extent1[0]);
                else
                    (coefficient1[0]) = 0.0f;
            }
            {
                if ((AB[2][0]) > 0.0f)
                    (coefficient1[1]) = (hitSide) * (extent1[1]);
                else if ((AB[2][0]) < 0.0f)
                    (coefficient1[1]) = -(hitSide) * (extent1[1]);
                else
                    (coefficient1[1]) = 0.0f;
            }
            denominator = 1.0f - (AB[2][2] * AB[2][2]);
            if (NiAbs(denominator) > tolerance)
            {
                offsetAtHit = relativeVelocity;
                offsetAtHit *= fIntrTime;
                offsetAtHit += startOffset;
                along0 = axes0[2].Dot(offsetAtHit);
                along1 = axes1[2].Dot(offsetAtHit);
                term = (AB[0][2] * coefficient0[0]) + (AB[1][2] * coefficient0[1]) - along1;
                coefficient0[2] = (along0 + (AB[2][2] * term) + (AB[2][0] * coefficient1[0]) + (AB[2][1] * coefficient1[1])) / denominator;
            }
            else
            {
                coefficient0[2] = 0.0f;
            }
            {
                for (int k = 0; k < 3; k++)
                {
                    (kIntrPt)[k] = (box0).GetCenter()[k] + ((fIntrTime) * (kV0)[k]) + (coefficient0)[0] * (box0).GetAxis(0)[k] + (coefficient0)[1] * (box0).GetAxis(1)[k] + (coefficient0)[2] * (box0).GetAxis(2)[k];
                }
            }

            // the point lies on the first box; bring it onto the second too
            RefinePoint(fTime, &box0, &kV0, &box1, &kV1, fIntrTime, kIntrPt);

            if (bCalcNormals)
            {
                if (hitSide < 0)
                    kNormal0 = -axes0[2].Cross(axes1[2]);
                else
                    kNormal0 = axes0[2].Cross(axes1[2]);
            }

            break;
        }
    }

    if (bCalcNormals)
    {
        // scaled to length 1 only when it is not already
        const float squaredLength = kNormal0.SqrLength();
        if (NiAbs(squaredLength - 1.0f) > FLT_EPSILON)
        {
            if (squaredLength > FLT_EPSILON)
                kNormal0.Unitize();
            else
                kNormal0 = NiPoint3_UNIT_X;
        }
        kNormal1 = -kNormal0;
    }

    return true;
}
}   // namespace ns_NiBoxBV_BoxBoxFindIntersect

// @f4 0x141be8ab0  gamebryo/corelibs/nicollision/NiBoxBV.cpp:1609
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiBoxBV_BoxTriFindIntersect {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameter name)
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// Our own helper: the cross product, returned through the three-float constructor.
// Q14: kept for the bytes; NiPoint3::Cross in the shared header fills a named local instead, and with it 10,645 bytes differ (13,024 B instead of 12,920).
inline NiPoint3 CrossProduct(const NiPoint3& first, const NiPoint3& second)
{
    return NiPoint3(first.y * second.z - first.z * second.y, first.z * second.x - first.x * second.z,
        first.x * second.y - first.y * second.x);
}




// src: PC_PDB_2019 0x141be8ab0 (class and function names)
// src: PDB 1.10.155 (base, member, accessors, parameter names)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiPoint3& GetCenter() const { return m_kBox.m_kCenter; }
    const NiPoint3* GetAxes() const { return m_kBox.m_akAxis; }
    const float* GetExtents() const { return m_kBox.m_afExtent; }

    static bool BoxTriFindIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1, float& fIntrTime,
        NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1);

    NiBox m_kBox;
};

// The tests and the contact-point steps are the library's test macros expanded in full, written with our own names: every
// parenthesis and block is the expansion's. Along each axis the triangle's projection starts at its first corner's
// offset and moves with the relative velocity; the box's projection reaches the same way to both sides. A test
// returns false when the axis separates the two for the whole time; otherwise it records the latest time the axis
// stops separating them, the side, and which corner of the triangle comes in first.

// When does the oriented box, moving at kV0, first touch the triangle moving at kV1, between now and fTime, and
// where? The box is held still and the triangle moves at the difference of the velocities. The latest time any of
// the thirteen separating axes stops separating them is the contact time; false when one axis separates them for the
// whole time. The contact point is built on the feature that axis names; the normals are the triangle's.
bool NiBoxBV::BoxTriFindIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
    const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1, float& fIntrTime,
    NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    const NiBoxBV& box = static_cast<const NiBoxBV&>(kBV0);

    const NiPoint3* axes = box.GetAxes();
    const float* extents = box.GetExtents();

    // the triangle's velocity as seen from the box
    NiPoint3 relativeVelocity = kV1;
    relativeVelocity -= kV0;

    // the edges from the first corner (the third is filled in when needed), their normal, and the first corner seen
    // from the box's centre
    NiPoint3 offset;
    NiPoint3 edges[3];
    NiPoint3 normal;
    edges[0] = kVert1;
    edges[0] -= kVert0;
    edges[1] = kVert2;
    edges[1] -= kVert0;
    normal = CrossProduct(edges[0], edges[1]);
    offset = kVert0;
    offset -= box.GetCenter();

    // the axis that stops separating the box and the triangle last, the triangle's corner there, and the side
    unsigned int hitAxis = 0;
    unsigned int hitCorner = 0;
    int hitSide = 0;
    fIntrTime = 0.0f;
    int axisIndex;

    // the triangle's normal
    float axisNormal[3];
    axisNormal[0] = axes[0].Dot(normal);
    axisNormal[1] = axes[1].Dot(normal);
    axisNormal[2] = axes[2].Dot(normal);
    float radius = (extents[0] * NiAbs(axisNormal[0])) + (extents[1] * NiAbs(axisNormal[1])) + (extents[2] * NiAbs(axisNormal[2]));
    float normalOffset = normal.Dot(offset);
    {
        float crossing, approach;
        if ((normalOffset) > (radius))
        {
            approach = (normal).Dot(relativeVelocity);
            if ((normalOffset) + ((fTime) * approach) > (radius))
                return false;
            crossing = ((radius) - (normalOffset)) / approach;
            if (crossing > (fIntrTime))
            {
                (fIntrTime) = crossing;
                (hitAxis) = (1);
                (hitSide) = 1;
            }
        }
        else if ((normalOffset) < -(radius))
        {
            approach = (normal).Dot(relativeVelocity);
            if ((normalOffset) + ((fTime) * approach) < -(radius))
                return false;
            crossing = -((radius) + (normalOffset)) / approach;
            if (crossing > (fIntrTime))
            {
                (fIntrTime) = crossing;
                (hitAxis) = (1);
                (hitSide) = -1;
            }
        }
    }

    float AD[3];
    float AE[3][3];

    // the box's three axes
    for (axisIndex = 0; axisIndex < 3; axisIndex++)
    {
        AD[axisIndex] = axes[axisIndex].Dot(offset);
        AE[axisIndex][0] = axes[axisIndex].Dot(edges[0]);
        AE[axisIndex][1] = axes[axisIndex].Dot(edges[1]);
        float axisVelocity = axes[axisIndex].Dot(relativeVelocity);
        {
            float crossing;
            if ((AD[axisIndex]) > (extents[axisIndex]))
            {
                float lowest;
                if ((AE[axisIndex][0]) > 0.0f)
                {
                    if ((AE[axisIndex][1]) >= 0.0f)
                    {
                        if ((AD[axisIndex]) + ((fTime) * (axisVelocity)) > (extents[axisIndex]))
                            return false;
                        crossing = ((extents[axisIndex]) - (AD[axisIndex])) / (axisVelocity);
                        if (crossing > (fIntrTime))
                        {
                            (fIntrTime) = crossing;
                            (hitAxis) = (axisIndex + 2);
                            (hitCorner) = 0;
                            (hitSide) = 1;
                        }
                    }
                    else
                    {
                        lowest = (AD[axisIndex]) + (AE[axisIndex][1]);
                        if (lowest > (extents[axisIndex]))
                        {
                            if (lowest + ((fTime) * (axisVelocity)) > (extents[axisIndex]))
                                return false;
                            crossing = ((extents[axisIndex]) - lowest) / (axisVelocity);
                            if (crossing > (fIntrTime))
                            {
                                (fIntrTime) = crossing;
                                (hitAxis) = (axisIndex + 2);
                                (hitCorner) = 2;
                                (hitSide) = 1;
                            }
                        }
                    }
                }
                else if ((AE[axisIndex][1]) <= (AE[axisIndex][0]))
                {
                    lowest = (AD[axisIndex]) + (AE[axisIndex][1]);
                    if (lowest > (extents[axisIndex]))
                    {
                        if (lowest + ((fTime) * (axisVelocity)) > (extents[axisIndex]))
                            return false;
                        crossing = ((extents[axisIndex]) - lowest) / (axisVelocity);
                        if (crossing > (fIntrTime))
                        {
                            (fIntrTime) = crossing;
                            (hitAxis) = (axisIndex + 2);
                            (hitCorner) = 2;
                            (hitSide) = 1;
                        }
                    }
                }
                else
                {
                    lowest = (AD[axisIndex]) + (AE[axisIndex][0]);
                    if (lowest > (extents[axisIndex]))
                    {
                        if (lowest + ((fTime) * (axisVelocity)) > (extents[axisIndex]))
                            return false;
                        crossing = ((extents[axisIndex]) - lowest) / (axisVelocity);
                        if (crossing > (fIntrTime))
                        {
                            (fIntrTime) = crossing;
                            (hitAxis) = (axisIndex + 2);
                            (hitCorner) = 1;
                            (hitSide) = 1;
                        }
                    }
                }
            }
            else if ((AD[axisIndex]) < -(extents[axisIndex]))
            {
                float highest;
                if ((AE[axisIndex][0]) <= 0.0f)
                {
                    if ((AE[axisIndex][1]) <= 0.0f)
                    {
                        if ((AD[axisIndex]) + ((fTime) * (axisVelocity)) < -(extents[axisIndex]))
                            return false;
                        crossing = -((extents[axisIndex]) + (AD[axisIndex])) / (axisVelocity);
                        if (crossing > (fIntrTime))
                        {
                            (fIntrTime) = crossing;
                            (hitAxis) = (axisIndex + 2);
                            (hitCorner) = 0;
                            (hitSide) = -1;
                        }
                    }
                    else
                    {
                        highest = (AD[axisIndex]) + (AE[axisIndex][1]);
                        if (highest < -(extents[axisIndex]))
                        {
                            if (highest + ((fTime) * (axisVelocity)) < -(extents[axisIndex]))
                                return false;
                            crossing = -((extents[axisIndex]) + highest) / (axisVelocity);
                            if (crossing > (fIntrTime))
                            {
                                (fIntrTime) = crossing;
                                (hitAxis) = (axisIndex + 2);
                                (hitCorner) = 2;
                                (hitSide) = -1;
                            }
                        }
                    }
                }
                else if ((AE[axisIndex][1]) >= (AE[axisIndex][0]))
                {
                    highest = (AD[axisIndex]) + (AE[axisIndex][1]);
                    if (highest < -(extents[axisIndex]))
                    {
                        if (highest + ((fTime) * (axisVelocity)) < -(extents[axisIndex]))
                            return false;
                        crossing = -((extents[axisIndex]) + highest) / (axisVelocity);
                        if (crossing > (fIntrTime))
                        {
                            (fIntrTime) = crossing;
                            (hitAxis) = (axisIndex + 2);
                            (hitCorner) = 2;
                            (hitSide) = -1;
                        }
                    }
                }
                else
                {
                    highest = (AD[axisIndex]) + (AE[axisIndex][0]);
                    if (highest < -(extents[axisIndex]))
                    {
                        if (highest + ((fTime) * (axisVelocity)) < -(extents[axisIndex]))
                            return false;
                        crossing = -((extents[axisIndex]) + highest) / (axisVelocity);
                        if (crossing > (fIntrTime))
                        {
                            (fIntrTime) = crossing;
                            (hitAxis) = (axisIndex + 2);
                            (hitCorner) = 1;
                            (hitSide) = -1;
                        }
                    }
                }
            }
        }
    }

    // the box's first axis crossed with edge 0
    NiPoint3 cross00;
    cross00 = CrossProduct(axes[0], edges[0]);
    float cross00Offset = cross00.Dot(offset);
    float cross00Velocity = cross00.Dot(relativeVelocity);
    radius = (extents[1] * NiAbs(AE[2][0])) + (extents[2] * NiAbs(AE[1][0]));
    {
        float crossing;
        if ((cross00Offset) > (radius))
        {
            if ((axisNormal[0]) >= 0.0f)
            {
                if ((cross00Offset) + ((fTime) * (cross00Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross00Offset)) / (cross00Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (5);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross00Offset) + (axisNormal[0]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross00Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross00Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (5);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross00Offset) < -(radius))
        {
            if ((axisNormal[0]) <= 0.0f)
            {
                if ((cross00Offset) + ((fTime) * (cross00Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross00Offset)) / (cross00Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (5);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross00Offset) + (axisNormal[0]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross00Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross00Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (5);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's first axis crossed with edge 1
    NiPoint3 cross01;
    cross01 = CrossProduct(axes[0], edges[1]);
    float cross01Offset = cross01.Dot(offset);
    float cross01Velocity = cross01.Dot(relativeVelocity);
    radius = (extents[1] * NiAbs(AE[2][1])) + (extents[2] * NiAbs(AE[1][1]));
    {
        float crossing;
        if ((cross01Offset) > (radius))
        {
            if ((-axisNormal[0]) >= 0.0f)
            {
                if ((cross01Offset) + ((fTime) * (cross01Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross01Offset)) / (cross01Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (6);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross01Offset) + (-axisNormal[0]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross01Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross01Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (6);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross01Offset) < -(radius))
        {
            if ((-axisNormal[0]) <= 0.0f)
            {
                if ((cross01Offset) + ((fTime) * (cross01Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross01Offset)) / (cross01Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (6);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross01Offset) + (-axisNormal[0]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross01Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross01Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (6);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's first axis crossed with the third edge (edge 1 minus edge 0)
    AE[1][2] = AE[1][1] - AE[1][0];
    AE[2][2] = AE[2][1] - AE[2][0];
    float cross02Offset = cross01Offset - cross00Offset;
    float cross02Velocity = cross01Velocity - cross00Velocity;
    radius = (extents[1] * NiAbs(AE[2][2])) + (extents[2] * NiAbs(AE[1][2]));
    {
        float crossing;
        if ((cross02Offset) > (radius))
        {
            if ((-axisNormal[0]) >= 0.0f)
            {
                if ((cross02Offset) + ((fTime) * (cross02Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross02Offset)) / (cross02Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (7);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross02Offset) + (-axisNormal[0]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross02Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross02Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (7);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross02Offset) < -(radius))
        {
            if ((-axisNormal[0]) <= 0.0f)
            {
                if ((cross02Offset) + ((fTime) * (cross02Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross02Offset)) / (cross02Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (7);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross02Offset) + (-axisNormal[0]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross02Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross02Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (7);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's second axis crossed with edge 0
    NiPoint3 cross10;
    cross10 = CrossProduct(axes[1], edges[0]);
    float cross10Offset = cross10.Dot(offset);
    float cross10Velocity = cross10.Dot(relativeVelocity);
    radius = (extents[0] * NiAbs(AE[2][0])) + (extents[2] * NiAbs(AE[0][0]));
    {
        float crossing;
        if ((cross10Offset) > (radius))
        {
            if ((axisNormal[1]) >= 0.0f)
            {
                if ((cross10Offset) + ((fTime) * (cross10Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross10Offset)) / (cross10Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (8);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross10Offset) + (axisNormal[1]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross10Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross10Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (8);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross10Offset) < -(radius))
        {
            if ((axisNormal[1]) <= 0.0f)
            {
                if ((cross10Offset) + ((fTime) * (cross10Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross10Offset)) / (cross10Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (8);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross10Offset) + (axisNormal[1]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross10Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross10Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (8);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's second axis crossed with edge 1
    NiPoint3 cross11;
    cross11 = CrossProduct(axes[1], edges[1]);
    float cross11Offset = cross11.Dot(offset);
    float cross11Velocity = cross11.Dot(relativeVelocity);
    radius = (extents[0] * NiAbs(AE[2][1])) + (extents[2] * NiAbs(AE[0][1]));
    {
        float crossing;
        if ((cross11Offset) > (radius))
        {
            if ((-axisNormal[1]) >= 0.0f)
            {
                if ((cross11Offset) + ((fTime) * (cross11Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross11Offset)) / (cross11Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (9);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross11Offset) + (-axisNormal[1]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross11Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross11Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (9);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross11Offset) < -(radius))
        {
            if ((-axisNormal[1]) <= 0.0f)
            {
                if ((cross11Offset) + ((fTime) * (cross11Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross11Offset)) / (cross11Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (9);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross11Offset) + (-axisNormal[1]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross11Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross11Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (9);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's second axis crossed with the third edge (edge 1 minus edge 0)
    AE[0][2] = AE[0][1] - AE[0][0];
    float cross12Offset = cross11Offset - cross10Offset;
    float cross12Velocity = cross11Velocity - cross10Velocity;
    radius = (extents[0] * NiAbs(AE[2][2])) + (extents[2] * NiAbs(AE[0][2]));
    {
        float crossing;
        if ((cross12Offset) > (radius))
        {
            if ((-axisNormal[1]) >= 0.0f)
            {
                if ((cross12Offset) + ((fTime) * (cross12Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross12Offset)) / (cross12Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (10);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross12Offset) + (-axisNormal[1]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross12Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross12Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (10);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross12Offset) < -(radius))
        {
            if ((-axisNormal[1]) <= 0.0f)
            {
                if ((cross12Offset) + ((fTime) * (cross12Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross12Offset)) / (cross12Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (10);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross12Offset) + (-axisNormal[1]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross12Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross12Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (10);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's third axis crossed with edge 0
    NiPoint3 cross20;
    cross20 = CrossProduct(axes[2], edges[0]);
    float cross20Offset = cross20.Dot(offset);
    float cross20Velocity = cross20.Dot(relativeVelocity);
    radius = (extents[0] * NiAbs(AE[1][0])) + (extents[1] * NiAbs(AE[0][0]));
    {
        float crossing;
        if ((cross20Offset) > (radius))
        {
            if ((axisNormal[2]) >= 0.0f)
            {
                if ((cross20Offset) + ((fTime) * (cross20Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross20Offset)) / (cross20Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (11);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross20Offset) + (axisNormal[2]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross20Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross20Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (11);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross20Offset) < -(radius))
        {
            if ((axisNormal[2]) <= 0.0f)
            {
                if ((cross20Offset) + ((fTime) * (cross20Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross20Offset)) / (cross20Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (11);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross20Offset) + (axisNormal[2]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross20Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross20Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (11);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's third axis crossed with edge 1
    NiPoint3 cross21;
    cross21 = CrossProduct(axes[2], edges[1]);
    float cross21Offset = cross21.Dot(offset);
    float cross21Velocity = cross21.Dot(relativeVelocity);
    radius = (extents[0] * NiAbs(AE[1][1])) + (extents[1] * NiAbs(AE[0][1]));
    {
        float crossing;
        if ((cross21Offset) > (radius))
        {
            if ((-axisNormal[2]) >= 0.0f)
            {
                if ((cross21Offset) + ((fTime) * (cross21Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross21Offset)) / (cross21Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (12);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross21Offset) + (-axisNormal[2]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross21Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross21Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (12);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross21Offset) < -(radius))
        {
            if ((-axisNormal[2]) <= 0.0f)
            {
                if ((cross21Offset) + ((fTime) * (cross21Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross21Offset)) / (cross21Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (12);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross21Offset) + (-axisNormal[2]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross21Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross21Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (12);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the box's third axis crossed with the third edge (edge 1 minus edge 0)
    float cross22Offset = cross21Offset - cross20Offset;
    float cross22Velocity = cross21Velocity - cross20Velocity;
    radius = (extents[0] * NiAbs(AE[1][2])) + (extents[1] * NiAbs(AE[0][2]));
    {
        float crossing;
        if ((cross22Offset) > (radius))
        {
            if ((-axisNormal[2]) >= 0.0f)
            {
                if ((cross22Offset) + ((fTime) * (cross22Velocity)) > (radius))
                    return false;
                crossing = ((radius) - (cross22Offset)) / (cross22Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (13);
                    (hitCorner) = 0;
                    (hitSide) = 1;
                }
            }
            else
            {
                float lowest = (cross22Offset) + (-axisNormal[2]);
                if (lowest > (radius))
                {
                    if (lowest + ((fTime) * (cross22Velocity)) > (radius))
                        return false;
                    crossing = ((radius) - lowest) / (cross22Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (13);
                        (hitCorner) = 1;
                        (hitSide) = 1;
                    }
                }
            }
        }
        else if ((cross22Offset) < -(radius))
        {
            if ((-axisNormal[2]) <= 0.0f)
            {
                if ((cross22Offset) + ((fTime) * (cross22Velocity)) < -(radius))
                    return false;
                crossing = -((radius) + (cross22Offset)) / (cross22Velocity);
                if (crossing > (fIntrTime))
                {
                    (fIntrTime) = crossing;
                    (hitAxis) = (13);
                    (hitCorner) = 0;
                    (hitSide) = -1;
                }
            }
            else
            {
                float highest = (cross22Offset) + (-axisNormal[2]);
                if (highest < -(radius))
                {
                    if (highest + ((fTime) * (cross22Velocity)) < -(radius))
                        return false;
                    crossing = -((radius) + highest) / (cross22Velocity);
                    if (crossing > (fIntrTime))
                    {
                        (fIntrTime) = crossing;
                        (hitAxis) = (13);
                        (hitCorner) = 1;
                        (hitSide) = -1;
                    }
                }
            }
        }
    }

    // the contact point, on the feature the last separating axis names
    float coefficient[3];
    float numerator;
    float offsetCrossDot[3];
    float crossDot[3][3];
    NiPoint3 offsetCross[3];
    NiPoint3 cross02;
    NiPoint3 cross12;
    NiPoint3 cross22;

    switch (hitAxis)
    {
        case 0:  // already touching: a point from the triangle's corners and the box's centre, as the game computes it
        {
            const float oneThird = 1.0f / 3.0f;  // Q14: one third by name, kept for the bytes (the PDB lists no such local; without it 128 bytes differ)
            kIntrPt = kVert0;
            kIntrPt += kVert1;
            kIntrPt += kVert2;
            kIntrPt *= 0.5f * oneThird;
            kIntrPt += box.GetCenter();
            break;
        }
        case 1:  // the triangle's normal: a corner of the box
        {
            {
                if ((axisNormal[0]) > 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else if ((axisNormal[0]) < 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((axisNormal[1]) > 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else if ((axisNormal[1]) < 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            {
                if ((axisNormal[2]) > 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else if ((axisNormal[2]) < 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 2:  // a box axis: a corner of the triangle
        case 3:
        case 4:
        {
            if (hitCorner == 0)
            {
                kIntrPt = kV1;
                kIntrPt *= fIntrTime;
                kIntrPt += kVert0;
            }
            else if (hitCorner == 1)
            {
                kIntrPt = kV1;
                kIntrPt *= fIntrTime;
                kIntrPt += edges[0];
                kIntrPt += kVert0;
            }
            else
            {
                kIntrPt = kV1;
                kIntrPt *= fIntrTime;
                kIntrPt += edges[1];
                kIntrPt += kVert0;
            }
            break;
        }
        case 5:  // the box's first axis crossed with edge 0: an edge of each
        {
            {
                if ((AE[2][0]) > 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else if ((AE[2][0]) < 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            {
                if ((AE[1][0]) > 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else if ((AE[1][0]) < 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[0] = CrossProduct(offset, edges[0]);
            offsetCrossDot[0] = cross00.Dot(offsetCross[0]);
            crossDot[0][0] = cross00.Dot(cross00);
            crossDot[1][0] = cross00.Dot(cross10);
            crossDot[2][0] = cross00.Dot(cross20);
            numerator = offsetCrossDot[0] - (crossDot[1][0] * coefficient[1]) - (crossDot[2][0] * coefficient[2]);
            if (hitCorner == 0)
                coefficient[0] = numerator / crossDot[0][0];
            else
                coefficient[0] = (numerator - cross00.Dot(normal)) / crossDot[0][0];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 6:  // the box's first axis crossed with edge 1: an edge of each
        {
            {
                if ((AE[2][1]) > 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else if ((AE[2][1]) < 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            {
                if ((AE[1][1]) > 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else if ((AE[1][1]) < 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[1] = CrossProduct(offset, edges[1]);
            offsetCrossDot[1] = cross01.Dot(offsetCross[1]);
            crossDot[0][1] = cross01.Dot(cross01);
            crossDot[1][1] = cross01.Dot(cross11);
            crossDot[2][1] = cross01.Dot(cross21);
            numerator = offsetCrossDot[1] - (crossDot[1][1] * coefficient[1]) - (crossDot[2][1] * coefficient[2]);
            if (hitCorner == 0)
                coefficient[0] = numerator / crossDot[0][1];
            else
                coefficient[0] = (numerator + cross01.Dot(normal)) / crossDot[0][1];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 7:  // the box's first axis crossed with edge 2: an edge of each
        {
            edges[2] = edges[1];
            edges[2] -= edges[0];
            cross02 = CrossProduct(axes[0], edges[2]);
            cross12 = CrossProduct(axes[1], edges[2]);
            cross22 = CrossProduct(axes[2], edges[2]);

            {
                if ((AE[2][2]) > 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else if ((AE[2][2]) < 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            {
                if ((AE[1][2]) > 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else if ((AE[1][2]) < 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[2] = CrossProduct(offset, edges[2]);
            offsetCrossDot[2] = cross02.Dot(offsetCross[2]);
            crossDot[0][2] = cross02.Dot(cross02);
            crossDot[1][2] = cross02.Dot(cross12);
            crossDot[2][2] = cross02.Dot(cross22);
            numerator = offsetCrossDot[2] - (crossDot[1][2] * coefficient[1]) - (crossDot[2][2] * coefficient[2]);
            if (hitCorner == 0)
                coefficient[0] = numerator / crossDot[0][2];
            else
                coefficient[0] = (numerator + cross02.Dot(normal)) / crossDot[0][2];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 8:  // the box's second axis crossed with edge 0: an edge of each
        {
            {
                if ((AE[2][0]) > 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else if ((AE[2][0]) < 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((AE[0][0]) > 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else if ((AE[0][0]) < 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[0] = CrossProduct(offset, edges[0]);
            offsetCrossDot[0] = cross10.Dot(offsetCross[0]);
            crossDot[0][0] = cross10.Dot(cross00);
            crossDot[1][0] = cross10.Dot(cross10);
            crossDot[2][0] = cross10.Dot(cross20);
            numerator = offsetCrossDot[0] - (crossDot[0][0] * coefficient[0]) - (crossDot[2][0] * coefficient[2]);
            if (hitCorner == 0)
                coefficient[1] = numerator / crossDot[1][0];
            else
                coefficient[1] = (numerator - cross10.Dot(normal)) / crossDot[1][0];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 9:  // the box's second axis crossed with edge 1: an edge of each
        {
            {
                if ((AE[2][1]) > 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else if ((AE[2][1]) < 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((AE[0][1]) > 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else if ((AE[0][1]) < 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[1] = CrossProduct(offset, edges[1]);
            offsetCrossDot[1] = cross11.Dot(offsetCross[1]);
            crossDot[0][1] = cross11.Dot(cross01);
            crossDot[1][1] = cross11.Dot(cross11);
            crossDot[2][1] = cross11.Dot(cross21);
            numerator = offsetCrossDot[1] - (crossDot[0][1] * coefficient[0]) - (crossDot[2][1] * coefficient[2]);
            if (hitCorner == 0)
                coefficient[1] = numerator / crossDot[1][1];
            else
                coefficient[1] = (numerator + cross11.Dot(normal)) / crossDot[1][1];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 10:  // the box's second axis crossed with edge 2: an edge of each
        {
            edges[2] = edges[1];
            edges[2] -= edges[0];
            cross02 = CrossProduct(axes[0], edges[2]);
            cross12 = CrossProduct(axes[1], edges[2]);
            cross22 = CrossProduct(axes[2], edges[2]);

            {
                if ((AE[2][2]) > 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else if ((AE[2][2]) < 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((AE[0][2]) > 0.0f)
                    (coefficient[2]) = -(hitSide) * (extents[2]);
                else if ((AE[0][2]) < 0.0f)
                    (coefficient[2]) = (hitSide) * (extents[2]);
                else
                    (coefficient[2]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[2] = CrossProduct(offset, edges[2]);
            offsetCrossDot[2] = cross12.Dot(offsetCross[2]);
            crossDot[0][2] = cross12.Dot(cross02);
            crossDot[1][2] = cross12.Dot(cross12);
            crossDot[2][2] = cross12.Dot(cross22);
            numerator = offsetCrossDot[2] - (crossDot[0][2] * coefficient[0]) - (crossDot[2][2] * coefficient[2]);
            if (hitCorner == 0)
                coefficient[1] = numerator / crossDot[1][2];
            else
                coefficient[1] = (numerator + cross12.Dot(normal)) / crossDot[1][2];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 11:  // the box's third axis crossed with edge 0: an edge of each
        {
            {
                if ((AE[1][0]) > 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else if ((AE[1][0]) < 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((AE[0][0]) > 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else if ((AE[0][0]) < 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[0] = CrossProduct(offset, edges[0]);
            offsetCrossDot[0] = cross20.Dot(offsetCross[0]);
            crossDot[0][0] = cross20.Dot(cross00);
            crossDot[1][0] = cross20.Dot(cross10);
            crossDot[2][0] = cross20.Dot(cross20);
            numerator = offsetCrossDot[0] - (crossDot[0][0] * coefficient[0]) - (crossDot[1][0] * coefficient[1]);
            if (hitCorner == 0)
                coefficient[2] = numerator / crossDot[2][0];
            else
                coefficient[2] = (numerator - cross20.Dot(normal)) / crossDot[2][0];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 12:  // the box's third axis crossed with edge 1: an edge of each
        {
            {
                if ((AE[1][1]) > 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else if ((AE[1][1]) < 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((AE[0][1]) > 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else if ((AE[0][1]) < 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[1] = CrossProduct(offset, edges[1]);
            offsetCrossDot[1] = cross21.Dot(offsetCross[1]);
            crossDot[0][1] = cross21.Dot(cross01);
            crossDot[1][1] = cross21.Dot(cross11);
            crossDot[2][1] = cross21.Dot(cross21);
            numerator = offsetCrossDot[1] - (crossDot[0][1] * coefficient[0]) - (crossDot[1][1] * coefficient[1]);
            if (hitCorner == 0)
                coefficient[2] = numerator / crossDot[2][1];
            else
                coefficient[2] = (numerator + cross21.Dot(normal)) / crossDot[2][1];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
        case 13:  // the box's third axis crossed with edge 2: an edge of each
        {
            edges[2] = edges[1];
            edges[2] -= edges[0];
            cross02 = CrossProduct(axes[0], edges[2]);
            cross12 = CrossProduct(axes[1], edges[2]);
            cross22 = CrossProduct(axes[2], edges[2]);

            {
                if ((AE[1][2]) > 0.0f)
                    (coefficient[0]) = -(hitSide) * (extents[0]);
                else if ((AE[1][2]) < 0.0f)
                    (coefficient[0]) = (hitSide) * (extents[0]);
                else
                    (coefficient[0]) = 0.0f;
            }
            {
                if ((AE[0][2]) > 0.0f)
                    (coefficient[1]) = (hitSide) * (extents[1]);
                else if ((AE[0][2]) < 0.0f)
                    (coefficient[1]) = -(hitSide) * (extents[1]);
                else
                    (coefficient[1]) = 0.0f;
            }
            offset += (relativeVelocity * fIntrTime);
            offsetCross[2] = CrossProduct(offset, edges[2]);
            offsetCrossDot[2] = cross22.Dot(offsetCross[2]);
            crossDot[0][2] = cross22.Dot(cross02);
            crossDot[1][2] = cross22.Dot(cross12);
            crossDot[2][2] = cross22.Dot(cross22);
            numerator = offsetCrossDot[2] - (crossDot[0][2] * coefficient[0]) - (crossDot[1][2] * coefficient[1]);
            if (hitCorner == 0)
                coefficient[2] = numerator / crossDot[2][2];
            else
                coefficient[2] = (numerator + cross22.Dot(normal)) / crossDot[2][2];

            {
                const NiPoint3& middle = (box).GetCenter();
                const NiPoint3* boxAxes = (box).GetAxes();
                for (int coordinate = 0; coordinate < 3; coordinate++)
                {
                    // Q14: these pointers stand in for the index operator the shared NiPoint3 lacks; without them 11,659 bytes differ (12,892 B instead of 12,920)
                    float* contact = &(kIntrPt).x;
                    const float* centre = &middle.x;
                    const float* moving = &(kV0).x;
                    const float* axis0 = &boxAxes[0].x;
                    const float* axis1 = &boxAxes[1].x;
                    const float* axis2 = &boxAxes[2].x;
                    contact[coordinate] = centre[coordinate] + (fIntrTime) * moving[coordinate]
                        + (coefficient)[0] * axis0[coordinate] + (coefficient)[1] * axis1[coordinate] + (coefficient)[2] * axis2[coordinate];
                }
            }
            break;
        }
    }

    // the normals are the triangle's, scaled to length 1
    if (bCalcNormals)
    {
        kNormal1 = normal;
        kNormal1.Unitize();
        kNormal0 = -kNormal1;
    }

    return true;
}
}   // namespace ns_NiBoxBV_BoxTriFindIntersect
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141bebd30  gamebryo/corelibs/nicollision/NiBoxBV.cpp:1511
namespace ns_NiBoxBV_GetNormal {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
  float Dot(const NiPoint3 &p) const { return z * p.z + (y * p.y + x * p.x); }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &p) {
    x -= p.x;
    y -= p.y;
    z -= p.z;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
extern float NiPoint3_Unitize(NiPoint3 *);
struct NiBoxBV {
  void *dispatch;
  NiPoint3 center, axis[3];
  NiPoint3 NiBoxBV_GetNormal(int xSide, int ySide, int zSide,
                         const NiPoint3 &direction) const;
};
NiPoint3 NiBoxBV::NiBoxBV_GetNormal(int iSign0, int iSign1, int iSign2,
                                    const NiPoint3 &kVelocity) const {
  NiPoint3 result(NiPoint3_ZERO);
  unsigned count = 0;
  bool all = (kVelocity == NiPoint3_ZERO) != 0;
  if (all || fabsf(axis[0].Dot(kVelocity)) > FLT_EPSILON) {
    if (iSign0 == 1) {
      result += axis[0];
      ++count;
    } else if (iSign0 == -1) {
      result -= axis[0];
      ++count;
    }
  }
  if (all || fabsf(axis[1].Dot(kVelocity)) > FLT_EPSILON) {
    if (iSign1 == 1) {
      result += axis[1];
      ++count;
    } else if (iSign1 == -1) {
      result -= axis[1];
      ++count;
    }
  }
  if (all || fabsf(axis[2].Dot(kVelocity)) > FLT_EPSILON) {
    if (iSign2 == 1) {
      result += axis[2];
      ++count;
    } else if (iSign2 == -1) {
      result -= axis[2];
      ++count;
    }
  }
  if (count != 1)
    NiPoint3_Unitize(&result);
  return result;
}
}   // namespace ns_NiBoxBV_GetNormal
