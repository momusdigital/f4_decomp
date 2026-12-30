// Functions of bspathfinding/BSPathingAvoidNode in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include "BSTArray_inst.h"

// @f4 0x1425193f0  bspathfinding/BSPathingAvoidNode.cpp:20
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

inline float SqrLength(const NiPoint3& v) { return v.x * v.x + v.y * v.y + v.z * v.z; }

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_SPHERE = 0,
        AVOID_NODE_CYLINDER = 1
    };

    float GetCostForPoint(const NiPoint3& arPoint) const;

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

// src: PC_PDB_2019 0x1425193f0
float BSPathingAvoidNode::GetCostForPoint(const NiPoint3& arPoint) const
{
    float fDistSqr = FLT_MAX;
    const float fRadiusSqr = fRadius * fRadius;
    if (fRadiusSqr > 0.0f)
    {
        switch (eType)
        {
        case AVOID_NODE_CYLINDER:
        {
            const NiPoint3 kDir = Point2 - Point1;
            const NiPoint3 kOffset = arPoint - Point1;
            const float fLengthSqr = kDir.x * kDir.x + kDir.y * kDir.y + kDir.z * kDir.z;
            const float fProjection = kOffset.x * kDir.x + kOffset.y * kDir.y + kOffset.z * kDir.z;
            const NiPoint3 kOffsetToEnd = arPoint - Point2;   // Q14: unreferenced; keeps the vector's registers as in the game
            if (fProjection < 0.0f)
            {
                fDistSqr = SqrLength(arPoint - Point1);
            }
            else if (fProjection > fLengthSqr)
            {
                const NiPoint3 kEnd = arPoint - Point2;
                fDistSqr = kEnd * kEnd;
            }
            else
            {
                fDistSqr = kOffset * kOffset - fProjection * fProjection / fLengthSqr;
            }
        }
        break;
        default:
        {
            const NiPoint3 kDiff = Point1 - arPoint;
            fDistSqr = kDiff * kDiff;
        }
        }
    }
    return fDistSqr < fRadiusSqr ? (1.0f - fDistSqr / fRadiusSqr) * fCost : 0.0f;
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1425197c0  bspathfinding/BSPathingAvoidNode.cpp:77
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathingAvoidNodeArray_ComputeCenter {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class BSPathingAvoidNode {
  public:
    enum AVOID_NODE_TYPE : int { AVOID_POINT = 0, AVOID_SEGMENT = 1 };
    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

template <class T, class Allocator> class BSTArrayRefCounted : public BSTArray<T, Allocator> {
  public:
    unsigned int m_uiRefCount;
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> {
  public:
    float ComputeCenter(const NiPoint3 &arStartPoint, NiPoint3 &arCenter) const;
};

static __forceinline NiPoint3 ClosestPoint(const BSPathingAvoidNode &rNode, const NiPoint3 &arStartPoint,
                                           const NiPoint3 &point) {
    if (rNode.eType != BSPathingAvoidNode::AVOID_SEGMENT)
        return point;
    NiPoint3 direction = rNode.Point2 - point;
    const float fDot = (arStartPoint - point).Dot(direction);
    if (fDot >= 0.0f) {
        if (fDot > direction.Dot(direction)) {
            return rNode.Point2;
        } else {
            const float fLength = direction.UnitizeGetLength();
            direction *= fDot;
            const float fInverse = 1.0f / fLength;
            NiPoint3 projected;
            projected = direction * fInverse + point;
            return projected;
        }
    }
    return point;
}

// src: PC_PDB_2019 0x1425197c0
float BSPathingAvoidNodeArray::ComputeCenter(const NiPoint3 &arStartPoint, NiPoint3 &arCenter) const {
    arCenter = NiPoint3::ZERO;
    float fTotalCost = 0.0f;
    float fTotalRadius = 0.0f;
    const unsigned int uiSize = size;
    if (uiSize) {
        for (unsigned int i = 0; i < uiSize; ++i) {
            const BSPathingAvoidNode &rNode = static_cast<const BSPathingAvoidNode *>(data)[i];
            const float &fCost = rNode.fCost;
            const float fWeight = fCost;
            NiPoint3 point = rNode.Point1;
            point = ClosestPoint(rNode, arStartPoint, point);
            NiPoint3 addend = point * fCost;
            arCenter += addend;
            fTotalCost += fWeight;
            fTotalRadius += rNode.fRadius;
        }
        const float fInverse = 1.0f / fTotalCost;
        arCenter *= fInverse;
    }
    return fTotalRadius;
}
}   // namespace ns_BSPathingAvoidNodeArray_ComputeCenter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
