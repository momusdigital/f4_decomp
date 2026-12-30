// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <nmmintrin.h>
#include <cstdint>

// @f4 0x14184be40  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:421
struct CallbackTarget
{
    virtual void unk00() = 0;
    virtual void unk08(void* buffer, int32_t count) = 0;
};

struct WorkBuffer
{
    uint8_t data[0x100];
    int32_t count;
    CallbackTarget* target;
};

void hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkAabb(void* arg0, void* arg1, WorkBuffer* buffer);

void hkcdSimdTree_aabbOverlaps_OutOfLine(void* self, void* aabb, CallbackTarget* target)
{
    WorkBuffer buffer;
    buffer.target = target;
    buffer.count = 0;
    hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkAabb(self, aabb, &buffer);
    int32_t count = buffer.count;
    if (count > 0)
        buffer.target->unk08(&buffer, count);
}

// @f4 0x14184be90  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:429
struct Handler {
    virtual void unk00() = 0;
    virtual void unk08(void* data, int32_t count) = 0;
};

struct Context {
    uint8_t buffer[0x100];
    int32_t count;
    Handler* handler;
};

extern "C" void hkcdSimdTree_aabbOverlapsNearMiss_hkcdSimdTreeUtils_LeafCollectorQuery(void* first, void* second, void* buffer, void* fourth, uint32_t value);

void hkcdSimdTree_aabbOverlapsNearMiss_OutOfLine(void* first, void* second, Handler* handler, void* fourth, uint32_t value)
{
    Context context;
    context.handler = handler;
    context.count = 0;
    hkcdSimdTree_aabbOverlapsNearMiss_hkcdSimdTreeUtils_LeafCollectorQuery(first, second, context.buffer, fourth, value);
    int32_t count = context.count;
    if (count > 0)
        context.handler->unk08(context.buffer, count);
}

// @f4 0x14184bef0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:413
namespace ns_hkcdSimdTree_treeOverlaps {
struct Object;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

extern Object* hkSingleton_hkHardwareInfo_s_instance;
void hkcdSimdTreeUtils_treeOverlaps(void*, void*, void*, void*, int);
void hkcdSimdTreeUtils_treeOverlaps_hkcdSimdTreeUtils_CompactAndCount_SSE42(void*, void*, void*, void*, int);

void hkcdSimdTree_treeOverlaps(void* treeA, void* treeB, void* collector, void* rootA, unsigned int rootB)
{
    if ((hkSingleton_hkHardwareInfo_s_instance->m14 & 0x820040) == 0x820040)
    {
        hkcdSimdTreeUtils_treeOverlaps_hkcdSimdTreeUtils_CompactAndCount_SSE42(treeA, treeB, collector, rootA, rootB);
        return;
    }
    hkcdSimdTreeUtils_treeOverlaps(treeA, treeB, collector, rootA, rootB);
}
}   // namespace ns_hkcdSimdTree_treeOverlaps

// @f4 0x14184bf30  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1185
void hkcdSimdTreeUtils_aabbOverlaps_Trampoline_LeafCollectorQuery();

void hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_TransposedAabb(void)
{
    hkcdSimdTreeUtils_aabbOverlaps_Trampoline_LeafCollectorQuery();
    return;
}

// @f4 0x14184bf40  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1177
namespace ns_hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkAabb {
struct hkVector4f
{
    __m128 v;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdSimdTreeUtils
{
struct LeafCollectorQuery
{
    unsigned int m_leaves[256];
    int m_numLeaves;
    unsigned int pad108;
    void* m_collector;
};
}

struct hkcdSimdTree
{
    unsigned char pad00[8];
    unsigned char m_nodes[16];

    struct TransposedAabb
    {
        __m128 m_x0;
        __m128 m_x1;
        __m128 m_y0;
        __m128 m_y1;
        __m128 m_z0;
        __m128 m_z1;
    };

    void aabbOverlaps(const hkAabb& aabb, hkcdSimdTreeUtils::LeafCollectorQuery& query, unsigned int root) const;
};

void hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_TransposedAabb(const hkcdSimdTree* tree, const hkcdSimdTree::TransposedAabb& aabbT, hkcdSimdTreeUtils::LeafCollectorQuery& query, unsigned int root);

// src: PC_PDB_2019 0x14184bf40
void hkcdSimdTree::aabbOverlaps(const hkAabb& aabb, hkcdSimdTreeUtils::LeafCollectorQuery& query, unsigned int root) const
{
    TransposedAabb aabbT;
    __m128 min = aabb.m_min.v;
    __m128 max = aabb.m_max.v;

    aabbT.m_x0 = _mm_shuffle_ps(min, min, 0x00);
    aabbT.m_y0 = _mm_shuffle_ps(min, min, 0x55);
    aabbT.m_z0 = _mm_shuffle_ps(min, min, 0xaa);

    aabbT.m_x1 = _mm_shuffle_ps(max, max, 0x00);
    aabbT.m_y1 = _mm_shuffle_ps(max, max, 0x55);
    aabbT.m_z1 = _mm_shuffle_ps(max, max, 0xaa);

    hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_TransposedAabb(this, aabbT, query, root);
}
}   // namespace ns_hkcdSimdTree_aabbOverlaps_hkcdSimdTreeUtils_LeafCollectorQuery_hkAabb

// @f4 0x14184f240  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:718
namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_hkcdSimdTreeOutOfLine_3 {
struct hkcdFourAabb

{

	hkVector4 m_lx;

	hkVector4 m_hx;

	hkVector4 m_ly;

	hkVector4 m_hy;

	hkVector4 m_lz;

	hkVector4 m_hz;

};

namespace hkcdSimdTree

{

	struct TransposedAabb : public hkcdFourAabb

	{

	};

	struct Node : public hkcdFourAabb

	{

		unsigned int m_data[4];

	};

}

extern "C" const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];

namespace hkcdSimdTreeUtils

{

	struct CompactAndCount_SSE42

	{

		static __forceinline int compactAndCount(hkVector4ComparisonParameter mask, hkIntVector& v)

		{

			const int m = mask.getMask();

			v.m_quad = _mm_shuffle_epi8(v.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);

			return _mm_popcnt_u32(m);

		}

	};

	struct BufferedQueryCallback

	{

		virtual ~BufferedQueryCallback();

		virtual void processPairs(const unsigned int* a, const unsigned int* b, int count) = 0;

	};

	struct BufferedQuery

	{

		unsigned int m_bufferA[256];

		unsigned int m_bufferB[256];

		BufferedQueryCallback* m_callback;

		int m_count;

		__forceinline void processSimdTreeLeaves(const hkIntVector& a, const hkIntVector& b, int n)

		{

			a.storeNotAligned<4>(m_bufferA + m_count);

			b.storeNotAligned<4>(m_bufferB + m_count);

			m_count += n;

		}

		__forceinline void flushIfNeeded()

		{

			if (m_count >= 192)

			{

				m_callback->processPairs(m_bufferA, m_bufferB, m_count);

				m_count = 0;

			}

		}

	};

	template <int N, typename QUERY>

	struct PairwiseQueryWrapper

	{

		hkIntVector m_operand;

		QUERY& m_query;

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int n)

		{

			m_query.processSimdTreeLeaves(m_operand, leaves, n);

		}

		__forceinline void flushIfNeeded()

		{

			m_query.flushIfNeeded();

		}

	};

	template <typename COMPACT, int A, int B, int C, typename QUERY>

	void aabbOverlaps_Internal(const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* nodes, QUERY& query, const unsigned int* stackBase, unsigned int* __restrict stack)

