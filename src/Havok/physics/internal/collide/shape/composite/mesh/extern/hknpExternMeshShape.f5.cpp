// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "hknpCollisionTypes.h"

// @f4 0x141660c80  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1119
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdSimdTree_aabbCast_hknpExternMeshShapeInternals {
// src: PC_PDB_2019 0x141660c80
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	extern const signed char hkcdSimdTreeUtils_Tables_g_orderingTable[64][4];
	extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33];
}


struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;
};

struct hkcdSimdTree : hkBaseObject
{
	enum
	{
		UNARY_STACK_SIZE = 256
	};

	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		template <int I>
		__forceinline hkUint32 getChildData() const { return m_data[I]; }

		__forceinline hkUint32 getChildData(int i) const { return m_data[i]; }
	};

	struct TransposedPoint
	{
		hkVector4f m_x;
		hkVector4f m_y;
		hkVector4f m_z;

		__forceinline TransposedPoint() {}
		__forceinline TransposedPoint(const hkVector4f& p)
		{
			m_x.setBroadcast<0>(p);
			m_y.setBroadcast<1>(p);
			m_z.setBroadcast<2>(p);
		}
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;

	template <typename QUERY>
	void aabbCast(const hkcdRay& ray, const hkVector4f& aabbHalfExtents, QUERY& query, bool stopAtFirstHit, unsigned int root) const;
};

namespace hkcdSimdTreeUtils
{
	__forceinline int sortVector(const hkVector4f& v)
	{
		hkVector4f yzwx; yzwx.setPermutation<hkVectorPermutation::YZWX>(v);
		hkVector4f zwxy; zwxy.setPermutation<hkVectorPermutation::ZWXY>(v);
		hkVector4f wxyz; wxyz.setPermutation<hkVectorPermutation::WXYZ>(v);
		const int m0 = v.less(yzwx).getMask() & 7;
		const int m1 = v.less(zwxy).getMask() & 3;
		const int m2 = v.less(wxyz).getMask() & 1;
		return m0 | (m1 << 3) | (m2 << 5);
	}

	template <int A, int B>
	__forceinline unsigned int sortPushTwo(const hkVector4f& values, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		if (values(A) < values(B))
		{
			*stack++ = node->getChildData<B>();
			return node->getChildData<A>();
		}
		else
		{
			*stack++ = node->getChildData<A>();
			return node->getChildData<B>();
		}
	}

	template <int MASK>
	__forceinline unsigned int sortPushT(const hkVector4f& values, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		switch (MASK)
		{
		case 1: return node->getChildData<0>();
		case 2: return node->getChildData<1>();
		case 4: return node->getChildData<2>();
		case 8: return node->getChildData<3>();
		case 3: return sortPushTwo<0, 1>(values, stack, node);
		case 5: return sortPushTwo<0, 2>(values, stack, node);
		case 9: return sortPushTwo<0, 3>(values, stack, node);
		case 6: return sortPushTwo<1, 2>(values, stack, node);
		case 10: return sortPushTwo<1, 3>(values, stack, node);
		case 12: return sortPushTwo<2, 3>(values, stack, node);
		default:
			{
				const int order = sortVector(values);
				const signed char* indices = hkcdSimdTreeUtils_Tables_g_orderingTable[order];
				const int count = ((MASK & 1) ? 1 : 0) + ((MASK & 2) ? 1 : 0) + ((MASK & 4) ? 1 : 0) + ((MASK & 8) ? 1 : 0);
				if (count > 3) { *stack++ = node->getChildData(indices[3]); }
				if (count > 2) { *stack++ = node->getChildData(indices[2]); }
				if (count > 1) { *stack++ = node->getChildData(indices[1]); }
				return node->getChildData(indices[0]);
			}
		}
	}

