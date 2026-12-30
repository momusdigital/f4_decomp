// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpExternMeshShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpCollisionQueryContext.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpExternMeshShape[64]; }

// @f4 0x141663e40  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1200
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTree_aabbOverlapsNearMiss_hknpCollisionQueryCollector {
// flags: /O2 /GS- /MD /GR
// src: PC_PDB_2019 0x141663e40
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpExternMeshShape
extern "C" { extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33]; }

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
	};

	struct TransposedAabb : hkcdFourAabb
	{
		__forceinline TransposedAabb() {}
		__forceinline TransposedAabb(const hkAabb& aabb)
		{
			splat(aabb);
		}

		__forceinline void splat(const hkAabb& aabb)
		{
			m_lx.setBroadcast<0>(aabb.m_min);
			m_ly.setBroadcast<1>(aabb.m_min);
			m_lz.setBroadcast<2>(aabb.m_min);
			m_hx.setBroadcast<0>(aabb.m_max);
			m_hy.setBroadcast<1>(aabb.m_max);
			m_hz.setBroadcast<2>(aabb.m_max);
		}

		__forceinline void gatherInner(hkAabb* __restrict out) const
		{
			out->m_min.set(
				m_lx.horizontalMax<4>(),
				m_ly.horizontalMax<4>(),
				m_lz.horizontalMax<4>(),
				hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			out->m_max.set(
				m_hx.horizontalMin<4>(),
				m_hy.horizontalMin<4>(),
				m_hz.horizontalMin<4>(),
				hkSimdFloat32::getConstant<HK_QUADREAL_0>());
		}
	};

	struct LeafCollector
	{
		virtual ~LeafCollector();
		virtual void addLeaves(const unsigned int* leaves, int numLeaves);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;

	template <typename QUERY>
	void aabbOverlapsNearMiss(const hkAabb& aabb, QUERY& query, hkAabb& nmp, unsigned int root) const;
};

namespace hkcdSimdTreeUtils
{
	template <int MASK>
	__forceinline void updateNmp(
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		if (MASK != 0)
		{
			hkVector4f dxMin; dxMin.setSub(node->m_lx, query->m_hx);
			hkVector4f dxMax; dxMax.setSub(node->m_hx, query->m_lx);
			hkVector4f dyMin; dyMin.setSub(node->m_ly, query->m_hy);
			hkVector4f dyMax; dyMax.setSub(node->m_hy, query->m_ly);
			hkVector4f dzMin; dzMin.setSub(node->m_lz, query->m_hz);
			hkVector4f dzMax; dzMax.setSub(node->m_hz, query->m_lz);

			const hkVector4f zero = hkVector4f::getZero();
			hkVector4f dx; dx.setMin(zero, dxMax); dx.setMax(dx, dxMin);
			hkVector4f dy; dy.setMin(zero, dyMax); dy.setMax(dy, dyMin);
			hkVector4f dz; dz.setMin(zero, dzMax); dz.setMax(dz, dzMin);

			hkVector4fComparison sx = dx.lessZero();
			hkVector4fComparison sy = dy.lessZero();
			hkVector4fComparison sz = dz.lessZero();

			hkVector4f dx2; dx2.setMul(dx, dx);
			hkVector4f dy2; dy2.setMul(dy, dy);
			hkVector4f dz2; dz2.setMul(dz, dz);

			hkVector4f posMax; posMax.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
			hkVector4f negMax; negMax.setAll(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

			hkVector4f infX; infX.setSelect(sx, negMax, posMax);
			hkVector4f infY; infY.setSelect(sy, negMax, posMax);
			hkVector4f infZ; infZ.setSelect(sz, negMax, posMax);

			hkVector4f planeX; planeX.setSelect(sx, query->m_lx, query->m_hx); planeX.add(dx);
			hkVector4f planeY; planeY.setSelect(sy, query->m_ly, query->m_hy); planeY.add(dy);
			hkVector4f planeZ; planeZ.setSelect(sz, query->m_lz, query->m_hz); planeZ.add(dz);

			hkVector4fComparison ignore; ignore.set<(hkVector4ComparisonMask::Mask)(~MASK & 15)>();

			hkVector4fComparison notMaxX;
			notMaxX.setOr(dx2.less(dy2), dx2.less(dz2));
			notMaxX.setOr(notMaxX, ignore);

			hkVector4fComparison notMaxY;
			notMaxY.setOr(dy2.less(dx2), dy2.less(dz2));
			notMaxY.setOr(notMaxY, ignore);

			hkVector4fComparison notMaxZ;
			notMaxZ.setOr(dz2.less(dx2), dz2.less(dy2));
			notMaxZ.setOr(notMaxZ, ignore);

			planeX.setSelect(notMaxX, infX, planeX);
			planeY.setSelect(notMaxY, infY, planeY);
			planeZ.setSelect(notMaxZ, infZ, planeZ);

			hkVector4f p1X; p1X.setSelect(sx, posMax, negMax);
			hkVector4f p1Y; p1Y.setSelect(sy, posMax, negMax);
			hkVector4f p1Z; p1Z.setSelect(sz, posMax, negMax);

			hkVector4f loX; loX.setMin(planeX, p1X);
			hkVector4f loY; loY.setMin(planeY, p1Y);
			hkVector4f loZ; loZ.setMin(planeZ, p1Z);

			hkVector4f hiX; hiX.setMax(planeX, p1X);
			hkVector4f hiY; hiY.setMax(planeY, p1Y);
			hkVector4f hiZ; hiZ.setMax(planeZ, p1Z);

			nmp->m_lx.setMax(loX, nmp->m_lx);
			nmp->m_ly.setMax(loY, nmp->m_ly);
			nmp->m_lz.setMax(loZ, nmp->m_lz);

			nmp->m_hx.setMin(hiX, nmp->m_hx);
			nmp->m_hy.setMin(hiY, nmp->m_hy);
			nmp->m_hz.setMin(hiZ, nmp->m_hz);
		}
	}

	template <int MASK>
	__forceinline unsigned int updateNmpAndPushT(
		unsigned int*& stack,
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		updateNmp<15 ^ MASK>(node, query, nmp);
		if (MASK & 1) { *stack++ = node->getChildData<0>(); }
		if (MASK & 2) { *stack++ = node->getChildData<1>(); }
		if (MASK & 4) { *stack++ = node->getChildData<2>(); }
		if (MASK & 8) { *stack++ = node->getChildData<3>(); }
		return *--stack;
	}

	__forceinline unsigned int updateNmpAndPush(
		int mask,
		unsigned int*& stack,
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		switch (mask & 0xf)
		{
		case 1: return updateNmpAndPushT<1>(stack, node, query, nmp);
		case 2: return updateNmpAndPushT<2>(stack, node, query, nmp);
		case 3: return updateNmpAndPushT<3>(stack, node, query, nmp);
		case 4: return updateNmpAndPushT<4>(stack, node, query, nmp);
		case 5: return updateNmpAndPushT<5>(stack, node, query, nmp);
		case 6: return updateNmpAndPushT<6>(stack, node, query, nmp);
		case 7: return updateNmpAndPushT<7>(stack, node, query, nmp);
		case 8: return updateNmpAndPushT<8>(stack, node, query, nmp);
		case 9: return updateNmpAndPushT<9>(stack, node, query, nmp);
		case 10: return updateNmpAndPushT<10>(stack, node, query, nmp);
		case 11: return updateNmpAndPushT<11>(stack, node, query, nmp);
		case 12: return updateNmpAndPushT<12>(stack, node, query, nmp);
		case 13: return updateNmpAndPushT<13>(stack, node, query, nmp);
		case 14: return updateNmpAndPushT<14>(stack, node, query, nmp);
		default: return updateNmpAndPushT<15>(stack, node, query, nmp);
		}
	}
}



class hknpShapeKeyMask : public hkReferencedObject
{
public:
	virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
};

struct hknpShapeKeyPath
{
	__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

	// Appends a child key below the bits already used by the path.
	__forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
	{
		return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
	}

	__forceinline hkUint32 getKey() const { return m_key; }

	hkUint32 m_key;
	int m_size;
};

struct hknpMaterialIdBaseDiscriminant;

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<unsigned int> m_shapeIsScaled;
	hkPadSpu<unsigned int> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		RAY_CAST,
		GET_CLOSEST_POINTS,
		SHAPE_CAST,
		UNDEFINED3,
		UNDEFINED4,
		QUERY_AABB
	};
};

