// The game's Havok build has no copy constructor in its vector class.
// Q14: kept for the bytes; 14706 B with it (exact), 14706 B without it with 241 bytes differing
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpCollisionQueryContext.h"
#include "types/hkRefCountedProperties.h"

// Tables and strings the shared map does not name; the PDB's names stand beside them.
extern const char str_P_P4_Other_DevRel_Clients_Bethesda_Insti_2[];        // the path of the library's source file, for its error report
extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];       // hkcdSimdTreeUtils::Tables: how many bits are set in a four-lane mask
extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];   // hkcdSimdTreeUtils::CompactAndCount_SSE_Base: byte shuffles that pack the marked lanes to the front
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];  // the leading bits of a shape key, by the number of bits in use
class hkHardwareInfo;
extern hkHardwareInfo* hkSingleton_hkHardwareInfo_s_instance;     // hkSingleton<hkHardwareInfo>::s_instance

class hknpBody;
class hknpWorld;
struct hknpBodyIdPair;
class hknpTriangleShape;
class hknpExternMeshShapeData;
class hknpCollisionQueryDispatcherBase;
struct hknpShapeKeyMask;

// src: Havok 2014.1.0 SDK, Common/Base/System/Hardware/hkHardwareInfo.h
class hkHardwareInfo : public hkReferencedObject, public hkSingleton<hkHardwareInfo>
{
public:
	enum CpuFeature
	{
		CMPXCHG8, CMPXCHG16B, CMOV, CLFLUSH, PCLMULDQ, MOVBE, POPCNT, LZCNT, F16C, FMA, AES, MMX, AVX, AVX2, SSE, SSE2, SSE3, SSSE3, SSE41, SSE42,
		FP16C, BMI1, BMI2, DUMMY, NUM_CPU_FEATURES
	};

	static bool hasFeatureSet(CpuFeature f0, CpuFeature f1 = DUMMY, CpuFeature f2 = DUMMY, CpuFeature f3 = DUMMY)
	{
		const hkUint32 wanted = hkUint32((1 << f0) | (1 << f1) | (1 << f2) | (1 << f3));
		return (hkSingleton_hkHardwareInfo_s_instance->m_cpuFeatures & wanted) == wanted;
	}

protected:
	int m_numHardwareThreads;
	hkUint32 m_cpuFeatures;
};

// src: PDB 1.10.155
struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED = 0,
		RAY_CAST = 1,
		SHAPE_CAST = 2,
		POINT_QUERY = 3,
		GET_CLOSEST_POINTS = 4,
		QUERY_AABB = 5
	};
};

// src: PDB 1.10.155 (struct and members)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
	// Q14: forced inline, kept for the bytes; 14706 B with it (exact), 14714 B with plain inline with 4952 bytes differing
	__forceinline hknpMaterialId() {}
	// Q14: the member is assigned from the handle's value, kept for the bytes; 14706 B with it (exact), 14706 B built through the base constructor with 4556 bytes differing
	hknpMaterialId(const hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>& b) { m_value = b.valueUnchecked(); }
};

// src: PDB 1.10.155 (struct and members)
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
};

// src: PDB 1.10.155 (struct and members)
struct hknpQueryFilterData
{
	hknpQueryFilterData()
	{
		m_materialId = hknpMaterialId::invalid();
		m_collisionFilterInfo = 0;
		m_userData = 0;
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeKeyPath
{
	// Q14: forced inline, kept for the bytes; 14706 B with it (exact), 14683 B with plain inline with 2483 bytes differing
	__forceinline hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
	{
		const int size = m_size + sizeInBits;
		hkUint32 maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shiftedSubkey = ((subkey + 1) << (8 * sizeof(hkUint32) - size)) - 1;
		return shiftedSubkey | maskedOldKey;
	}
	hkUint32 getKey() const { return m_key; }

	hkUint32 m_key;
	int m_size;
};

// src: PDB 1.10.155 (class and members)
// Q14: 16-byte alignment gives the PDB's size of 0x30, kept for the bytes; 14706 B with it (exact), 14706 B without it with 24 bytes differing
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
	hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }

	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	hkRefCountedProperties* m_properties;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4 m_shapeScale;
	hkVector4 m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionFilter : public hkReferencedObject
{
public:
	// src: PDB 1.10.155 (struct and members)
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};

	virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hkUint8 layerIndex) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;

	hkUint8 m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, hknpQueryFilterData* filterDataOut) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape,
		const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape, hknpQueryFilterData* decodedDataOut) const = 0;

	hkUint8 m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
	virtual int getNumTriangles() const = 0;
	virtual void getTriangleVertices(int index, hkVector4* verticesOut) const = 0;
	virtual hkUint16 getTriangleShapeTag(int index) const = 0;
	virtual bool isMutable() const;
};

// src: PDB 1.10.155 (class and members, with the PDB's spelling)
template <typename ValueT>
class hknpSparseCompactMap
{
public:
	hkUint32 m_secondaryKeyMask;
	hkUint32 m_sencondaryKeyBits;
	hkArray<ValueT> m_primaryKeyToIndex;
	hkArray<ValueT> m_valueAndSecondaryKeys;
};

// src: PDB 1.10.155 (class and members)
class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
	hkUint32 m_shapeTagCodecInfo;
};

// src: PDB 1.10.155 (class and members)
class hknpExternMeshShape : public hknpCompositeShape
{
public:
	const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }

	const hknpExternMeshShapeGeometry* m_geometry;
	const hknpExternMeshShapeData* m_boundingVolumeData;
};


// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (struct and members)
struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

// src: PDB 1.10.155 (struct and members)
struct hknpAabbQueryUtil
{
	// Q14: forced inline, kept for the bytes; 14706 B with it (exact), 15139 B with plain inline with 11089 bytes differing
	// Q14: __restrict here and below is part of the names of the game's copies of these helpers; no byte depends on it
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, hkArray<hkUint32>* results)
	{
		results->pushBack(targetShapeKey);
	}

	// Q14: forced inline, kept for the bytes; 14706 B with it (exact), 15306 B with plain inline with 10618 bytes differing
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryShapeFilterData, const hknpBody* __restrict targetBody,
		hkUint32 targetShapeKey, const hknpQueryFilterData& targetShapeFilterData, hkArray<hkUint32>* results)
	{
		results->pushBack(targetShapeKey);
	}
};

namespace hknpExternMeshShapeInternals
{
	// src: PDB 1.10.155 (struct and members)
	struct BaseQuery
	{
		const hknpExternMeshShape* m_targetShape;
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename ResultsT>
	struct AabbOverlaps : public BaseQuery
	{
		// Q14: forced inline, kept for the bytes; 14706 B with it (exact), 2282 B with plain inline with 2220 bytes differing
		__forceinline hkUint32 processLeaf(int leafShapeKey)
		{
			hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(leafShapeKey, m_targetShape->getNumShapeKeyBits());

			if (m_queryContext->m_shapeTagCodec)
			{
				// The mesh has shape tags: decode the triangle's own filter data, then ask the collision filter.
				hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

				hkUint16 targetShapeTag = m_targetShape->getGeometry()->getTriangleShapeTag(leafShapeKey);

				m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape,
					m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);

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
					shapeFilterInputB.m_parentShape = m_targetShape;
					shapeFilterInputB.m_shapeKey = targetShapeKey;
					shapeFilterInputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, shapeFilterInputA, shapeFilterInputB))
					{
						return 1;
					}
				}

				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body, targetShapeKey, targetChildShapeFilterData, m_collector);
			}
			else
			{
				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
			}

			return 1;
		}

		// Q14: forced inline, kept for the bytes; 14706 B with it (exact), 2442 B with plain inline with 2369 bytes differing
		__forceinline void processSimdTreeLeaf(hkUint32 leafData)
		{
			processLeaf((int)leafData);
		}

		// Q14: forced inline, kept for the bytes; 14706 B with it (exact), 2409 B with plain inline with 2347 bytes differing
		__forceinline void processSimdTreeLeaves(const hkIntVector& leavesData, int numLeaves)
		{
			switch (numLeaves)
			{
				// every case also handles the ones below it
				case 4: processSimdTreeLeaf(leavesData.getU32<3>());
				case 3: processSimdTreeLeaf(leavesData.getU32<2>());
				case 2: processSimdTreeLeaf(leavesData.getU32<1>());
				case 1: processSimdTreeLeaf(leavesData.getU32<0>());
				default: break;
			}
		}

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		ResultsT* m_collector;
	};
}

