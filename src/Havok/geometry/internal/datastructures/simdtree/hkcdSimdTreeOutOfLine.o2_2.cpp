// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine[64]; }
#include <tmmintrin.h>
#include <nmmintrin.h>

// @f4 0x14184e320  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:718
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_CompactAndCount_GenericSimd_LeafCollectorQuery {
// src: PC_PDB_2019 0x14184e320
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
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

	struct LeafCollector
	{
		virtual ~LeafCollector();
		virtual void addLeaves(const unsigned int* leaves, int numLeaves);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	struct LeafCollectorQuery
	{
		hkUint32 m_leaves[64];
		int m_numLeaves;
		hkcdSimdTree::LeafCollector* m_collector;

		__forceinline LeafCollectorQuery() : m_numLeaves(0) {}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			leaves.store<4, HK_IO_NATIVE_ALIGNED>(&m_leaves[m_numLeaves]);
			m_numLeaves += count;
			flush(false);
		}

		__forceinline void flush(bool force)
		{
			if (m_numLeaves > 0 && (force || m_numLeaves >= 60))
			{
				m_collector->addLeaves(m_leaves, m_numLeaves);
			}
		}
	};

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
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabbT,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stackBase,
		unsigned int* __restrict stack)
	{
		size_t stackSize = (size_t)(stack - stackBase);
		if (stackSize != 0)
		{
			do
			{
				if (B0 && stackSize >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[stack[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[stack[-1]];
					stack -= 2;
					processA_leaves<COMPACT>::process(aabbT, nodes, node0, query, stack);
					processA_leaves<COMPACT>::process(aabbT, nodes, node1, query, stack);
				}
				else
				{
					--stack;
					processA_leaves<COMPACT>::process(aabbT, nodes, &nodes[*stack], query, stack);
				}
				stackSize = (size_t)(stack - stackBase);
				QueryFlushPolicy<HAS_FLUSH>::flushIfNeeded(query);
			}
			while (stackSize != 0);
		}
	}

	template void aabbOverlaps_Internal<CompactAndCount_GenericSimd, true, false, false, LeafCollectorQuery>(
			const hkcdSimdTree::TransposedAabb&, const hkcdSimdTree::Node*, LeafCollectorQuery&,
			const unsigned int*, unsigned int* __restrict);
}
}   // namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_CompactAndCount_GenericSimd_LeafCollectorQuery
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14184e9a0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:718
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_hkcdSimdTreeOutOfLine {
// src: PC_PDB_2019 0x14184e9a0
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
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
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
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
	};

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
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabbT,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stackBase,
		unsigned int* __restrict stack)
	{
		size_t stackSize = (size_t)(stack - stackBase);
		if (stackSize != 0)
		{
			do
			{
				if (B0 && stackSize >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[stack[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[stack[-1]];
					stack -= 2;
					processA_leaves<COMPACT>::process(aabbT, nodes, node0, query, stack);
					processA_leaves<COMPACT>::process(aabbT, nodes, node1, query, stack);
				}
				else
				{
					--stack;
					processA_leaves<COMPACT>::process(aabbT, nodes, &nodes[*stack], query, stack);
				}
				stackSize = (size_t)(stack - stackBase);
				QueryFlushPolicy<HAS_FLUSH>::flushIfNeeded(query);
			}
			while (stackSize != 0);
		}
	}

	template void aabbOverlaps_Internal<CompactAndCount_GenericSimd, false, false, true, PairwiseQueryWrapper<true, BufferedQuery> >(
			const hkcdSimdTree::TransposedAabb&, const hkcdSimdTree::Node*,
			PairwiseQueryWrapper<true, BufferedQuery>&, const unsigned int*, unsigned int* __restrict);
}
}   // namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_hkcdSimdTreeOutOfLine
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14184ecb0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:718
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_hkcdSimdTreeOutOfLine_2 {
// src: PC_PDB_2019 0x14184ecb0
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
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
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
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
	};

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
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabbT,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stackBase,
		unsigned int* __restrict stack)
	{
		size_t stackSize = (size_t)(stack - stackBase);
		if (stackSize != 0)
		{
			do
			{
				if (B0 && stackSize >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[stack[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[stack[-1]];
					stack -= 2;
					processA_leaves<COMPACT>::process(aabbT, nodes, node0, query, stack);
					processA_leaves<COMPACT>::process(aabbT, nodes, node1, query, stack);
				}
				else
				{
					--stack;
					processA_leaves<COMPACT>::process(aabbT, nodes, &nodes[*stack], query, stack);
				}
				stackSize = (size_t)(stack - stackBase);
				QueryFlushPolicy<HAS_FLUSH>::flushIfNeeded(query);
			}
			while (stackSize != 0);
		}
	}

	template void aabbOverlaps_Internal<CompactAndCount_GenericSimd, false, false, true, PairwiseQueryWrapper<false, BufferedQuery> >(
			const hkcdSimdTree::TransposedAabb&, const hkcdSimdTree::Node*,
			PairwiseQueryWrapper<false, BufferedQuery>&, const unsigned int*, unsigned int* __restrict);
}
}   // namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_hkcdSimdTreeOutOfLine_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14184efc0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:718
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_CompactAndCount_SSE42_LeafCollectorQuery {
// src: PC_PDB_2019 0x14184efc0
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
extern "C" { extern __declspec(align(16)) const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16]; }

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

	struct LeafCollector
	{
		virtual ~LeafCollector();
		virtual void addLeaves(const unsigned int* leaves, int numLeaves);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison cx; cx.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		hkVector4fComparison cy; cy.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		hkVector4fComparison cz; cz.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		hkVector4fComparison cxy; cxy.setAnd(cx, cy);
		hkVector4fComparison cxyz; cxyz.setAnd(cxy, cz);
		return cxyz;
	}

	struct LeafCollectorQuery
	{
		hkUint32 m_leaves[64];
		int m_numLeaves;
		hkcdSimdTree::LeafCollector* m_collector;

		__forceinline LeafCollectorQuery() : m_numLeaves(0) {}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			leaves.store<4, HK_IO_NATIVE_ALIGNED>(&m_leaves[m_numLeaves]);
			m_numLeaves += count;
			flush(false);
		}

		__forceinline void flush(bool force)
		{
			if (m_numLeaves > 0 && (force || m_numLeaves >= 60))
			{
				m_collector->addLeaves(m_leaves, m_numLeaves);
			}
		}
	};

	struct CompactAndCount_SSE42
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4ComparisonMask::Mask m = mask.getMask();
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			return (int)_mm_popcnt_u32((unsigned int)m);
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
			hkIntVector internalData;
			int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			stack += numInternals;
			hkIntVector leavesData;
			int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};

	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, typename QUERY>
	__forceinline void aabbOverlaps_Internal(
		const hkcdSimdTree::TransposedAabb& aabbT,
		const hkcdSimdTree::Node* nodes,
		QUERY& query,
		const unsigned int* stackBase,
		unsigned int* __restrict stack)
	{
		size_t stackSize = (size_t)(stack - stackBase);
		if (stackSize != 0)
		{
			do
			{
				if (B0 && stackSize >= 2)
				{
					const hkcdSimdTree::Node* node0 = &nodes[stack[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[stack[-1]];
					stack -= 2;
					processA_leaves<COMPACT>::process(aabbT, nodes, node0, query, stack);
					processA_leaves<COMPACT>::process(aabbT, nodes, node1, query, stack);
				}
				else
				{
					--stack;
					processA_leaves<COMPACT>::process(aabbT, nodes, &nodes[*stack], query, stack);
				}
				stackSize = (size_t)(stack - stackBase);
				QueryFlushPolicy<HAS_FLUSH>::flushIfNeeded(query);
			}
			while (stackSize != 0);
		}
	}

	template void aabbOverlaps_Internal<CompactAndCount_SSE42, true, false, false, LeafCollectorQuery>(
			const hkcdSimdTree::TransposedAabb&, const hkcdSimdTree::Node*, LeafCollectorQuery&,
			const unsigned int*, unsigned int* __restrict);
}
}   // namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_CompactAndCount_SSE42_LeafCollectorQuery
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
