// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "hknpSolverInfo.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x1414e6250  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:890
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpHeightFieldShape_buildSurfaceGeometry {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#define HKMASKALIGN_SPECIAL_MEMBERS

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector, Common/Base/Types/Geometry/Aabb
// (the shared hkPlanarPrelude.h carries the hkVector4f, hkSimdFloat32,
// hkVector4fComparison, hkAabb and hkArray declarations used below)

// src: PDB 1.10.155 (class, member, method, parameter and enumeration names and layouts)


struct hknpAabbQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
class hknpCollisionQueryCollector;
struct hknpRayCastQuery;
struct hknpPointQuery;
class hknpShapeSignals;
namespace hkcdGsk
{
struct Cache;
}

// src: PDB 1.10.155 (class, nested type, members)
struct hkGeometry : public hkReferencedObject
{
public:
	struct Triangle
	{
		// src: Havok 2014.1.0 hkGeometry.h:38, hkTraitIsPod.h:56 HK_DECLARE_POD_TYPE
		hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

		void set(int a, int b, int c, int material)
		{
			m_a = a;
			m_b = b;
			m_c = c;
			m_material = material;
		}

		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

// src: PDB 1.10.155 (class template)
template <typename T>
struct hkBlockStream
{
	struct Writer;
};



// src: PDB 1.10.155 (class, base, virtual slots 4 to 29 in descending overload-group order, parameter names, members)
class hknpShape : public hkReferencedObject
{
public:
	struct SdfQuery;
	struct SdfContactPoint;
	struct GetShapeKeysConfig;
	struct MassConfig;
	enum ConvexRadiusDisplayMode
	{
		CONVEX_RADIUS_DISPLAY_NONE = 0,
		CONVEX_RADIUS_DISPLAY_PLANAR = 1,
		CONVEX_RADIUS_DISPLAY_ROUNDED = 2,
	};

	struct BuildSurfaceGeometryConfig
	{
		ConvexRadiusDisplayMode m_radiusMode;
		hkBool m_storeShapeKeyInTriangleMaterial;
		hknpShapeKeyMask* m_shapeKeyMask;
		int m_levelOfDetail;
	};

	enum FlagsEnum
	{
		FLAGS_UNKNOWN = 0,
	};

	virtual hknpShapeType::Enum getType() const;
	virtual int calcSize() const;
	virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
	virtual hknpShapeSignals* getMutationSignals();
	virtual int getNumberOfSupportVertices() const;
	virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;
	virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertexBufferOut) const;
	virtual void convertVertexIdsToVertices(const unsigned char* ids, int numIds, hkcdVertex* verticesOut) const;
	virtual int getNumberOfFaces() const;
	virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
	virtual int getFaceVertices(int faceId, hkVector4f& planeOut, hkcdVertex* vertexBufferOut) const;
	virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const;
	virtual float calcMinAngleBetweenFaces() const;
	virtual void getSignedDistances(const hknpShape::SdfQuery& query, hknpShape::SdfContactPoint* contactsOut) const;
	virtual int getSignedDistanceContacts(const hknpCdBody& body, float t, int a, hkBlockStream<hknpShape::SdfContactPoint>::Writer& writer) const;
	virtual hknpShapeKeyMask* createShapeKeyMask() const;
	virtual int getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig& config) const;
	virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
	virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
	virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const hknpPointQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut) const;
	virtual int selectLevelOfDetail(const hknpSolverInfo& si, const hknpCdBody& partner, int previousLevelOfDetail) const;
	virtual void buildMassProperties(const hknpShape::MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;
	virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig& config, hkGeometry* geometryOut) const;
	virtual void checkConsistency() const;

	hkFlags<FlagsEnum, unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned __int64 unk28;
};