	__forceinline unsigned int sortPush(const hkVector4f& values, int mask, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		switch (mask)
		{
		case 1: return sortPushT<1>(values, stack, node);
		case 2: return sortPushT<2>(values, stack, node);
		case 3: return sortPushT<3>(values, stack, node);
		case 4: return sortPushT<4>(values, stack, node);
		case 5: return sortPushT<5>(values, stack, node);
		case 6: return sortPushT<6>(values, stack, node);
		case 7: return sortPushT<7>(values, stack, node);
		case 8: return sortPushT<8>(values, stack, node);
		case 9: return sortPushT<9>(values, stack, node);
		case 10: return sortPushT<10>(values, stack, node);
		case 11: return sortPushT<11>(values, stack, node);
		case 12: return sortPushT<12>(values, stack, node);
		case 13: return sortPushT<13>(values, stack, node);
		case 14: return sortPushT<14>(values, stack, node);
		default: return sortPushT<15>(values, stack, node);
		}
	}

	__forceinline hkVector4fComparison rayCastFourAabbs(
		const hkcdSimdTree::TransposedPoint& rayOrigin,
		const hkcdSimdTree::TransposedPoint& rayInvDir,
		const hkVector4f& maxFraction,
		const hkcdFourAabb* aabb,
		hkVector4f* __restrict fractionsOut)
	{
		hkVector4f t0x; t0x.setSub(aabb->m_lx, rayOrigin.m_x);
		hkVector4f t1x; t1x.setSub(aabb->m_hx, rayOrigin.m_x);
		t0x.mul(rayInvDir.m_x);
		t1x.mul(rayInvDir.m_x);

		hkVector4f t0y; t0y.setSub(aabb->m_ly, rayOrigin.m_y);
		hkVector4f t1y; t1y.setSub(aabb->m_hy, rayOrigin.m_y);
		t0y.mul(rayInvDir.m_y);
		t1y.mul(rayInvDir.m_y);

		hkVector4f t0z; t0z.setSub(aabb->m_lz, rayOrigin.m_z);
		hkVector4f t1z; t1z.setSub(aabb->m_hz, rayOrigin.m_z);
		t0z.mul(rayInvDir.m_z);
		t1z.mul(rayInvDir.m_z);

		hkVector4f minX; minX.setMin(t0x, t1x);
		hkVector4f maxX; maxX.setMax(t0x, t1x);
		hkVector4f minY; minY.setMin(t0y, t1y);
		hkVector4f maxY; maxY.setMax(t0y, t1y);
		hkVector4f minZ; minZ.setMin(t0z, t1z);
		hkVector4f maxZ; maxZ.setMax(t0z, t1z);

		hkVector4f nearT; nearT.setMax(minX, minY);
		nearT.setMax(nearT, minZ);
		nearT.setMax(nearT, hkVector4f::getZero());

		hkVector4f farT; farT.setMin(maxX, maxY);
		farT.setMin(farT, maxZ);
		farT.setMin(farT, maxFraction);

		hkVector4fComparison hit = nearT.lessEqual(farT);
		hkVector4fComparison valid = aabb->m_lx.lessEqual(aabb->m_hx);
		hit.setAnd(hit, valid);
		*fractionsOut = nearT;
		return hit;
	}
}

struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED = 0,
		RAY_CAST = 1,
		SHAPE_CAST = 2
	};
};

class hknpShapeKeyMask;

class hknpShape
{
public:
	unsigned char _pad0[0x14];
	hkReal m_convexRadius; // +0x14
};

template <typename T>
struct hkRelArray
{
	hkUint16 m_size;
	hkUint16 m_offset;

	__forceinline T* begin()
	{
		return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
	}
};

struct hkcdVertex : hkVector4f
{
	__forceinline hkcdVertex() {}
	__forceinline hkcdVertex& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
};
struct hknpConvexPolytopeShape : hknpShape
{
	unsigned char _pad18[0x30 - 0x18];
	hkRelArray<hkcdVertex> m_vertices;   // +0x30
	unsigned char _pad34[0x40 - 0x34];
	hkRelArray<hkVector4f> m_planes;     // +0x40

