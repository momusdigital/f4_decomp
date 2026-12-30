#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpCollisionQueryContext.h"
#include "types/hkRefCountedProperties.h"
// flags: /O2 /GS- /MD /GR
// src: PC_PDB_2019 0x141661890 (port of matched sibling 0x14184bfa0)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpExternMeshShape[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpExternMeshShape
#include "hkPlanarPrelude.h"
extern "C" {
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
	void aabbOverlapsNearMiss(const hkAabb& aabb, QUERY& query, hkAabb& nearMissAabb, unsigned int root) const;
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
	__forceinline unsigned int updateNmpAndPush(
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
		case 1: return updateNmpAndPush<1>(stack, node, query, nmp);
		case 2: return updateNmpAndPush<2>(stack, node, query, nmp);
		case 3: return updateNmpAndPush<3>(stack, node, query, nmp);
		case 4: return updateNmpAndPush<4>(stack, node, query, nmp);
		case 5: return updateNmpAndPush<5>(stack, node, query, nmp);
		case 6: return updateNmpAndPush<6>(stack, node, query, nmp);
		case 7: return updateNmpAndPush<7>(stack, node, query, nmp);
		case 8: return updateNmpAndPush<8>(stack, node, query, nmp);
		case 9: return updateNmpAndPush<9>(stack, node, query, nmp);
		case 10: return updateNmpAndPush<10>(stack, node, query, nmp);
		case 11: return updateNmpAndPush<11>(stack, node, query, nmp);
		case 12: return updateNmpAndPush<12>(stack, node, query, nmp);
		case 13: return updateNmpAndPush<13>(stack, node, query, nmp);
		case 14: return updateNmpAndPush<14>(stack, node, query, nmp);
		default: return updateNmpAndPush<15>(stack, node, query, nmp);
		}
	}
}

struct hknpCollisionQueryType
{
	enum Enum
	{
		AABB_QUERY = 5
	};
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	hkRefCountedProperties* m_properties;
	void* m_mutationSignals;

	__forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};

struct hknpShapeKeyPath
{
	__forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
	{
		const int size = m_size + numSubKeyBits;
		hkUint32 shiftedSubkey = ((subKey + 1) << (sizeof(hkUint32) * 8 - size)) - 1;
		hkUint32 maskedOldKey = hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key;
		return shiftedSubkey | maskedOldKey;
	}

	__forceinline hkUint32 getKey() const { return m_key; }

	hkUint32 m_key;
	int m_size;
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) { clear(); }
	__forceinline void clear() { m_materialId = hknpMaterialId::invalid(); m_collisionFilterInfo = 0; m_userData = 0; }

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
};

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant>
{
	__forceinline hknpBodyId() {}
	__forceinline explicit hknpBodyId(hkUint32 v) { m_value = v; }
};

class hknpBody
{
public:
	hkUint8 m_pad0[0x60];
	hknpBodyId m_id;
};


class hknpCollisionFilter : public hkReferencedObject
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
	hkPadSpu<hknpCollisionFilter*> m_filter;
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
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hkUint32> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;

		__forceinline BodyInfo()
		{
			m_bodyId = hknpBodyId(0x7fffffff);
			m_shapeKey = 0xffffffff;
			m_shapeMaterialId = hknpMaterialId::invalid();
			m_shapeCollisionFilterInfo = 0;
			m_shapeUserData = 0;
		}
		__forceinline void clear()
		{
			m_bodyId = hknpBodyId(0x7fffffff);
			m_shapeKey = 0xffffffff;
			m_shapeMaterialId = hknpMaterialId::invalid();
			m_shapeCollisionFilterInfo = 0;
			m_shapeUserData = 0;
		}
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e38f;
		m_queryBodyInfo.clear();
		m_hitBodyInfo.clear();
		m_queryType = 0;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	int m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void vf01();
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpExternMeshShapeGeometry
{
public:
	virtual ~hknpExternMeshShapeGeometry();
	virtual void pad1();
	virtual void pad2();
	virtual void pad3();
	virtual void pad4();
	virtual void pad5();
	virtual hkUint16 getShapeTag(hkUint32 leafKey) const;
};

class hknpCompositeShape : public hknpShape
{
public:
	hkUint32 m_shapeTagCodecInfo;
	hkUint32 m_pad34;
	hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
	const hknpExternMeshShapeGeometry* m_geometry;

	__forceinline const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }
};