// src: PDB 1.10.155 (class, base, members)
class hknpCompositeShape : public hknpShape
{
public:
	unsigned __int64 unk30;
	unsigned __int64 m_edgeWeldingMap_m_primaryKeyToIndex_m_data;
	unsigned __int64 unk40;
	unsigned __int64 m_edgeWeldingMap_m_valueAndSecondaryKeys_m_data;
	unsigned __int64 unk50;
	unsigned int m_shapeTagCodecInfo;
};

// src: PDB 1.10.155 (class, members)
struct hknpMinMaxQuadTree
{
	struct MinMaxLevel;

	hkArray<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;
	hkVector4f m_offset;
	float m_multiplier;
	float m_invMultiplier;
	unsigned __int64 unk28;
};

// src: PDB 1.10.155 (class, base, virtual slots 30 to 31, parameter names, members)
class hknpHeightFieldShape : public hknpCompositeShape
{
public:
	virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, unsigned short* shapeTag, unsigned int* triangleFlip) const = 0;
	virtual void getCoarseMinMax(int level, int x, int z, hkVector4f* minOut, hkVector4f* maxOut) const;
	hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig& config, hkGeometry* geometryOut) const;

	hkAabb m_aabb;
	hkVector4f m_floatToIntScale;
	hkVector4f m_intToFloatScale;
	int m_intSizeX;
	int m_intSizeZ;
	int m_numBitsX;
	int m_numBitsZ;
	hknpMinMaxQuadTree m_minMaxTree;
	int m_minMaxTreeCoarseness;
	hkBool m_includeShapeKeyInSdfContacts;
	unsigned __int64 unke8;
};

namespace hknpHeightFieldShapeUtils
{
// src: PDB 1.10.155 (class, members)
struct QuadTreeWalkerStackElement
{
	hkAabb m_aabb;
	int m_level;
	int m_x;
	int m_z;
	float m_minSquaredDist;
};

// src: PDB 1.10.155 (class, methods)
struct NoCacheT
{
	void clear() { }
	bool get(int, int, hkVector4f*, unsigned short*, unsigned int*) const { return false; }
	void put(int, int, const hkVector4f&, unsigned short, unsigned int) { }
};

// src: PDB 1.10.155 (class template, members, methods)
template <typename ShapeType, typename CacheType>
struct QuadCollector
{
	QuadCollector(const ShapeType* obj) : m_obj(obj) { }

	void collect4Heights(int x, int z, hkVector4f* heights, unsigned short* shapeTag, unsigned int* triangleFlip)
	{
		if (!m_cache.get(x, z, heights, shapeTag, triangleFlip))
		{
			m_obj->getQuadInfoAt(x, z, heights, shapeTag, triangleFlip);
			m_cache.put(x, z, *heights, *shapeTag, *triangleFlip);
		}
	}

	const ShapeType* m_obj;
	CacheType m_cache;
};

// src: PDB 1.10.155 (class template, base, members, methods)
template <typename ShapeType, typename CacheType>
struct TriangleEvaluator : QuadCollector<ShapeType, CacheType>
{
	TriangleEvaluator(const ShapeType* obj) : QuadCollector<ShapeType, CacheType>(obj) { }

	void gatherHeightsAndInfo(int x, int z)
	{
		this->collect4Heights(x, z, &m_heights, &m_shapeTag, &m_triangleFlip);
	}

	hkVector4f m_heights;
	unsigned short m_shapeTag;
	unsigned int m_triangleFlip;
};

}