	{

		hk_size_t stackSize = stack - stackBase;

		while (stackSize)

		{

			const hkcdSimdTree::Node& node = nodes[*--stack];

			hkIntVector data; data.load<4>(node.m_data);
			hkIntVector children; children.setShiftRight32<1>(data);

			hkVector4Comparison y; y.setAnd(aabbT.m_ly.lessEqual(node.m_hy), node.m_ly.lessEqual(aabbT.m_hy));

			hkVector4Comparison x; x.setAnd(aabbT.m_lx.lessEqual(node.m_hx), node.m_lx.lessEqual(aabbT.m_hx));

			hkVector4Comparison z; z.setAnd(aabbT.m_lz.lessEqual(node.m_hz), node.m_lz.lessEqual(aabbT.m_hz));

			hkVector4Comparison mask; mask.setAnd(y, x); mask.setAnd(mask, z);

			hkIntVector lowBit; lowBit.setShiftLeft32<31>(data);

			const hkVector4Comparison isInternal = lowBit.equalZeroS32();

			hkVector4Comparison leafMask; leafMask.setAndNot(mask, isInternal);

			mask.m_mask = _mm_and_ps(mask.m_mask, isInternal.m_mask);

			hkIntVector internals = children;

			const int numInternals = COMPACT::compactAndCount(mask, internals);

			internals.storeNotAligned<4>(stack);

			stack += numInternals;

			hkIntVector leaves = children;

			const int numLeaves = COMPACT::compactAndCount(leafMask, leaves);

			stackSize = stack - stackBase;

			query.processSimdTreeLeaves(leaves, numLeaves);

			query.flushIfNeeded();

		}

	}

	// src: PC_PDB_2019 0x14184f240

	template void aabbOverlaps_Internal<CompactAndCount_SSE42, 0, 0, 1, PairwiseQueryWrapper<1, BufferedQuery> >(const hkcdSimdTree::TransposedAabb&, const hkcdSimdTree::Node*, PairwiseQueryWrapper<1, BufferedQuery>&, const unsigned int*, unsigned int* __restrict);

}
}   // namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_hkcdSimdTreeOutOfLine_3

// @f4 0x14184f3f0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:718
namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_hkcdSimdTreeOutOfLine_4 {
struct hkcdFourAabb

{

	hkVector4 m_lx;

	hkVector4 m_hx;

	hkVector4 m_ly;

	hkVector4 m_hy;

	hkVector4 m_lz;

	hkVector4 m_hz;

};

namespace hkcdSimdTree

{

	struct TransposedAabb : public hkcdFourAabb

	{

	};

	struct Node : public hkcdFourAabb

	{

		unsigned int m_data[4];

	};

}

extern "C" const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];

namespace hkcdSimdTreeUtils

{

	struct CompactAndCount_SSE42

	{

		static __forceinline int compactAndCount(hkVector4ComparisonParameter mask, hkIntVector& v)

		{

			const int m = mask.getMask();

			v.m_quad = _mm_shuffle_epi8(v.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);

			return _mm_popcnt_u32(m);

		}

	};

	struct BufferedQueryCallback

	{

		virtual ~BufferedQueryCallback();

		virtual void processPairs(const unsigned int* a, const unsigned int* b, int count) = 0;

	};

	struct BufferedQuery

	{

		unsigned int m_bufferA[256];

		unsigned int m_bufferB[256];

		BufferedQueryCallback* m_callback;

		int m_count;

		__forceinline void processSimdTreeLeaves(const hkIntVector& a, const hkIntVector& b, int n)

		{

			a.storeNotAligned<4>(m_bufferA + m_count);

			b.storeNotAligned<4>(m_bufferB + m_count);

			m_count += n;

		}

		__forceinline void flushIfNeeded()

		{

			if (m_count >= 192)

			{

				m_callback->processPairs(m_bufferA, m_bufferB, m_count);

				m_count = 0;

			}

		}

	};

	template <int N, typename QUERY>

	struct PairwiseQueryWrapper

	{

		hkIntVector m_operand;

		QUERY& m_query;

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int n)

		{

			m_query.processSimdTreeLeaves(leaves, m_operand, n);

		}

		__forceinline void flushIfNeeded()

		{

			m_query.flushIfNeeded();

		}

	};

	template <typename COMPACT, int A, int B, int C, typename QUERY>

	void aabbOverlaps_Internal(const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* nodes, QUERY& query, const unsigned int* stackBase, unsigned int* __restrict stack)

	{

		hk_size_t stackSize = stack - stackBase;

		while (stackSize)

		{

			const hkcdSimdTree::Node& node = nodes[*--stack];

			hkIntVector data; data.load<4>(node.m_data);
			hkIntVector children; children.setShiftRight32<1>(data);

			hkVector4Comparison y; y.setAnd(aabbT.m_ly.lessEqual(node.m_hy), node.m_ly.lessEqual(aabbT.m_hy));

			hkVector4Comparison x; x.setAnd(aabbT.m_lx.lessEqual(node.m_hx), node.m_lx.lessEqual(aabbT.m_hx));

			hkVector4Comparison z; z.setAnd(aabbT.m_lz.lessEqual(node.m_hz), node.m_lz.lessEqual(aabbT.m_hz));

			hkVector4Comparison mask; mask.setAnd(y, x); mask.setAnd(mask, z);

			hkIntVector lowBit; lowBit.setShiftLeft32<31>(data);

			const hkVector4Comparison isInternal = lowBit.equalZeroS32();

			hkVector4Comparison leafMask; leafMask.setAndNot(mask, isInternal);

			mask.m_mask = _mm_and_ps(mask.m_mask, isInternal.m_mask);

			hkIntVector internals = children;

			const int numInternals = COMPACT::compactAndCount(mask, internals);

			internals.storeNotAligned<4>(stack);

			stack += numInternals;

			hkIntVector leaves = children;

			const int numLeaves = COMPACT::compactAndCount(leafMask, leaves);

			stackSize = stack - stackBase;

			query.processSimdTreeLeaves(leaves, numLeaves);

			query.flushIfNeeded();

		}

	}

	// src: PC_PDB_2019 0x14184f3f0

	template void aabbOverlaps_Internal<CompactAndCount_SSE42, 0, 0, 1, PairwiseQueryWrapper<0, BufferedQuery> >(const hkcdSimdTree::TransposedAabb&, const hkcdSimdTree::Node*, PairwiseQueryWrapper<0, BufferedQuery>&, const unsigned int*, unsigned int* __restrict);

}
}   // namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Internal_hkcdSimdTreeOutOfLine_4

// @f4 0x14184fef0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:705
namespace ns_hkcdSimdTreeUtils_queryHasFlush_flushIfNeeded_1 {
struct Object;
struct BufferedQuery;
struct PairCollector;

struct Object
{
    uint8_t pad0[0x10];
    BufferedQuery* m10; // +0x10
};

struct BufferedQuery
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    PairCollector* m800; // +0x800
    int m808; // +0x808
};

struct PairCollector
{
    virtual void vf0();
    virtual void addPairs(void*, void*, int);
};


void hkcdSimdTreeUtils_queryHasFlush_flushIfNeeded_1(Object* query)
{
    void* value2 = query->m10;
    if (query->m10->m808 >= 0xc0)
    {
        BufferedQuery* value = query->m10;
        query->m10->m800->addPairs(query->m10, &query->m10->m400, query->m10->m808);
        value->m808 = 0;
        value2 = value;
    }
}
}   // namespace ns_hkcdSimdTreeUtils_queryHasFlush_flushIfNeeded_1

// @f4 0x14184ff40  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:705
namespace ns_hkcdSimdTreeUtils_queryHasFlush_flushIfNeeded_0 {
struct Object;
struct BufferedQuery;
struct PairCollector;

struct Object
{
    uint8_t pad0[0x10];
    BufferedQuery* m10; // +0x10
};

struct BufferedQuery
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    PairCollector* m800; // +0x800
    int m808; // +0x808
};