struct hknpAabbQueryUtil
{
	static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
		hkArray<unsigned int, hkContainerHeapAllocator>* collector)
	{
		const hkUint32 k = shapeKey;
		hkPadSpu<hkUint32> key(k);
		hkPadSpu<hkUint32> key2(key);
		collector->pushBack(key2);
	}

	static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
		const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData,
		hkArray<unsigned int, hkContainerHeapAllocator>* collector)
	{
		hkUint32 a0 = shapeKey;
		hkUint32 a1 = a0;
		hkUint32 a2 = a1;
		hkUint32 a3 = a2;
		hkUint32 a4 = a3;
		hkUint32 a5 = a4;
		hkUint32 a6 = a5;
		hkUint32 a7 = a6;
		hkUint32 a8 = a7;
		hkUint32 a9 = a8;
		hkUint32 a10 = a9;
		hkUint32 a11 = a10;
		hkUint32 a12 = a11;
		const hkUint32 k = shapeKey;
		hkPadSpu<hkUint32> key(k);
		hkPadSpu<hkUint32> key2(key);
		collector->pushBack(key2);
	}

	static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
		const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::AABB_QUERY;
		hit.m_queryBodyInfo.m_bodyId = (queryBody ? queryBody->m_id : hknpBodyId(0x7fffffff));
		hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
		hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
		hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
		hit.m_hitBodyInfo.m_bodyId = (targetBody ? targetBody->m_id : hknpBodyId(0x7fffffff));
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
		hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
		hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
		collector->addHit(hit);
	}

	static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::AABB_QUERY;
		hit.m_queryBodyInfo.m_bodyId = (queryBody ? queryBody->m_id : hknpBodyId(0x7fffffff));
		hit.m_hitBodyInfo.m_bodyId = (targetBody ? targetBody->m_id : hknpBodyId(0x7fffffff));
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		collector->addHit(hit);
	}
};

namespace hknpExternMeshShapeInternals
{
	struct BaseQuery
	{
		const hknpExternMeshShape* m_targetShape;
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : BaseQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		COLLECTOR* m_collector;

		__forceinline void processLeaf(hkUint32 leafData)
		{
			const hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(leafData, m_targetShape->getNumShapeKeyBits());

			if (m_queryContext->m_shapeTagCodec)
			{
				hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
				const hkUint16 targetShapeTag = m_targetShape->getGeometry()->getShapeTag(leafData);
				m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::AABB_QUERY, m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape, m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);

				if (m_query->m_filter)
				{
					hknpCollisionFilter::FilterInput shapeFilterInputA;
					shapeFilterInputA.m_filterData.clear();
					shapeFilterInputA.m_filterData = m_query->m_filterData;
					shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
					shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					shapeFilterInputA.m_shapeKey = hkPadSpu<hkUint32>(m_queryShapeInfo->m_shapeKeyPath.getKey());
					shapeFilterInputA.m_shape = 0;

					hknpCollisionFilter::FilterInput shapeFilterInputB;
					shapeFilterInputB.m_filterData.clear();
					shapeFilterInputB.m_filterData = targetChildShapeFilterData;
					shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
					shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					shapeFilterInputB.m_parentShape = m_targetShape;
					shapeFilterInputB.m_shapeKey = hkPadSpu<hkUint32>(targetShapeKey);
					shapeFilterInputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB_QUERY, true,
							shapeFilterInputA, shapeFilterInputB))
					{
						return;
					}
				}

				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey,
					m_query->m_filterData, targetChildShapeFilterData, m_collector);
			}
			else
			{
				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
			}
		}

		__forceinline void processSimdTreeLeaf(hkUint32 leafData)
		{
			processLeaf(leafData);
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			switch (count)
			{
			case 4:
				processSimdTreeLeaf(leaves.getU32<3>());
			case 3:
				processSimdTreeLeaf(leaves.getU32<2>());
			case 2:
				processSimdTreeLeaf(leaves.getU32<1>());
			case 1:
				processSimdTreeLeaf(leaves.getU32<0>());
			default:
				break;
			}
		}
	};
}


template <>
void hkcdSimdTree::aabbOverlapsNearMiss<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >>(const hkAabb& aabb, hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >& query, hkAabb& nearMissAabb, unsigned int root) const
{
	TransposedAabb aabbT(aabb);
	TransposedAabb nmpT(nearMissAabb);
	hkUint32 stack[UNARY_STACK_SIZE];
	stack[UNARY_STACK_SIZE - 1] = 0xcf213844u;
	hkUint32* top = stack;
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
	while (top != stack);
	nmpT.gatherInner(&nearMissAabb);
	if (stack[UNARY_STACK_SIZE - 1] != 0xcf213844u)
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
