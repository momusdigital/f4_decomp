// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpCollisionQueryContext.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine[64]; }

// @f4 0x141666b40  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:718
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_CompactAndCount_GenericSimd_hknpExternMeshShapeInternals_hkArray {
// src: PC_PDB_2019 0x141666b40
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
extern "C" {
	extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
	extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33];
}

struct hkVectorSort
{
	template <hkMathSortDir ORDER>
	static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b)
	{
		return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a);
	}

	template <hkMathSortDir ORDER, typename KEYS, typename VALUES>
	static __forceinline void sort(const KEYS& keys, const VALUES& values, KEYS* __restrict keysOut, VALUES* __restrict valuesOut)
	{
		VALUES yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(values);
		KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);
		hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);
		KEYS k1; k1.setSelect(c1, yxwz_k, keys);
		VALUES v1; v1.setSelect(c1, yxwz_v, values);
		VALUES zwxy_v; zwxy_v.template setPermutation<hkVectorPermutation::ZWXY>(v1);
		KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);
		hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);
		KEYS k2; k2.setSelect(c2, zwxy_k, k1);
		VALUES v2; v2.setSelect(c2, zwxy_v, v1);
		VALUES xzyw_v; xzyw_v.template setPermutation<hkVectorPermutation::XZYW>(v2);
		KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);
		hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);
		KEYS k3; k3.setSelect(c3, xzyw_k, k2);
		VALUES v3; v3.setSelect(c3, xzyw_v, v2);
		*keysOut = k3;
		*valuesOut = v3;
	}
};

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
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];
	};
	struct TransposedAabb : hkcdFourAabb {};
	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		AABB_QUERY = 5
	};
};


class hknpBody
{
public:
	unsigned char _pad0[0x60];
	hknpBodyId m_id;
	__forceinline hknpBodyId getId() const { return m_id; }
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

	__forceinline hkUint32 makeKey(hkUint32 subKey, int numBits) const
	{
		int newSize = numBits + m_size;
		hkUint32 parent = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shifted = ((subKey + 1) << (sizeof(hkUint32) * 8 - newSize)) - 1;
		return parent | shifted;
	}
};

struct hknpShapeQueryInfo
{
	const hknpBody* m_body;
	const hknpShape* m_rootShape;
	const hknpShape* m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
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
		const hknpShape* childShape,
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
		bool isNew,
		const FilterInput& inputA,
		const FilterInput& inputB) const;
};


struct hknpAabbQuery
{
	const hknpCollisionFilter* m_filter;
	hknpQueryFilterData m_filterData;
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

class hknpExternMeshShape
{
public:
	unsigned char _pad0[0x12];
	hkUint8 m_numShapeKeyBits;
	unsigned char _pad1[0x60 - 0x13];
	const hknpExternMeshShapeGeometry* m_geometry;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hkUint16 m_shapeMaterialId;
		hkUint32 m_shapeKey;
		hkUint32 m_shapeCollisionFilterInfo;
		hkUint64 m_shapeUserData;

		__forceinline BodyInfo()
			: m_shapeMaterialId(0xffff)
			, m_shapeKey(0xffffffffu)
			, m_shapeCollisionFilterInfo(0)
			, m_shapeUserData(0)
		{}
	};

	hkVector4f m_position;
	hkVector4f m_normal;
	hkReal m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hkUint64 m_queryType;

	__forceinline hknpCollisionResult()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e38f;
		m_queryType = hknpCollisionQueryType::AABB_QUERY;
	}
};

class hknpCollisionQueryCollector
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void pad1();
	virtual void pad2();
	virtual void addHit(const hknpCollisionResult& hit);
};

struct hknpAabbQueryUtil
{
	static __forceinline void addHit(
		const hknpBody* __restrict queryBody,
		const hknpBody* __restrict targetBody,
		hkUint32 shapeKey,
		hkArray<unsigned int, hkContainerHeapAllocator>* collector)
	{
		collector->pushBack(shapeKey);
	}

	static __forceinline void addHit(
		const hknpBody* __restrict queryBody,
		const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody,
		hkUint32 shapeKey,
		const hknpQueryFilterData& targetFilterData,
		hkArray<unsigned int, hkContainerHeapAllocator>* collector)
	{
		collector->pushBack(shapeKey);
	}

	static __forceinline void addHit(
		const hknpBody* __restrict queryBody,
		const hknpBody* __restrict targetBody,
		hkUint32 shapeKey,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->getId() : hknpBodyId();
		hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->getId() : hknpBodyId();
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		collector->addHit(hit);
	}

