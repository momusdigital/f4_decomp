// Functions of Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometryWeldUtil in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometryWeldUtil
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdPlanarGeometryWeldUtil[64];

// @f4 0x141ffd2e0  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometryWeldUtil.cpp:172
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkVector4Comparison_maskToFirstIndex")
#define hkVector4Comparison_maskToFirstIndex hkVector4Comparison_maskToFirstIndex_2

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometryWeldUtil

using hkcdPlanarGeometryPrimitives::Plane;
namespace hkcdPlaneWeldUtilImpl {
// @f4-second-body 0x141ffd910
void approximateNormal(const hkcdPlanarGeometryPrimitives::Plane &plane,
                       hkIntVector &planeNormalOut) {
  hkInt64Vector4 vNrm;
  plane.getExactNormal(vNrm);
  hkInt64Vector4 vAbsNrm;
  vAbsNrm.setAbs(vNrm);
  const hkInt64 dominant =
      vNrm.getComponent(vAbsNrm.getIndexOfMaxComponent<3>());
  const int amount =
      33 - hkMath::countLeadingZeros<hkUint64>(hkMath::abs(dominant));
  const int shift = amount > 0 ? amount : 0;
  if (dominant < 0)
    vNrm.setNeg<4>(vNrm);
  planeNormalOut.set((int)(vNrm.getComponent<0>() >> shift),
                     (int)(vNrm.getComponent<1>() >> shift),
                     (int)(vNrm.getComponent<2>() >> shift), 0);
}
} // namespace hkcdPlaneWeldUtilImpl

namespace hkAlgorithm {
    template<class T, class Compare>
    void explicitStackQuickSort(T* data, int count, Compare compare);
}
extern int hkcdPlaneWeldUtilImpl_vectorLess(const hkIntVector&, const hkIntVector&);
extern hkcdPlanarGeometryPredicates::Coplanarity hkcdPlanarGeometryPredicates_coplanar(const Plane&, const Plane&);

static __forceinline bool normalLess(const hkIntVector& lhs, const hkIntVector& rhs)
{
    const int less = lhs.compareLessThanS32(rhs).getMask<hkVector4ComparisonMask::MASK_XYZ>();
    const int equal = lhs.compareEqualS32(rhs).getMask<hkVector4ComparisonMask::MASK_XY>();
    // Each pair of masks selects the lexicographic result for the three coordinates.
    return ((0xfaf8faf0u >> ((less << 2) | equal)) & 1) != 0;
}

static __forceinline bool sameNormal(const hkIntVector& a, const hkIntVector& b, const hkVector4Comparison& xyz)
{
    hkVector4Comparison different;
    different.setAndNot(xyz, a.compareEqualS32(b));
    return !different.anyIsSet();
}

class hkcdPlanarGeometryWeldUtil {
public:
    static void computeMappingBetweenPlaneSets(const hkArray<Plane>&, const hkArray<Plane>&, hkArray<int>&, int);
};

// src: PC_PDB_2019 0x141ffd2e0
void hkcdPlanarGeometryWeldUtil::computeMappingBetweenPlaneSets(
    const hkArray<Plane>& planesIncluded, const hkArray<Plane>& allPlanes, hkArray<int>& remapTableOut, int invalidPlaneValue)
{
    const int numA = planesIncluded.getSize(), numB = allPlanes.getSize();
    hkArray<hkIntVector> normalsIn, normalsAll;
    normalsIn.setSize(numA);
    normalsAll.setSize(numB);
    remapTableOut.setSize(numA);
    for (int i = numA - 1; i >= 0; --i) {
        hkIntVector v;
        hkcdPlaneWeldUtilImpl::approximateNormal(planesIncluded[i], v);
        v.setComponent<3>(i);
        normalsIn[i] = v;
    }
    for (int i = numB - 1; i >= 0; --i) {
        hkIntVector v;
        hkcdPlaneWeldUtilImpl::approximateNormal(allPlanes[i], v);
        v.setComponent<3>(i);
        normalsAll[i] = v;
    }
    hkAlgorithm::explicitStackQuickSort(normalsIn.begin(), numA, hkcdPlaneWeldUtilImpl_vectorLess);
    hkAlgorithm::explicitStackQuickSort(normalsAll.begin(), numB, hkcdPlaneWeldUtilImpl_vectorLess);
    hkVector4Comparison xyz;
    xyz.set<hkVector4ComparisonMask::MASK_XYZ>();
    for (int i = 0; i < numA; ++i) {
        const hkIntVector& normalA = normalsIn[i];
        int indexA = normalsIn[i].getComponent<3>();
        const Plane& planeA = planesIncluded[indexA];
        int low = 0, high = normalsAll.getSize() - 1;
        while (high > low) {
            int mid = (low + high) >> 1;
            if (normalLess(normalsAll[mid], normalA))
                low = mid + 1;
            else
                high = mid;
        }
        int j = low;
        if (low != high || normalLess(normalsAll[low], normalA)
            || normalLess(normalA, normalsAll[low]) || j == -1) {
            remapTableOut[indexA] = invalidPlaneValue;
            continue;
        }
        while (j > 0 && sameNormal(normalsAll[j - 1], normalA, xyz))
            --j;
        bool found = false;
        for (; j < numB && !found; ++j) {
            const hkIntVector& normalB = normalsAll[j];
            if (!sameNormal(normalA, normalB, xyz))
                break;
            int indexB = normalB.getComponent<3>();
            hkcdPlanarGeometryPredicates::Coplanarity relation = hkcdPlanarGeometryPredicates_coplanar(planeA, allPlanes[indexB]);
            if (relation != hkcdPlanarGeometryPredicates::NOT_COPLANAR) {
                remapTableOut[indexA] = relation == hkcdPlanarGeometryPredicates::COINCIDENT
                    ? indexB : (indexB | hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
                found = true;
            }
        }
        if (!found)
            remapTableOut[indexA] = invalidPlaneValue;
    }
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkVector4Comparison_maskToFirstIndex")
