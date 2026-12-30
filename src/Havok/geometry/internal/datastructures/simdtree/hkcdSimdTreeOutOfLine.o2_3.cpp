// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <tmmintrin.h>
#include <nmmintrin.h>
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine[64]; }

// @f4 0x141857be0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:305
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
// src: PC_PDB_2019 0x141857be0
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
extern "C" {
	extern __declspec(align(16)) const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
	extern const hkUint16 hkcdSimdTreeUtils_Tables_g_spreadMaskBits[4][16];
}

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
		template <int I>
		__forceinline void splat(const hkcdFourAabb& aabb)
		{
			m_lx.setBroadcast<I>(aabb.m_lx);
			m_hx.setBroadcast<I>(aabb.m_hx);
			m_ly.setBroadcast<I>(aabb.m_ly);
			m_hy.setBroadcast<I>(aabb.m_hy);
			m_lz.setBroadcast<I>(aabb.m_lz);
			m_hz.setBroadcast<I>(aabb.m_hz);
		}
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

		__forceinline void processSimdTreeLeaves(hkUint32 idA, const hkIntVector& vb, int count)
		{
			hkIntVector va;
			va.setAll((int)idA);
			va.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[0][m_size]);
			vb.store<4, HK_IO_NATIVE_ALIGNED>(&m_lanes[1][m_size]);
			m_size += count;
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

		static __forceinline int compactAndCount(hkVector4ComparisonMask::Mask mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
			return (int)_mm_popcnt_u32((unsigned int)mask);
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
					processA_leaves<COMPACT>::process(aabb, nodes, node0, query, top);
					processA_leaves<COMPACT>::process(aabb, nodes, node1, query, top);
				}
				else
				{
					--top;
					processA_leaves<COMPACT>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = (size_t)(top - stack);
				QueryFlushPolicy<HAS_FLUSH>::flushIfNeeded(query);
			}
			while (count != 0);
		}
	}

	template <typename COMPACT, int J, typename QUERY>
	__forceinline void processBxAs(
		unsigned int* __restrict stack,
		QUERY& query,
		int transposedMasks,
		const hkcdSimdTree::Node* nodesA,
		const hkIntVector& dataValuesA,
		const hkcdSimdTree::Node& nodeB,
		const hkIntVector& dataValuesB)
	{
		hkVector4ComparisonMask::Mask mask = (hkVector4ComparisonMask::Mask)((transposedMasks >> (4 * J)) & 0xf);
		if (mask)
		{
			PairwiseQueryWrapper<false, QUERY> leafQuery(dataValuesB.getU32<J>(), query);
			hkcdSimdTree::TransposedAabb aabbT;
			aabbT.splat<J>(nodeB);
			hkIntVector internals;
			int count = COMPACT::compactAndCount(mask, dataValuesA, &internals);
			internals.store<4, HK_IO_NATIVE_ALIGNED>(stack);
			aabbOverlaps_Internal<COMPACT, false, false, true>(aabbT, nodesA, leafQuery, stack, stack + count);
		}
	}

	template <typename COMPACT, int I, typename QUERY>
	__forceinline void processAxBs(
		const hkcdSimdTree::Node*& nodesB,
		QUERY& query,
		unsigned int* __restrict& topA,
		const hkcdSimdTree::Node& nodeA,
		const hkIntVector& dataValuesA,
		hkVector4ComparisonMask::Mask maskIntA,
		unsigned int* __restrict& topB,
		const hkcdSimdTree::Node& nodeB,
		const hkIntVector& dataValuesB,
		const hkVector4fComparison& internalsB,
		int& transposedMasks)
	{
		hkcdSimdTree::TransposedAabb aabb;
		aabb.splat<I>(nodeA);
		hkVector4fComparison ov = overlaps_aabb_1v4(aabb, nodeB);
		hkVector4fComparison ovInt; ovInt.setAnd(ov, internalsB);
		hkVector4fComparison ovLeaf; ovLeaf.setAndNot(ov, internalsB);
		hkIntVector intB;
		int nIntB = COMPACT::compactAndCount(ovInt, dataValuesB, &intB);
		if (maskIntA & (1 << I))
		{
			hkIntVector idA; idA.setBroadcast<I>(dataValuesA);
			idA.store<4, HK_IO_NATIVE_ALIGNED>(topA);
			intB.store<4, HK_IO_NATIVE_ALIGNED>(topB);
			topA += nIntB;
			topB += nIntB;
			transposedMasks |= hkcdSimdTreeUtils_Tables_g_spreadMaskBits[I][ovLeaf.getMask()];
		}
		else
		{
			PairwiseQueryWrapper<true, QUERY> leafQuery(dataValuesA.getU32<I>(), query);
			intB.store<4, HK_IO_NATIVE_ALIGNED>(topB);
			aabbOverlaps_Internal<COMPACT, false, false, true>(aabb, nodesB, leafQuery, topB, topB + nIntB);
			hkIntVector leafB;
			int nLeafB = COMPACT::compactAndCount(ovLeaf, dataValuesB, &leafB);
			query.processSimdTreeLeaves(dataValuesA.getU32<I>(), leafB, nLeafB);
		}
	}

	template <typename COMPACT, typename QUERY>
	__forceinline void processAB(
		const hkcdSimdTree::Node* nodesA,
		const hkcdSimdTree::Node& nodeA,
		unsigned int* __restrict& stackA,
		const hkcdSimdTree::Node* nodesB,
		const hkcdSimdTree::Node& nodeB,
		unsigned int* __restrict& stackB,
		QUERY& query)
	{
		hkIntVector dataA; dataA.load<4>(nodeA.m_data);
		hkIntVector dataB; dataB.load<4>(nodeB.m_data);
		hkIntVector dataValuesA; dataValuesA.setShiftRight32<1>(dataA);
		hkIntVector dataValuesB; dataValuesB.setShiftRight32<1>(dataB);
		hkIntVector dataMaskedA; dataMaskedA.setShiftLeft32<31>(dataA);
		hkIntVector dataMaskedB; dataMaskedB.setShiftLeft32<31>(dataB);
		hkVector4ComparisonMask::Mask maskIntA = dataMaskedA.equalZeroS32().getMask();
		hkVector4fComparison internalsB = dataMaskedB.equalZeroS32();
		int transposedMasks = 0;
		processAxBs<COMPACT, 0>(nodesB, query, stackA, nodeA, dataValuesA, maskIntA, stackB, nodeB, dataValuesB, internalsB, transposedMasks);
		processAxBs<COMPACT, 1>(nodesB, query, stackA, nodeA, dataValuesA, maskIntA, stackB, nodeB, dataValuesB, internalsB, transposedMasks);
		processAxBs<COMPACT, 2>(nodesB, query, stackA, nodeA, dataValuesA, maskIntA, stackB, nodeB, dataValuesB, internalsB, transposedMasks);
		processAxBs<COMPACT, 3>(nodesB, query, stackA, nodeA, dataValuesA, maskIntA, stackB, nodeB, dataValuesB, internalsB, transposedMasks);
		processBxAs<COMPACT, 0>(stackA, query, transposedMasks, nodesA, dataValuesA, nodeB, dataValuesB);
		processBxAs<COMPACT, 1>(stackA, query, transposedMasks, nodesA, dataValuesA, nodeB, dataValuesB);
		processBxAs<COMPACT, 2>(stackA, query, transposedMasks, nodesA, dataValuesA, nodeB, dataValuesB);
		processBxAs<COMPACT, 3>(stackA, query, transposedMasks, nodesA, dataValuesA, nodeB, dataValuesB);
	}

	template void processAB<CompactAndCount_SSE42, BufferedQuery>(
			const hkcdSimdTree::Node*, const hkcdSimdTree::Node&, unsigned int* __restrict&,
			const hkcdSimdTree::Node*, const hkcdSimdTree::Node&, unsigned int* __restrict&, BufferedQuery&);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