	static __forceinline void addHit(
		const hknpBody* __restrict queryBody,
		const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody,
		hkUint32 shapeKey,
		const hknpQueryFilterData& targetFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->getId() : hknpBodyId();
		hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
		hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
		hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
		hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->getId() : hknpBodyId();
		hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
		hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
		collector->addHit(hit);
	}
};

namespace hknpExternMeshShapeInternals
{
	template <typename COLLECTOR>
	struct AabbOverlaps
	{
		const hknpExternMeshShape* m_shape;
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		COLLECTOR* m_collector;

		__forceinline void processSimdTreeLeaf(hkUint32 leafKey)
		{
			hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(leafKey, m_shape->m_numShapeKeyBits);
			if (m_queryContext->m_shapeTagCodec != 0)
			{
				hknpQueryFilterData filterData = *m_targetShapeFilterData;
				hkUint16 shapeTag = m_shape->m_geometry->getShapeTag(leafKey);
				m_shapeTagCodec->decode(
					shapeTag,
					hknpCollisionQueryType::AABB_QUERY,
					m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape,
					reinterpret_cast<const hknpShape*>(m_shape),
					shapeKey,
					0,
					&filterData);
				if (m_query->m_filter != 0)
				{
					hknpCollisionFilter::FilterInput inputA;
					inputA.m_filterData = m_query->m_filterData;
					inputA.m_body = m_queryShapeInfo->m_body;
					inputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					inputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					inputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
					inputA.m_shape = 0;

					hknpCollisionFilter::FilterInput inputB;
					inputB.m_filterData = filterData;
					inputB.m_body = m_targetShapeInfo->m_body;
					inputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					inputB.m_parentShape = reinterpret_cast<const hknpShape*>(m_shape);
					inputB.m_shapeKey = shapeKey;
					inputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB_QUERY, true, inputA, inputB))
					{
						return;
					}
				}
				hknpAabbQueryUtil::addHit(
					m_queryShapeInfo->m_body,
					m_query->m_filterData,
					m_targetShapeInfo->m_body,
					shapeKey,
					filterData,
					m_collector);
			}
			else
			{
				hknpAabbQueryUtil::addHit(
					m_queryShapeInfo->m_body,
					m_targetShapeInfo->m_body,
					shapeKey,
					m_collector);
			}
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

namespace hkcdSimdTreeUtils
{
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison x, y, z, xy, xyz;
		x.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		y.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		z.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		xy.setAnd(x, y);
		xyz.setAnd(xy, z);
		return xyz;
	}

	struct CompactAndCount_GenericSimd
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4f keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421));
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}
	};

	template <typename COMPACT>
	struct processA_leaves
	{
		template <typename QUERY>
		static __forceinline void process(
			const hkcdSimdTree::TransposedAabb& aabbT,
			const hkcdSimdTree::Node* nodes,
			const hkcdSimdTree::Node* node,
			QUERY& query,
			unsigned int* __restrict& stack)
		{
			hkIntVector data; data.load<4>(node->m_data);
			hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
			hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
			hkVector4fComparison internals = dataMasked.equalZeroS32();
			hkVector4fComparison overlaps = overlaps_aabb_1v4(aabbT, *node);
			hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
			hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
			hkIntVector internalData; int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack); stack += numInternals;
			hkIntVector leavesData; int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, typename QUERY>
	void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabb,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stack,
		unsigned int* __restrict top);

	template <>
	void aabbOverlaps_Internal<CompactAndCount_GenericSimd, true, false, false, hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >>(
		const hkcdSimdTree::TransposedAabb& aabb,
		const hkcdSimdTree::Node* nodes,
		hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >& query,
		const unsigned int* stack,
		unsigned int* __restrict top)
	{
		size_t count = (size_t)(top - stack);
		if (count != 0)
		{
			do
			{
				if (count >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
					top -= 2;
					processA_leaves<CompactAndCount_GenericSimd>::process(aabb, nodes, node0, query, top);
					processA_leaves<CompactAndCount_GenericSimd>::process(aabb, nodes, node1, query, top);
				}
				else
				{
					--top;
					processA_leaves<CompactAndCount_GenericSimd>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = (size_t)(top - stack);
			}
			while (count != 0);
		}
	}
}
}   // namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_CompactAndCount_GenericSimd_hknpExternMeshShapeInternals_hkArray
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14167dbc0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:646
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processA_leaves_process_hknpExternMeshShapeInternals_hknpCollisionQueryCollector {
// src: PC_PDB_2019 0x14167dbc0
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
extern "C" {
	extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
	extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33];
}