struct PairCollector
{
    virtual void vf0();
    virtual void addPairs(void*, void*, int);
};


void hkcdSimdTreeUtils_queryHasFlush_flushIfNeeded_0(Object* query)
{
    void* value2 = query->m10;
    if (query->m10->m808 >= 0xc0)
    {
        BufferedQuery* value = query->m10;
        query->m10->m800->addPairs(query->m10, &query->m10->m400, query->m10->m808);
        value->m808 = 0;
        value2 = value;
    }
}
}   // namespace ns_hkcdSimdTreeUtils_queryHasFlush_flushIfNeeded_0

// @f4 0x14185d5a0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_GenericSimd_1 {
// src: PC_PDB_2019 0x14185d5a0
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

extern "C" {
    extern const hkQuadFloat32 g_vectorfConstants_46_m128_f32_0;
    extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
    extern const uint16_t hkcdSimdTreeUtils_Tables_g_spreadMaskBits_1_0[16];
}

// src: PC_PDB_2019 0x14185d5a0
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185d5a0
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_GenericSimd
    {
        static __forceinline void sortByMask(hkIntVectorParameter in, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(_mm_load_ps((const float*)&g_vectorfConstants_46_m128_f32_0), cmp.m_mask);
            hkIntVector vals;

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 2, 0, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 3, 1, 1));
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(in.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, in);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_movelh_ps(keys.m_quad, keys.m_quad);
                hkVector4f k1; k1.m_quad = _mm_movehl_ps(keys.m_quad, keys.m_quad);
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, vals);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 2, 2, 0));
                hkVector4fComparison swap = k0.less(k1);
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(3, 1, 2, 0));
                out.setSelect(swap, vSwapped, vals);
            }
        }

        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            sortByMask(data, cmp, out);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[cmp.getMask()];
        }
    };

    static __forceinline hkVector4fComparison overlaps_aabb_1v4(
        hkVector4fParameter minX, hkVector4fParameter maxX,
        hkVector4fParameter minY, hkVector4fParameter maxY,
        hkVector4fParameter minZ, hkVector4fParameter maxZ,
        const hkcdSimdTree::Node& node)
    {
        hkVector4fComparison cx0 = minX.lessEqual(node.m_hx);
        hkVector4fComparison cx1 = node.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(node.m_hy);
        hkVector4fComparison cy1 = node.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(node.m_hz);
        hkVector4fComparison cz1 = node.m_lz.lessEqual(maxZ);
        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison ov; ov.setAnd(cxy, cz);
        return ov;
    }
    // src: PC_PDB_2019 0x14185d5a0
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& dataValuesA,
        hkVector4ComparisonMask::Mask dataInternalsA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& dataValuesB,
        const hkVector4fComparison& dataInternalsB,
        int& transposedMasks)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison overlapsAxBs = overlaps_aabb_1v4(minX, maxX, minY, maxY, minZ, maxZ, nodeB);

        hkVector4fComparison isB = dataInternalsB;
        hkVector4fComparison overlappingInternalsB; overlappingInternalsB.setAnd(overlapsAxBs, isB);
        hkVector4fComparison overlappingLeavesB; overlappingLeavesB.setAndNot(overlapsAxBs, isB);

        hkIntVector compactedB;
        int numInternals = CompactAndCount::compactAndCount(dataValuesB, overlappingInternalsB, compactedB);

        if (dataInternalsA & (1 << I))
        {
            hkIntVector valuesA;
            valuesA.setBroadcast<I>(dataValuesA);
            valuesA.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numInternals;
            stackB += numInternals;
            transposedMasks |= hkcdSimdTreeUtils_Tables_g_spreadMaskBits_1_0[overlappingLeavesB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = dataValuesA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numInternals;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);
                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compactAndCount(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compactAndCount(children, leafOv, leafChildren);
                remaining = stackPtr - stackBase;
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeaves = CompactAndCount::compactAndCount(dataValuesB, overlappingLeavesB, leafChildrenB);
            hkUint32 leafIdA2 = dataValuesA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeaves);
        }
    }

    template void processAxBs<CompactAndCount_GenericSimd, 1, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_GenericSimd_1
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185dbe0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_GenericSimd_2 {
// src: PC_PDB_2019 0x14185dbe0
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

extern "C" {
    extern const hkQuadFloat32 g_vectorfConstants_46_m128_f32_0;
    extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
    extern const uint16_t hkcdSimdTreeUtils_Tables_g_spreadMaskBits_2_0[16];
}

// src: PC_PDB_2019 0x14185dbe0
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185dbe0
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_GenericSimd
    {
        static __forceinline void sortByMask(hkIntVectorParameter in, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(_mm_load_ps((const float*)&g_vectorfConstants_46_m128_f32_0), cmp.m_mask);
            hkIntVector vals;

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 2, 0, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 3, 1, 1));
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(in.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, in);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_movelh_ps(keys.m_quad, keys.m_quad);
                hkVector4f k1; k1.m_quad = _mm_movehl_ps(keys.m_quad, keys.m_quad);
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, vals);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 2, 2, 0));
                hkVector4fComparison swap = k0.less(k1);
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(3, 1, 2, 0));
                out.setSelect(swap, vSwapped, vals);
            }
        }

        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            sortByMask(data, cmp, out);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[cmp.getMask()];
        }
    };

    static __forceinline hkVector4fComparison overlaps_aabb_1v4(
        hkVector4fParameter minX, hkVector4fParameter maxX,
        hkVector4fParameter minY, hkVector4fParameter maxY,
        hkVector4fParameter minZ, hkVector4fParameter maxZ,
        const hkcdSimdTree::Node& node)
    {
        hkVector4fComparison cx0 = minX.lessEqual(node.m_hx);
        hkVector4fComparison cx1 = node.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(node.m_hy);
        hkVector4fComparison cy1 = node.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(node.m_hz);
        hkVector4fComparison cz1 = node.m_lz.lessEqual(maxZ);
        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison ov; ov.setAnd(cxy, cz);
        return ov;
    }
    // src: PC_PDB_2019 0x14185dbe0
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& dataValuesA,
        hkVector4ComparisonMask::Mask dataInternalsA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& dataValuesB,
        const hkVector4fComparison& dataInternalsB,
        int& transposedMasks)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison overlapsAxBs = overlaps_aabb_1v4(minX, maxX, minY, maxY, minZ, maxZ, nodeB);

        hkVector4fComparison isB = dataInternalsB;
        hkVector4fComparison overlappingInternalsB; overlappingInternalsB.setAnd(overlapsAxBs, isB);
        hkVector4fComparison overlappingLeavesB; overlappingLeavesB.setAndNot(overlapsAxBs, isB);

        hkIntVector compactedB;
        int numInternals = CompactAndCount::compactAndCount(dataValuesB, overlappingInternalsB, compactedB);

        if (dataInternalsA & (1 << I))
        {
            hkIntVector valuesA;
            valuesA.setBroadcast<I>(dataValuesA);
            valuesA.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numInternals;
            stackB += numInternals;
            transposedMasks |= hkcdSimdTreeUtils_Tables_g_spreadMaskBits_2_0[overlappingLeavesB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = dataValuesA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numInternals;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);
                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compactAndCount(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compactAndCount(children, leafOv, leafChildren);
                remaining = stackPtr - stackBase;
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeaves = CompactAndCount::compactAndCount(dataValuesB, overlappingLeavesB, leafChildrenB);
            hkUint32 leafIdA2 = dataValuesA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeaves);
        }
    }

    template void processAxBs<CompactAndCount_GenericSimd, 2, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_GenericSimd_2
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185e220  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_GenericSimd_3 {
// src: PC_PDB_2019 0x14185e220
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

extern "C" {
    extern const hkQuadFloat32 g_vectorfConstants_46_m128_f32_0;
    extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
    extern const uint16_t hkcdSimdTreeUtils_Tables_g_spreadMaskBits_3_0[16];
}

// src: PC_PDB_2019 0x14185e220
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185e220
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_GenericSimd
    {
        static __forceinline void sortByMask(hkIntVectorParameter in, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(_mm_load_ps((const float*)&g_vectorfConstants_46_m128_f32_0), cmp.m_mask);
            hkIntVector vals;

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 2, 0, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 3, 1, 1));
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(in.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, in);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_movelh_ps(keys.m_quad, keys.m_quad);
                hkVector4f k1; k1.m_quad = _mm_movehl_ps(keys.m_quad, keys.m_quad);
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, vals);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 2, 2, 0));
                hkVector4fComparison swap = k0.less(k1);
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(3, 1, 2, 0));
                out.setSelect(swap, vSwapped, vals);
            }
        }

        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            sortByMask(data, cmp, out);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[cmp.getMask()];
        }
    };

    static __forceinline hkVector4fComparison overlaps_aabb_1v4(
        hkVector4fParameter minX, hkVector4fParameter maxX,
        hkVector4fParameter minY, hkVector4fParameter maxY,
        hkVector4fParameter minZ, hkVector4fParameter maxZ,
        const hkcdSimdTree::Node& node)
    {
        hkVector4fComparison cx0 = minX.lessEqual(node.m_hx);
        hkVector4fComparison cx1 = node.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(node.m_hy);
        hkVector4fComparison cy1 = node.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(node.m_hz);
        hkVector4fComparison cz1 = node.m_lz.lessEqual(maxZ);
        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison ov; ov.setAnd(cxy, cz);
        return ov;
    }
    // src: PC_PDB_2019 0x14185e220
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& dataValuesA,
        hkVector4ComparisonMask::Mask dataInternalsA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& dataValuesB,
        const hkVector4fComparison& dataInternalsB,
        int& transposedMasks)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison overlapsAxBs = overlaps_aabb_1v4(minX, maxX, minY, maxY, minZ, maxZ, nodeB);

        hkVector4fComparison isB = dataInternalsB;
        hkVector4fComparison overlappingInternalsB; overlappingInternalsB.setAnd(overlapsAxBs, isB);
        hkVector4fComparison overlappingLeavesB; overlappingLeavesB.setAndNot(overlapsAxBs, isB);

        hkIntVector compactedB;
        int numInternals = CompactAndCount::compactAndCount(dataValuesB, overlappingInternalsB, compactedB);

        if (dataInternalsA & (1 << I))
        {
            hkIntVector valuesA;
            valuesA.setBroadcast<I>(dataValuesA);
            valuesA.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numInternals;
            stackB += numInternals;
            transposedMasks |= hkcdSimdTreeUtils_Tables_g_spreadMaskBits_3_0[overlappingLeavesB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = dataValuesA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numInternals;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);
                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compactAndCount(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compactAndCount(children, leafOv, leafChildren);
                remaining = stackPtr - stackBase;
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeaves = CompactAndCount::compactAndCount(dataValuesB, overlappingLeavesB, leafChildrenB);
            hkUint32 leafIdA2 = dataValuesA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeaves);
        }
    }

    template void processAxBs<CompactAndCount_GenericSimd, 3, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_GenericSimd_3
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185e860  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_GenericSimd_0 {
// src: PC_PDB_2019 0x14185e860
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

extern "C" {
    extern const hkQuadFloat32 g_vectorfConstants_46_m128_f32_0;
    extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
    extern const uint16_t hkcdSimdTreeUtils_Tables_g_spreadMaskBits[16];
}

// src: PC_PDB_2019 0x14185e860
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185e860
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_GenericSimd
    {
        static __forceinline void sortByMask(hkIntVectorParameter in, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(_mm_load_ps((const float*)&g_vectorfConstants_46_m128_f32_0), cmp.m_mask);
            hkIntVector vals;

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 2, 0, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 3, 1, 1));
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(in.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, in);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_movelh_ps(keys.m_quad, keys.m_quad);
                hkVector4f k1; k1.m_quad = _mm_movehl_ps(keys.m_quad, keys.m_quad);
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, vals);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 2, 2, 0));
                hkVector4fComparison swap = k0.less(k1);
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(3, 1, 2, 0));
                out.setSelect(swap, vSwapped, vals);
            }
        }

        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            sortByMask(data, cmp, out);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[cmp.getMask()];
        }
    };

    static __forceinline hkVector4fComparison overlaps_aabb_1v4(
        hkVector4fParameter minX, hkVector4fParameter maxX,
        hkVector4fParameter minY, hkVector4fParameter maxY,
        hkVector4fParameter minZ, hkVector4fParameter maxZ,
        const hkcdSimdTree::Node& node)
    {
        hkVector4fComparison cx0 = minX.lessEqual(node.m_hx);
        hkVector4fComparison cx1 = node.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(node.m_hy);
        hkVector4fComparison cy1 = node.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(node.m_hz);
        hkVector4fComparison cz1 = node.m_lz.lessEqual(maxZ);
        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison ov; ov.setAnd(cxy, cz);
        return ov;
    }
    // src: PC_PDB_2019 0x14185e860
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& dataValuesA,
        hkVector4ComparisonMask::Mask dataInternalsA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& dataValuesB,
        const hkVector4fComparison& dataInternalsB,
        int& transposedMasks)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison overlapsAxBs = overlaps_aabb_1v4(minX, maxX, minY, maxY, minZ, maxZ, nodeB);

        hkVector4fComparison isB = dataInternalsB;
        hkVector4fComparison overlappingInternalsB; overlappingInternalsB.setAnd(overlapsAxBs, isB);
        hkVector4fComparison overlappingLeavesB; overlappingLeavesB.setAndNot(overlapsAxBs, isB);

        hkIntVector compactedB;
        int numInternals = CompactAndCount::compactAndCount(dataValuesB, overlappingInternalsB, compactedB);

        if (dataInternalsA & (1 << I))
        {
            hkIntVector valuesA;
            valuesA.setBroadcast<I>(dataValuesA);
            valuesA.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numInternals;
            stackB += numInternals;
            transposedMasks |= hkcdSimdTreeUtils_Tables_g_spreadMaskBits[overlappingLeavesB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = dataValuesA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numInternals;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);
                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compactAndCount(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compactAndCount(children, leafOv, leafChildren);
                remaining = stackPtr - stackBase;
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeaves = CompactAndCount::compactAndCount(dataValuesB, overlappingLeavesB, leafChildrenB);
            hkUint32 leafIdA2 = dataValuesA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeaves);
        }
    }

    template void processAxBs<CompactAndCount_GenericSimd, 0, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_GenericSimd_0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185eea0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_SSE42_1 {
// src: PC_PDB_2019 0x14185eea0
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
    extern const uint16_t hkcdSimdTreeUtils_Tables_g_spreadMaskBits_1_0[16];
}