	__forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
	{
		hkcdVertex* __restrict verts = m_vertices.begin();
		hkVector4f* __restrict planes = m_planes.begin();
		hkVector4f normal;
		hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
		const hkSimdFloat32 invLen = normal.lengthInverse<3>();
		normal.setXYZ_W(normal, -a.dot<3>(normal));
		normal.mul(invLen);
		verts[0] = a;
		verts[1] = b;
		verts[2] = c;
		verts[3] = a;
		verts[0].setInt24W(0);
		verts[1].setInt24W(1);
		verts[2].setInt24W(2);
		verts[3].setInt24W(0);
		planes[0] = normal;
		planes[1].setNeg<4>(normal);
		planes[2] = normal;
		planes[3] = normal;
	}
};

struct hknpQueryFilterData
{
	hkUint16 m_materialId;
	hkUint32 m_collisionFilterInfo;
	hkUint64 m_userData;

	__forceinline hknpQueryFilterData()
		: m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0)
	{}

	__forceinline hknpQueryFilterData& operator=(const hknpQueryFilterData& other)
	{
		m_materialId = other.m_materialId;
		m_collisionFilterInfo = other.m_collisionFilterInfo;
		m_userData = other.m_userData;
		return *this;
	}
};

struct hknpShapeKeyPath
{
	hkUint32 m_key;
	int m_size;

	__forceinline hknpShapeKeyPath() : m_key(0xffffffffu), m_size(0) {}

	__forceinline hkUint32 append(hkUint32 subKey, int numBits) const
	{
		int newSize = numBits + m_size;
		hkUint32 parent = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shifted = ((subKey + 1) << (sizeof(hkUint32) * 8 - newSize)) - 1;
		return parent | shifted;
	}

	__forceinline hkUint32 makeKey(hkUint32 subKey, int numBits) const
	{
		int newSize = numBits + m_size;
		hkUint32 parent = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shifted = ((subKey + 1) << (sizeof(hkUint32) * 8 - newSize)) - 1;
		return parent | shifted;
	}
	__forceinline void appendSubKey(hkUint32 subKey, int numBits)
	{
		m_key = makeKey(subKey, numBits);
		m_size += numBits;
	}
};

struct hknpShapeQueryInfo
{
	const hknpBody* m_body;                    // +0x00
	const hknpShape* m_rootShape;              // +0x08
	const hknpShape* m_parentShape;            // +0x10
	hknpShapeKeyPath m_shapeKeyPath;           // +0x18
	const hkTransformf* m_shapeToWorld;        // +0x20
	const hknpShapeKeyMask* m_shapeKeyMask;    // +0x28
	hkUint32 m_shapeConvexRadius;                // +0x30
	hkUint32 m_shapeIsScaled;                  // +0x34
	hkUint32 m_shapeScaleMode;                 // +0x38
	hkVector4f m_shapeScale;                   // +0x40
	hkVector4f m_shapeScaleOffset;             // +0x50

	__forceinline void setFromInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}
};

class hknpShapeTagCodec
{
public:
	virtual ~hknpShapeTagCodec();
	virtual void pad1();
	virtual void pad2();
	virtual void pad3();
	virtual void pad4();
	virtual void decode(
		hkUint16 shapeTag,
		hknpCollisionQueryType::Enum queryType,
		const hknpBody* body,
		const hknpShape* rootShape,
		const hknpShape* parentShape,
		hkUint32 shapeKey,
		const hknpShape* shape,
		hknpQueryFilterData* filterDataOut) const;
};

class hknpCollisionFilter
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};

	virtual ~hknpCollisionFilter();
	virtual void pad1();
	virtual void pad2();
	virtual void pad3();
	virtual void pad4();
	virtual bool isCollisionEnabled(
		hknpCollisionQueryType::Enum queryType,
		bool isQueryA,
		const FilterInput& inputA,
		const FilterInput& inputB) const;
};

class hknpCollisionQueryCollector
{
public:
	unsigned char _pad0[0x08];
	hkSimdFloat32 m_earlyOutThreshold; // +0x10

	virtual ~hknpCollisionQueryCollector();
	virtual void pad1();
	virtual void pad2();
	virtual void pad3();
	virtual bool hasHit() const;
};