struct hkVectorSort
{
	template <hkMathSortDir ORDER>
	static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b)
	{
		return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a);
	}

	template <hkMathSortDir ORDER, typename KEYS, typename VALUES>
	static __forceinline void sort(const KEYS& keysIn, const VALUES& valuesIn, KEYS* __restrict keysOut, VALUES* __restrict valuesOut)
	{
		KEYS k = keysIn;
		VALUES v = valuesIn;
		{
			KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(k);
			VALUES yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(v);
			KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(k);
			KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(k);
			hkVector4Comparison c = vectorCompareT<ORDER>(yyww, xxzz);
			k.setSelect(c, yxwz_k, k);
			v.setSelect(c, yxwz_v, v);
		}
		{
			KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k);
			VALUES zwxy_v; zwxy_v.template setPermutation<hkVectorPermutation::ZWXY>(v);
			KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k);
			KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k);
			hkVector4Comparison c = vectorCompareT<ORDER>(zwzw, xyxy);
			k.setSelect(c, zwxy_k, k);
			v.setSelect(c, zwxy_v, v);
		}
		{
			KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k);
			VALUES xzyw_v; xzyw_v.template setPermutation<hkVectorPermutation::XZYW>(v);
			KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k);
			KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k);
			hkVector4Comparison c = vectorCompareT<ORDER>(xzzw, xyyw);
			k.setSelect(c, xzyw_k, k);
			v.setSelect(c, xzyw_v, v);
		}
		*keysOut = k;
		*valuesOut = v;
	}
};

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
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];
	};
	struct TransposedAabb : hkcdFourAabb {};
	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		AABB_QUERY = 5
	};
};

struct hknpBodyId
{
	hkUint32 m_serialAndIndex;
	__forceinline hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
};

class hknpBody
{
public:
	unsigned char _pad0[0x60];
	hknpBodyId m_id;
	__forceinline hknpBodyId getId() const { return m_id; }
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

	__forceinline hkUint32 makeKey(hkUint32 subKey, int numBits) const
	{
		int newSize = numBits + m_size;
		hkUint32 parent = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shifted = ((subKey + 1) << (sizeof(hkUint32) * 8 - newSize)) - 1;
		return parent | shifted;
	}
};

struct hknpShapeQueryInfo
{
	const hknpBody* m_body;
	const hknpShape* m_rootShape;
	const hknpShape* m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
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
		const hknpShape* childShape,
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
		bool isNew,
		const FilterInput& inputA,
		const FilterInput& inputB) const;
};


struct hknpAabbQuery
{
	const hknpCollisionFilter* m_filter;
	hknpQueryFilterData m_filterData;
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

class hknpExternMeshShape
{
public:
	unsigned char _pad0[0x12];
	hkUint8 m_numShapeKeyBits;
	unsigned char _pad1[0x60 - 0x13];
	const hknpExternMeshShapeGeometry* m_geometry;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hkUint16 m_shapeMaterialId;
		hkUint32 m_shapeKey;
		hkUint32 m_shapeCollisionFilterInfo;
		hkUint64 m_shapeUserData;
	};

	hkVector4f m_position;
	hkVector4f m_normal;
	hkReal m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	int m_hitStatus;

	__forceinline hknpCollisionResult()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e38f;
		m_queryBodyInfo.m_shapeKey = 0xffffffffu;
		m_queryBodyInfo.m_shapeMaterialId = 0xffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_shapeMaterialId = 0xffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::AABB_QUERY;
		m_hitStatus = 0;
	}
};

class hknpCollisionQueryCollector
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void pad1();
	virtual void pad2();
	virtual void addHit(const hknpCollisionResult& hit);
};

struct hknpAabbQueryUtil
{
	static __forceinline void addHit(
		const hknpBody* __restrict queryBody,
		const hknpBody* __restrict targetBody,
		hkUint32 shapeKey,
		hkArray<unsigned int, hkContainerHeapAllocator>* collector)
	{
		collector->pushBack(shapeKey);
	}

	static __forceinline void addHit(
		const hknpBody* __restrict queryBody,
		const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody,
		hkUint32 shapeKey,
		const hknpQueryFilterData& targetFilterData,
		hkArray<unsigned int, hkContainerHeapAllocator>* collector)
	{
		collector->pushBack(shapeKey);
	}