// src: PC_PDB_2019 0x14185eea0
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185eea0
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compactAndCount(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x14185eea0
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& dataValuesA,
        hkVector4ComparisonMask::Mask dataInternalsA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& dataValuesB,
        const hkVector4fComparison& dataInternalsB,
        int& transposedMasks)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison cx0 = minX.lessEqual(nodeB.m_hx);
        hkVector4fComparison cx1 = nodeB.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(nodeB.m_hy);
        hkVector4fComparison cy1 = nodeB.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(nodeB.m_hz);
        hkVector4fComparison cz1 = nodeB.m_lz.lessEqual(maxZ);

        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

        hkVector4fComparison isB = dataInternalsB;
        hkVector4fComparison overlappingInternalsB; overlappingInternalsB.setAnd(isB, overlap);
        hkVector4fComparison overlappingLeavesB; overlappingLeavesB.setAndNot(overlap, isB);

        hkIntVector overlappingInternalsValuesB;
        int numInternals = CompactAndCount::compactAndCount(dataValuesB, overlappingInternalsB, overlappingInternalsValuesB);

        if (dataInternalsA & (1 << I))
        {
            hkIntVector valuesA;
            valuesA.setBroadcast<I>(dataValuesA);
            valuesA.storeNotAligned<4>(stackA);
            overlappingInternalsValuesB.storeNotAligned<4>(stackB);
            stackA += numInternals;
            stackB += numInternals;
            transposedMasks |= hkcdSimdTreeUtils_Tables_g_spreadMaskBits_1_0[overlappingLeavesB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = dataValuesA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            overlappingInternalsValuesB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numInternals;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);
                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compactAndCount(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;
                remaining = stackPtr - stackBase;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compactAndCount(children, leafOv, leafChildren);
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector overlappingLeavesValuesB;
            int numLeaves = CompactAndCount::compactAndCount(dataValuesB, overlappingLeavesB, overlappingLeavesValuesB);
            hkUint32 leafIdA2 = dataValuesA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, overlappingLeavesValuesB, numLeaves);
        }
    }

    template void processAxBs<CompactAndCount_SSE42, 1, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_SSE42_1
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185f280  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_SSE42_2 {
// src: PC_PDB_2019 0x14185f280
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
    extern const uint16_t hkcdSimdTreeUtils_Tables_g_spreadMaskBits_2_0[16];
}