struct hknpCollisionQueryDispatcherBase
{
	void castShape(
		struct hknpCollisionQueryContext* queryContext,
		const struct hknpShapeCastQuery& query,
		const hknpShapeQueryInfo& queryShapeInfo,
		const hknpShape* targetShape,
		const hknpQueryFilterData& targetShapeFilterData,
		const hknpShapeQueryInfo& targetShapeInfo,
		const hkTransformf& queryToTarget,
		bool queryAndTargetSwapped,
		hknpCollisionQueryCollector* collector,
		hknpCollisionQueryCollector* startCollector) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher; // +0x00
	const hknpShapeTagCodec* m_shapeTagCodec;             // +0x08
	hknpConvexPolytopeShape* m_queryTriangle;             // +0x10
	hknpConvexPolytopeShape* m_targetTriangle;            // +0x18
	hkUint32 m_externallyAllocatedTriangles;              // +0x20
};

struct hknpShapeCastQuery
{
	const hknpCollisionFilter* m_filter;      // +0x00
	hknpQueryFilterData m_filterData;         // +0x08
	hkUint8 m_levelOfDetail;                  // +0x18
	const hknpShape* m_shape;                 // +0x20
};

class hknpExternMeshShapeGeometry
{
public:
	virtual ~hknpExternMeshShapeGeometry();
	virtual void pad1();
	virtual void pad2();
	virtual void pad3();
	virtual void pad4();
	virtual void getTriangle(hkUint32 key, hkVector4f* vertsOut) const;
	virtual hkUint16 getShapeTag(hkUint32 key) const;
};

class hknpExternMeshShape : public hknpShape
{
public:
	unsigned char _pad18[0x60 - 0x18];
	const hknpExternMeshShapeGeometry* m_geometry;

	__forceinline hkUint8 getNumShapeKeyBits() const
	{
		return reinterpret_cast<const hkUint8*>(this)[0x12];
	}
};

namespace hknpExternMeshShapeInternals
{
	struct ShapeCastQueryUnscaled
	{
		const hknpExternMeshShape* m_targetShape;             // +0x00
		unsigned char _pad08[0x10 - 0x08];                    // +0x08
		hkTransformf m_queryToMesh;                           // +0x10
		hknpCollisionQueryContext* m_queryContext;            // +0x50
		const hknpShapeCastQuery* m_query;                    // +0x58
		const hknpShapeQueryInfo* m_queryShapeInfo;           // +0x60
		const hknpQueryFilterData* m_targetShapeFilterData;   // +0x68
		const hknpShapeTagCodec* m_targetShapeTagCodec;       // +0x70
		const hknpShapeQueryInfo* m_targetShapeInfo;          // +0x78
		bool m_queryAndTargetSwapped;                         // +0x80
		hknpCollisionQueryCollector* m_collector;             // +0x88
		hknpCollisionQueryCollector* m_startCollector;        // +0x90

		__forceinline hkSimdFloat32 getFraction() const
		{
			return m_collector->m_earlyOutThreshold;
		}

		__forceinline bool processSimdTreeLeaf(hkUint32 leafKey)
		{
			hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.append(leafKey, m_targetShape->getNumShapeKeyBits());
			hkVector4f verts[3];
			m_targetShape->m_geometry->getTriangle(leafKey, verts);
			verts[0].setInt24W(0);
			verts[2].setInt24W(2);
			verts[1].setInt24W(1);
			hknpConvexPolytopeShape* triShape = m_queryContext->m_targetTriangle;
			triShape->_setVertices(verts[0], verts[1], verts[2]);
			triShape->m_convexRadius = m_targetShape->m_convexRadius;

			hknpShapeQueryInfo targetTriInfo;
			targetTriInfo.setFromInfo(*m_targetShapeInfo);
			targetTriInfo.m_parentShape = m_targetShape;
			targetTriInfo.m_shapeKeyPath.appendSubKey(leafKey, m_targetShape->getNumShapeKeyBits());

			hknpQueryFilterData filterData = *m_targetShapeFilterData;
			if (m_queryContext->m_shapeTagCodec != 0)
			{
				hkUint16 shapeTag = m_targetShape->m_geometry->getShapeTag(leafKey);
				m_targetShapeTagCodec->decode(
					shapeTag,
					hknpCollisionQueryType::SHAPE_CAST,
					m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape,
					m_targetShape,
					shapeKey,
					triShape,
					&filterData);
				if (m_query->m_filter != 0)
				{
					hknpCollisionFilter::FilterInput inputA;
					inputA.m_filterData = m_query->m_filterData;
					inputA.m_body = m_queryShapeInfo->m_body;
					inputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					inputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					inputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
					inputA.m_shape = m_query->m_shape;

					hknpCollisionFilter::FilterInput inputB;
					inputB.m_filterData = filterData;
					inputB.m_body = m_targetShapeInfo->m_body;
					inputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					inputB.m_parentShape = m_targetShape;
					inputB.m_shapeKey = shapeKey;
					inputB.m_shape = triShape;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, inputA, inputB))
					{
						return m_collector->hasHit();
					}
				}
			}