struct hknpBodyIdBaseDiscriminant;


__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
	return body ? body->m_id : hknpBodyId(hknpBodyId::invalid());
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		hkPadSpu<const hknpBody*> m_body;
		hkPadSpu<const hknpShape*> m_rootShape;
		hkPadSpu<const hknpShape*> m_parentShape;
		hkPadSpu<hkUint32> m_shapeKey;
		hkPadSpu<const hknpShape*> m_shape;
	};

	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
		const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
		const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const = 0;
	virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
		hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;


struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo()
		{
			m_bodyId = hknpBodyId::invalid();
			m_shapeKey = 0xffffffff;
			m_shapeMaterialId = hknpMaterialId::invalid();
			m_shapeCollisionFilterInfo = 0;
			m_shapeUserData = 0;
		}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkUint32 m_shapeKey;
		hkUint32 m_shapeCollisionFilterInfo;
		hkUint64 m_shapeUserData;
	};

	__forceinline hknpCollisionResult() : m_fraction(3.40282e38f)
	{
		m_position.setZero();
		m_normal.setZero();
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hkUint64 m_queryType;
};

class hknpCollisionQueryCollector
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void vf01();
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
	virtual void getNumTriangles();
	virtual void getTriangleVertices();
	virtual hkUint16 getShapeTag(hkUint32 leafKey) const;
};

