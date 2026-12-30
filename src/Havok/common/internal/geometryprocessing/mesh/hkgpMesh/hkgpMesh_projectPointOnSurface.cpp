#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkgpConvexHull.h"


class hkgpMeshBase
{
public:
	struct Triangle;
};

// src: PDB 1.10.155 (member layout of hkgpMesh)
class hkgpMesh
{
public:
	struct IConvexOverlap;

	hkSimdFloat32 projectPointOnSurface(float offset, hkVector4f& point, int iterations) const;
	hkSimdFloat32 squaredDistanceToPoint(const hkVector4f& point, hkVector4f& normal, hkVector4fComparison& inside) const;

	uint8_t unknown000[0x40];
	const IConvexOverlap* m_iconvexoverlap;
	void* m_trianglesTree;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
	hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator> m_planeRoots;
	hkgpConvexHull* m_convexHull;
	bool m_hasErrors;
	bool m_hasPerVertexNormals;
	float m_epsMinEdgeSqLength;
	float m_epsMinTwiceTriangleArea;
};

// src: PC_PDB_2019 0x14194f7b0
hkSimdFloat32 hkgpMesh::projectPointOnSurface(float offset, hkVector4f& point, int iterations) const
{
	const hkSimdFloat32 sOffset = hkSimdFloat32::fromFloat(offset);
	hkSimdFloat32 distance;
	distance.setZero();
	hkVector4f normal;
	normal.setZero();
	hkVector4fComparison inside;
	hkInplaceArray<hkVector4f, 32, hkContainerHeapAllocator> samples;
	samples.reserve(iterations);
	for (int i = 0; i < iterations; ++i)
	{
		distance.setFlipSign(squaredDistanceToPoint(point, normal, inside).sqrt(), inside);
		point.addMul((sOffset - distance) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), normal);
		samples.pushBackUnchecked(point);
	}
	point.setZero();
	const unsigned int numSamples = samples.getSize(); // Q14: the sample count, kept for the bytes (589 B with it, 590 B with the loop bound written as an inline size expression; the PDB lists no such local)
	for (int i = 0; i < static_cast<int>(numSamples); ++i)
	{
		point.add(samples[i]);
	}
	hkSimdFloat32 invCount;
	invCount.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::fromInt32(numSamples));
	point.mul(invCount);
	distance.setFlipSign(squaredDistanceToPoint(point, normal, inside).sqrt(), inside);
	return distance;
}