namespace hknpHeightFieldShapeUtils
{
// src: PC_PDB_2019 (hknpHeightFieldShapeUtils::rayCastFindStartCell, the QuadTreeWalkerStackElement overload, inlined in
// QuadTreeWalker<0,0>::QuadTreeWalker 0x1414f8b20; locals x1, z1, x2, z2, leadingEqualBitsX/Z, level, x, z, gridSize)
// @f4-second-body 0x1414e7e20
__forceinline void rayCastFindStartCell(QuadTreeWalkerStackElement& element, const hkVector4f& posA, const hkVector4f& posB, int sizeX, int sizeZ, hkReal minY, hkReal maxY)
{
	int x1 = hkMath::clamp(int(posA(0)), 0, sizeX - 1);
	int z1 = hkMath::clamp(int(posA(2)), 0, sizeZ - 1);
	int x2 = hkMath::clamp(int(posB(0)), 0, sizeX - 1);
	int z2 = hkMath::clamp(int(posB(2)), 0, sizeZ - 1);
	unsigned int leadingEqualBitsX = hkMath::countLeadingZeros(x1 ^ x2);
	unsigned int leadingEqualBitsZ = hkMath::countLeadingZeros(z1 ^ z2);
	int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
	int x = x1 >> level;
	int z = z1 >> level;
	int gridSize = 1 << level;
	element.m_level = level;
	element.m_x = x;
	element.m_z = z;
	element.m_aabb.m_min.set(hkReal(x * gridSize), minY, hkReal(z * gridSize), 0.0f);
	element.m_aabb.m_max.set(hkReal((x + 1) * gridSize), maxY, hkReal((z + 1) * gridSize), 0.0f);
}
}

// src: PC_PDB_2019 0x1417c4600 (name and signature; called by descendQuadTreeWithAabb<1> 0x1414f64b0)
class hknpQueryAabbNmpUtil
{
public:
	static hkBool32 checkOverlapWithNmp(const hkAabb& queryAabb, const hkAabb& aabb, hkAabb* nmpInOut);
};

namespace hknpHeightFieldShapeUtils
{
// src: PC_PDB_2019 0x1414f51d0 (descendQuadTreeWithAabb<0>; parameter order from the listing, shape as the verified
// sibling descendQuadTreeWithRay, work\1414e7880\final.cpp)
// @f4-second-body 0x1414f51d0
template <int N>
__forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement* stack, int* stackSize, const hkAabb& aabb, const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int nextlevel, const hkAabb& intAabb, hkAabb* nmpInOut)
{
		(*stackSize)--;

		hkVector4f center;
		aabb.getCenter(center);

		hkVector4fComparison mask0; mask0.set(hkVector4ComparisonMask::MASK_NONE);
		hkVector4fComparison mask1; mask1.set(hkVector4ComparisonMask::MASK_X);
		hkVector4fComparison mask2; mask2.set(hkVector4ComparisonMask::MASK_XZ);
		hkVector4fComparison mask3; mask3.set(hkVector4ComparisonMask::MASK_Z);

		hkAabb aabb0;
		aabb0.m_min.setSelect(mask0, center, aabb.m_min);
		aabb0.m_max.setSelect(mask0, aabb.m_max, center);
		aabb0.m_min.setComponent<1>(minY.getComponent<0>());
		aabb0.m_max.setComponent<1>(maxY.getComponent<0>());

		hkAabb aabb1;
		aabb1.m_min.setSelect(mask1, center, aabb.m_min);
		aabb1.m_max.setSelect(mask1, aabb.m_max, center);
		aabb1.m_min.setComponent<1>(minY.getComponent<1>());
		aabb1.m_max.setComponent<1>(maxY.getComponent<1>());

		hkAabb aabb2;
		aabb2.m_min.setSelect(mask2, center, aabb.m_min);
		aabb2.m_max.setSelect(mask2, aabb.m_max, center);
		aabb2.m_min.setComponent<1>(minY.getComponent<2>());
		aabb2.m_max.setComponent<1>(maxY.getComponent<2>());

		hkAabb aabb3;
		aabb3.m_min.setSelect(mask3, center, aabb.m_min);
		aabb3.m_max.setSelect(mask3, aabb.m_max, center);
		aabb3.m_min.setComponent<1>(minY.getComponent<3>());
		aabb3.m_max.setComponent<1>(maxY.getComponent<3>());

		if (N)
		{
			if (hknpQueryAabbNmpUtil::checkOverlapWithNmp(intAabb, aabb0, nmpInOut))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2;
				newElement.m_z = z * 2;
				newElement.m_aabb = aabb0;
			}
			if (hknpQueryAabbNmpUtil::checkOverlapWithNmp(intAabb, aabb1, nmpInOut))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2 + 1;
				newElement.m_z = z * 2;
				newElement.m_aabb = aabb1;
			}
			if (hknpQueryAabbNmpUtil::checkOverlapWithNmp(intAabb, aabb2, nmpInOut))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2 + 1;
				newElement.m_z = z * 2 + 1;
				newElement.m_aabb = aabb2;
			}
			if (hknpQueryAabbNmpUtil::checkOverlapWithNmp(intAabb, aabb3, nmpInOut))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2;
				newElement.m_z = z * 2 + 1;
				newElement.m_aabb = aabb3;
			}
		}
		else
		{
			if (aabb0.overlaps(intAabb))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2;
				newElement.m_z = z * 2;
				newElement.m_aabb = aabb0;
			}
			if (aabb1.overlaps(intAabb))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2 + 1;
				newElement.m_z = z * 2;
				newElement.m_aabb = aabb1;
			}
			if (aabb2.overlaps(intAabb))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2 + 1;
				newElement.m_z = z * 2 + 1;
				newElement.m_aabb = aabb2;
			}
			if (aabb3.overlaps(intAabb))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2;
				newElement.m_z = z * 2 + 1;
				newElement.m_aabb = aabb3;
			}
		}
	}
}