	static __forceinline void addHit(
		const hknpBody* __restrict queryBody,
		const hknpBody* __restrict targetBody,
		hkUint32 shapeKey,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->getId() : hknpBodyId();
		hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->getId() : hknpBodyId();
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		collector->addHit(hit);
	}

	static __forceinline void addHit(
		const hknpBody* __restrict queryBody,
		const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody,
		hkUint32 shapeKey,
		const hknpQueryFilterData& targetFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->getId() : hknpBodyId();
		hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
		hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
		hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
		hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->getId() : hknpBodyId();
		hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
		hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
		collector->addHit(hit);
	}
};

namespace hknpExternMeshShapeInternals
{
	template <typename COLLECTOR>
	struct AabbOverlaps
	{
		const hknpExternMeshShape* m_shape;
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		COLLECTOR* m_collector;

		__forceinline void processSimdTreeLeaf(hkUint32 leafKey)
		{
			hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(leafKey, m_shape->m_numShapeKeyBits);
			if (m_queryContext->m_shapeTagCodec != 0)
			{
				hknpQueryFilterData filterData = *m_targetShapeFilterData;
				hkUint16 shapeTag = m_shape->m_geometry->getShapeTag(leafKey);
				m_shapeTagCodec->decode(
					shapeTag,
					hknpCollisionQueryType::AABB_QUERY,
					m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape,
					reinterpret_cast<const hknpShape*>(m_shape),
					shapeKey,
					0,
					&filterData);
				if (m_query->m_filter != 0)
				{
					hknpCollisionFilter::FilterInput inputA;
					inputA.m_filterData = m_query->m_filterData;
					inputA.m_body = m_queryShapeInfo->m_body;
					inputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					inputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					inputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
					inputA.m_shape = 0;

					hknpCollisionFilter::FilterInput inputB;
					inputB.m_filterData = filterData;
					inputB.m_body = m_targetShapeInfo->m_body;
					inputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					inputB.m_parentShape = reinterpret_cast<const hknpShape*>(m_shape);
					inputB.m_shapeKey = shapeKey;
					inputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB_QUERY, true, inputA, inputB))
					{
						return;
					}
				}
				hknpAabbQueryUtil::addHit(
					m_queryShapeInfo->m_body,
					m_query->m_filterData,
					m_targetShapeInfo->m_body,
					shapeKey,
					filterData,
					m_collector);
			}
			else
			{
				const hknpBody* tBody = m_targetShapeInfo->m_body;
				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, tBody, shapeKey, m_collector);
			}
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

namespace hkcdSimdTreeUtils
{
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison x, y, z, xy, xyz;
		x.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		y.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		z.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		xy.setAnd(x, y);
		xyz.setAnd(xy, z);
		return xyz;
	}

	struct CompactAndCount_GenericSimd
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}
	};

	template <typename COMPACT>
	struct processA_leaves
	{
		template <typename QUERY>
		static void process(
			const hkcdSimdTree::TransposedAabb& aabbT,
			const hkcdSimdTree::Node* nodes,
			const hkcdSimdTree::Node* node,
			QUERY& query,
			unsigned int* __restrict& stack);
	};

	template <>
	template <>
	void processA_leaves<CompactAndCount_GenericSimd>::process<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>>(
		const hkcdSimdTree::TransposedAabb& aabbT,
		const hkcdSimdTree::Node* nodes,
		const hkcdSimdTree::Node* node,
		hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>& query,
		unsigned int* __restrict& stack)
	{
		hkIntVector data; data.load<4>(node->m_data);
		hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
		hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
		hkVector4fComparison internals = dataMasked.equalZeroS32();
		hkVector4fComparison overlaps = overlaps_aabb_1v4(aabbT, *node);
		hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
		hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
		hkIntVector internalData; int numInternals = CompactAndCount_GenericSimd::compactAndCount(validInternals, dataValues, &internalData);
		internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack); stack += numInternals;
		hkIntVector leavesData; int numLeaves = CompactAndCount_GenericSimd::compactAndCount(validLeaves, dataValues, &leavesData);
		query.processSimdTreeLeaves(leavesData, numLeaves);
	}
}
}   // namespace ns_hkcdSimdTreeUtils_processA_leaves_process_hknpExternMeshShapeInternals_hknpCollisionQueryCollector
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