class hknpExternMeshShape : public hknpShape
{
public:
	unsigned char m_pad30[0x60 - sizeof(hknpShape)];
	const hknpExternMeshShapeGeometry* m_geometry;
};

struct hknpAabbQueryUtil
{
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
		hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
		hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
		hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
		hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
		hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
		hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
		collector->addHit(hit);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
		hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		collector->addHit(hit);
	}
};

namespace hknpExternMeshShapeInternals
{
	struct BaseQuery
	{
		const hknpExternMeshShape* m_shape;
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public BaseQuery
	{
		__forceinline hkUint32 processLeaf(int leafKey)
		{
			const hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(leafKey, m_shape->m_numShapeKeyBits);

			if (m_queryContext->m_shapeTagCodec)
			{
				hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
				const hkUint16 targetShapeTag = m_shape->m_geometry->getShapeTag(leafKey);
				m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape, m_shape, targetShapeKey, 0, &targetChildShapeFilterData);

				if (m_query->m_filter)
				{
					hknpCollisionFilter::FilterInput shapeFilterInputA;
					shapeFilterInputA.m_filterData = m_query->m_filterData;
					shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
					shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
					shapeFilterInputA.m_shape = 0;

					hknpCollisionFilter::FilterInput shapeFilterInputB;
					shapeFilterInputB.m_filterData = targetChildShapeFilterData;
					shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
					shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					shapeFilterInputB.m_parentShape = m_shape;
					shapeFilterInputB.m_shapeKey = targetShapeKey;
					shapeFilterInputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
							shapeFilterInputA, shapeFilterInputB))
					{
						return 1;
					}
				}

				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body,
					targetShapeKey, targetChildShapeFilterData, m_collector);
			}
			else
			{
				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
			}
			return 1;
		}

		__forceinline void processSimdTreeLeaf(hkUint32 leafKey)
		{
			processLeaf(leafKey);
		}

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		COLLECTOR* m_collector;
	};
}