// src: PDB 1.10.155 (struct and members)
struct hkcdFourAabb
{
	hkVector4 m_lx, m_hx;
	hkVector4 m_ly, m_hy;
	hkVector4 m_lz, m_hz;
};

// src: PDB 1.10.155 (struct and members)
struct hkcdSimdTree : public hkBaseObject
{
	// src: PDB 1.10.155 (struct and members)
	struct TransposedAabb : public hkcdFourAabb {};

	// src: PDB 1.10.155 (struct and members)
	struct Node : public hkcdFourAabb
	{
		hkUint32 m_data[4];
	};

	hkArray<Node> m_nodes;
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkVectorSort.h
struct hkVectorSort
{
	template <hkMathSortDir kDirection>
	static hkVector4Comparison vectorCompareT(hkVector4Parameter a, hkVector4Parameter b)
	{
		return (kDirection == HK_SORT_ASCENDING) ? a.less(b) : b.less(a);
	}

	// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkVectorSort.inl
	// Q14: forced inline, kept for the bytes; 14706 B with it (exact), 11932 B with plain inline with 11469 bytes differing
	template <hkMathSortDir kDirection, typename KeyT, typename ValueT>
	static __forceinline void sort(const KeyT& keys, const ValueT& values, KeyT* __restrict keysOut, ValueT* __restrict valuesOut)
	{
		// Compare exchange [XY,ZW]
		ValueT yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(values);
		KeyT yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KeyT yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KeyT xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

		hkVector4Comparison swapPairs = vectorCompareT<kDirection>(yyww, xxzz);

		KeyT k1; k1.setSelect(swapPairs, yxwz_k, keys);
		ValueT v1; v1.setSelect(swapPairs, yxwz_v, values);

		// Compare exchange [XZ,YW]
		ValueT zwxy_v; zwxy_v.template setPermutation<hkVectorPermutation::ZWXY>(v1);
		KeyT zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KeyT zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KeyT xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

		hkVector4Comparison swapHalves = vectorCompareT<kDirection>(zwzw, xyxy);

		KeyT k2; k2.setSelect(swapHalves, zwxy_k, k1);
		ValueT v2; v2.setSelect(swapHalves, zwxy_v, v1);

		// Compare exchange [YZ]
		ValueT xzyw_v; xzyw_v.template setPermutation<hkVectorPermutation::XZYW>(v2);
		KeyT xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KeyT xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KeyT xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

		hkVector4Comparison swapMiddle = vectorCompareT<kDirection>(xzzw, xyyw);

		KeyT k3; k3.setSelect(swapMiddle, xzyw_k, k2);
		ValueT v3; v3.setSelect(swapMiddle, xzyw_v, v2);

		// Store results.
		*keysOut = k3;
		*valuesOut = v3;
	}
};

namespace hkcdSimdTreeUtils
{
	// src: PDB 1.10.155
	// Q14: forced inline, kept for the bytes; 14706 B with it (exact), 14580 B with plain inline with 7461 bytes differing
	static __forceinline hkVector4Comparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4Comparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4Comparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4Comparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));

		hkVector4Comparison cxy; cxy.setAnd(cx, cy);
		hkVector4Comparison all; all.setAnd(cxy, cz);

		return all;
	}

	// src: PDB 1.10.155 (struct and members)
	struct CompactAndCount_GenericSimd
	{
		// Q14: forced inline, kept for the bytes; 14706 B with it (exact), 11600 B with plain inline with 11153 bytes differing
		static __forceinline int compactAndCount(hkVector4ComparisonParameter comp, const hkIntVector& vIn, hkIntVector* __restrict vOut)
		{
			hkVector4 keys = hkVector4::getConstant<HK_QUADREAL_8421>(); keys.zeroIfFalse(comp);
			hkVector4 sorted;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vIn, &sorted, vOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[comp.getMask()];
		}
	};

	// src: PDB 1.10.155 (struct and members)
	struct CompactAndCount_SSE42
	{
		static int compactAndCount(hkVector4ComparisonMask::Mask mask, const hkIntVector& vIn, hkIntVector* __restrict vOut)
		{
			vOut->m_quad = _mm_shuffle_epi8(vIn.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
			return _mm_popcnt_u32(mask);
		}

		static int compactAndCount(hkVector4ComparisonParameter comp, const hkIntVector& vIn, hkIntVector* __restrict vOut)
		{
			return compactAndCount(comp.getMask(), vIn, vOut);
		}
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename PackerT>
	struct processA_leaves
	{
		// Q14: forced inline, kept for the bytes; 14706 B with it (exact), 542 B with plain inline with 513 bytes differing
		template <typename QueryT>
		static __forceinline void process(const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* nodes, const hkcdSimdTree::Node* node, QueryT& query, hkUint32* __restrict& stack)
		{
			hkIntVector data; data.load<4>(node->m_data);
			hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
			hkIntVector dataValues; dataValues.setShiftRight32<1>(data);

			hkVector4Comparison isInternal = dataMasked.equalZeroS32();
			hkVector4Comparison hits = overlaps_aabb_1v4(aabbT, *node);

			hkVector4Comparison validInternals; validInternals.setAnd(hits, isInternal);
			hkVector4Comparison validLeaves; validLeaves.setAndNot(hits, isInternal);

			// Children that are inner nodes go back on the stack.
			hkIntVector internalData;
			const int numInterals = PackerT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInterals;

			// Children that are leaves go to the query.
			hkIntVector leaves;
			const int count = PackerT::compactAndCount(validLeaves, dataValues, &leaves);
			query.processSimdTreeLeaves(leaves, count);
		}
	};

	// src: PDB 1.10.155 (struct and members)
	struct queryHasNoFlush
	{
		template <typename QueryT>
		static void flushIfNeeded(QueryT&) {}
	};

	// src: PDB 1.10.155
	// Q14: forced inline, kept for the bytes; 14706 B with it (exact), 186 B with plain inline with 173 bytes differing
	template <typename PackerT, int kUnroll, int kMode, int kNearMiss, typename QueryT>
	__forceinline void aabbOverlaps_Internal(const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* nodes, QueryT& query, const hkUint32* stackBase, hkUint32* __restrict stack)
	{
		hkUlong stackSize = hkUlong(stack - stackBase);
		if (stackSize)
		{
			// Two nodes per round while the stack holds two, then a single one.
			do
			{
				if (kUnroll && stackSize >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[stack[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[stack[-1]];
					stack -= 2;
					processA_leaves<PackerT>::process(aabbT, nodes, node0, query, stack);
					processA_leaves<PackerT>::process(aabbT, nodes, node1, query, stack);
				}
				else
				{
					--stack;
					processA_leaves<PackerT>::process(aabbT, nodes, &nodes[*stack], query, stack);
				}
				stackSize = hkUlong(stack - stackBase);
				queryHasNoFlush::flushIfNeeded(query);
			} while (stackSize);
		}
	}

	template <int kMode, typename QueryT>
	void aabbOverlaps_Trampoline(const hkcdSimdTree* tree, const hkcdSimdTree::TransposedAabb& aabbT, QueryT& query, hkUint32 root);

	// src: PC_PDB_2019 0x14166f750
	template <>
	void aabbOverlaps_Trampoline<0, hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32>> >(const hkcdSimdTree* tree, const hkcdSimdTree::TransposedAabb& aabbT,
		hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32>>& query, hkUint32 root)
	{
		const hkcdSimdTree::Node* treeNodes = tree->m_nodes.begin();
		// The last entry guards the stack: it must be unchanged at the end.
		hkUint32 buffer[256]; buffer[255] = 0xcf213844;
		hkUint32* stackTop = buffer; *stackTop++ = root;

		if (hkHardwareInfo::hasFeatureSet(hkHardwareInfo::SSSE3, hkHardwareInfo::POPCNT))
			aabbOverlaps_Internal<CompactAndCount_SSE42, 1, 0, 0>(aabbT, treeNodes, query, buffer, stackTop);
		else
			aabbOverlaps_Internal<CompactAndCount_GenericSimd, 1, 0, 0>(aabbT, treeNodes, query, buffer, stackTop);

		if (buffer[255] != 0xcf213844)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Stack overflow";
			if (hkError::messageError(0xca3f6c0f, assertBuf, str_P_P4_Other_DevRel_Clients_Bethesda_Insti_2, 755))
			{
				__debugbreak();
			}
		}
	}
}