// src: PC_PDB_2019 0x14185f280
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185f280
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compactAndCount(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x14185f280
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& dataValuesA,
        hkVector4ComparisonMask::Mask dataInternalsA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& dataValuesB,
        const hkVector4fComparison& dataInternalsB,
        int& transposedMasks)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison cx0 = minX.lessEqual(nodeB.m_hx);
        hkVector4fComparison cx1 = nodeB.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(nodeB.m_hy);
        hkVector4fComparison cy1 = nodeB.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(nodeB.m_hz);
        hkVector4fComparison cz1 = nodeB.m_lz.lessEqual(maxZ);

        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

        hkVector4fComparison isB = dataInternalsB;
        hkVector4fComparison overlappingInternalsB; overlappingInternalsB.setAnd(isB, overlap);
        hkVector4fComparison overlappingLeavesB; overlappingLeavesB.setAndNot(overlap, isB);

        hkIntVector overlappingInternalsValuesB;
        int numInternals = CompactAndCount::compactAndCount(dataValuesB, overlappingInternalsB, overlappingInternalsValuesB);

        if (dataInternalsA & (1 << I))
        {
            hkIntVector valuesA;
            valuesA.setBroadcast<I>(dataValuesA);
            valuesA.storeNotAligned<4>(stackA);
            overlappingInternalsValuesB.storeNotAligned<4>(stackB);
            stackA += numInternals;
            stackB += numInternals;
            transposedMasks |= hkcdSimdTreeUtils_Tables_g_spreadMaskBits_2_0[overlappingLeavesB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = dataValuesA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            overlappingInternalsValuesB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numInternals;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);
                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compactAndCount(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;
                remaining = stackPtr - stackBase;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compactAndCount(children, leafOv, leafChildren);
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector overlappingLeavesValuesB;
            int numLeaves = CompactAndCount::compactAndCount(dataValuesB, overlappingLeavesB, overlappingLeavesValuesB);
            hkUint32 leafIdA2 = dataValuesA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, overlappingLeavesValuesB, numLeaves);
        }
    }

    template void processAxBs<CompactAndCount_SSE42, 2, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_SSE42_2
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185f660  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_SSE42_3 {
// src: PC_PDB_2019 0x14185f660
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
    extern const uint16_t hkcdSimdTreeUtils_Tables_g_spreadMaskBits_3_0[16];
}

// src: PC_PDB_2019 0x14185f660
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185f660
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compactAndCount(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x14185f660
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& dataValuesA,
        hkVector4ComparisonMask::Mask dataInternalsA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& dataValuesB,
        const hkVector4fComparison& dataInternalsB,
        int& transposedMasks)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison cx0 = minX.lessEqual(nodeB.m_hx);
        hkVector4fComparison cx1 = nodeB.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(nodeB.m_hy);
        hkVector4fComparison cy1 = nodeB.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(nodeB.m_hz);
        hkVector4fComparison cz1 = nodeB.m_lz.lessEqual(maxZ);

        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

        hkVector4fComparison isB = dataInternalsB;
        hkVector4fComparison overlappingInternalsB; overlappingInternalsB.setAnd(isB, overlap);
        hkVector4fComparison overlappingLeavesB; overlappingLeavesB.setAndNot(overlap, isB);

        hkIntVector overlappingInternalsValuesB;
        int numInternals = CompactAndCount::compactAndCount(dataValuesB, overlappingInternalsB, overlappingInternalsValuesB);

        if (dataInternalsA & (1 << I))
        {
            hkIntVector valuesA;
            valuesA.setBroadcast<I>(dataValuesA);
            valuesA.storeNotAligned<4>(stackA);
            overlappingInternalsValuesB.storeNotAligned<4>(stackB);
            stackA += numInternals;
            stackB += numInternals;
            transposedMasks |= hkcdSimdTreeUtils_Tables_g_spreadMaskBits_3_0[overlappingLeavesB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = dataValuesA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            overlappingInternalsValuesB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numInternals;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);
                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compactAndCount(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;
                remaining = stackPtr - stackBase;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compactAndCount(children, leafOv, leafChildren);
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector overlappingLeavesValuesB;
            int numLeaves = CompactAndCount::compactAndCount(dataValuesB, overlappingLeavesB, overlappingLeavesValuesB);
            hkUint32 leafIdA2 = dataValuesA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, overlappingLeavesValuesB, numLeaves);
        }
    }

    template void processAxBs<CompactAndCount_SSE42, 3, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_SSE42_3
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185fa40  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:264
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_SSE42_0 {
// src: PC_PDB_2019 0x14185fa40
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
    extern const uint16_t hkcdSimdTreeUtils_Tables_g_spreadMaskBits[16];
}

// src: PC_PDB_2019 0x14185fa40
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x14185fa40
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compactAndCount(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x14185fa40
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& dataValuesA,
        hkVector4ComparisonMask::Mask dataInternalsA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& dataValuesB,
        const hkVector4fComparison& dataInternalsB,
        int& transposedMasks)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison cx0 = minX.lessEqual(nodeB.m_hx);
        hkVector4fComparison cx1 = nodeB.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(nodeB.m_hy);
        hkVector4fComparison cy1 = nodeB.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(nodeB.m_hz);
        hkVector4fComparison cz1 = nodeB.m_lz.lessEqual(maxZ);

        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

        hkVector4fComparison isB = dataInternalsB;
        hkVector4fComparison overlappingInternalsB; overlappingInternalsB.setAnd(isB, overlap);
        hkVector4fComparison overlappingLeavesB; overlappingLeavesB.setAndNot(overlap, isB);

        hkIntVector overlappingInternalsValuesB;
        int numInternals = CompactAndCount::compactAndCount(dataValuesB, overlappingInternalsB, overlappingInternalsValuesB);

        if (dataInternalsA & (1 << I))
        {
            hkIntVector valuesA;
            valuesA.setBroadcast<I>(dataValuesA);
            valuesA.storeNotAligned<4>(stackA);
            overlappingInternalsValuesB.storeNotAligned<4>(stackB);
            stackA += numInternals;
            stackB += numInternals;
            transposedMasks |= hkcdSimdTreeUtils_Tables_g_spreadMaskBits[overlappingLeavesB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = dataValuesA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            overlappingInternalsValuesB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numInternals;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);
                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compactAndCount(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;
                remaining = stackPtr - stackBase;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compactAndCount(children, leafOv, leafChildren);
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector overlappingLeavesValuesB;
            int numLeaves = CompactAndCount::compactAndCount(dataValuesB, overlappingLeavesB, overlappingLeavesValuesB);
            hkUint32 leafIdA2 = dataValuesA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, overlappingLeavesValuesB, numLeaves);
        }
    }

    template void processAxBs<CompactAndCount_SSE42, 0, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace ns_hkcdSimdTreeUtils_processAxBs_CompactAndCount_SSE42_0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141861010  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:244
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processBxAs_CompactAndCount_SSE42_1 {
// src: PC_PDB_2019 0x141861010
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
}