namespace
{
enum ENodeEval
{
	NODE_EMPTY = 0,
	NODE_INNER = 1,
	NODE_LEAF = 2,
};

// src: PDB 1.10.155 (class template, members, methods, parameter names)
template <int A, int B>
struct QuadTreeWalker
{
	QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4f& posA, const hkVector4f& posB);

	__forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& top()
	{
		return m_stack[m_stackSize - 1];
	}

	// src: PC_PDB_2019 0x1414fa960
// @f4-second-body 0x1414fa960
	__forceinline ENodeEval evalTop()
	{
		if (top().m_level == 0)
		{
			if (top().m_x < m_hfShape->m_intSizeX && top().m_z < m_hfShape->m_intSizeZ)
			{
				m_eval.gatherHeightsAndInfo(top().m_x, top().m_z);
				m_cornerLeafHeights = m_eval.m_heights;
				m_shapeTag = m_eval.m_shapeTag;
				m_triangleFlip = m_eval.m_triangleFlip;
				return NODE_LEAF;
			}
			return NODE_EMPTY;
		}
		return NODE_INNER;
	}

	// src: PC_PDB_2019 0x1414fa340
// @f4-second-body 0x1414fa340
	__forceinline void calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut)
	{
		minYOut->setAll(top().m_aabb.m_min.getComponent<1>());
		maxYOut->setAll(top().m_aabb.m_max.getComponent<1>());
		int nextlevel = top().m_level - 1;
		if (nextlevel >= m_hfShape->m_minMaxTreeCoarseness)
		{
			m_hfShape->getCoarseMinMax(nextlevel, top().m_x, top().m_z, minYOut, maxYOut);
			switch (rotOffset)
			{
			case 1:
				minYOut->setPermutation<hkVectorPermutation::YZWX>(*minYOut);
				maxYOut->setPermutation<hkVectorPermutation::YZWX>(*maxYOut);
				break;
			case 2:
				minYOut->setPermutation<hkVectorPermutation::ZWXY>(*minYOut);
				maxYOut->setPermutation<hkVectorPermutation::ZWXY>(*maxYOut);
				break;
			case 3:
				minYOut->setPermutation<hkVectorPermutation::WXYZ>(*minYOut);
				maxYOut->setPermutation<hkVectorPermutation::WXYZ>(*maxYOut);
				break;
			}
		}
	}

	// src: PC_PDB_2019 0x1414fb8e0
