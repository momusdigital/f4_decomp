// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1408c8080  game/ai/combat/CombatMathUtilities.cpp:1141
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateIntersection_SweptShape {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 CombatFlagsT<char>
template <class T> class CombatFlagsT {
public:
    T Flags;
};

namespace CombatMathUtilities {

// src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT<char> Flags;
};

// src: PC_PDB_2019 CombatMathUtilities::ShapeT<T>
template <class T> class ShapeT : public Shape {
public:
    static unsigned int uiShapeType;
};

// src: PC_PDB_2019 CombatMathUtilities::Sphere
class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

// src: PC_PDB_2019 CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

// src: PC_PDB_2019 0x1408c8080
bool CalculateIntersection(const SweptShape<Sphere>& arSweptSphere1, const SweptShape<Sphere>& arSweptSphere2, float& arfIntersection)
{
    arfIntersection = -1.0f;

    float fRadius = arSweptSphere1.mShape.fRadius + arSweptSphere2.mShape.fRadius;                   // src: reasoned (sum of radii)
    NiPoint3 kDelta = arSweptSphere2.mShape.Center - arSweptSphere1.mShape.Center;                // src: reasoned (center delta)
    NiPoint3 kVelocity = arSweptSphere2.Translation - arSweptSphere1.Translation;                   // src: reasoned (relative sweep)

    float fC = kDelta.y * kDelta.y + kDelta.x * kDelta.x + kDelta.z * kDelta.z - fRadius * fRadius;  // src: reasoned (quadratic c)
    if (fC < 0.0f) {
        arfIntersection = 0.0f;
    } else {
        float fA = kVelocity.x * kVelocity.x + kVelocity.y * kVelocity.y + kVelocity.z * kVelocity.z;    // src: reasoned (quadratic a)
        if (fA > 0.0001f) {
            float fB = kVelocity.x * kDelta.x + kVelocity.y * kDelta.y + kVelocity.z * kDelta.z;        // src: reasoned (quadratic b/2)
            if (fB < 0.0f) {
                float fDisc = fB * fB - fA * fC;                                                         // src: reasoned (discriminant)
                if (fDisc >= 0.0f) {
                    arfIntersection = (-fB - sqrtf(fDisc)) / fA;
                }
            }
        }
    }
    return arfIntersection >= 0.0f && arfIntersection <= 1.0f;
}

}
}   // namespace ns_CombatMathUtilities_CalculateIntersection_SweptShape
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408c85f0  game/ai/combat/CombatMathUtilities.cpp:1282
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateClosestPoint_Triangle {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities
{
class Triangle
{
public:
    NiPoint3 VertexArray[3];
};

inline float ClampUnit(float value)
{
    if (value > 1.0f)
        return 1.0f;
    if (value < 0.0f)
        return 0.0f;
    return value;
}

// src: PC_PDB_2019 0x1408c85f0
void CalculateClosestPoint(const Triangle& arTriangle, const NiPoint3& arPoint, NiPoint3& arClosestPoint)
{
    const NiPoint3 C = arTriangle.VertexArray[2];
    const NiPoint3 B = arTriangle.VertexArray[1];
    const NiPoint3& A = arTriangle.VertexArray[0];
    // Keep the squared lengths together and bind the first entry before its dot product.
    float lengthSq[2];
    NiPoint3 edge0 = B;
    edge0 -= A;
    float& firstLengthSq = lengthSq[0];
    firstLengthSq = edge0.Dot(edge0);

    NiPoint3 diff;
    diff.x = A.x - arPoint.x;
    diff.y = A.y - arPoint.y;
    diff.z = A.z - arPoint.z;

    NiPoint3 edge1 = C;
    edge1 -= A;
    lengthSq[1] = edge1.Dot(edge1);

    float edgeDot = edge0.Dot(edge1);
    float proj0 = edge0.Dot(diff);
    float proj1 = edge1.Dot(diff);

    // Unnormalized barycentric coordinates along the two edges.
    float det = firstLengthSq * lengthSq[1] - edgeDot * edgeDot;
    float s = edgeDot * proj1 - lengthSq[1] * proj0;
    float t = edgeDot * proj0 - firstLengthSq * proj1;

    if (s + t < det)
    {
        if (s >= 0.0f && t >= 0.0f)
        {
            float invDet = 1.0f / det;
            s *= invDet;
            t *= invDet;
        }
        else
        {
            bool useFirstEdge = (s >= 0.0f || t < 0.0f) && (proj0 < 0.0f || t < 0.0f);
            s = useFirstEdge ? ClampUnit(-proj0 / firstLengthSq) : 0.0f;
            t = useFirstEdge ? 0.0f : ClampUnit(-proj1 / lengthSq[1]);
        }
    }
    else if (s < 0.0f)
    {
        bool opposite = edgeDot + proj0 > lengthSq[1] + proj1;
        s = opposite ? ClampUnit((edgeDot + proj0 - lengthSq[1] - proj1) / (firstLengthSq - 2.0f * edgeDot + lengthSq[1])) : 0.0f;
        t = opposite ? 1.0f - s : ClampUnit(-proj1 / lengthSq[1]);
    }
    else
    {
        // Preserve the original fallback to the second edge projection.
        bool opposite = t >= 0.0f || firstLengthSq + proj0 > edgeDot + proj1;
        s = ClampUnit(opposite ? (lengthSq[1] + proj1 - edgeDot - proj0) / (firstLengthSq - 2.0f * edgeDot + lengthSq[1]) : -proj1 / lengthSq[1]);
        t = opposite ? 1.0f - s : 0.0f;
    }

    NiPoint3 result = A + edge0 * s + edge1 * t;
    arClosestPoint.x = result.x;
    arClosestPoint.y = result.y;
    arClosestPoint.z = result.z;
}

}
}   // namespace ns_CombatMathUtilities_CalculateClosestPoint_Triangle
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
