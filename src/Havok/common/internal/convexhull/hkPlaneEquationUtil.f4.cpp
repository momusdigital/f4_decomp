// Functions of Havok/common/internal/convexhull/hkPlaneEquationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418922a0  Havok/common/internal/convexhull/hkPlaneEquationUtil.cpp:367
namespace ns_hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations {
// src: PC_PDB_2019 0x1418922a0 (hkPlaneEquationUtil::getConvexVerticesFromPlaneEquations); body follows the Havok source.




// src: Havok (hkContainerHeapAllocator)



// src: Havok (hkgpConvexHull)
class hkgpConvexHullImpl;
class hkgpConvexHull
{
public:
	enum Inputs
	{
		SOURCE_VERTICES,
		INTERNAL_VERTICES
	};

	struct BuildConfig
	{
		BuildConfig();

		char m_data[0x10];
	};

	hkgpConvexHull();
	virtual ~hkgpConvexHull();

	int buildFromPlanes(const hkVector4f* planes, int numPlanes, const BuildConfig& config = BuildConfig());
	void fetchPositions(Inputs set, hkArray<hkVector4f, hkContainerHeapAllocator>& positionsOut) const;

	unsigned short m_memSizeAndFlags;   // 08
	short m_referenceCount;             // 0a
	hkgpConvexHullImpl* m_data;                       // 10
	void* m_userData;                   // 18
	int m_dimensions;                   // 20
	void* m_config;                      // 28
};

// src: Havok (hkPlaneEquationUtil)
class hkPlaneEquationUtil
{
public:
	static hkResult getConvexVerticesFromPlaneEquations(const hkArray<hkVector4f, hkContainerHeapAllocator>& planeEquationsIn,
		hkArray<hkVector4f, hkContainerHeapAllocator>& vertexCloudOut);
};

hkResult hkPlaneEquationUtil::getConvexVerticesFromPlaneEquations(const hkArray<hkVector4f, hkContainerHeapAllocator>& planeEquationsIn,
	hkArray<hkVector4f, hkContainerHeapAllocator>& vertexCloudOut)
{
	if (planeEquationsIn.getSize() >= 4)
	{
		hkgpConvexHull hull;
		if (hull.buildFromPlanes(planeEquationsIn.begin(), planeEquationsIn.getSize()) != -1)
		{
			hull.fetchPositions(hkgpConvexHull::INTERNAL_VERTICES, vertexCloudOut);
			return HK_SUCCESS;
		}
	}
	return HK_FAILURE;
}
}   // namespace ns_hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations

// @f4 0x141892350  Havok/common/internal/convexhull/hkPlaneEquationUtil.cpp:286
namespace ns_hkPlaneEquationUtil_getStartingPoint {
class hkPlaneEquationUtil {
  public:
    struct IntersectionPoint {
        hkVector4f m_location;
        int m_planeA, m_planeB, m_planeC;
    };
    struct PlanePair {
        int lower, upper;
        PlanePair() {}
        PlanePair(int a, int b) : lower(a), upper(b) {}
        bool operator==(const PlanePair &rhs) const { return lower == rhs.lower && upper == rhs.upper; }
    };
    static hkResult findPlanarIntersections(const hkVector4f &, const hkArray<hkVector4f> &, int, int,
                                            IntersectionPoint &, IntersectionPoint &);
    static hkResult getStartingPoint(const hkArray<hkVector4f> &planeEquations, int &nearlyParallelPlaneLower,
                                     int &nearlyParallelPlaneUpper, IntersectionPoint &lowerPoint,
                                     IntersectionPoint &upperPoint);
};

// src: PC_PDB_2019 0x141892350
hkResult hkPlaneEquationUtil::getStartingPoint(const hkArray<hkVector4f> &planeEquations,
                                               int &nearlyParallelPlaneLower, int &nearlyParallelPlaneUpper,
                                               IntersectionPoint &lowerPoint, IntersectionPoint &upperPoint) {
    hkInplaceArray<PlanePair, 32> usedPlaneEquations;
    bool found = false;
    while (!found) {
        hkSimdFloat32 best = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
        PlanePair usedPlaneEquation(-1, -1);
        for (int i = 0; i < planeEquations.getSize(); ++i) {
            for (int j = i + 1; j < planeEquations.getSize(); ++j) {
                hkSimdFloat32 dot = planeEquations[i].dot<3>(planeEquations[j]);
                if (dot > best && dot < hkSimdFloat32::fromFloat(0.9f)) {
                    PlanePair pair(i, j);
                    if (usedPlaneEquations.indexOf(pair) == -1) {
                        nearlyParallelPlaneLower = i;
                        nearlyParallelPlaneUpper = j;
                        best = dot;
                        usedPlaneEquation.lower = i;
                        usedPlaneEquation.upper = j;
                    }
                }
            }
        }
        if (usedPlaneEquation.lower == -1)
            return HK_FAILURE;
        usedPlaneEquations.pushBack(usedPlaneEquation);
        const hkVector4f &upperPlane = planeEquations[nearlyParallelPlaneUpper];
        const hkVector4f &lowerPlane = planeEquations[nearlyParallelPlaneLower];
        hkVector4f intersectionLineDir;
        intersectionLineDir.setCross(lowerPlane, upperPlane);
        if (findPlanarIntersections(hkVector4f(intersectionLineDir), planeEquations, nearlyParallelPlaneLower,
                                    nearlyParallelPlaneUpper, upperPoint, lowerPoint) == HK_FAILURE)
            return HK_FAILURE;
        hkVector4f delta;
        delta.setSub(upperPoint.m_location, lowerPoint.m_location);
        if (delta.dot<3>(intersectionLineDir) > -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
            found = true;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkPlaneEquationUtil_getStartingPoint

// @f4 0x141892d60  Havok/common/internal/convexhull/hkPlaneEquationUtil.cpp:553
#pragma push_macro("g_vectorfConstants")
namespace ns_hkPlaneEquationUtil_walkAlongEdge {
#define g_vectorfConstants g_vectorfConstants_2

class hkPlaneEquationUtil {
public:
    struct IntersectionPoint {
        hkVector4f m_location;
        int m_planeA, m_planeB, m_planeC;
    };
    struct VisitedEdge {
        int m_planeA, m_planeB;
        IntersectionPoint *m_fromPoint;
        hkQuadFloat32 m_intersectionLineDir;
        hkBool operator==(const VisitedEdge &other) const {
            return (m_planeA == other.m_planeA && m_planeB == other.m_planeB) ||
                   (m_planeB == other.m_planeA && m_planeA == other.m_planeB);
        }
    };
    static hkBool isNextIntersectionPoint(const hkVector4f &, const hkArray<hkVector4f> &, int, int, hkVector4f &, hkArray<IntersectionPoint> &);
    static void calculateIntersectionLine(const hkArray<hkVector4f> &, int, int, int, hkVector4f &);
    static void walkAlongEdge(VisitedEdge &, const hkArray<hkVector4f> &, hkArray<VisitedEdge> &, hkArray<hkVector4f> &);
};

// src: PC_PDB_2019 0x141892d60
void hkPlaneEquationUtil::walkAlongEdge(VisitedEdge &v, const hkArray<hkVector4f> &planeEquations,
        hkArray<VisitedEdge> &visitedEdges, hkArray<hkVector4f> &vertexCloudOut) {
    if (visitedEdges.indexOf(v) != -1) return;
    visitedEdges.pushBack(v);
    hkArray<IntersectionPoint> nextPoints;
    if (isNextIntersectionPoint(reinterpret_cast<const hkVector4f &>(v.m_intersectionLineDir), planeEquations, v.m_planeA, v.m_planeB,
            v.m_fromPoint->m_location, nextPoints)) {
        vertexCloudOut.pushBack(nextPoints[0].m_location);
        for (int i = 0; i < nextPoints.getSize(); ++i) {
            VisitedEdge next1, next2;
            next1.m_planeA = nextPoints[i].m_planeA;
            next1.m_planeB = nextPoints[i].m_planeC;
            next1.m_fromPoint = &nextPoints[i];
            calculateIntersectionLine(planeEquations, nextPoints[i].m_planeA, nextPoints[i].m_planeC,
                                      nextPoints[i].m_planeB, reinterpret_cast<hkVector4f &>(next1.m_intersectionLineDir));
            walkAlongEdge(next1, planeEquations, visitedEdges, vertexCloudOut);
            next2.m_planeA = nextPoints[i].m_planeB;
            next2.m_planeB = nextPoints[i].m_planeC;
            next2.m_fromPoint = &nextPoints[i];
            calculateIntersectionLine(planeEquations, nextPoints[i].m_planeB, nextPoints[i].m_planeC,
                                      nextPoints[i].m_planeA, reinterpret_cast<hkVector4f &>(next2.m_intersectionLineDir));
            walkAlongEdge(next2, planeEquations, visitedEdges, vertexCloudOut);
        }
    }
}
}   // namespace ns_hkPlaneEquationUtil_walkAlongEdge
#pragma pop_macro("g_vectorfConstants")