// @f4-second-body 0x1414fb8e0
	__forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* getNextLeafAabb(const hkAabb& queryAabb, hkAabb* __restrict nmp)
	{
		hkVector4f maxY;
		hkVector4f minY;
		while (m_stackSize)
		{
			switch (evalTop())
			{
			case NODE_LEAF:
				m_stackSize--;
				return &m_stack[m_stackSize];
			case NODE_EMPTY:
				m_stackSize--;
				continue;
			case NODE_INNER:
				break;
			}
			calcNextMinMax(0, &minY, &maxY);
			hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>(m_stack, &m_stackSize, top().m_aabb, minY, maxY, top().m_x, top().m_z, top().m_level - 1, queryAabb, nmp);
		}
		return 0;
	}

	hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement m_stack[48];
	int m_stackSize;
	const hknpHeightFieldShape* m_hfShape;
	hkVector4f m_cornerLeafHeights;
	unsigned short m_shapeTag;
	unsigned int m_triangleFlip;
	hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::NoCacheT> m_eval;
};
// src: PC_PDB_2019 0x1414f8b20
// @f4-second-body 0x1414f8b20
template <int A, int B>
QuadTreeWalker<A, B>::QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4f& posA, const hkVector4f& posB)
	: m_eval(shape)
{
	m_hfShape = shape;
	hkAabb intAabb;
	intAabb.m_min.setMul(m_hfShape->m_aabb.m_min, shape->m_floatToIntScale);
	intAabb.m_max.setMul(m_hfShape->m_aabb.m_max, shape->m_floatToIntScale);
	hknpHeightFieldShapeUtils::rayCastFindStartCell(m_stack[0], posA, posB, shape->m_intSizeX, shape->m_intSizeZ, intAabb.m_min.getComponent<1>(), intAabb.m_max.getComponent<1>());
	m_stack[0].m_minSquaredDist = 0.0f;
	m_stackSize = 1;
}
}

// src: PC_PDB_2019 0x1414e6250
hkResult hknpHeightFieldShape::buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig& config, hkGeometry* geometryOut) const
{

	hkVector4f m; m.set(hkReal(m_intSizeX), 0.0f, hkReal(m_intSizeZ), 0.0f);
	QuadTreeWalker<0, 0> quadTreeWalker(this, hkVector4f::getZero(), m);

	hkAabb testAabb;
	hkVector4fComparison mask[4];
	mask[0].set(hkVector4ComparisonMask::MASK_NONE);
	mask[1].set(hkVector4ComparisonMask::MASK_X);
	mask[2].set(hkVector4ComparisonMask::MASK_Z);
	mask[3].set(hkVector4ComparisonMask::MASK_XZ);

	testAabb.setFull();

	while (hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* leaf = quadTreeWalker.getNextLeafAabb(testAabb, 0))
	{
		hkGeometry::Triangle tri;
		const int start = geometryOut->m_vertices.getSize();
		tri.m_a = start;
		for (int i = 0; i < 4; i++)
		{
			hkVector4f& v = geometryOut->m_vertices.expandOne();
			v.setSelect(mask[i], leaf->m_aabb.m_max, leaf->m_aabb.m_min);
			v.setComponent<1>(quadTreeWalker.m_cornerLeafHeights.getComponent(i));
			v.mul(m_intToFloatScale);
		}
		if (quadTreeWalker.m_triangleFlip)
		{
			tri.m_b = start + 3; tri.m_c = start + 1; tri.m_material = quadTreeWalker.m_shapeTag;
			geometryOut->m_triangles.expandOne() = tri;
			tri.m_b = start + 2; tri.m_c = start + 3; tri.m_material = quadTreeWalker.m_shapeTag;
			geometryOut->m_triangles.expandOne() = tri;
		}
		else
		{
			tri.m_b = start + 2; tri.m_c = start + 1; tri.m_material = quadTreeWalker.m_shapeTag;
			geometryOut->m_triangles.expandOne() = tri;
			tri.m_a = start + 1; tri.m_b = start + 2; tri.m_c = start + 3; tri.m_material = quadTreeWalker.m_shapeTag;
			geometryOut->m_triangles.expandOne() = tri;
		}
	}
	return HK_SUCCESS;
}
}   // namespace ns_hknpHeightFieldShape_buildSurfaceGeometry
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
