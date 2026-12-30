// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <tmmintrin.h>
#include <nmmintrin.h>
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine[64]; }

// @f4 0x14184bfa0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1200
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTree_aabbOverlapsNearMiss_hkcdSimdTreeUtils_LeafCollectorQuery {
// src: PC_PDB_2019 0x14184bfa0
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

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

namespace hkcdSimdTreeUtils
{
	struct LeafCollectorQuery
	{
		hkUint32 m_leaves[64];
		int m_numLeaves;
		hkcdSimdTree::LeafCollector* m_collector;

		__forceinline LeafCollectorQuery() : m_numLeaves(0) {}

		__forceinline void processSimdTreeLeaf(hkUint32 leafId)
		{
			m_leaves[m_numLeaves++] = leafId;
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
}

template <>
void hkcdSimdTree::aabbOverlapsNearMiss<hkcdSimdTreeUtils::LeafCollectorQuery>(const hkAabb& aabb, hkcdSimdTreeUtils::LeafCollectorQuery& query, hkAabb& nearMissAabb, unsigned int root) const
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
			if (hkError::messageError((int)0xca3f6c0f, assertBuf, "D:\\depot\\Clients\\Bethesda\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x4e5))
			{
				__debugbreak();
			}
		} while (0);
	}
}
}   // namespace ns_hkcdSimdTree_aabbOverlapsNearMiss_hkcdSimdTreeUtils_LeafCollectorQuery
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine[64]; }

// @f4 0x14184f5a0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:746
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Trampoline_LeafCollectorQuery {
// src: // src: PC_PDB_2019 0x14184f5a0
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

struct hkSystemInfoStub { unsigned char _pad[0x14]; unsigned int m_flags; };
extern "C" {
	extern __declspec(align(16)) const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
	extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
	extern hkSystemInfoStub* hkSingleton_hkHardwareInfo_s_instance;
}

struct hkVectorSort {
	template <hkMathSortDir ORDER>
	static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b) {
		return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a);
	}
	template <hkMathSortDir ORDER, typename KEYS, typename VALUES>
	static __forceinline void sort(const KEYS& keys, const VALUES& values, KEYS* __restrict keysOut, VALUES* __restrict valuesOut) {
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
		*keysOut = k3; *valuesOut = v3;
	}
};

struct hkcdFourAabb { hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz; };
struct hkcdSimdTree : hkBaseObject {
	struct Node : hkcdFourAabb { hkUint32 m_data[4]; };
	struct TransposedAabb : hkcdFourAabb {};
	struct LeafCollector {
		virtual ~LeafCollector();
		virtual void addLeaves(const unsigned int* leaves, int numLeaves);
	};
	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils {
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b) {
		hkVector4fComparison x, y, z, xy, xyz;
		x.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		y.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		z.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		xy.setAnd(x, y);
		xyz.setAnd(xy, z);
		return xyz;
	}
	struct LeafCollectorQuery {
		hkUint32 m_leaves[64];
		int m_numLeaves;
		hkcdSimdTree::LeafCollector* m_collector;
		__forceinline LeafCollectorQuery() : m_numLeaves(0) {}
		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count) {
			leaves.store<4, HK_IO_NATIVE_ALIGNED>(&m_leaves[m_numLeaves]);
			m_numLeaves += count;
			flush(false);
		}
		__forceinline void flush(bool force) {
			if (m_numLeaves > 0 && (force || m_numLeaves >= 60)) {
				m_collector->addLeaves(m_leaves, m_numLeaves);
			}
		}
	};
	struct CompactAndCount_SSE42 {
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut) {
			hkVector4ComparisonMask::Mask m = mask.getMask();
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			return (int)_mm_popcnt_u32((unsigned int)m);
		}
	};
	struct CompactAndCount_GenericSimd {
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut) {
			hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}
	};
	template <typename COMPACT>
	struct processA_leaves {
		template <typename QUERY>
		static __forceinline void process(const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* __restrict nodes, const hkcdSimdTree::Node* node, QUERY& query, unsigned int* __restrict& stack) {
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
	__forceinline void aabbOverlaps_Internal(const hkcdSimdTree::TransposedAabb& aabb, const hkcdSimdTree::Node* __restrict nodes, QUERY& query, const unsigned int* stack, unsigned int* __restrict top) {
		size_t count = top - stack;
		if (count != 0) {
			do {
				if (B0 && count >= 2) {
					const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
					top -= 2;
					processA_leaves<COMPACT>::process(aabb, nodes, node0, query, top);
					processA_leaves<COMPACT>::process(aabb, nodes, node1, query, top);
				} else {
					--top;
					processA_leaves<COMPACT>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = top - stack;
				if (HAS_FLUSH) { query.flush(false); }
			} while (count != 0);
		}
	}
	template <bool HAS_FLUSH, typename QUERY>
	void aabbOverlaps_Trampoline(const hkcdSimdTree* tree, const hkcdSimdTree::TransposedAabb& aabbT, QUERY& query, unsigned int root) {
		const hkcdSimdTree::Node* __restrict nodes = tree->m_nodes.begin();
		unsigned int buffer[256];
		buffer[255] = 0xcf213844u;
		unsigned int* top = buffer;
		*top++ = root;
		if ((hkSingleton_hkHardwareInfo_s_instance->m_flags & 0x820040) == 0x820040) {
			aabbOverlaps_Internal<CompactAndCount_SSE42, true, false, HAS_FLUSH>(aabbT, nodes, query, buffer, top);
		} else {
			aabbOverlaps_Internal<CompactAndCount_GenericSimd, true, false, HAS_FLUSH>(aabbT, nodes, query, buffer, top);
		}
		if (buffer[255] != 0xcf213844u) {
			do {
				char assertBuf[0x200];
				hkErrStream ostr(assertBuf, 0x200);
				ostr << "Stack overflow";
				if (hkError::messageError((int)0xca3f6c0f, assertBuf, "D:\\depot\\Clients\\Bethesda\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x2f3)) {
					__debugbreak();
				}
			} while (0);
		}
	}
	template void aabbOverlaps_Trampoline<false, LeafCollectorQuery>(const hkcdSimdTree*, const hkcdSimdTree::TransposedAabb&, LeafCollectorQuery&, unsigned int);
}
}   // namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Trampoline_LeafCollectorQuery
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