// src: PC_PDB_2019 0x141861010
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x141861010
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compactAndCount(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x141861010
    template <typename CompactAndCount, int I, typename Query>
    void processBxAs(hkUint32* __restrict stack, Query& query, int transposedMasks, const hkcdSimdTree::Node* nodesA, const hkIntVector& dataValuesA, const hkcdSimdTree::Node& nodeB, const hkIntVector& dataValuesB)
    {
        hkVector4ComparisonMask::Mask mask = static_cast<hkVector4ComparisonMask::Mask>((transposedMasks >> (I * 4)) & 0xf);
        if (!mask)
        {
            return;
        }

        hkUint32 leafIdB = dataValuesB.getU32<I>();
        hkIntVector leafIdB4;
        leafIdB4.setAll(static_cast<int>(leafIdB));

        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeB.m_lx);
        maxX.setBroadcast<I>(nodeB.m_hx);
        minY.setBroadcast<I>(nodeB.m_ly);
        maxY.setBroadcast<I>(nodeB.m_hy);
        minZ.setBroadcast<I>(nodeB.m_lz);
        maxZ.setBroadcast<I>(nodeB.m_hz);

        hkUint32* stackPtr = stack;
        {
            hkIntVector internals;
            int count = CompactAndCount::compactAndCount(dataValuesA, mask, internals);
            internals.storeNotAligned<4>(stackPtr);
            stackPtr += count;
        }

        for (ptrdiff_t remaining = stackPtr - stack; remaining != 0; )
        {
            const hkcdSimdTree::Node& nodeA = nodesA[*(--stackPtr)];

            hkIntVector children; children.setShiftRight32<1>(nodeA.m_data);
            hkIntVector shifted; shifted.setShiftLeft32<31>(nodeA.m_data);
            hkVector4fComparison isNode;
            isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

            hkVector4fComparison cx0 = minX.lessEqual(nodeA.m_hx);
            hkVector4fComparison cx1 = nodeA.m_lx.lessEqual(maxX);
            hkVector4fComparison cy0 = minY.lessEqual(nodeA.m_hy);
            hkVector4fComparison cy1 = nodeA.m_ly.lessEqual(maxY);
            hkVector4fComparison cz0 = minZ.lessEqual(nodeA.m_hz);
            hkVector4fComparison cz1 = nodeA.m_lz.lessEqual(maxZ);

            hkVector4fComparison cx; cx.setAnd(cx0, cx1);
            hkVector4fComparison cy; cy.setAnd(cy0, cy1);
            hkVector4fComparison cz; cz.setAnd(cz0, cz1);
            hkVector4fComparison cxy; cxy.setAnd(cy, cx);
            hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

            hkVector4fComparison leafOverlap; leafOverlap.setAndNot(overlap, isNode);
            hkVector4fComparison nodeOverlap; nodeOverlap.setAnd(overlap, isNode);

            hkIntVector nodeChildren;
            int numNodes = CompactAndCount::compactAndCount(children, nodeOverlap, nodeChildren);
            nodeChildren.storeNotAligned<4>(stackPtr);
            stackPtr += numNodes;
            remaining = stackPtr - stack;

            hkIntVector leafChildren;
            int numLeaves = CompactAndCount::compactAndCount(children, leafOverlap, leafChildren);
            query.addLeaves(leafChildren, leafIdB4, numLeaves);
        }
    }

    template void processBxAs<CompactAndCount_SSE42, 1, BufferedQuery>(
        hkUint32* __restrict, BufferedQuery&, int, const hkcdSimdTree::Node*,
        const hkIntVector&, const hkcdSimdTree::Node&, const hkIntVector&);
}
}   // namespace ns_hkcdSimdTreeUtils_processBxAs_CompactAndCount_SSE42_1
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141861280  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:244
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processBxAs_CompactAndCount_SSE42_2 {
// src: PC_PDB_2019 0x141861280
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
}

// src: PC_PDB_2019 0x141861280
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x141861280
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compactAndCount(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x141861280
    template <typename CompactAndCount, int I, typename Query>
    void processBxAs(hkUint32* __restrict stack, Query& query, int transposedMasks, const hkcdSimdTree::Node* nodesA, const hkIntVector& dataValuesA, const hkcdSimdTree::Node& nodeB, const hkIntVector& dataValuesB)
    {
        hkVector4ComparisonMask::Mask mask = static_cast<hkVector4ComparisonMask::Mask>((transposedMasks >> (I * 4)) & 0xf);
        if (!mask)
        {
            return;
        }

        hkUint32 leafIdB = dataValuesB.getU32<I>();
        hkIntVector leafIdB4;
        leafIdB4.setAll(static_cast<int>(leafIdB));

        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeB.m_lx);
        maxX.setBroadcast<I>(nodeB.m_hx);
        minY.setBroadcast<I>(nodeB.m_ly);
        maxY.setBroadcast<I>(nodeB.m_hy);
        minZ.setBroadcast<I>(nodeB.m_lz);
        maxZ.setBroadcast<I>(nodeB.m_hz);

        hkUint32* stackPtr = stack;
        {
            hkIntVector internals;
            int count = CompactAndCount::compactAndCount(dataValuesA, mask, internals);
            internals.storeNotAligned<4>(stackPtr);
            stackPtr += count;
        }

        for (ptrdiff_t remaining = stackPtr - stack; remaining != 0; )
        {
            const hkcdSimdTree::Node& nodeA = nodesA[*(--stackPtr)];

            hkIntVector children; children.setShiftRight32<1>(nodeA.m_data);
            hkIntVector shifted; shifted.setShiftLeft32<31>(nodeA.m_data);
            hkVector4fComparison isNode;
            isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

            hkVector4fComparison cx0 = minX.lessEqual(nodeA.m_hx);
            hkVector4fComparison cx1 = nodeA.m_lx.lessEqual(maxX);
            hkVector4fComparison cy0 = minY.lessEqual(nodeA.m_hy);
            hkVector4fComparison cy1 = nodeA.m_ly.lessEqual(maxY);
            hkVector4fComparison cz0 = minZ.lessEqual(nodeA.m_hz);
            hkVector4fComparison cz1 = nodeA.m_lz.lessEqual(maxZ);

            hkVector4fComparison cx; cx.setAnd(cx0, cx1);
            hkVector4fComparison cy; cy.setAnd(cy0, cy1);
            hkVector4fComparison cz; cz.setAnd(cz0, cz1);
            hkVector4fComparison cxy; cxy.setAnd(cy, cx);
            hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

            hkVector4fComparison leafOverlap; leafOverlap.setAndNot(overlap, isNode);
            hkVector4fComparison nodeOverlap; nodeOverlap.setAnd(overlap, isNode);

            hkIntVector nodeChildren;
            int numNodes = CompactAndCount::compactAndCount(children, nodeOverlap, nodeChildren);
            nodeChildren.storeNotAligned<4>(stackPtr);
            stackPtr += numNodes;
            remaining = stackPtr - stack;

            hkIntVector leafChildren;
            int numLeaves = CompactAndCount::compactAndCount(children, leafOverlap, leafChildren);
            query.addLeaves(leafChildren, leafIdB4, numLeaves);
        }
    }

    template void processBxAs<CompactAndCount_SSE42, 2, BufferedQuery>(
        hkUint32* __restrict, BufferedQuery&, int, const hkcdSimdTree::Node*,
        const hkIntVector&, const hkcdSimdTree::Node&, const hkIntVector&);
}
}   // namespace ns_hkcdSimdTreeUtils_processBxAs_CompactAndCount_SSE42_2
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1418614f0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:244
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processBxAs_CompactAndCount_SSE42_3 {
// src: PC_PDB_2019 0x1418614f0
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
}

