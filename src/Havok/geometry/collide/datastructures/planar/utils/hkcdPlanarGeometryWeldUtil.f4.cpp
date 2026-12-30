// Functions of Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometryWeldUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ffcd70  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometryWeldUtil.cpp:62
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdPlanarGeometryWeldUtil_weldPlanes {
// src: PC_PDB_2019 0x141ffcd70
// src: Havok 2014.1 SDK Geometry/Collide/DataStructures/Planar/Utils/hkcdPlanarGeometryWeldUtil.h:17-33 (class), Memory/hkcdPlanarGeometryPlanesCollection.h:41-49 (NUM_BOUNDS)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkcdPlanarGeometryWeldUtil
{
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    static void weldPlanes(const hkArray<Plane,hkContainerHeapAllocator>& planesIn, hkArray<Plane,hkContainerHeapAllocator>& weldedPlanesOut, hkArray<int,hkContainerHeapAllocator>& remapTableOut);
};

extern const hkQuadFloat32 hkVector4fComparison_maskToComparison_28_hkcdPlanarGeometryWeldUtil;

namespace hkcdPlaneWeldUtilImpl
{
    void approximateNormal(const hkcdPlanarGeometryPrimitives::Plane& plane, hkIntVector& planeNormalOut);
    int vectorLess(const hkIntVector& ivA, const hkIntVector& ivB);
}

namespace hkAlgorithm
{
    template <typename T, typename L> void explicitStackQuickSort(T* pArr, int iSize, L cmpLess);
}

void hkcdPlanarGeometryWeldUtil::weldPlanes(const hkArray<Plane,hkContainerHeapAllocator>& planesIn, hkArray<Plane,hkContainerHeapAllocator>& weldedPlanesOut, hkArray<int,hkContainerHeapAllocator>& remapTableOut)
{
    typedef hkcdPlanarGeometryPredicates::Coplanarity Coplanarity;

    const int numAllPlanes = planesIn.getSize();
    const int numBounds = 6;

    remapTableOut.setSize(numAllPlanes, -1);
    weldedPlanesOut.setSize(numBounds);
    for (int k = numBounds - 1; k >= 0; k--)
    {
        weldedPlanesOut[k] = planesIn[k];
        remapTableOut[k] = k;
    }

    hkArray<hkIntVector> normals;
    normals.setSize(numAllPlanes + 1);
    for (int k = numAllPlanes - 1; k >= numBounds; k--)
    {
        hkIntVector v;
        hkcdPlaneWeldUtilImpl::approximateNormal(planesIn[k], v);
        hkIntVector t = v;
        t.setComponent<3>(k);
        normals[k] = t;
        v = t;
    }

    hkAlgorithm::explicitStackQuickSort(&normals[numBounds], numAllPlanes - numBounds, hkcdPlaneWeldUtilImpl::vectorLess);
    normals[numAllPlanes].setAll(-1);

    {
        hkIntVector prevNrmGroup;
        prevNrmGroup.setAll(-1);
        hkVector4Comparison mXYZ;
        mXYZ.m_mask = hkVector4fComparison_maskToComparison_28_hkcdPlanarGeometryWeldUtil;
        int prevGroupStartIdx = numBounds;

        for (int k = numBounds; k <= numAllPlanes; k++)
        {
            const hkIntVector crtPlane = normals[k];
            hkVector4Comparison cmp = prevNrmGroup.compareEqualS32(crtPlane);
            cmp.setAndNot(mXYZ, cmp);

            if (cmp.anyIsSet())
            {
                if (k - prevGroupStartIdx)
                {
                    const int startNewPlaneIdx = weldedPlanesOut.getSize();

                    for (int i = prevGroupStartIdx; i < k; i++)
                    {
                        const int oldPlaneIdx = normals[i].getComponent<3>();
                        const Plane& pOld = planesIn[oldPlaneIdx];

                        int j = weldedPlanesOut.getSize() - 1;
                        for (; j >= startNewPlaneIdx; j--)
                        {
                            const Plane& pNew = weldedPlanesOut[j];
                            const Coplanarity coplanarRes = hkcdPlanarGeometryPredicates::coplanar(pOld, pNew);

                            if (coplanarRes != hkcdPlanarGeometryPredicates::NOT_COPLANAR)
                            {
                                const int newJ = (coplanarRes == hkcdPlanarGeometryPredicates::COINCIDENT) ? j : (hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG | j);
                                remapTableOut[oldPlaneIdx] = newJ;
                                break;
                            }
                        }

                        if (j < startNewPlaneIdx)
                        {
                            remapTableOut[oldPlaneIdx] = weldedPlanesOut.getSize();
                            weldedPlanesOut.pushBack(pOld);
                        }
                    }
                }

                prevGroupStartIdx = k;
                prevNrmGroup = crtPlane;
            }
        }
    }
}

}   // namespace ns_hkcdPlanarGeometryWeldUtil_weldPlanes
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ffd750  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometryWeldUtil.cpp:264
namespace ns_hkcdPlanarGeometryWeldUtil_getPotentiallyCollidingPoints {
struct hkKeyPair;

class hk1AxisSweep
{
public:
    struct AabbInt
    {
        hkIntVector uiUnknown00; // meaning unknown
        hkIntVector uiUnknown10; // meaning unknown

        void set(const hkAabb&, int);
    };

    static void sortAabbs(AabbInt*, int);
    static void collide(const AabbInt*, int, hkArray<hkKeyPair>&);
};

class hkcdPlanarGeometryWeldUtil
{
public:
    static void getPotentiallyCollidingPoints(hkArray<hkIntVector>& m_points,
        unsigned int tolerance, hkArray<hkKeyPair>& pairs);
};

// src: PC_PDB_2019 0x141ffd750
void hkcdPlanarGeometryWeldUtil::getPotentiallyCollidingPoints(
    hkArray<hkIntVector>& m_points, unsigned int tolerance, hkArray<hkKeyPair>& pairs)
{
    hkVector4 extent;
    extent.setAll(hkSimdReal::fromFloat(static_cast<float>(tolerance)));
    hkArray<hk1AxisSweep::AabbInt> boxes(m_points.getSize() + 4);
    int i = 0;
    const int count = m_points.getSize();
    for (; i < count; ++i)
    {
        hkVector4 point;
        m_points[i].convertU32ToF32(point);
        hkAabb tmpAabb;
        tmpAabb.m_min.setSub(point, extent);
        tmpAabb.m_max.setAdd(point, extent);
        boxes[i].set(tmpAabb, i);
    }
    boxes[i].uiUnknown00.m_quad.m128i_u32[0] = 0xffffffff;
    boxes[i + 1].uiUnknown00.m_quad.m128i_u32[0] = 0xffffffff;
    boxes[i + 2].uiUnknown00.m_quad.m128i_u32[0] = 0xffffffff;
    boxes[i + 3].uiUnknown00.m_quad.m128i_u32[0] = 0xffffffff;
    hk1AxisSweep::sortAabbs(boxes.begin(), boxes.getSize() - 4);
    hk1AxisSweep::collide(boxes.begin(), boxes.getSize() - 4, pairs);
}
}   // namespace ns_hkcdPlanarGeometryWeldUtil_getPotentiallyCollidingPoints
