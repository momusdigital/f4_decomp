// src: PC_PDB_2019 0x14185a100
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
#define g_intVectorConstants g_intVectorConstants_2
#include "hkPlanarPrelude.h"
#undef g_intVectorConstants
extern "C" { extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16]; }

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

	template <hkMathSortDir ORDER, typename KEYS, typename VALUES0, typename VALUES1>
	static __forceinline void sort(const KEYS& keys, const VALUES0& values0, const VALUES1& values1, KEYS* __restrict keysOut, VALUES0* __restrict values0Out, VALUES1* __restrict values1Out)
	{
		VALUES0 yxwz_v0; yxwz_v0.template setPermutation<hkVectorPermutation::YXWZ>(values0);
		VALUES1 yxwz_v1; yxwz_v1.template setPermutation<hkVectorPermutation::YXWZ>(values1);
		KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

		hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

		KEYS k1; k1.setSelect(c1, yxwz_k, keys);
		VALUES0 v10; v10.setSelect(c1, yxwz_v0, values0);
		VALUES1 v11; v11.setSelect(c1, yxwz_v1, values1);

		VALUES0 zwxy_v0; zwxy_v0.template setPermutation<hkVectorPermutation::ZWXY>(v10);
		VALUES1 zwxy_v1; zwxy_v1.template setPermutation<hkVectorPermutation::ZWXY>(v11);
		KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

		hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);

		KEYS k2; k2.setSelect(c2, zwxy_k, k1);
		VALUES0 v20; v20.setSelect(c2, zwxy_v0, v10);
		VALUES1 v21; v21.setSelect(c2, zwxy_v1, v11);

		VALUES0 xzyw_v0; xzyw_v0.template setPermutation<hkVectorPermutation::XZYW>(v20);
		VALUES1 xzyw_v1; xzyw_v1.template setPermutation<hkVectorPermutation::XZYW>(v21);
		KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

		hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);

		KEYS k3; k3.setSelect(c3, xzyw_k, k2);
		VALUES0 v30; v30.setSelect(c3, xzyw_v0, v20);
		VALUES1 v31; v31.setSelect(c3, xzyw_v1, v21);

		*keysOut = k3;
		*values0Out = v30;
		*values1Out = v31;
	}
};

struct hkcdFourAabb
{
	enum BoundIndex
	{
		X_MIN = 0,
		X_MAX = 1,
		Y_MIN = 2,
		Y_MAX = 3,
		Z_MIN = 4,
		Z_MAX = 5
	};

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
		enum Flags
		{
			HAS_INTERNALS = 1,
			HAS_LEAVES = 2,
			HAS_NULLS = 4
		};

