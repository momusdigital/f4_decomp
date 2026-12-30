// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpCollisionTypes.h"

// @f4 0x14179f4a0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:1090
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hknpBody and associated identifier types
template <typename Data, typename Index, typename Volume>
class hknpHybridAabbTree;
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;



static_assert(sizeof(hknpBodyId) == 4 && sizeof(hkAabb16) == 16, "array elements");
static_assert(sizeof(hknpBody) == 144, "body stride");
static_assert(offsetof(hknpBody, m_aabb) == 80 && offsetof(hknpBody, m_id) == 96, "body AABB");
static_assert(offsetof(hknpBody, m_motionToBodyRotation) == 128, "packed rotation");

namespace
{
    // The degenerate split copies all eight 16-bit fields, including both keys.
    inline void copyBounds(hkAabb16& dst, const hkAabb16& src)
    {
        hkIntVector bits;
        hkString::memCpy16<sizeof(hkAabb16)>(&bits, &src);
        bits.store<4>(reinterpret_cast<hkUint32*>(&dst));
    }

    // PC_PDB_2019 inline names. Keep centers doubled until the final bounds.
    inline void getExtent(const hkAabb16& box, hkUint32* extent)
    {
        extent[0] = box.m_max[0] - box.m_min[0];
        extent[1] = box.m_max[1] - box.m_min[1];
        extent[2] = box.m_max[2] - box.m_min[2];
    }

    inline int getMajorAxis(const hkUint32* extent)
    {
        int axis = extent[0] < extent[1] ? 1 : 0;
        return extent[axis] < extent[2] ? 2 : axis;
    }

    inline hkUint32 getCenter2(const hkAabb16& box, int axis)
    {
        return box.m_min[axis] + box.m_max[axis];
    }

    inline void getCenter2(const hkAabb16& box, hkUint32* center)
    {
        center[0] = box.m_min[0] + box.m_max[0];
        center[1] = box.m_min[1] + box.m_max[1];
        center[2] = box.m_min[2] + box.m_max[2];
    }

    inline void setEmpty(hkUint32* max2, hkUint32* min2)
    {
        max2[0] = max2[1] = max2[2] = 0;
        min2[0] = min2[1] = min2[2] = ~0u;
    }

    inline void includePoint(hkUint32* max2, hkUint32* min2, const hkUint32* point)
    {
        max2[0] = hkMath::max2(max2[0], point[0]);
        max2[1] = hkMath::max2(max2[1], point[1]);
        max2[2] = hkMath::max2(max2[2], point[2]);
        min2[0] = hkMath::min2(min2[0], point[0]);
        min2[1] = hkMath::min2(min2[1], point[1]);
        min2[2] = hkMath::min2(min2[2], point[2]);
    }

    inline void setToAabb16(const hkUint32* max2, const hkUint32* min2, hkAabb16& box)
    {
        box.m_max[0] = static_cast<hkUint16>(max2[0] >> 1);
        box.m_max[1] = static_cast<hkUint16>(max2[1] >> 1);
        box.m_max[2] = static_cast<hkUint16>(max2[2] >> 1);
        box.m_min[0] = static_cast<hkUint16>(min2[0] >> 1);
        box.m_min[1] = static_cast<hkUint16>(min2[1] >> 1);
        box.m_min[2] = static_cast<hkUint16>(min2[2] >> 1);
    }
}

// src: PC_PDB_2019 0x14179f4a0
void splitInto2(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
                const hkAabb16& centerSpace, hknpBody* bodies, hknpBodyId* ids,
                int leafStartIdx, int numLeaves, hkAabb16& leftCSpace, hkAabb16& rightCSpace,
                int& numChildrenLeft, int& numChildrenRight)
{
    hkUint32 leftMax2[3], leftMin2[3], rightMax2[3], rightMin2[3];
    setEmpty(leftMax2, leftMin2);
    setEmpty(rightMax2, rightMin2);

    hkUint32 extentV[3];
    getExtent(centerSpace, extentV);
    const int majorAxis = getMajorAxis(extentV);
    const hkUint32 center2 = getCenter2(centerSpace, majorAxis);

    int l;
    if (extentV[majorAxis] > 1)
    {
        int r = leafStartIdx + numLeaves - 1;
        l = leafStartIdx;
        hkUint32 centerL[3], centerR[3];
        do
        {
            while (l < r)
            {
                getCenter2(bodies[static_cast<int>(ids[l].value())].m_aabb, centerL);
                if (centerL[majorAxis] > center2)
                    break;
                ++l;
                includePoint(leftMax2, leftMin2, centerL);
            }
            while (r > l)
            {
                getCenter2(bodies[static_cast<int>(ids[r].value())].m_aabb, centerR);
                if (centerR[majorAxis] <= center2)
                    break;
                --r;
                includePoint(rightMax2, rightMin2, centerR);
            }
            if (l >= r)
                break;
            hkMath::swap(ids[l], ids[r]);
            includePoint(leftMax2, leftMin2, centerR);
            includePoint(rightMax2, rightMin2, centerL);
            ++l;
            --r;
        } while (l <= r);

        setToAabb16(leftMax2, leftMin2, leftCSpace);
        setToAabb16(rightMax2, rightMin2, rightCSpace);
    }
    else
    {
        // Q14: form the midpoint before copying both complete bounds.
        l = leafStartIdx + (numLeaves >> 1);
        copyBounds(leftCSpace, centerSpace);
        copyBounds(rightCSpace, centerSpace);
    }
    numChildrenLeft = l - leafStartIdx;
    numChildrenRight = numLeaves - numChildrenLeft;
}
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")
