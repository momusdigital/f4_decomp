// Functions of gamebryo/corelibs/nicollision/NiOBBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <float.h>
#include "types/NiOBBRoot.h"

// @f4 0x141c08120  gamebryo/corelibs/nicollision/NiOBBox.cpp:46
namespace ns_NiOBBox_TestIntersection {
// src: PDB 1.10.155 (function name, parameter name)
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// src: PDB 1.10.155 (members, operators, Dot, Cross)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    float operator*(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }

    NiPoint3 Cross(const NiPoint3& other) const
    {
        return NiPoint3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
};

// src: PDB 1.10.155 (slot 0, members, accessors)
class NiOBBRoot
{
public:
    virtual ~NiOBBRoot();

    float GetDeltaTime() const { return m_fDeltaTime; }
    const NiPoint3& GetVelocity() const { return m_velocity; }

    float m_fDeltaTime;
    uint8_t unknown00c[0x10];
    NiPoint3 m_velocity;
    uint8_t unknown028[0x58];
};

// src: PC_PDB_2019 0x141c08120 (class and function name)
// src: PDB 1.10.155 (members, parameter name)
class NiOBBox
{
public:
    int TestIntersection(const NiOBBox& box);

    uint8_t unknown000[0x3c];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// Do two oriented boxes touch at any time during the root's time step? Each box moves with its root's velocity.
// Returns 0 as soon as one axis separates them over the whole step, 1 when none does.
int NiOBBox::TestIntersection(const NiOBBox& box)
{
    const NiPoint3* thisAxis = m_wBasis;
    const NiPoint3* boxAxis = box.m_wBasis;
    const float* thisExtent = m_wExtent;
    const float* boxExtent = box.m_wExtent;

    NiPoint3 centerOffset = box.m_wCenter - m_wCenter;
    NiPoint3 relativeVelocity = box.m_pRoot->GetVelocity() - m_pRoot->GetVelocity();
    float deltaTime = m_pRoot->GetDeltaTime();

    // Kept for the edge-pair axes: the dot product of every pair of axes, and the offset of the centres along
    // this box's axes at the start and at the end of the step.
    float axisDot[3][3];
    float startOffset[3];
    float endOffset[3];

    // This box's first axis.
    axisDot[0][0] = thisAxis[0] * boxAxis[0];
    axisDot[0][1] = thisAxis[0] * boxAxis[1];
    axisDot[0][2] = thisAxis[0] * boxAxis[2];
    startOffset[0] = thisAxis[0] * centerOffset;
    endOffset[0] = startOffset[0] + deltaTime * (thisAxis[0] * relativeVelocity);
    float thisRadius = NiAbs(thisExtent[0]);
    float boxRadius = NiAbs(boxExtent[0] * axisDot[0][0]) + NiAbs(boxExtent[1] * axisDot[0][1]) +
        NiAbs(boxExtent[2] * axisDot[0][2]);
    float reach = thisRadius + boxRadius;
    if ((startOffset[0] > reach && endOffset[0] > reach) || (startOffset[0] < -reach && endOffset[0] < -reach))
        return 0;

    // This box's second axis.
    axisDot[1][0] = thisAxis[1] * boxAxis[0];
    axisDot[1][1] = thisAxis[1] * boxAxis[1];
    axisDot[1][2] = thisAxis[1] * boxAxis[2];
    startOffset[1] = thisAxis[1] * centerOffset;
    endOffset[1] = startOffset[1] + deltaTime * (thisAxis[1] * relativeVelocity);
    thisRadius = NiAbs(thisExtent[1]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[1][0]) + NiAbs(boxExtent[1] * axisDot[1][1]) +
        NiAbs(boxExtent[2] * axisDot[1][2]);
    reach = thisRadius + boxRadius;
    if ((startOffset[1] > reach && endOffset[1] > reach) || (startOffset[1] < -reach && endOffset[1] < -reach))
        return 0;

    // This box's third axis.
    axisDot[2][0] = thisAxis[2] * boxAxis[0];
    axisDot[2][1] = thisAxis[2] * boxAxis[1];
    axisDot[2][2] = thisAxis[2] * boxAxis[2];
    startOffset[2] = thisAxis[2] * centerOffset;
    endOffset[2] = startOffset[2] + deltaTime * (thisAxis[2] * relativeVelocity);
    thisRadius = NiAbs(thisExtent[2]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[2][0]) + NiAbs(boxExtent[1] * axisDot[2][1]) +
        NiAbs(boxExtent[2] * axisDot[2][2]);
    reach = thisRadius + boxRadius;
    if ((startOffset[2] > reach && endOffset[2] > reach) || (startOffset[2] < -reach && endOffset[2] < -reach))
        return 0;

    // The other box's first axis.
    thisRadius = NiAbs(thisExtent[0] * axisDot[0][0]) + NiAbs(thisExtent[1] * axisDot[1][0]) +
        NiAbs(thisExtent[2] * axisDot[2][0]);
    boxRadius = NiAbs(boxExtent[0]);
    reach = thisRadius + boxRadius;
    float startDistance = boxAxis[0] * centerOffset;
    float endDistance = startDistance + deltaTime * (boxAxis[0] * relativeVelocity);
    if ((startDistance > reach && endDistance > reach) || (startDistance < -reach && endDistance < -reach))
        return 0;

    // The other box's second axis.
    thisRadius = NiAbs(thisExtent[0] * axisDot[0][1]) + NiAbs(thisExtent[1] * axisDot[1][1]) +
        NiAbs(thisExtent[2] * axisDot[2][1]);
    boxRadius = NiAbs(boxExtent[1]);
    reach = thisRadius + boxRadius;
    startDistance = boxAxis[1] * centerOffset;
    endDistance = startDistance + deltaTime * (boxAxis[1] * relativeVelocity);
    if ((startDistance > reach && endDistance > reach) || (startDistance < -reach && endDistance < -reach))
        return 0;

    // The other box's third axis.
    thisRadius = NiAbs(thisExtent[0] * axisDot[0][2]) + NiAbs(thisExtent[1] * axisDot[1][2]) +
        NiAbs(thisExtent[2] * axisDot[2][2]);
    boxRadius = NiAbs(boxExtent[2]);
    reach = thisRadius + boxRadius;
    startDistance = boxAxis[2] * centerOffset;
    endDistance = startDistance + deltaTime * (boxAxis[2] * relativeVelocity);
    if ((startDistance > reach && endDistance > reach) || (startDistance < -reach && endDistance < -reach))
        return 0;

    // The nine cross products of one axis from each box. The end distance is only worked out when the start
    // distance is already outside.
    // First axis of this box with the first axis of the other.
    thisRadius = NiAbs(thisExtent[1] * axisDot[2][0]) + NiAbs(thisExtent[2] * axisDot[1][0]);
    boxRadius = NiAbs(boxExtent[1] * axisDot[0][2]) + NiAbs(boxExtent[2] * axisDot[0][1]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[2] * axisDot[1][0] - startOffset[1] * axisDot[2][0];
    if (startDistance > reach)
    {
        endDistance = endOffset[2] * axisDot[1][0] - endOffset[1] * axisDot[2][0];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[2] * axisDot[1][0] - endOffset[1] * axisDot[2][0];
        if (endDistance < -reach)
            return 0;
    }

    // First with second.
    thisRadius = NiAbs(thisExtent[1] * axisDot[2][1]) + NiAbs(thisExtent[2] * axisDot[1][1]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[0][2]) + NiAbs(boxExtent[2] * axisDot[0][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[2] * axisDot[1][1] - startOffset[1] * axisDot[2][1];
    if (startDistance > reach)
    {
        endDistance = endOffset[2] * axisDot[1][1] - endOffset[1] * axisDot[2][1];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[2] * axisDot[1][1] - endOffset[1] * axisDot[2][1];
        if (endDistance < -reach)
            return 0;
    }

    // First with third.
    thisRadius = NiAbs(thisExtent[1] * axisDot[2][2]) + NiAbs(thisExtent[2] * axisDot[1][2]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[0][1]) + NiAbs(boxExtent[1] * axisDot[0][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[2] * axisDot[1][2] - startOffset[1] * axisDot[2][2];
    if (startDistance > reach)
    {
        endDistance = endOffset[2] * axisDot[1][2] - endOffset[1] * axisDot[2][2];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[2] * axisDot[1][2] - endOffset[1] * axisDot[2][2];
        if (endDistance < -reach)
            return 0;
    }

    // Second with first.
    thisRadius = NiAbs(thisExtent[0] * axisDot[2][0]) + NiAbs(thisExtent[2] * axisDot[0][0]);
    boxRadius = NiAbs(boxExtent[1] * axisDot[1][2]) + NiAbs(boxExtent[2] * axisDot[1][1]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[0] * axisDot[2][0] - startOffset[2] * axisDot[0][0];
    if (startDistance > reach)
    {
        endDistance = endOffset[0] * axisDot[2][0] - endOffset[2] * axisDot[0][0];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[0] * axisDot[2][0] - endOffset[2] * axisDot[0][0];
        if (endDistance < -reach)
            return 0;
    }

    // Second with second.
    thisRadius = NiAbs(thisExtent[0] * axisDot[2][1]) + NiAbs(thisExtent[2] * axisDot[0][1]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[1][2]) + NiAbs(boxExtent[2] * axisDot[1][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[0] * axisDot[2][1] - startOffset[2] * axisDot[0][1];
    if (startDistance > reach)
    {
        endDistance = endOffset[0] * axisDot[2][1] - endOffset[2] * axisDot[0][1];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[0] * axisDot[2][1] - endOffset[2] * axisDot[0][1];
        if (endDistance < -reach)
            return 0;
    }

    // Second with third.
    thisRadius = NiAbs(thisExtent[0] * axisDot[2][2]) + NiAbs(thisExtent[2] * axisDot[0][2]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[1][1]) + NiAbs(boxExtent[1] * axisDot[1][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[0] * axisDot[2][2] - startOffset[2] * axisDot[0][2];
    if (startDistance > reach)
    {
        endDistance = endOffset[0] * axisDot[2][2] - endOffset[2] * axisDot[0][2];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[0] * axisDot[2][2] - endOffset[2] * axisDot[0][2];
        if (endDistance < -reach)
            return 0;
    }

    // Third with first.
    thisRadius = NiAbs(thisExtent[0] * axisDot[1][0]) + NiAbs(thisExtent[1] * axisDot[0][0]);
    boxRadius = NiAbs(boxExtent[1] * axisDot[2][2]) + NiAbs(boxExtent[2] * axisDot[2][1]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[1] * axisDot[0][0] - startOffset[0] * axisDot[1][0];
    if (startDistance > reach)
    {
        endDistance = endOffset[1] * axisDot[0][0] - endOffset[0] * axisDot[1][0];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[1] * axisDot[0][0] - endOffset[0] * axisDot[1][0];
        if (endDistance < -reach)
            return 0;
    }

    // Third with second.
    thisRadius = NiAbs(thisExtent[0] * axisDot[1][1]) + NiAbs(thisExtent[1] * axisDot[0][1]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[2][2]) + NiAbs(boxExtent[2] * axisDot[2][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[1] * axisDot[0][1] - startOffset[0] * axisDot[1][1];
    if (startDistance > reach)
    {
        endDistance = endOffset[1] * axisDot[0][1] - endOffset[0] * axisDot[1][1];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[1] * axisDot[0][1] - endOffset[0] * axisDot[1][1];
        if (endDistance < -reach)
            return 0;
    }

    // Third with third.
    thisRadius = NiAbs(thisExtent[0] * axisDot[1][2]) + NiAbs(thisExtent[1] * axisDot[0][2]);
    boxRadius = NiAbs(boxExtent[0] * axisDot[2][1]) + NiAbs(boxExtent[1] * axisDot[2][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[1] * axisDot[0][2] - startOffset[0] * axisDot[1][2];
    if (startDistance > reach)
    {
        endDistance = endOffset[1] * axisDot[0][2] - endOffset[0] * axisDot[1][2];
        if (endDistance > reach)
            return 0;
    }
    else if (startDistance < -reach)
    {
        endDistance = endOffset[1] * axisDot[0][2] - endOffset[0] * axisDot[1][2];
        if (endDistance < -reach)
            return 0;
    }

    // No fixed axis separates the boxes. Seen along the relative motion they can still pass beside each other,
    // so test the six axes made of the velocity crossed with each box axis.
    NiPoint3 velocityCrossOffset = relativeVelocity.Cross(centerOffset);
    float velocityOnThis[3];
    float velocityOnBox[3];

    // The velocity crossed with this box's first axis.
    velocityOnThis[1] = relativeVelocity.Dot(thisAxis[1]);
    velocityOnThis[2] = relativeVelocity.Dot(thisAxis[2]);
    float distance = NiAbs(thisAxis[0].Dot(velocityCrossOffset));
    float thisSpan = thisExtent[1] * NiAbs(velocityOnThis[2]) + thisExtent[2] * NiAbs(velocityOnThis[1]);
    float boxSpan = boxExtent[0] * NiAbs(axisDot[1][0] * velocityOnThis[2] - axisDot[2][0] * velocityOnThis[1]) +
        boxExtent[1] * NiAbs(axisDot[1][1] * velocityOnThis[2] - axisDot[2][1] * velocityOnThis[1]) +
        boxExtent[2] * NiAbs(axisDot[1][2] * velocityOnThis[2] - axisDot[2][2] * velocityOnThis[1]);
    float span = thisSpan + boxSpan;
    if (distance > span)
        return 0;

    // With this box's second axis.
    velocityOnThis[0] = relativeVelocity.Dot(thisAxis[0]);
    distance = NiAbs(thisAxis[1].Dot(velocityCrossOffset));
    thisSpan = thisExtent[2] * NiAbs(velocityOnThis[0]) + thisExtent[0] * NiAbs(velocityOnThis[2]);
    boxSpan = boxExtent[0] * NiAbs(axisDot[2][0] * velocityOnThis[0] - axisDot[0][0] * velocityOnThis[2]) +
        boxExtent[1] * NiAbs(axisDot[2][1] * velocityOnThis[0] - axisDot[0][1] * velocityOnThis[2]) +
        boxExtent[2] * NiAbs(axisDot[2][2] * velocityOnThis[0] - axisDot[0][2] * velocityOnThis[2]);
    span = thisSpan + boxSpan;
    if (distance > span)
        return 0;

    // With this box's third axis.
    distance = NiAbs(thisAxis[2].Dot(velocityCrossOffset));
    thisSpan = thisExtent[0] * NiAbs(velocityOnThis[1]) + thisExtent[1] * NiAbs(velocityOnThis[0]);
    boxSpan = boxExtent[0] * NiAbs(axisDot[0][0] * velocityOnThis[1] - axisDot[1][0] * velocityOnThis[0]) +
        boxExtent[1] * NiAbs(axisDot[0][1] * velocityOnThis[1] - axisDot[1][1] * velocityOnThis[0]) +
        boxExtent[2] * NiAbs(axisDot[0][2] * velocityOnThis[1] - axisDot[1][2] * velocityOnThis[0]);
    span = thisSpan + boxSpan;
    if (distance > span)
        return 0;

    // With the other box's first axis.
    velocityOnBox[1] = relativeVelocity.Dot(boxAxis[1]);
    velocityOnBox[2] = relativeVelocity.Dot(boxAxis[2]);
    distance = NiAbs(boxAxis[0].Dot(velocityCrossOffset));
    thisSpan = thisExtent[0] * NiAbs(axisDot[0][1] * velocityOnBox[2] - axisDot[0][2] * velocityOnBox[1]) +
        thisExtent[1] * NiAbs(axisDot[1][1] * velocityOnBox[2] - axisDot[1][2] * velocityOnBox[1]) +
        thisExtent[2] * NiAbs(axisDot[2][1] * velocityOnBox[2] - axisDot[2][2] * velocityOnBox[1]);
    boxSpan = boxExtent[1] * NiAbs(velocityOnBox[2]) + boxExtent[2] * NiAbs(velocityOnBox[1]);
    span = thisSpan + boxSpan;
    if (distance > span)
        return 0;

    // With the other box's second axis.
    velocityOnBox[0] = relativeVelocity.Dot(boxAxis[0]);
    distance = NiAbs(boxAxis[1].Dot(velocityCrossOffset));
    thisSpan = thisExtent[0] * NiAbs(axisDot[0][2] * velocityOnBox[0] - axisDot[0][0] * velocityOnBox[2]) +
        thisExtent[1] * NiAbs(axisDot[1][2] * velocityOnBox[0] - axisDot[1][0] * velocityOnBox[2]) +
        thisExtent[2] * NiAbs(axisDot[2][2] * velocityOnBox[0] - axisDot[2][0] * velocityOnBox[2]);
    boxSpan = boxExtent[2] * NiAbs(velocityOnBox[0]) + boxExtent[0] * NiAbs(velocityOnBox[2]);
    span = thisSpan + boxSpan;
    if (distance > span)
        return 0;

    // With the other box's third axis.
    distance = NiAbs(boxAxis[2].Dot(velocityCrossOffset));
    thisSpan = thisExtent[0] * NiAbs(axisDot[0][0] * velocityOnBox[1] - axisDot[0][1] * velocityOnBox[0]) +
        thisExtent[1] * NiAbs(axisDot[1][0] * velocityOnBox[1] - axisDot[1][1] * velocityOnBox[0]) +
        thisExtent[2] * NiAbs(axisDot[2][0] * velocityOnBox[1] - axisDot[2][1] * velocityOnBox[0]);
    boxSpan = boxExtent[0] * NiAbs(velocityOnBox[1]) + boxExtent[1] * NiAbs(velocityOnBox[0]);
    span = thisSpan + boxSpan;
    if (distance > span)
        return 0;

    return 1;
}
}   // namespace ns_NiOBBox_TestIntersection

// @f4 0x141c093f0  gamebryo/corelibs/nicollision/NiOBBox.cpp:439
namespace ns_NiOBBox_FindIntersection {
// src: PDB 1.10.155 (function name, parameter name)
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// src: PDB 1.10.155 (members, constructors, assignment, operators)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    NiPoint3(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    float operator*(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
};

inline NiPoint3 operator*(float scale, const NiPoint3& point)
{
    return NiPoint3(scale * point.x, scale * point.y, scale * point.z);
}

// src: PDB 1.10.155 (slot 0, members, accessors)
class NiOBBRoot
{
public:
    virtual ~NiOBBRoot();

    float GetDeltaTime() const { return m_fDeltaTime; }
    const NiPoint3& GetVelocity() const { return m_velocity; }

    float m_fDeltaTime;
    uint8_t unknown00c[0x10];
    NiPoint3 m_velocity;
    uint8_t unknown028[0x58];
};

// src: PC_PDB_2019 0x141c093f0 (class and function name)
// src: PDB 1.10.155 (members, parameter names, the locals C, x and y)
class NiOBBox
{
public:
    int FindIntersection(const NiOBBox& box, float& t, NiPoint3& p);

    uint8_t unknown000[0x3c];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// Which axis kept the boxes apart the longest: one of this box's axes, one of the other box's, or the cross
// product of one from each.
enum
{
    kAxisNone,
    kAxisThis0,
    kAxisThis1,
    kAxisThis2,
    kAxisBox0,
    kAxisBox1,
    kAxisBox2,
    kAxisEdge00,
    kAxisEdge01,
    kAxisEdge02,
    kAxisEdge10,
    kAxisEdge11,
    kAxisEdge12,
    kAxisEdge20,
    kAxisEdge21,
    kAxisEdge22
};

// When and where do two moving oriented boxes first touch during the root's time step? Returns 0 when one axis
// separates them over the whole step. Otherwise t is the latest time at which an axis stops separating them and p
// the point of contact on the feature that axis names.
int NiOBBox::FindIntersection(const NiOBBox& box, float& t, NiPoint3& p)
{
    const NiPoint3* thisAxis = m_wBasis;
    const NiPoint3* boxAxis = box.m_wBasis;
    const float* thisExtent = m_wExtent;
    const float* boxExtent = box.m_wExtent;

    float thisRadius, boxRadius, reach, startDistance, endDistance;

    // Kept for the edge-pair axes: the dot product of every pair of axes, and the offset of the centres along
    // this box's axes at the start and at the end of the step.
    float C[3][3];
    float startOffset[3], endOffset[3];

    NiPoint3 centerOffset = box.m_wCenter - m_wCenter;
    NiPoint3 relativeVelocity = box.m_pRoot->GetVelocity() - m_pRoot->GetVelocity();

    float deltaTime = m_pRoot->GetDeltaTime();

    int axis = kAxisNone, direction = 0;
    float crossingTime, latestTime = 0.0f;

    // This box's first axis.
    C[0][0] = thisAxis[0] * boxAxis[0];
    C[0][1] = thisAxis[0] * boxAxis[1];
    C[0][2] = thisAxis[0] * boxAxis[2];
    startDistance = startOffset[0] = thisAxis[0] * centerOffset;
    endDistance = endOffset[0] = startOffset[0] + deltaTime * (relativeVelocity * thisAxis[0]);
    thisRadius = NiAbs(thisExtent[0]);
    boxRadius = NiAbs(boxExtent[0] * C[0][0]) + NiAbs(boxExtent[1] * C[0][1]) +
        NiAbs(boxExtent[2] * C[0][2]);
    reach = thisRadius + boxRadius;
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisThis0;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisThis0;
            direction = -1;
        }
    }

    // This box's second axis.
    C[1][0] = thisAxis[1] * boxAxis[0];
    C[1][1] = thisAxis[1] * boxAxis[1];
    C[1][2] = thisAxis[1] * boxAxis[2];
    // As in the game, the tests of the second and third axes still use the first axis's two distances.
    startOffset[1] = thisAxis[1] * centerOffset;
    endOffset[1] = startOffset[1] + deltaTime * (thisAxis[1] * relativeVelocity);
    thisRadius = NiAbs(thisExtent[1]);
    boxRadius = NiAbs(boxExtent[0] * C[1][0]) + NiAbs(boxExtent[1] * C[1][1]) +
        NiAbs(boxExtent[2] * C[1][2]);
    reach = thisRadius + boxRadius;
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisThis1;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisThis1;
            direction = -1;
        }
    }

    // This box's third axis.
    C[2][0] = thisAxis[2] * boxAxis[0];
    C[2][1] = thisAxis[2] * boxAxis[1];
    C[2][2] = thisAxis[2] * boxAxis[2];
    startOffset[2] = thisAxis[2] * centerOffset;
    endOffset[2] = startOffset[2] + deltaTime * (thisAxis[2] * relativeVelocity);
    thisRadius = NiAbs(thisExtent[2]);
    boxRadius = NiAbs(boxExtent[0] * C[2][0]) + NiAbs(boxExtent[1] * C[2][1]) +
        NiAbs(boxExtent[2] * C[2][2]);
    reach = thisRadius + boxRadius;
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisThis2;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisThis2;
            direction = -1;
        }
    }

    // The other box's first axis.
    thisRadius = NiAbs(thisExtent[0] * C[0][0]) + NiAbs(thisExtent[1] * C[1][0]) +
        NiAbs(thisExtent[2] * C[2][0]);
    boxRadius = NiAbs(boxExtent[0]);
    reach = thisRadius + boxRadius;
    startDistance = boxAxis[0] * centerOffset;
    endDistance = startDistance + deltaTime * (boxAxis[0] * relativeVelocity);
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisBox0;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisBox0;
            direction = -1;
        }
    }

    // The other box's second axis.
    thisRadius = NiAbs(thisExtent[0] * C[0][1]) + NiAbs(thisExtent[1] * C[1][1]) +
        NiAbs(thisExtent[2] * C[2][1]);
    boxRadius = NiAbs(boxExtent[1]);
    reach = thisRadius + boxRadius;
    startDistance = boxAxis[1] * centerOffset;
    endDistance = startDistance + deltaTime * (boxAxis[1] * relativeVelocity);
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisBox1;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisBox1;
            direction = -1;
        }
    }

    // The other box's third axis.
    thisRadius = NiAbs(thisExtent[0] * C[0][2]) + NiAbs(thisExtent[1] * C[1][2]) +
        NiAbs(thisExtent[2] * C[2][2]);
    boxRadius = NiAbs(boxExtent[2]);
    reach = thisRadius + boxRadius;
    startDistance = boxAxis[2] * centerOffset;
    endDistance = startDistance + deltaTime * (boxAxis[2] * relativeVelocity);
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisBox2;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisBox2;
            direction = -1;
        }
    }

    // The cross product of this box's first axis and the other's first.
    thisRadius = NiAbs(thisExtent[1] * C[2][0]) + NiAbs(thisExtent[2] * C[1][0]);
    boxRadius = NiAbs(boxExtent[1] * C[0][2]) + NiAbs(boxExtent[2] * C[0][1]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[2] * C[1][0] - startOffset[1] * C[2][0];
    endDistance = endOffset[2] * C[1][0] - endOffset[1] * C[2][0];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge00;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge00;
            direction = -1;
        }
    }

    // The cross product of this box's first axis and the other's second.
    thisRadius = NiAbs(thisExtent[1] * C[2][1]) + NiAbs(thisExtent[2] * C[1][1]);
    boxRadius = NiAbs(boxExtent[0] * C[0][2]) + NiAbs(boxExtent[2] * C[0][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[2] * C[1][1] - startOffset[1] * C[2][1];
    endDistance = endOffset[2] * C[1][1] - endOffset[1] * C[2][1];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge01;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge01;
            direction = -1;
        }
    }

    // The cross product of this box's first axis and the other's third.
    thisRadius = NiAbs(thisExtent[1] * C[2][2]) + NiAbs(thisExtent[2] * C[1][2]);
    boxRadius = NiAbs(boxExtent[0] * C[0][1]) + NiAbs(boxExtent[1] * C[0][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[2] * C[1][2] - startOffset[1] * C[2][2];
    endDistance = endOffset[2] * C[1][2] - endOffset[1] * C[2][2];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge02;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge02;
            direction = -1;
        }
    }

    // The cross product of this box's second axis and the other's first.
    thisRadius = NiAbs(thisExtent[0] * C[2][0]) + NiAbs(thisExtent[2] * C[0][0]);
    boxRadius = NiAbs(boxExtent[1] * C[1][2]) + NiAbs(boxExtent[2] * C[1][1]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[0] * C[2][0] - startOffset[2] * C[0][0];
    endDistance = endOffset[0] * C[2][0] - endOffset[2] * C[0][0];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge10;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge10;
            direction = -1;
        }
    }

    // The cross product of this box's second axis and the other's second.
    thisRadius = NiAbs(thisExtent[0] * C[2][1]) + NiAbs(thisExtent[2] * C[0][1]);
    boxRadius = NiAbs(boxExtent[0] * C[1][2]) + NiAbs(boxExtent[2] * C[1][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[0] * C[2][1] - startOffset[2] * C[0][1];
    endDistance = endOffset[0] * C[2][1] - endOffset[2] * C[0][1];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge11;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge11;
            direction = -1;
        }
    }

    // The cross product of this box's second axis and the other's third.
    thisRadius = NiAbs(thisExtent[0] * C[2][2]) + NiAbs(thisExtent[2] * C[0][2]);
    boxRadius = NiAbs(boxExtent[0] * C[1][1]) + NiAbs(boxExtent[1] * C[1][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[0] * C[2][2] - startOffset[2] * C[0][2];
    endDistance = endOffset[0] * C[2][2] - endOffset[2] * C[0][2];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge12;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge12;
            direction = -1;
        }
    }

    // The cross product of this box's third axis and the other's first.
    thisRadius = NiAbs(thisExtent[0] * C[1][0]) + NiAbs(thisExtent[1] * C[0][0]);
    boxRadius = NiAbs(boxExtent[1] * C[2][2]) + NiAbs(boxExtent[2] * C[2][1]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[1] * C[0][0] - startOffset[0] * C[1][0];
    endDistance = endOffset[1] * C[0][0] - endOffset[0] * C[1][0];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge20;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge20;
            direction = -1;
        }
    }

    // The cross product of this box's third axis and the other's second.
    thisRadius = NiAbs(thisExtent[0] * C[1][1]) + NiAbs(thisExtent[1] * C[0][1]);
    boxRadius = NiAbs(boxExtent[0] * C[2][2]) + NiAbs(boxExtent[2] * C[2][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[1] * C[0][1] - startOffset[0] * C[1][1];
    endDistance = endOffset[1] * C[0][1] - endOffset[0] * C[1][1];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge21;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge21;
            direction = -1;
        }
    }

    // The cross product of this box's third axis and the other's third.
    thisRadius = NiAbs(thisExtent[0] * C[1][2]) + NiAbs(thisExtent[1] * C[0][2]);
    boxRadius = NiAbs(boxExtent[0] * C[2][1]) + NiAbs(boxExtent[1] * C[2][0]);
    reach = thisRadius + boxRadius;
    startDistance = startOffset[1] * C[0][2] - startOffset[0] * C[1][2];
    endDistance = endOffset[1] * C[0][2] - endOffset[0] * C[1][2];
    if (startDistance > reach)
    {
        if (endDistance > reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge22;
            direction = +1;
        }
    }
    else if (startDistance < -reach)
    {
        if (endDistance < -reach)
        {
            return 0;
        }
        crossingTime = deltaTime * (-reach - startDistance) / (endDistance - startDistance);
        if (crossingTime > latestTime)
        {
            latestTime = crossingTime;
            axis = kAxisEdge22;
            direction = -1;
        }
    }

    t = latestTime;

    // The point of contact.
    const float tolerance = 1e-06f;
    int i, j;
    float x[3], y[3], thisAlong, boxAlong, denominator, partial;
    NiPoint3 offsetAtContact;
    const NiPoint3& thisVelocity = m_pRoot->GetVelocity();
    const NiPoint3& boxVelocity = box.m_pRoot->GetVelocity();

    switch (axis)
    {
    case kAxisThis0:
    case kAxisThis1:
    case kAxisThis2:
    {
        // A face of this box: the touching corner of the other box.
        i = axis - 1;
        for (j = 0; j < 3; ++j)
        {
            if (C[i][j] > 0.0f)
            {
                y[j] = -direction * boxExtent[j];
            }
            else if (C[i][j] < 0.0f)
            {
                y[j] = direction * boxExtent[j];
            }
            else
            {
                y[j] = 0.0f;
            }
        }
        p = box.m_wCenter + t * boxVelocity + y[0] * boxAxis[0] + y[1] * boxAxis[1] + y[2] * boxAxis[2];
        break;
    }
    case kAxisBox0:
    case kAxisBox1:
    case kAxisBox2:
    {
        // A face of the other box: the touching corner of this box.
        j = axis - 4;
        for (i = 0; i < 3; ++i)
        {
            if (C[i][j] > 0.0f)
            {
                x[i] = direction * thisExtent[i];
            }
            else if (C[i][j] < 0.0f)
            {
                x[i] = -direction * thisExtent[i];
            }
            else
            {
                x[i] = 0.0f;
            }
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge00:
    {
        if (C[2][0] > 0.0f)
        {
            x[1] = -direction * thisExtent[1];
        }
        else if (C[2][0] < 0.0f)
        {
            x[1] = direction * thisExtent[1];
        }
        else
        {
            x[1] = 0.0f;
        }
        if (C[1][0] > 0.0f)
        {
            x[2] = direction * thisExtent[2];
        }
        else if (C[1][0] < 0.0f)
        {
            x[2] = -direction * thisExtent[2];
        }
        else
        {
            x[2] = 0.0f;
        }
        if (C[0][2] > 0.0f)
        {
            y[1] = -direction * boxExtent[1];
        }
        else if (C[0][2] < 0.0f)
        {
            y[1] = direction * boxExtent[1];
        }
        else
        {
            y[1] = 0.0f;
        }
        if (C[0][1] > 0.0f)
        {
            y[2] = direction * boxExtent[2];
        }
        else if (C[0][1] < 0.0f)
        {
            y[2] = -direction * boxExtent[2];
        }
        else
        {
            y[2] = 0.0f;
        }
        denominator = 1.0f - C[0][0] * C[0][0];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[0] * offsetAtContact;
            boxAlong = boxAxis[0] * offsetAtContact;
            partial = C[1][0] * x[1] + C[2][0] * x[2] - boxAlong;
            x[0] = (thisAlong + C[0][0] * partial + C[0][1] * y[1] + C[0][2] * y[2]) / denominator;
        }
        else
        {
            x[0] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge01:
    {
        if (C[2][1] > 0.0f)
        {
            x[1] = -direction * thisExtent[1];
        }
        else if (C[2][1] < 0.0f)
        {
            x[1] = direction * thisExtent[1];
        }
        else
        {
            x[1] = 0.0f;
        }
        if (C[1][1] > 0.0f)
        {
            x[2] = direction * thisExtent[2];
        }
        else if (C[1][1] < 0.0f)
        {
            x[2] = -direction * thisExtent[2];
        }
        else
        {
            x[2] = 0.0f;
        }
        if (C[0][2] > 0.0f)
        {
            y[0] = direction * boxExtent[0];
        }
        else if (C[0][2] < 0.0f)
        {
            y[0] = -direction * boxExtent[0];
        }
        else
        {
            y[0] = 0.0f;
        }
        if (C[0][0] > 0.0f)
        {
            y[2] = -direction * boxExtent[2];
        }
        else if (C[0][0] < 0.0f)
        {
            y[2] = direction * boxExtent[2];
        }
        else
        {
            y[2] = 0.0f;
        }
        denominator = 1.0f - C[0][1] * C[0][1];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[0] * offsetAtContact;
            boxAlong = boxAxis[1] * offsetAtContact;
            partial = C[1][1] * x[1] + C[2][1] * x[2] - boxAlong;
            x[0] = (thisAlong + C[0][1] * partial + C[0][0] * y[0] + C[0][2] * y[2]) / denominator;
        }
        else
        {
            x[0] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge02:
    {
        if (C[2][2] > 0.0f)
        {
            x[1] = -direction * thisExtent[1];
        }
        else if (C[2][2] < 0.0f)
        {
            x[1] = direction * thisExtent[1];
        }
        else
        {
            x[1] = 0.0f;
        }
        if (C[1][2] > 0.0f)
        {
            x[2] = direction * thisExtent[2];
        }
        else if (C[1][2] < 0.0f)
        {
            x[2] = -direction * thisExtent[2];
        }
        else
        {
            x[2] = 0.0f;
        }
        if (C[0][1] > 0.0f)
        {
            y[0] = -direction * boxExtent[0];
        }
        else if (C[0][1] < 0.0f)
        {
            y[0] = direction * boxExtent[0];
        }
        else
        {
            y[0] = 0.0f;
        }
        if (C[0][0] > 0.0f)
        {
            y[1] = direction * boxExtent[1];
        }
        else if (C[0][0] < 0.0f)
        {
            y[1] = -direction * boxExtent[1];
        }
        else
        {
            y[1] = 0.0f;
        }
        denominator = 1.0f - C[0][2] * C[0][2];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[0] * offsetAtContact;
            boxAlong = boxAxis[2] * offsetAtContact;
            partial = C[1][2] * x[1] + C[2][2] * x[2] - boxAlong;
            x[0] = (thisAlong + C[0][2] * partial + C[0][0] * y[0] + C[0][1] * y[1]) / denominator;
        }
        else
        {
            x[0] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge10:
    {
        if (C[2][0] > 0.0f)
        {
            x[0] = direction * thisExtent[0];
        }
        else if (C[2][0] < 0.0f)
        {
            x[0] = -direction * thisExtent[0];
        }
        else
        {
            x[0] = 0.0f;
        }
        if (C[0][0] > 0.0f)
        {
            x[2] = -direction * thisExtent[2];
        }
        else if (C[0][0] < 0.0f)
        {
            x[2] = direction * thisExtent[2];
        }
        else
        {
            x[2] = 0.0f;
        }
        if (C[1][2] > 0.0f)
        {
            y[1] = -direction * boxExtent[1];
        }
        else if (C[1][2] < 0.0f)
        {
            y[1] = direction * boxExtent[1];
        }
        else
        {
            y[1] = 0.0f;
        }
        if (C[1][1] > 0.0f)
        {
            y[2] = direction * boxExtent[2];
        }
        else if (C[1][1] < 0.0f)
        {
            y[2] = -direction * boxExtent[2];
        }
        else
        {
            y[2] = 0.0f;
        }
        denominator = 1.0f - C[1][0] * C[1][0];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[1] * offsetAtContact;
            boxAlong = boxAxis[0] * offsetAtContact;
            partial = C[0][0] * x[0] + C[2][0] * x[2] - boxAlong;
            x[1] = (thisAlong + C[1][0] * partial + C[1][1] * y[1] + C[1][2] * y[2]) / denominator;
        }
        else
        {
            x[1] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge11:
    {
        if (C[2][1] > 0.0f)
        {
            x[0] = direction * thisExtent[0];
        }
        else if (C[2][1] < 0.0f)
        {
            x[0] = -direction * thisExtent[0];
        }
        else
        {
            x[0] = 0.0f;
        }
        if (C[0][1] > 0.0f)
        {
            x[2] = -direction * thisExtent[2];
        }
        else if (C[0][1] < 0.0f)
        {
            x[2] = direction * thisExtent[2];
        }
        else
        {
            x[2] = 0.0f;
        }
        if (C[1][2] > 0.0f)
        {
            y[0] = direction * boxExtent[0];
        }
        else if (C[1][2] < 0.0f)
        {
            y[0] = -direction * boxExtent[0];
        }
        else
        {
            y[0] = 0.0f;
        }
        if (C[1][0] > 0.0f)
        {
            y[2] = -direction * boxExtent[2];
        }
        else if (C[1][0] < 0.0f)
        {
            y[2] = direction * boxExtent[2];
        }
        else
        {
            y[2] = 0.0f;
        }
        denominator = 1.0f - C[1][1] * C[1][1];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[1] * offsetAtContact;
            boxAlong = boxAxis[1] * offsetAtContact;
            partial = C[0][1] * x[0] + C[2][1] * x[2] - boxAlong;
            x[1] = (thisAlong + C[1][1] * partial + C[1][0] * y[0] + C[1][2] * y[2]) / denominator;
        }
        else
        {
            x[1] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge12:
    {
        if (C[2][2] > 0.0f)
        {
            x[0] = direction * thisExtent[0];
        }
        else if (C[2][2] < 0.0f)
        {
            x[0] = -direction * thisExtent[0];
        }
        else
        {
            x[0] = 0.0f;
        }
        if (C[0][2] > 0.0f)
        {
            x[2] = -direction * thisExtent[2];
        }
        else if (C[0][2] < 0.0f)
        {
            x[2] = direction * thisExtent[2];
        }
        else
        {
            x[2] = 0.0f;
        }
        if (C[1][1] > 0.0f)
        {
            y[0] = -direction * boxExtent[0];
        }
        else if (C[1][1] < 0.0f)
        {
            y[0] = direction * boxExtent[0];
        }
        else
        {
            y[0] = 0.0f;
        }
        if (C[1][0] > 0.0f)
        {
            y[1] = direction * boxExtent[1];
        }
        else if (C[1][0] < 0.0f)
        {
            y[1] = -direction * boxExtent[1];
        }
        else
        {
            y[1] = 0.0f;
        }
        denominator = 1.0f - C[1][2] * C[1][2];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[1] * offsetAtContact;
            boxAlong = boxAxis[2] * offsetAtContact;
            partial = C[0][2] * x[0] + C[2][2] * x[2] - boxAlong;
            x[1] = (thisAlong + C[1][2] * partial + C[1][0] * y[0] + C[1][1] * y[1]) / denominator;
        }
        else
        {
            x[1] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge20:
    {
        if (C[1][0] > 0.0f)
        {
            x[0] = -direction * thisExtent[0];
        }
        else if (C[1][0] < 0.0f)
        {
            x[0] = direction * thisExtent[0];
        }
        else
        {
            x[0] = 0.0f;
        }
        if (C[0][0] > 0.0f)
        {
            x[1] = direction * thisExtent[1];
        }
        else if (C[0][0] < 0.0f)
        {
            x[1] = -direction * thisExtent[1];
        }
        else
        {
            x[1] = 0.0f;
        }
        if (C[2][2] > 0.0f)
        {
            y[1] = -direction * boxExtent[1];
        }
        else if (C[2][2] < 0.0f)
        {
            y[1] = direction * boxExtent[1];
        }
        else
        {
            y[1] = 0.0f;
        }
        if (C[2][1] > 0.0f)
        {
            y[2] = direction * boxExtent[2];
        }
        else if (C[2][1] < 0.0f)
        {
            y[2] = -direction * boxExtent[2];
        }
        else
        {
            y[2] = 0.0f;
        }
        denominator = 1.0f - C[2][0] * C[2][0];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[2] * offsetAtContact;
            boxAlong = boxAxis[0] * offsetAtContact;
            partial = C[0][0] * x[0] + C[1][0] * x[1] - boxAlong;
            x[2] = (thisAlong + C[2][0] * partial + C[2][1] * y[1] + C[2][2] * y[2]) / denominator;
        }
        else
        {
            x[2] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge21:
    {
        if (C[1][1] > 0.0f)
        {
            x[0] = -direction * thisExtent[0];
        }
        else if (C[1][1] < 0.0f)
        {
            x[0] = direction * thisExtent[0];
        }
        else
        {
            x[0] = 0.0f;
        }
        if (C[0][1] > 0.0f)
        {
            x[1] = direction * thisExtent[1];
        }
        else if (C[0][1] < 0.0f)
        {
            x[1] = -direction * thisExtent[1];
        }
        else
        {
            x[1] = 0.0f;
        }
        if (C[2][2] > 0.0f)
        {
            y[0] = direction * boxExtent[0];
        }
        else if (C[2][2] < 0.0f)
        {
            y[0] = -direction * boxExtent[0];
        }
        else
        {
            y[0] = 0.0f;
        }
        if (C[2][0] > 0.0f)
        {
            y[2] = -direction * boxExtent[2];
        }
        else if (C[2][0] < 0.0f)
        {
            y[2] = direction * boxExtent[2];
        }
        else
        {
            y[2] = 0.0f;
        }
        denominator = 1.0f - C[2][1] * C[2][1];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[2] * offsetAtContact;
            boxAlong = boxAxis[1] * offsetAtContact;
            partial = C[0][1] * x[0] + C[1][1] * x[1] - boxAlong;
            x[2] = (thisAlong + C[2][1] * partial + C[2][0] * y[0] + C[2][2] * y[2]) / denominator;
        }
        else
        {
            x[2] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    case kAxisEdge22:
    {
        if (C[1][2] > 0.0f)
        {
            x[0] = -direction * thisExtent[0];
        }
        else if (C[1][2] < 0.0f)
        {
            x[0] = direction * thisExtent[0];
        }
        else
        {
            x[0] = 0.0f;
        }
        if (C[0][2] > 0.0f)
        {
            x[1] = direction * thisExtent[1];
        }
        else if (C[0][2] < 0.0f)
        {
            x[1] = -direction * thisExtent[1];
        }
        else
        {
            x[1] = 0.0f;
        }
        if (C[2][1] > 0.0f)
        {
            y[0] = -direction * boxExtent[0];
        }
        else if (C[2][1] < 0.0f)
        {
            y[0] = direction * boxExtent[0];
        }
        else
        {
            y[0] = 0.0f;
        }
        if (C[2][0] > 0.0f)
        {
            y[1] = direction * boxExtent[1];
        }
        else if (C[2][0] < 0.0f)
        {
            y[1] = -direction * boxExtent[1];
        }
        else
        {
            y[1] = 0.0f;
        }
        denominator = 1.0f - C[2][2] * C[2][2];
        if (NiAbs(denominator) > tolerance)
        {
            offsetAtContact = centerOffset + t * relativeVelocity;
            thisAlong = thisAxis[2] * offsetAtContact;
            boxAlong = boxAxis[2] * offsetAtContact;
            partial = C[0][2] * x[0] + C[1][2] * x[1] - boxAlong;
            x[2] = (thisAlong + C[2][2] * partial + C[2][0] * y[0] + C[2][1] * y[1]) / denominator;
        }
        else
        {
            x[2] = 0.0f;
        }
        p = m_wCenter + t * thisVelocity + x[0] * thisAxis[0] + x[1] * thisAxis[1] + x[2] * thisAxis[2];
        break;
    }
    }

    return 1;
}
}   // namespace ns_NiOBBox_FindIntersection

// @f4 0x141c0ba70  gamebryo/corelibs/nicollision/NiOBBox.cpp:834
namespace ns_NiOBBox_ComputeNormal {
// src: PC_PDB_2019 0x141c0ba70 (function name)
// src: PDB 1.10.155 (class, member and parameter names, layouts)

// src: PDB 1.10.155 (members, constructors, assignment, the difference, the dot product, Unitize)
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
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    // scaled to unit length, or the zero vector when too short to scale
    void Unitize()
    {
        float length = sqrtf(x * x + y * y + z * z);
        if (length > 1e-06f)
        {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        }
        else
        {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, ComputeNormal and its parameters)
class NiOBBox
{
public:
    void ComputeNormal(const NiPoint3& p, NiPoint3& normal) const;

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// The normal of the world box at the point p on it: the box's axis across which it is flat, if it is flat, otherwise
// the normal of the ellipsoid through the box's corners, scaled to unit length.
void NiOBBox::ComputeNormal(const NiPoint3& p, NiPoint3& normal) const
{
    NiPoint3 extents(m_wExtent[0], m_wExtent[1], m_wExtent[2]);
    extents.Unitize();

    const float flatness = 1e-04f;
    if (extents.x <= flatness)
    {
        normal = m_wBasis[0];
        return;
    }
    if (extents.y <= flatness)
    {
        normal = m_wBasis[1];
        return;
    }
    if (extents.z <= flatness)
    {
        normal = m_wBasis[2];
        return;
    }

    NiPoint3 offset = p - m_wCenter;
    normal.x = (offset * m_wBasis[0]) / (m_wExtent[0] * m_wExtent[0]);
    normal.y = (offset * m_wBasis[1]) / (m_wExtent[1] * m_wExtent[1]);
    normal.z = (offset * m_wBasis[2]) / (m_wExtent[2] * m_wExtent[2]);
    normal.Unitize();
}
}   // namespace ns_NiOBBox_ComputeNormal

// @f4 0x141c0bc10  gamebryo/corelibs/nicollision/NiOBBox.cpp:877
namespace ns_NiOBBox_TestIntersection_NiPoint3 {
// src: PC_PDB_2019 0x141c0bc10 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)

// src: PDB 1.10.155 (NiAbs and its parameter): the absolute value through the float overload of fabs
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// src: PDB 1.10.155 (members, constructors, the difference, the dot product)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, GetWorldCenter, GetWorldBasis, GetWorldExtent, TestIntersection and its parameters)
class NiOBBox
{
public:
    const NiPoint3& GetWorldCenter() const { return m_wCenter; }
    const NiPoint3* GetWorldBasis() const { return m_wBasis; }
    const float* GetWorldExtent() const { return m_wExtent; }

    int TestIntersection(const NiPoint3& origin, const NiPoint3& dir);

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// Whether the line through origin along dir meets the world box ahead of origin: the slabs between each axis's two
// faces are clipped to the parameter range that lies inside all three; a line parallel to a slab must start inside it.
// 1 for a hit, 0 for a miss.
int NiOBBox::TestIntersection(const NiPoint3& origin, const NiPoint3& dir)
{
    float nearest = -FLT_MAX;
    float farthest = FLT_MAX;

    const NiPoint3* axes = GetWorldBasis();

    float afExtent[3] =
    {
        NiAbs(GetWorldExtent()[0]),
        NiAbs(GetWorldExtent()[1]),
        NiAbs(GetWorldExtent()[2])
    };

    NiPoint3 offset = GetWorldCenter() - origin;

    for (int i = 0; i < 3; i++)
    {
        float along = axes[i] * offset;
        float speed = axes[i] * dir;

        // 1e-07: the smallest slope that is not taken as parallel
        if (NiAbs(speed) > 1e-07f)
        {
            float inverse = 1.0f / speed;
            float entry = (along + afExtent[i]) * inverse;
            float exit = (along - afExtent[i]) * inverse;
            if (entry > exit)
            {
                float swap = entry;
                entry = exit;
                exit = swap;
            }

            if (entry > nearest)
            {
                nearest = entry;
            }

            if (exit < farthest)
            {
                farthest = exit;
            }

            if (nearest > farthest || farthest < 0.0f)
            {
                return 0;
            }
        }
        else if (NiAbs(along) > afExtent[i])
        {
            return 0;
        }
    }

    return 1;
}
}   // namespace ns_NiOBBox_TestIntersection_NiPoint3

// @f4 0x141c0bdf0  gamebryo/corelibs/nicollision/NiOBBox.cpp:931
struct BoxVector
{
    float x, y, z;
    BoxVector& operator=(const BoxVector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct BoxFrame
{
    BoxVector center;
    BoxVector axis[3];
    BoxVector extent;
};

struct RayBox
{
    BoxFrame model, world;
};

int NiOBBox_FindIntersection_2(const RayBox& box, const BoxVector& origin, const BoxVector& direction,
                  float& distance, BoxVector& normal)
{
    float entry = -FLT_MAX;
    float exit = FLT_MAX;
    int entryAxis = -1;
    int exitAxis = -1;
    const BoxVector offset = { box.world.center.x - origin.x, box.world.center.y - origin.y, box.world.center.z - origin.z };
    float halfSize[3] = { fabsf(box.world.extent.x), fabsf(box.world.extent.y), fabsf(box.world.extent.z) };
    const BoxVector* worldAxis = box.world.axis;
    for (int i = 0; i < 3; ++i) {
        const BoxVector& axis = worldAxis[i];
        float projected = axis.x * offset.x + axis.y * offset.y + axis.z * offset.z;
        float slope = axis.x * direction.x + axis.y * direction.y + axis.z * direction.z;
        if (fabsf(slope) > 1e-7f) {
            float inverse = 1.0f / slope;
            float nearTime = (projected + halfSize[i]) * inverse;
            float farTime = (projected - halfSize[i]) * inverse;
            if (nearTime > farTime) {
                float swap = nearTime;
                nearTime = farTime;
                farTime = swap;
            }
            if (nearTime > entry) {
                entry = nearTime;
                entryAxis = i;
            }
            if (farTime < exit) {
                exit = farTime;
                exitAxis = i;
            }
            if (entry > exit || exit < 0.0f)
                return 0;
        } else if (fabsf(projected) > halfSize[i]) {
            return 0;
        }
    }

    const BoxVector* axes = box.world.axis;
    if (entry > 0.0f) {
        distance = entry;
        normal = axes[entryAxis];
    } else {
        distance = exit;
        if (exitAxis == -1)
            return 0;
        normal = axes[exitAxis];
    }
    if (normal.x * direction.x + normal.y * direction.y + normal.z * direction.z > 0.0f) {
        normal.x = -normal.x;
        normal.y = -normal.y;
        normal.z = -normal.z;
    }
    return 1;
}