		hkUint32 m_data[4];
	};

	struct TransposedAabb : hkcdFourAabb
	{
	};

	struct PairCollector
	{
		virtual ~PairCollector();
		virtual void addPairs(const unsigned int* a, const unsigned int* b, int numPairs);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	// Q14: semantically equivalent AABB overlap comparison operand orders matching compiler instruction selection per inlined site.
	template <int OV>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b);

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<0>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<8>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), b.m_ly.lessEqual(a.m_hy));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	template <>
	__forceinline hkVector4fComparison overlaps_aabb_1v4_M<36>(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(b.m_hy.greaterEqual(a.m_ly), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), b.m_lz.lessEqual(a.m_hz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	struct BufferedQuery
	{
		enum Config
		{
			MARGIN = 64,
			CAPACITY = 256,
			THRESHOLD = 192
		};

		hkUint32 m_lanes[2][CAPACITY];
		hkcdSimdTree::PairCollector* m_collector;
		int m_size;

		__forceinline void flush()
		{
			if (m_size > 0)
			{
				m_collector->addPairs(m_lanes[0], m_lanes[1], m_size);
				m_size = 0;
			}
		}

		__forceinline void flushIfNeeded()
		{
			if (m_size >= THRESHOLD)
			{
				flush();
			}
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& va, const hkIntVector& vb, int count)
		{
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}

		__forceinline void processSimdTreeLeaves(hkUint32 idA, const hkIntVector& vb, int count)
		{
			hkIntVector va;
			va.setAll((int)idA);
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
		}
	};

	struct CompactAndCount_GenericSimd
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, const hkIntVector& idx, hkIntVector* __restrict valsOut, hkIntVector* __restrict idxOut)
		{
			hkVector4f keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421));
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, idx, &sortedKeys, valsOut, idxOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}

		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4f keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421));
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}
	};

	template <bool HAS_FLUSH>
	struct QueryFlushPolicy;

	template <>
	struct QueryFlushPolicy<true>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY& query)
		{
			query.flushIfNeeded();
		}
	};

	template <>
	struct QueryFlushPolicy<false>
	{
		template <typename QUERY>
		static __forceinline void flushIfNeeded(QUERY&)
		{
		}
	};

	template <bool LEAF_IS_B, typename QUERY>
	struct PairwiseQueryWrapper
	{
		hkIntVector m_operand;
		QUERY& m_query;

		__forceinline PairwiseQueryWrapper(hkUint32 operand, QUERY& q) : m_query(q)
		{
			m_operand.setAll((int)operand);
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			if (LEAF_IS_B)
			{
				m_query.processSimdTreeLeaves(m_operand, leaves, count);
			}
			else
			{
				m_query.processSimdTreeLeaves(leaves, m_operand, count);
			}
		}

		__forceinline void flushIfNeeded()
		{
			m_query.flushIfNeeded();
		}
	};

	template <typename COMPACT, int OV = 0>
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
			hkVector4fComparison overlaps = overlaps_aabb_1v4_M<OV>(aabbT, *node);
			hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
			hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, int OV, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabb,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stack,
		unsigned int* __restrict top)
	{
		size_t count = (size_t)(top - stack);
		if (count != 0)
		{
			do
			{
				if (B0 && count >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
					top -= 2;
					processA_leaves<COMPACT, OV>::process(aabb, nodes, node0, query, top);
					processA_leaves<COMPACT, OV>::process(aabb, nodes, node1, query, top);
				}
				else
				{
					--top;
					processA_leaves<COMPACT, OV>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = (size_t)(top - stack);
				QueryFlushPolicy<HAS_FLUSH>::flushIfNeeded(query);
			}
			while (count != 0);
		}
	}

	template <typename COMPACT, int C, typename QUERY>
	__forceinline void processAxAs(
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		unsigned int* __restrict& stackA,
		unsigned int* __restrict& stackB,
		unsigned int* __restrict& stack,
		const hkcdSimdTree::TransposedAabb* aabbT,
		const hkcdSimdTree::Node& node,
		const hkIntVector& dataValues,
		const hkVector4fComparison& internals,
		hkVector4ComparisonMask::Mask internalsMask)
	{
		const hkVector4ComparisonMask::Mask UPPER = (C == 0) ? hkVector4ComparisonMask::MASK_YZW : (C == 1) ? hkVector4ComparisonMask::MASK_ZW : hkVector4ComparisonMask::MASK_W;
		hkVector4fComparison upper; upper.set<UPPER>();
		hkVector4fComparison ov; ov.setAnd(overlaps_aabb_1v4_M<0>(aabbT[C], node), upper);
		hkVector4fComparison ovInt; ovInt.setAnd(ov, internals);
		hkVector4fComparison ovLeaf; ovLeaf.setAndNot(ov, internals);
		hkIntVector i123;
		int nInt = COMPACT::compactAndCount(ovInt, dataValues, &i123);
		hkIntVector l123;
		hkIntVector leafChildIdx;
		int nLeaf = COMPACT::compactAndCount(ovLeaf, dataValues, hkIntVector::getConstant<HK_QUADINT_0123>(), &l123, &leafChildIdx);
		if (internalsMask & (1 << C))
		{
			hkIntVector i0; i0.setBroadcast<C>(dataValues);
			i0.store<4, HK_IO_NATIVE_ALIGNED>(stackA);
			i123.store<4, HK_IO_NATIVE_ALIGNED>(stackB);
			stackA += nInt;
			stackB += nInt;
			PairwiseQueryWrapper<false, QUERY> subQuery(0, query);
			i0.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			switch (nLeaf)
			{
				case 3:
					subQuery.m_operand.setBroadcast<2>(l123);
					aabbOverlaps_Internal<COMPACT, false, false, true, 36>(aabbT[leafChildIdx.getU32<2>()], nodes, subQuery, stack + 2, stack + 3);
				case 2:
					subQuery.m_operand.setBroadcast<1>(l123);
					aabbOverlaps_Internal<COMPACT, false, false, true, 36>(aabbT[leafChildIdx.getU32<1>()], nodes, subQuery, stack + 1, stack + 2);
				case 1:
					subQuery.m_operand.setBroadcast<0>(l123);
					aabbOverlaps_Internal<COMPACT, false, false, true, 8>(aabbT[leafChildIdx.getU32<0>()], nodes, subQuery, stack, stack + 1);
				default:
					break;
			}
		}
		else
		{
			PairwiseQueryWrapper<true, QUERY> subQuery(dataValues.getU32<C>(), query);
			i123.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			aabbOverlaps_Internal<COMPACT, false, false, true, 0>(aabbT[C], nodes, subQuery, stack, stack + nInt);
			query.processSimdTreeLeaves(dataValues.getU32<C>(), l123, nLeaf);
		}
	}

	template void processAxAs<CompactAndCount_GenericSimd, 2, BufferedQuery>(
			const hkcdSimdTree::Node*, BufferedQuery&, unsigned int* __restrict&, unsigned int* __restrict&, unsigned int* __restrict&,
			const hkcdSimdTree::TransposedAabb*, const hkcdSimdTree::Node&, const hkIntVector&,
			const hkVector4fComparison&, hkVector4ComparisonMask::Mask);
}