			m_queryContext->m_dispatcher->castShape(
				m_queryContext,
				*m_query,
				*m_queryShapeInfo,
				triShape,
				filterData,
				targetTriInfo,
				m_queryToMesh,
				m_queryAndTargetSwapped,
				m_collector,
				m_startCollector);
			return m_collector->hasHit();
		}
	};
}

template <>
void hkcdSimdTree::aabbCast<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>(
	const hkcdRay& ray,
	const hkVector4f& aabbHalfExtents,
	hknpExternMeshShapeInternals::ShapeCastQueryUnscaled& query,
	bool stopAtFirstHit,
	unsigned int root) const
{
	const hkVector4f maxFloat = hkVector4f::getConstant<HK_QUADREAL_MAX>();
	TransposedPoint ext(aabbHalfExtents);
	TransposedPoint rayOrigin(ray.m_origin);
	TransposedPoint rayInvDir(ray.m_invDirection);
	hkUint32 stack[UNARY_STACK_SIZE];
	stack[UNARY_STACK_SIZE - 1] = 0xcf213844u;
	hkUint32* top = stack;
	*top++ = root << 1;
	hkVector4f maxFraction;
	maxFraction.setAll(query.getFraction());

	do
	{
		hkUint32 cur = *--top;
		for (;;)
		{
			if (false == (cur & 1))
			{
				const Node& node = m_nodes[cur >> 1];
				hkcdFourAabb inflated;
				inflated.m_lx.setSub(node.m_lx, ext.m_x);
				inflated.m_hx.setAdd(node.m_hx, ext.m_x);
				inflated.m_ly.setSub(node.m_ly, ext.m_y);
				inflated.m_hy.setAdd(node.m_hy, ext.m_y);
				inflated.m_lz.setSub(node.m_lz, ext.m_z);
				inflated.m_hz.setAdd(node.m_hz, ext.m_z);
				hkVector4f fractions;
				hkVector4fComparison hit = hkcdSimdTreeUtils::rayCastFourAabbs(rayOrigin, rayInvDir, maxFraction, &inflated, &fractions);
				if (hit.anyIsSet<hkVector4ComparisonMask::MASK_XYZW>())
				{
					fractions.setSelect(hit, fractions, maxFloat);
					cur = hkcdSimdTreeUtils::sortPush(fractions, hit.getMask(), top, &node);
					continue;
				}
				break;
			}
			else
			{
				query.processSimdTreeLeaf(cur >> 1);
				hkVector4f newMaxFrac;
				newMaxFrac.setAll(query.getFraction());
				if (stopAtFirstHit && newMaxFrac.less(maxFraction).anyIsSet())
				{
					return;
				}
				maxFraction = newMaxFrac;
				break;
			}
		}
	}
	while (top != stack);

	if (stack[UNARY_STACK_SIZE - 1] != 0xcf213844u)
	{
		do
		{
			char assertBuf[0x200];
			hkErrStream ostr(assertBuf, 0x200);
			ostr << "Stack overflow";
			if (hkError::messageError((int)0xca3f6c0f, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x493))
			{
				__debugbreak();
			}
		} while (0);
	}
}
}   // namespace ns_hkcdSimdTree_aabbCast_hknpExternMeshShapeInternals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