// src: PC_PDB_2019 0x1418614f0
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x1418614f0
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compactAndCount(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x1418614f0
    template <typename CompactAndCount, int I, typename Query>
    void processBxAs(hkUint32* __restrict stack, Query& query, int transposedMasks, const hkcdSimdTree::Node* nodesA, const hkIntVector& dataValuesA, const hkcdSimdTree::Node& nodeB, const hkIntVector& dataValuesB)
    {
        hkVector4ComparisonMask::Mask mask = static_cast<hkVector4ComparisonMask::Mask>((transposedMasks >> (I * 4)) & 0xf);
        if (!mask)
        {
            return;
        }

        hkUint32 leafIdB = dataValuesB.getU32<I>();
        hkIntVector leafIdB4;
        leafIdB4.setAll(static_cast<int>(leafIdB));

        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeB.m_lx);
        maxX.setBroadcast<I>(nodeB.m_hx);
        minY.setBroadcast<I>(nodeB.m_ly);
        maxY.setBroadcast<I>(nodeB.m_hy);
        minZ.setBroadcast<I>(nodeB.m_lz);
        maxZ.setBroadcast<I>(nodeB.m_hz);

        hkUint32* stackPtr = stack;
        {
            hkIntVector internals;
            int count = CompactAndCount::compactAndCount(dataValuesA, mask, internals);
            internals.storeNotAligned<4>(stackPtr);
            stackPtr += count;
        }

        for (ptrdiff_t remaining = stackPtr - stack; remaining != 0; )
        {
            const hkcdSimdTree::Node& nodeA = nodesA[*(--stackPtr)];

            hkIntVector children; children.setShiftRight32<1>(nodeA.m_data);
            hkIntVector shifted; shifted.setShiftLeft32<31>(nodeA.m_data);
            hkVector4fComparison isNode;
            isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

            hkVector4fComparison cx0 = minX.lessEqual(nodeA.m_hx);
            hkVector4fComparison cx1 = nodeA.m_lx.lessEqual(maxX);
            hkVector4fComparison cy0 = minY.lessEqual(nodeA.m_hy);
            hkVector4fComparison cy1 = nodeA.m_ly.lessEqual(maxY);
            hkVector4fComparison cz0 = minZ.lessEqual(nodeA.m_hz);
            hkVector4fComparison cz1 = nodeA.m_lz.lessEqual(maxZ);

            hkVector4fComparison cx; cx.setAnd(cx0, cx1);
            hkVector4fComparison cy; cy.setAnd(cy0, cy1);
            hkVector4fComparison cz; cz.setAnd(cz0, cz1);
            hkVector4fComparison cxy; cxy.setAnd(cy, cx);
            hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

            hkVector4fComparison leafOverlap; leafOverlap.setAndNot(overlap, isNode);
            hkVector4fComparison nodeOverlap; nodeOverlap.setAnd(overlap, isNode);

            hkIntVector nodeChildren;
            int numNodes = CompactAndCount::compactAndCount(children, nodeOverlap, nodeChildren);
            nodeChildren.storeNotAligned<4>(stackPtr);
            stackPtr += numNodes;
            remaining = stackPtr - stack;

            hkIntVector leafChildren;
            int numLeaves = CompactAndCount::compactAndCount(children, leafOverlap, leafChildren);
            query.addLeaves(leafChildren, leafIdB4, numLeaves);
        }
    }

    template void processBxAs<CompactAndCount_SSE42, 3, BufferedQuery>(
        hkUint32* __restrict, BufferedQuery&, int, const hkcdSimdTree::Node*,
        const hkIntVector&, const hkcdSimdTree::Node&, const hkIntVector&);
}
}   // namespace ns_hkcdSimdTreeUtils_processBxAs_CompactAndCount_SSE42_3
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141861760  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:244
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_processBxAs_CompactAndCount_SSE42_0 {
// src: PC_PDB_2019 0x141861760
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine

extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
}