template <>
void hkcdSimdTree::aabbOverlapsNearMiss<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>>(const hkAabb& aabb, hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>& query, hkAabb& nmp, unsigned int root) const
{
	TransposedAabb aabbT(aabb);
	TransposedAabb nmpT(nmp);

	// The last slot holds a guard value that is verified after the walk.
	hkUint32 buffer[UNARY_STACK_SIZE];
	buffer[UNARY_STACK_SIZE - 1] = 0xcf213844u;

	// Child links store the node or leaf index shifted left by one; the low bit marks a leaf.
	hkUint32* top = buffer;
	*top++ = root << 1;
	do
	{
		hkUint32 cur = *--top;
		for (;;)
		{
			if (false == (cur & 1))
			{
				const Node& node = m_nodes[cur >> 1];
				hkVector4fComparison cx; cx.setOr(aabbT.m_lx.greater(node.m_hx), aabbT.m_hx.less(node.m_lx));
				hkVector4fComparison cy; cy.setOr(aabbT.m_ly.greater(node.m_hy), aabbT.m_hy.less(node.m_ly));
				hkVector4fComparison cz; cz.setOr(aabbT.m_lz.greater(node.m_hz), aabbT.m_hz.less(node.m_lz));
				hkVector4fComparison cxy; cxy.setOr(cx, cy);
				hkVector4fComparison cxyz; cxyz.setOr(cxy, cz);
				hkVector4fComparison overlaps; overlaps.setNot(cxyz);
				if (overlaps.anyIsSet<hkVector4ComparisonMask::MASK_XYZW>())
				{
					cur = hkcdSimdTreeUtils::updateNmpAndPush(overlaps.getMask(), top, &node, &aabbT, &nmpT);
					continue;
				}
				else
				{
					hkcdSimdTreeUtils::updateNmp<15>(&node, &aabbT, &nmpT);
					break;
				}
			}
			else
			{
				query.processSimdTreeLeaf(cur >> 1);
				break;
			}
		}
	}
	while (top != buffer);
	nmpT.gatherInner(&nmp);
	if (buffer[UNARY_STACK_SIZE - 1] != 0xcf213844u)
	{
		do
		{
			char assertBuf[0x200];
			hkErrStream ostr(assertBuf, 0x200);
			ostr << "Stack overflow";
			if (hkError::messageError((int)0xca3f6c0f, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x4e5))
			{
				__debugbreak();
			}
		} while (0);
	}
}
}   // namespace ns_hkcdSimdTree_aabbOverlapsNearMiss_hknpCollisionQueryCollector
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141679c20  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:945
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTree_buildFromGenericTree_hkcdStaticTree_DefaultTreeStorage6 {
// src: PC_PDB_2019 0x141679c20
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" { extern __declspec(align(16)) const unsigned int hkcdStaticTree_Codec3Axis_v_mask[4]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpExternMeshShape

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

	__forceinline void setEmpty()
	{
		m_lx = hkVector4f::getConstant<HK_QUADREAL_MAX>();
		m_ly = hkVector4f::getConstant<HK_QUADREAL_MAX>();
		m_lz = hkVector4f::getConstant<HK_QUADREAL_MAX>();
		m_hx = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
		m_hy = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
		m_hz = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
	}

	__forceinline void setAabb(int i, const hkAabb& aabb)
	{
		m_lx.setComponent(i, aabb.m_min.getComponent<0>());
		m_hx.setComponent(i, aabb.m_max.getComponent<0>());
		m_ly.setComponent(i, aabb.m_min.getComponent<1>());
		m_hy.setComponent(i, aabb.m_max.getComponent<1>());
		m_lz.setComponent(i, aabb.m_min.getComponent<2>());
		m_hz.setComponent(i, aabb.m_max.getComponent<2>());
	}
};

struct hkcdSimdTree : hkBaseObject
{
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		__forceinline void clear()
		{
			setEmpty();
			m_data[3] = 0;
			m_data[2] = 0;
			m_data[1] = 0;
			m_data[0] = 0;
		}

		__forceinline void setChild(int i, const hkAabb& aabb, hkUint32 data)
		{
			setAabb(i, aabb);
			m_data[i] = data;
		}