// src: PC_PDB_2019 0x141861760
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x141861760
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compactAndCount(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compactAndCount(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x141861760
    template <typename CompactAndCount, int I, typename Query>
    void processBxAs(hkUint32* __restrict stack, Query& query, int transposedMasks, const hkcdSimdTree::Node* nodesA, const hkIntVector& dataValuesA, const hkcdSimdTree::Node& nodeB, const hkIntVector& dataValuesB)
    {
        hkVector4ComparisonMask::Mask mask = static_cast<hkVector4ComparisonMask::Mask>((transposedMasks >> (I * 4)) & 0xf);
        if (!mask)
        {
            return;
        }

        hkUint32 leafIdB = dataValuesB.getU32<I>();
        hkIntVector leafIdB4;
        leafIdB4.setAll(static_cast<int>(leafIdB));

        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeB.m_lx);
        maxX.setBroadcast<I>(nodeB.m_hx);
        minY.setBroadcast<I>(nodeB.m_ly);
        maxY.setBroadcast<I>(nodeB.m_hy);
        minZ.setBroadcast<I>(nodeB.m_lz);
        maxZ.setBroadcast<I>(nodeB.m_hz);

        hkUint32* stackPtr = stack;
        {
            hkIntVector internals;
            int count = CompactAndCount::compactAndCount(dataValuesA, mask, internals);
            internals.storeNotAligned<4>(stackPtr);
            stackPtr += count;
        }

        for (ptrdiff_t remaining = stackPtr - stack; remaining != 0; )
        {
            const hkcdSimdTree::Node& nodeA = nodesA[*(--stackPtr)];

            hkIntVector children; children.setShiftRight32<1>(nodeA.m_data);
            hkIntVector shifted; shifted.setShiftLeft32<31>(nodeA.m_data);
            hkVector4fComparison isNode;
            isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

            hkVector4fComparison cx0 = minX.lessEqual(nodeA.m_hx);
            hkVector4fComparison cx1 = nodeA.m_lx.lessEqual(maxX);
            hkVector4fComparison cy0 = minY.lessEqual(nodeA.m_hy);
            hkVector4fComparison cy1 = nodeA.m_ly.lessEqual(maxY);
            hkVector4fComparison cz0 = minZ.lessEqual(nodeA.m_hz);
            hkVector4fComparison cz1 = nodeA.m_lz.lessEqual(maxZ);

            hkVector4fComparison cx; cx.setAnd(cx0, cx1);
            hkVector4fComparison cy; cy.setAnd(cy0, cy1);
            hkVector4fComparison cz; cz.setAnd(cz0, cz1);
            hkVector4fComparison cxy; cxy.setAnd(cy, cx);
            hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

            hkVector4fComparison leafOverlap; leafOverlap.setAndNot(overlap, isNode);
            hkVector4fComparison nodeOverlap; nodeOverlap.setAnd(overlap, isNode);

            hkIntVector nodeChildren;
            int numNodes = CompactAndCount::compactAndCount(children, nodeOverlap, nodeChildren);
            nodeChildren.storeNotAligned<4>(stackPtr);
            stackPtr += numNodes;
            remaining = stackPtr - stack;

            hkIntVector leafChildren;
            int numLeaves = CompactAndCount::compactAndCount(children, leafOverlap, leafChildren);
            query.addLeaves(leafChildren, leafIdB4, numLeaves);
        }
    }

    template void processBxAs<CompactAndCount_SSE42, 0, BufferedQuery>(
        hkUint32* __restrict, BufferedQuery&, int, const hkcdSimdTree::Node*,
        const hkIntVector&, const hkcdSimdTree::Node&, const hkIntVector&);
}
}   // namespace ns_hkcdSimdTreeUtils_processBxAs_CompactAndCount_SSE42_0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14186ed10  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:504
namespace ns_hkcdSimdTreeUtils_CompactAndCount_GenericSimd_compactAndCount_hkcdSimdTreeOutOfLine {
extern "C" {
extern const __m128 g_vectorfConstants_46_m128_f32_0;
extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
}

namespace hkcdSimdTreeUtils {
struct CompactAndCount_GenericSimd {
    static int compactAndCount(const hkVector4fComparison& comp, const hkIntVector& vIn0,
                               const hkIntVector& vIn1, hkIntVector* __restrict vOut0,
                               hkIntVector* __restrict vOut1);
};
}

// src: PC_PDB_2019 0x14186ed10
int hkcdSimdTreeUtils::CompactAndCount_GenericSimd::compactAndCount(
    const hkVector4fComparison& comp, const hkIntVector& vIn0,
    const hkIntVector& vIn1, hkIntVector* __restrict vOut0,
    hkIntVector* __restrict vOut1)
{
    hkVector4f keys;
    keys.m_quad = _mm_and_ps(comp.m_mask, g_vectorfConstants_46_m128_f32_0);

    hkIntVector s0, s1;
    {
        hkVector4f kSwap, kHigh, kLow;
        kSwap.setPermutation<hkVectorPermutation::YXWZ>(keys);
        kHigh.setPermutation<hkVectorPermutation::YYWW>(keys);
        kLow.setPermutation<hkVectorPermutation::XXZZ>(keys);
        const hkVector4fComparison cmp = kLow.less(kHigh);
        keys.setSelect(cmp, kSwap, keys);

        hkIntVector t0, t1;
        t0.setPermutation<hkVectorPermutation::YXWZ>(vIn0);
        t1.setPermutation<hkVectorPermutation::YXWZ>(vIn1);
        s0.setSelect(cmp, t0, vIn0);
        s1.setSelect(cmp, t1, vIn1);
    }
    {
        hkVector4f kSwap, kLow, kHigh;
        kSwap.setPermutation<hkVectorPermutation::ZWXY>(keys);
        kLow.setPermutation<hkVectorPermutation::XYXY>(keys);
        kHigh.setPermutation<hkVectorPermutation::ZWZW>(keys);
        const hkVector4fComparison cmp = kLow.less(kHigh);
        keys.setSelect(cmp, kSwap, keys);

        hkIntVector t0, t1;
        t0.setPermutation<hkVectorPermutation::ZWXY>(s0);
        t1.setPermutation<hkVectorPermutation::ZWXY>(s1);
        s0.setSelect(cmp, t0, s0);
        s1.setSelect(cmp, t1, s1);
    }
    {
        hkVector4f kSwap, kLow, kHigh;
        kSwap.setPermutation<hkVectorPermutation::XZYW>(keys);
        kLow.setPermutation<hkVectorPermutation::XYYW>(keys);
        kHigh.setPermutation<hkVectorPermutation::XZZW>(keys);
        const hkVector4fComparison cmp = kLow.less(kHigh);
        keys.setSelect(cmp, kSwap, keys);

        hkIntVector t0, t1;
        t0.setPermutation<hkVectorPermutation::XZYW>(s0);
        t1.setPermutation<hkVectorPermutation::XZYW>(s1);
        s0.setSelect(cmp, t0, s0);
        s1.setSelect(cmp, t1, s1);
    }
    vOut0->m_quad = s0.m_quad;
    vOut1->m_quad = s1.m_quad;
    return hkcdSimdTreeUtils_Tables_g_maskToBitCount[comp.getMask()];
}
}   // namespace ns_hkcdSimdTreeUtils_CompactAndCount_GenericSimd_compactAndCount_hkcdSimdTreeOutOfLine

// @f4 0x14186ef70  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:99
namespace ns_hkcdSimdTreeUtils_BufferedQuery_flush {
struct BufferedQuery;
struct PairCollector;

struct BufferedQuery
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    PairCollector* m_collector; // +0x800
    int m_size; // +0x808
    void flush();
};

struct PairCollector
{
    virtual void vf0();
    virtual void addPairs(BufferedQuery*, void*, int);
};


void BufferedQuery::flush()
{
    if (m_size > 0)
    {
        m_collector->addPairs(this, &m400, m_size);
        m_size = 0;
    }
}
}   // namespace ns_hkcdSimdTreeUtils_BufferedQuery_flush

// @f4 0x14186efe0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:145
namespace ns_hkcdSimdTreeUtils_PairwiseQueryWrapper_flushIfNeeded_1 {
struct Object;
struct BufferedQuery;
struct PairCollector;

struct Object
{
    uint8_t pad0[0x10];
    BufferedQuery* m10; // +0x10
};

struct BufferedQuery
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    PairCollector* m_collector; // +0x800
    int m_size; // +0x808
};

struct PairCollector
{
    virtual void vf0();
    virtual void addPairs(void*, void*, int);
};


void hkcdSimdTreeUtils_PairwiseQueryWrapper_flushIfNeeded_1(Object* apArg1)
{
    void* value2 = apArg1->m10;
    if (apArg1->m10->m_size >= 0xc0)
    {
        BufferedQuery* value = apArg1->m10;
        apArg1->m10->m_collector->addPairs(apArg1->m10, &apArg1->m10->m400, apArg1->m10->m_size);
        value->m_size = 0;
        value2 = value;
    }
}
}   // namespace ns_hkcdSimdTreeUtils_PairwiseQueryWrapper_flushIfNeeded_1

// @f4 0x14186f030  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:145
namespace ns_hkcdSimdTreeUtils_PairwiseQueryWrapper_flushIfNeeded_0 {
struct Object;
struct BufferedQuery;
struct PairCollector;

struct Object
{
    uint8_t pad0[0x10];
    BufferedQuery* m10; // +0x10
};

struct BufferedQuery
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    PairCollector* m_collector; // +0x800
    int m_size; // +0x808
};

struct PairCollector
{
    virtual void vf0();
    virtual void addPairs(void*, void*, int);
};


void hkcdSimdTreeUtils_PairwiseQueryWrapper_flushIfNeeded_0(Object* apArg1)
{
    void* value2 = apArg1->m10;
    if (apArg1->m10->m_size >= 0xc0)
    {
        BufferedQuery* value = apArg1->m10;
        apArg1->m10->m_collector->addPairs(apArg1->m10, &apArg1->m10->m400, apArg1->m10->m_size);
        value->m_size = 0;
        value2 = value;
    }
}
}   // namespace ns_hkcdSimdTreeUtils_PairwiseQueryWrapper_flushIfNeeded_0

// @f4 0x14186f080  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:90
struct BufferOwner
{
    uint8_t unk00[0x400];
    uint8_t buffer[0x400];
    void* iface;
    int32_t count;
};

struct BufferInterface
{
    virtual void unk00();
    virtual void unk08(BufferOwner* owner, uint8_t* buffer, int32_t count);
};

void hkcdSimdTreeUtils_BufferedQuery_flushIfNeeded(BufferOwner* owner)
{
    int32_t count = owner->count;
    if (count >= 0xc0)
    {
        BufferInterface* iface = (BufferInterface*)owner->iface;
        iface->unk08(owner, owner->buffer, count);
        owner->count = 0;
    }
}