		__forceinline void setChildData(int i, hkUint32 data)
		{
			m_data[i] = data;
		}
	};

	void clear();

	template <typename TREE>
	void buildFromGenericTree(const TREE& tree);

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];

		static __forceinline void unpack(
			const hkAabb& parent,
			const Codec3Axis& leftNode,
			const Codec3Axis& rightNode,
			hkAabb& leftOut,
			hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());
			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(hkcdStaticTree_Codec3Axis_v_mask);
			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);
			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);
			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0); lo0.convertS32ToF32(fLo0); hi1.convertS32ToF32(fHi1); lo1.convertS32ToF32(fLo1);
			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;

		__forceinline bool isInternal() const
		{
			return (m_hiData & 0x80) != 0;
		}

		__forceinline int getData() const
		{
			return ((int)m_hiData << 16) | m_loData;
		}

		__forceinline int getDelta() const
		{
			return (int)((((hkUint32)(m_hiData & 0x7f)) << 16) | m_loData) * 2;
		}
	};

	struct NodeContextBase
	{
		hkAabb m_aabb;
		hkPadSpu<int> m_index;
	};

	class DefaultTreeStorage6
	{
	public:
		struct NodeContext : NodeContextBase
		{
			const Codec3Axis6* m_node;

			__forceinline const NodeContext& operator=(const NodeContext& other)
			{
				m_aabb = other.m_aabb;
				m_index = other.m_index;
				m_node = other.m_node;
				return *this;
			}

			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			__forceinline const Codec3Axis6* operator->() const { return m_node; }
		};

		hkArray<Codec3Axis6, hkContainerHeapAllocator> m_nodes;
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return m_nodes.getSize() == 0; }

		__forceinline void initializeRootContext(NodeContext& ctx, bool) const
		{
			ctx.m_aabb = m_domain;
			ctx.m_index = 0;
			ctx.m_node = m_nodes.begin();
		}

		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool) const
		{
			children[0].m_index = parent.m_index + 1;
			children[1].m_index = parent.m_index + parent->getDelta();
			children[0].m_node = &m_nodes[children[0].m_index];
			children[1].m_node = &m_nodes[children[1].m_index];
			Codec3Axis::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
	};
}

template <>
void hkcdSimdTree::buildFromGenericTree<hkcdStaticTree::DefaultTreeStorage6>(
	const hkcdStaticTree::DefaultTreeStorage6& tree)
{
	typedef hkcdStaticTree::DefaultTreeStorage6 TREE;
	clear();
	if (!tree.isEmpty())
	{
		hkAabb emptyAabb;
		emptyAabb.setEmpty();
		hkInplaceArray<TREE::NodeContext, 32> contexts;
		hkInplaceArray<int, 32> parents;
		tree.initializeRootContext(contexts.expandOne(), false);
		parents.pushBack(-1);
		if (!contexts.back()->isInternal())
		{
			m_nodes[1].setChild(0, contexts.back().m_aabb, (contexts.back()->getData() << 1) | 1);
		}
		else
		{
			m_nodes.popBack();
			do
			{
				const int parentCode = parents.back();
				parents.popBack();
				TREE::NodeContext nodeCtx = contexts.back();
				contexts.popBack();
				const int nodeIdx = m_nodes.getSize();
				Node* node = &m_nodes.expandOne();
				node->clear();
				if (parentCode != -1)
				{
					m_nodes[parentCode >> 8].setChildData(parentCode & 0xff, nodeIdx << 1);
				}
				TREE::NodeContext children[4];
				tree.fetchChildren(nodeCtx, children, false);
				int numChildren = 2;
				bool expanded = true;
				while (expanded && (numChildren << 1) <= 4)
				{
					int nextCount = 0;
					expanded = false;
					TREE::NodeContext nextChildren[4];
					for (int i = 0; i < numChildren; ++i)
					{
						if (children[i]->isInternal())
						{
							tree.fetchChildren(children[i], &nextChildren[nextCount], false);
							nextCount += 2;
							expanded = true;
						}
						else
						{
							nextChildren[nextCount++] = children[i];
						}
					}
					for (int i = 0; i < nextCount; ++i)
					{
						children[i] = nextChildren[i];
					}
					numChildren = nextCount;
				}
				bool swapped = true;
				while (swapped)
				{
					swapped = false;
					for (int i = 1; i < numChildren; ++i)
					{
						if (children[i - 1]->isInternal() && !children[i]->isInternal())
						{
							hkMath::swap(children[i - 1], children[i]);
							swapped = true;
						}
					}
				}
				for (int i = 0; i < numChildren; ++i)
				{
					if (children[i]->isInternal())
					{
						node->setChild(i, children[i].m_aabb, 0);
						contexts.pushBack(children[i]);
						parents.pushBack((nodeIdx << 8) | i);
					}
					else
					{
						node->setChild(i, children[i].m_aabb, (children[i]->getData() << 1) | 1);
					}
				}
			} while (contexts.getSize() != 0);
		}
	}
}
}   // namespace ns_hkcdSimdTree_buildFromGenericTree_hkcdStaticTree_DefaultTreeStorage6
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
