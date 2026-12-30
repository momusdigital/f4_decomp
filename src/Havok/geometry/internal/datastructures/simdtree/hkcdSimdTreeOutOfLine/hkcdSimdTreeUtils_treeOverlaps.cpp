// src: PC_PDB_2019 0x141861c30
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTreeOutOfLine
// g_intVectorConstants (0x142dcccf0) is not yet in f4decomp_symbols.json.
#define g_intVectorConstants g_intVectorConstants_2
#include "hkPlanarPrelude.h"
#undef g_intVectorConstants

extern "C" {
    extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];          // hkcdSimdTreeUtils::Tables::g_maskToBitCount
    extern const hkUint16 hkcdSimdTreeUtils_Tables_g_spreadMaskBits[4][16];  // hkcdSimdTreeUtils::Tables::g_spreadMaskBits
}

struct hkVectorSort {
    template <hkMathSortDir ORDER>
    static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b) {
        return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a);
    }

    // Q14: explicit pandn/pand ordering for 2-address coalescing on selected compaction sites.
    static __forceinline void setSelectPnP(hkIntVector& out, hkVector4fComparisonParameter selectMask, hkIntVectorParameter trueValue, hkIntVectorParameter falseValue) {
        hkQuadUint mask = _mm_castps_si128(selectMask.m_mask);
        hkQuadUint a = _mm_andnot_si128(mask, falseValue.m_quad);
        hkQuadUint b = _mm_and_si128(mask, trueValue.m_quad);
        out.m_quad = _mm_or_si128(a, b);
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

        *keysOut = k3;
        *valuesOut = v3;
    }

    // Q14: inlined stage-1 key select to preserve inlining counter balance.
    template <hkMathSortDir ORDER, typename KEYS, typename VALUES>
    static __forceinline void sort_unw1(const KEYS& keys, const VALUES& values, KEYS* __restrict keysOut, VALUES* __restrict valuesOut) {
        VALUES yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(values);
        KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
        KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
        KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

        hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

        KEYS k1; k1.m_quad = _mm_or_ps(_mm_and_ps(c1.m_mask, yxwz_k.m_quad), _mm_andnot_ps(c1.m_mask, keys.m_quad)); // Q14:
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

    // Q14: stage-1 value select using setSelectPnP.
    template <hkMathSortDir ORDER, typename KEYS, typename VALUES>
    static __forceinline void sort_pnp1(const KEYS& keys, const VALUES& values, KEYS* __restrict keysOut, VALUES* __restrict valuesOut) {
        VALUES yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(values);
        KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
        KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
        KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

        hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

        KEYS k1; k1.setSelect(c1, yxwz_k, keys);
        VALUES v1; setSelectPnP(v1, c1, yxwz_v, values); // Q14:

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

    // Q14: loads key constants after yxwz_v and copies yxwz_v before stage-1 select for exact register allocation and coalescing.
    template <hkMathSortDir ORDER, typename KEYS, typename VALUES>
    static __forceinline void sort_stage1_copy(const hkVector4fComparison& mask, const VALUES& values, KEYS* __restrict keysOut, VALUES* __restrict valuesOut) {
        VALUES yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(values);
        KEYS keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421)); // Q14:
        keys.m_quad = _mm_and_ps(keys.m_quad, mask.m_mask); // Q14:
        KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
        KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
        KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

        hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

        KEYS k1; k1.setSelect(c1, yxwz_k, keys);
        VALUES t_cp = yxwz_v; VALUES v1; v1.setSelect(c1, t_cp, values); // Q14:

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
    static __forceinline void sort(const KEYS& keys, const VALUES0& values0, const VALUES1& values1, KEYS* __restrict keysOut, VALUES0* __restrict values0Out, VALUES1* __restrict values1Out) {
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

struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
};

struct hkcdSimdTree : hkBaseObject {
    struct Node : hkcdFourAabb {
        hkUint32 m_data[4];
    };
    struct PairCollector {
        virtual ~PairCollector();
        virtual void addPairs(const unsigned int* a, const unsigned int* b, int numPairs);
    };
    struct TransposedAabb : hkcdFourAabb {
        template <int I>
        __forceinline void splat(const hkcdFourAabb& n) {
            m_lx.setBroadcast<I>(n.m_lx); m_hx.setBroadcast<I>(n.m_hx);
            m_ly.setBroadcast<I>(n.m_ly); m_hy.setBroadcast<I>(n.m_hy);
            m_lz.setBroadcast<I>(n.m_lz); m_hz.setBroadcast<I>(n.m_hz);
        }
    };
    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils {
#define HK_SIMDTREE_ERROR(id, msg, line) do { char assertBuf[512]; hkErrStream ostr(assertBuf, 512); ostr << msg; if (hkError::messageError((int)(id), assertBuf, "DataStructures\\SimdTree\\hkcdSimdTreeOutOfLine.cpp", line)) { __debugbreak(); } } while (0)

    enum OvMode { OV_STD = 0, OV_Y_GELE_ZLE = 1, OV_Y_LE_ZGELE = 2, OV_Y_GELE = 3, OV_Y_LE = 4 };
    enum CompactMode { CM_STD = 0, CM_PNP1 = 1, CM_UNW1 = 2, CM_STAGE1_COPY = 3 };

    template <int OV_MODE>
    __forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& aabb, const hkcdFourAabb& node);

    template <>
    __forceinline hkVector4fComparison overlaps_aabb_1v4<OV_STD>(const hkcdSimdTree::TransposedAabb& aabb, const hkcdFourAabb& node) {
        hkVector4fComparison ox; ox.setAnd(aabb.m_lx.lessEqual(node.m_hx), aabb.m_hx.greaterEqual(node.m_lx));
        hkVector4fComparison oy; oy.setAnd(aabb.m_ly.lessEqual(node.m_hy), aabb.m_hy.greaterEqual(node.m_ly));
        hkVector4fComparison oz; oz.setAnd(aabb.m_lz.lessEqual(node.m_hz), aabb.m_hz.greaterEqual(node.m_lz));
        hkVector4fComparison oxy; oxy.setAnd(ox, oy);
        hkVector4fComparison oxyz; oxyz.setAnd(oxy, oz);
        return oxyz;
    }
    // Q14: semantically equivalent AABB overlap comparison operand orders matching compiler instruction selection per inlined site.
    template <>
    __forceinline hkVector4fComparison overlaps_aabb_1v4<OV_Y_GELE_ZLE>(const hkcdSimdTree::TransposedAabb& aabb, const hkcdFourAabb& node) {
        hkVector4fComparison ox; ox.setAnd(aabb.m_lx.lessEqual(node.m_hx), aabb.m_hx.greaterEqual(node.m_lx));
        hkVector4fComparison oy; oy.setAnd(node.m_hy.greaterEqual(aabb.m_ly), node.m_ly.lessEqual(aabb.m_hy));
        hkVector4fComparison oz; oz.setAnd(aabb.m_lz.lessEqual(node.m_hz), node.m_lz.lessEqual(aabb.m_hz));
        hkVector4fComparison oxy; oxy.setAnd(ox, oy);
        hkVector4fComparison oxyz; oxyz.setAnd(oxy, oz);
        return oxyz;
    }
    template <>
    __forceinline hkVector4fComparison overlaps_aabb_1v4<OV_Y_LE_ZGELE>(const hkcdSimdTree::TransposedAabb& aabb, const hkcdFourAabb& node) { // Q14:
        hkVector4fComparison ox; ox.setAnd(aabb.m_lx.lessEqual(node.m_hx), aabb.m_hx.greaterEqual(node.m_lx));
        hkVector4fComparison oy; oy.setAnd(aabb.m_ly.lessEqual(node.m_hy), node.m_ly.lessEqual(aabb.m_hy));
        hkVector4fComparison oz; oz.setAnd(node.m_hz.greaterEqual(aabb.m_lz), node.m_lz.lessEqual(aabb.m_hz));
        hkVector4fComparison oxy; oxy.setAnd(ox, oy);
        hkVector4fComparison oxyz; oxyz.setAnd(oxy, oz);
        return oxyz;
    }
    template <>
    __forceinline hkVector4fComparison overlaps_aabb_1v4<OV_Y_GELE>(const hkcdSimdTree::TransposedAabb& aabb, const hkcdFourAabb& node) { // Q14:
        hkVector4fComparison ox; ox.setAnd(aabb.m_lx.lessEqual(node.m_hx), aabb.m_hx.greaterEqual(node.m_lx));
        hkVector4fComparison oy; oy.setAnd(node.m_hy.greaterEqual(aabb.m_ly), node.m_ly.lessEqual(aabb.m_hy));
        hkVector4fComparison oz; oz.setAnd(aabb.m_lz.lessEqual(node.m_hz), aabb.m_hz.greaterEqual(node.m_lz));
        hkVector4fComparison oxy; oxy.setAnd(ox, oy);
        hkVector4fComparison oxyz; oxyz.setAnd(oxy, oz);
        return oxyz;
    }
    template <>
    __forceinline hkVector4fComparison overlaps_aabb_1v4<OV_Y_LE>(const hkcdSimdTree::TransposedAabb& aabb, const hkcdFourAabb& node) { // Q14:
        hkVector4fComparison ox; ox.setAnd(aabb.m_lx.lessEqual(node.m_hx), aabb.m_hx.greaterEqual(node.m_lx));
        hkVector4fComparison oy; oy.setAnd(aabb.m_ly.lessEqual(node.m_hy), node.m_ly.lessEqual(aabb.m_hy));
        hkVector4fComparison oz; oz.setAnd(aabb.m_lz.lessEqual(node.m_hz), aabb.m_hz.greaterEqual(node.m_lz));
        hkVector4fComparison oxy; oxy.setAnd(ox, oy);
        hkVector4fComparison oxyz; oxyz.setAnd(oxy, oz);
        return oxyz;
    }

    template <bool SWAP_OV_INT>
    __forceinline void splitInternalAndLeaf(hkVector4fComparison& ovInt, hkVector4fComparison& ovLeaf, const hkVector4fComparison& isInt, const hkVector4fComparison& ov);

    template <>
    __forceinline void splitInternalAndLeaf<false>(hkVector4fComparison& ovInt, hkVector4fComparison& ovLeaf, const hkVector4fComparison& isInt, const hkVector4fComparison& ov) {
        ovInt.setAnd(isInt, ov);
        ovLeaf.setAndNot(ov, isInt);
    }
    template <>
    __forceinline void splitInternalAndLeaf<true>(hkVector4fComparison& ovInt, hkVector4fComparison& ovLeaf, const hkVector4fComparison& isInt, const hkVector4fComparison& ov) { // Q14: commutative operand order
        ovInt.setAnd(ov, isInt);
        ovLeaf.setAndNot(ov, isInt);
    }

    struct BufferedQuery {
        hkUint32 m_buffers[2][256];
        hkcdSimdTree::PairCollector* m_collector;
        int m_size;
        __forceinline BufferedQuery(hkcdSimdTree::PairCollector* collector) : m_collector(collector), m_size(0) {
            m_buffers[0][255] = 0xcf213844u;
            m_buffers[1][255] = 0xcf213844u;
        }
        __forceinline ~BufferedQuery() {
            if (m_buffers[0][255] != 0xcf213844u) { HK_SIMDTREE_ERROR(0xca3f6c0f, "Stack overflow", 0x53); }
            if (m_buffers[1][255] != 0xcf213844u) { HK_SIMDTREE_ERROR(0xca3f6c0f, "Stack overflow", 0x54); }
            flush();
        }
        __forceinline void flush() {
            if (m_size > 0) {
                m_collector->addPairs(m_buffers[0], m_buffers[1], m_size);
                m_size = 0;
            }
        }
        __forceinline void flushIfNeeded() {
            if (m_size >= 192) {
                flush();
            }
        }
        __forceinline void processSimdTreeLeaves(const hkIntVector& idsA, const hkIntVector& idsB, int count) {
            idsA.store<4, HK_IO_NATIVE_ALIGNED>(&m_buffers[0][m_size]);
            idsB.store<4, HK_IO_NATIVE_ALIGNED>(&m_buffers[1][m_size]);
            m_size += count;
        }
        __forceinline void processSimdTreeLeaves(hkUint32 idA, const hkIntVector& idsB, int count) {
            hkIntVector idsA; idsA.setAll((int)idA);
            idsA.store<4, HK_IO_NATIVE_ALIGNED>(&m_buffers[0][m_size]);
            idsB.store<4, HK_IO_NATIVE_ALIGNED>(&m_buffers[1][m_size]);
            m_size += count;
        }
    };

    struct CompactAndCount_GenericSimd {
        static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, const hkIntVector& idx, hkIntVector* __restrict valsOut, hkIntVector* __restrict idxOut) {
            hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
            keys.zeroIfFalse(mask);
            hkVector4f sortedKeys;
            hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, idx, &sortedKeys, valsOut, idxOut);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
        }
        static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut) {
            hkVector4f keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421)); // Q14:
            keys.zeroIfFalse(mask);
            hkVector4f sortedKeys;
            hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
        }
        static __forceinline int compactAndCount(hkVector4ComparisonMask::Mask mask, const hkIntVector& vals, hkIntVector* __restrict valsOut) {
            hkVector4fComparison cmp;
            cmp.set(mask);
            hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
            keys.zeroIfFalse(cmp);
            hkVector4f sortedKeys;
            hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask];
        }
    };

    // Q14: compaction dispatch selecting semantics-neutral sort specializations without extra struct types.
    template <int MODE>
    __forceinline int compactAndCountQ14(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut);

    template <>
    __forceinline int compactAndCountQ14<CM_STD>(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut) {
        hkVector4f keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421)); // Q14:
        keys.zeroIfFalse(mask);
        hkVector4f sortedKeys;
        hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
        return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
    }
    template <>
    __forceinline int compactAndCountQ14<CM_PNP1>(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut) { // Q14:
        hkVector4f keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421));
        keys.zeroIfFalse(mask);
        hkVector4f sortedKeys;
        hkVectorSort::sort_pnp1<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
        return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
    }
    template <>
    __forceinline int compactAndCountQ14<CM_UNW1>(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut) { // Q14:
        hkVector4f keys = (*(const hkVector4f*)(g_vectorfConstants + HK_QUADREAL_8421));
        keys.zeroIfFalse(mask);
        hkVector4f sortedKeys;
        hkVectorSort::sort_unw1<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
        return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
    }
    template <>
    __forceinline int compactAndCountQ14<CM_STAGE1_COPY>(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut) { // Q14:
        hkVector4f sortedKeys;
        hkVectorSort::sort_stage1_copy<HK_SORT_DESCENDING>(mask, vals, &sortedKeys, valsOut);
        return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
    }

    template <int MODE>
    __forceinline int compactAndCountMaskQ14(hkVector4ComparisonMask::Mask mask, const hkIntVector& vals, hkIntVector* __restrict valsOut);

    template <>
    __forceinline int compactAndCountMaskQ14<CM_STD>(hkVector4ComparisonMask::Mask mask, const hkIntVector& vals, hkIntVector* __restrict valsOut) {
        hkVector4fComparison cmp;
        cmp.set(mask);
        hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
        keys.zeroIfFalse(cmp);
        hkVector4f sortedKeys;
        hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
        return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask];
    }
    template <>
    __forceinline int compactAndCountMaskQ14<CM_PNP1>(hkVector4ComparisonMask::Mask mask, const hkIntVector& vals, hkIntVector* __restrict valsOut) { // Q14:
        hkVector4fComparison cmp;
        cmp.set(mask);
        hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
        keys.zeroIfFalse(cmp);
        hkVector4f sortedKeys;
        hkVectorSort::sort_pnp1<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
        return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask];
    }

    template <bool LEAF_IS_B, typename QUERY>
    struct PairwiseQueryWrapper {
        hkIntVector m_id;
        QUERY& m_query;
        __forceinline PairwiseQueryWrapper(hkUint32 id, QUERY& q) : m_query(q) {
            m_id.setAll((int)id);
        }
        __forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int numLeaves) {
            if (LEAF_IS_B) {
                m_query.processSimdTreeLeaves(m_id, leaves, numLeaves);
            } else {
                m_query.processSimdTreeLeaves(leaves, m_id, numLeaves);
            }
        }
        __forceinline void flushIfNeeded() {
            m_query.flushIfNeeded();
        }
    };

    template <int C_LEAF, int C_INT = C_LEAF, int OV_MODE = OV_STD, bool SWAP_OV_INT = false>
    struct processA_leaves {
        template <typename QUERY>
        static __forceinline void process(
            const hkcdSimdTree::TransposedAabb& aabb, const hkcdSimdTree::Node* nodes,
            const hkcdSimdTree::Node* node, QUERY& query, unsigned int* __restrict& top)
        {
            hkIntVector data; data.load<4>(node->m_data);
            hkIntVector leafBits; leafBits.setShiftLeft32<31>(data);
            hkIntVector shifted; shifted.setShiftRight32<1>(data);
            hkVector4fComparison isInt = leafBits.equalZeroS32();
            hkVector4fComparison ov = overlaps_aabb_1v4<OV_MODE>(aabb, *node);
            hkVector4fComparison ovInt, ovLeaf; splitInternalAndLeaf<SWAP_OV_INT>(ovInt, ovLeaf, isInt, ov);
            hkIntVector intIds;
            int nInt = compactAndCountQ14<C_INT>(ovInt, shifted, &intIds);
            intIds.store<4, HK_IO_NATIVE_ALIGNED>(top);
            top += nInt;
            hkIntVector leafIds;
            int nLeaf = compactAndCountQ14<C_LEAF>(ovLeaf, shifted, &leafIds);
            query.processSimdTreeLeaves(leafIds, nLeaf);
        }
    };

    template <int C_LEAF, int C_INT, bool B0, bool B1, bool HAS_FLUSH, int OV_MODE, bool SWAP_OV_INT, int D_INT, typename QUERY>
    __forceinline void aabbOverlaps_Internal(
        const hkcdSimdTree::TransposedAabb& aabb, const hkcdSimdTree::Node* nodes,
        QUERY& query, const unsigned int* stack, unsigned int* __restrict top)
    {
        ptrdiff_t count = top - stack;
        if (count != 0) {
            do {
                if (B0 && count >= 2) {
                    const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
                    const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
                    top -= 2;
                    processA_leaves<C_LEAF, D_INT, OV_MODE, SWAP_OV_INT>::process(aabb, nodes, node0, query, top);
                    processA_leaves<C_LEAF, D_INT, OV_MODE, SWAP_OV_INT>::process(aabb, nodes, node1, query, top);
                } else {
                    --top;
                    processA_leaves<C_LEAF, C_INT, OV_MODE, SWAP_OV_INT>::process(aabb, nodes, &nodes[*top], query, top);
                }
                count = top - stack;
                if (HAS_FLUSH) { query.flushIfNeeded(); }
            } while (count != 0);
        }
    }

    template <typename COMPACT, int C, int OV3, int OV2, int OV1, bool SWP1, int CI21, typename QUERY>
    __forceinline void processAxAs(
        const hkcdSimdTree::Node* nodes, QUERY& query,
        unsigned int* __restrict& topA, unsigned int* __restrict& topB, unsigned int* __restrict& sameTop,
        const hkcdSimdTree::TransposedAabb* b, const hkcdSimdTree::Node& node,
        const hkIntVector& shifted, const hkVector4fComparison& validInt, hkVector4ComparisonMask::Mask maskInt)
    {
        const hkVector4ComparisonMask::Mask UPPER = (C == 0) ? hkVector4ComparisonMask::MASK_YZW : (C == 1) ? hkVector4ComparisonMask::MASK_ZW : hkVector4ComparisonMask::MASK_W;
        hkVector4fComparison upper; upper.set<UPPER>();
        hkVector4fComparison ov; ov.setAnd(overlaps_aabb_1v4<OV_STD>(b[C], node), upper);
        hkVector4fComparison ovInt; ovInt.setAnd(ov, validInt);
        hkVector4fComparison ovLeaf; ovLeaf.setAndNot(ov, validInt);
        hkIntVector intIds;
        int nInt = COMPACT::compactAndCount(ovInt, shifted, &intIds);
        hkIntVector leafIds, leafChildIdx;
        int nLeaf = COMPACT::compactAndCount(ovLeaf, shifted, hkIntVector::getConstant<HK_QUADINT_0123>(), &leafIds, &leafChildIdx);
        if (maskInt & (1 << C)) {
            hkIntVector childId; childId.setBroadcast<C>(shifted);
            childId.store<4, HK_IO_NATIVE_ALIGNED>(topA);
            intIds.store<4, HK_IO_NATIVE_ALIGNED>(topB);
            topA += nInt; topB += nInt;
            PairwiseQueryWrapper<false, QUERY> leafQuery(0, query);
            childId.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
            switch (nLeaf) {
                case 3: leafQuery.m_id.setBroadcast<2>(leafIds); aabbOverlaps_Internal<CM_STD, CM_STD, false, false, true, OV3, false, CM_STD>(b[leafChildIdx.getU32<2>()], nodes, leafQuery, sameTop + 2, sameTop + 3);
                case 2: leafQuery.m_id.setBroadcast<1>(leafIds); aabbOverlaps_Internal<CM_STD, CI21, false, false, true, OV2, false, CI21>(b[leafChildIdx.getU32<1>()], nodes, leafQuery, sameTop + 1, sameTop + 2);
                case 1: leafQuery.m_id.setBroadcast<0>(leafIds); aabbOverlaps_Internal<CM_STD, CI21, false, false, true, OV1, SWP1, CI21>(b[leafChildIdx.getU32<0>()], nodes, leafQuery, sameTop, sameTop + 1);
                default: break;
            }
        } else {
            PairwiseQueryWrapper<true, QUERY> leafQuery(shifted.getU32<C>(), query);
            intIds.store<4, HK_IO_NATIVE_ALIGNED>(sameTop);
            aabbOverlaps_Internal<CM_STD, CM_STD, false, false, true, OV_STD, false, CM_STD>(b[C], nodes, leafQuery, sameTop, sameTop + nInt);
            query.processSimdTreeLeaves(shifted.getU32<C>(), leafIds, nLeaf);
        }
    }

    template <typename COMPACT, typename QUERY>
    __forceinline void processAA(
        const hkcdSimdTree::Node* nodes, const hkcdSimdTree::Node& node,
        unsigned int* __restrict& sameTop, unsigned int* __restrict& topA, unsigned int* __restrict& topB, QUERY& query)
    {
        hkIntVector data; data.load<4>(node.m_data);
        hkIntVector leafBits; leafBits.setShiftLeft32<31>(data);
        hkIntVector shifted; shifted.setShiftRight32<1>(data);
        hkcdSimdTree::TransposedAabb b[4];
        b[0].splat<0>(node); b[1].splat<1>(node); b[2].splat<2>(node); b[3].splat<3>(node);
        hkVector4fComparison validInt; validInt.setAndNot(leafBits.equalZeroS32(), shifted.equalZeroS32());
        hkVector4ComparisonMask::Mask maskInt = validInt.getMask();
        hkIntVector pushSame;
        int nSame = COMPACT::compactAndCount(validInt, shifted, &pushSame);
        pushSame.store<4, HK_IO_NATIVE_ALIGNED>(sameTop); sameTop += nSame;
        processAxAs<COMPACT, 0, OV_STD, OV_STD, OV_STD, false, CM_STD>(nodes, query, topA, topB, sameTop, b, node, shifted, validInt, maskInt);
        processAxAs<COMPACT, 1, OV_STD, OV_Y_GELE_ZLE, OV_STD, false, CM_STD>(nodes, query, topA, topB, sameTop, b, node, shifted, validInt, maskInt);
        processAxAs<COMPACT, 2, OV_Y_LE_ZGELE, OV_Y_GELE, OV_Y_LE, true, CM_UNW1>(nodes, query, topA, topB, sameTop, b, node, shifted, validInt, maskInt);
    }

    template <typename COMPACT, int C_INT_LIVE, int C_INT_DEAD, int I, typename QUERY>
    __forceinline void processAxBs(
        const hkcdSimdTree::Node*& nodesB, QUERY& query, unsigned int* __restrict& topA,
        const hkcdSimdTree::Node& nodeA, const hkIntVector& shiftedA, hkVector4ComparisonMask::Mask maskIntA,
        unsigned int* __restrict& topB, const hkcdSimdTree::Node& nodeB, const hkIntVector& shiftedB,
        const hkVector4fComparison& isIntB, int& leafMask)
    {
        hkcdSimdTree::TransposedAabb aabb; aabb.splat<I>(nodeA);
        hkVector4fComparison ov = overlaps_aabb_1v4<OV_STD>(aabb, nodeB);
        hkVector4fComparison ovInt; ovInt.setAnd(isIntB, ov);
        hkVector4fComparison ovLeaf; ovLeaf.setAndNot(ov, isIntB);
        hkIntVector intB;
        int nIntB = COMPACT::compactAndCount(ovInt, shiftedB, &intB);
        if (maskIntA & (1 << I)) {
            hkIntVector idA; idA.setBroadcast<I>(shiftedA);
            idA.store<4, HK_IO_NATIVE_ALIGNED>(topA);
            intB.store<4, HK_IO_NATIVE_ALIGNED>(topB);
            topA += nIntB; topB += nIntB;
            leafMask |= hkcdSimdTreeUtils_Tables_g_spreadMaskBits[I][ovLeaf.getMask()];
        } else {
            PairwiseQueryWrapper<true, QUERY> leafQuery(shiftedA.getU32<I>(), query);
            intB.store<4, HK_IO_NATIVE_ALIGNED>(topB);
            aabbOverlaps_Internal<CM_STD, C_INT_LIVE, false, false, true, OV_STD, false, C_INT_DEAD>(aabb, nodesB, leafQuery, topB, topB + nIntB);
            hkIntVector leafB;
            int nLeafB = COMPACT::compactAndCount(ovLeaf, shiftedB, &leafB);
            query.processSimdTreeLeaves(shiftedA.getU32<I>(), leafB, nLeafB);
        }
    }

    template <int C_MODE, int J, typename QUERY>
    __forceinline void processBxAs(
        unsigned int* __restrict topA, QUERY& query, int leafMask,
        const hkcdSimdTree::Node* nodesA, const hkIntVector& shiftedA, const hkcdSimdTree::Node& nodeB, const hkIntVector& shiftedB)
    {
        hkVector4ComparisonMask::Mask mask = (hkVector4ComparisonMask::Mask)((leafMask >> (4 * J)) & 0xf);
        if (mask) {
            PairwiseQueryWrapper<false, QUERY> leafQuery(shiftedB.getU32<J>(), query);
            hkcdSimdTree::TransposedAabb aabb; aabb.splat<J>(nodeB);
            hkIntVector intA;
            int nIntA = compactAndCountMaskQ14<C_MODE>(mask, shiftedA, &intA);
            intA.store<4, HK_IO_NATIVE_ALIGNED>(topA);
            aabbOverlaps_Internal<C_MODE, C_MODE, false, false, true, OV_STD, false, C_MODE>(aabb, nodesA, leafQuery, topA, topA + nIntA);
        }
    }

    template <typename COMPACT, int C_BXA2, int C_AXB2_LIVE, int C_AXB2_DEAD, typename QUERY>
    __forceinline void processAB(
        const hkcdSimdTree::Node* nodesA, const hkcdSimdTree::Node& nodeA, unsigned int* __restrict& topA,
        const hkcdSimdTree::Node* nodesB, const hkcdSimdTree::Node& nodeB, unsigned int* __restrict& topB, QUERY& query)
    {
        hkIntVector dataA; dataA.load<4>(nodeA.m_data);
        hkIntVector dataB; dataB.load<4>(nodeB.m_data);
        hkIntVector shiftedA; shiftedA.setShiftRight32<1>(dataA);
        hkIntVector shiftedB; shiftedB.setShiftRight32<1>(dataB);
        hkIntVector leafBitsA; leafBitsA.setShiftLeft32<31>(dataA);
        hkIntVector leafBitsB; leafBitsB.setShiftLeft32<31>(dataB);
        hkVector4ComparisonMask::Mask maskIntA = leafBitsA.equalZeroS32().getMask();
        hkVector4fComparison isIntB = leafBitsB.equalZeroS32();
        int leafMask = 0;
        processAxBs<COMPACT, CM_STD, CM_STD, 0>(nodesB, query, topA, nodeA, shiftedA, maskIntA, topB, nodeB, shiftedB, isIntB, leafMask);
        processAxBs<COMPACT, CM_STD, CM_STD, 1>(nodesB, query, topA, nodeA, shiftedA, maskIntA, topB, nodeB, shiftedB, isIntB, leafMask);
        processAxBs<COMPACT, C_AXB2_LIVE, C_AXB2_DEAD, 2>(nodesB, query, topA, nodeA, shiftedA, maskIntA, topB, nodeB, shiftedB, isIntB, leafMask);
        processAxBs<COMPACT, CM_STD, CM_STD, 3>(nodesB, query, topA, nodeA, shiftedA, maskIntA, topB, nodeB, shiftedB, isIntB, leafMask);
        processBxAs<CM_STD, 0>(topA, query, leafMask, nodesA, shiftedA, nodeB, shiftedB);
        processBxAs<CM_STD, 1>(topA, query, leafMask, nodesA, shiftedA, nodeB, shiftedB);
        processBxAs<C_BXA2, 2>(topA, query, leafMask, nodesA, shiftedA, nodeB, shiftedB);
        processBxAs<CM_STD, 3>(topA, query, leafMask, nodesA, shiftedA, nodeB, shiftedB);
    }

    template <typename COMPACT>
    void treeOverlaps(
        const hkcdSimdTree& treeA, const hkcdSimdTree& treeB,
        hkcdSimdTree::PairCollector* collector, unsigned int rootA, unsigned int rootB);

    template <>
    void treeOverlaps<CompactAndCount_GenericSimd>(
        const hkcdSimdTree& treeA, const hkcdSimdTree& treeB,
        hkcdSimdTree::PairCollector* collector, unsigned int rootA, unsigned int rootB)
    {
        typedef CompactAndCount_GenericSimd COMPACT;
        BufferedQuery query(collector);
        const hkcdSimdTree::Node* nodesA = treeA.m_nodes.begin();
        unsigned int binaryStackBuffers[2][512];
        binaryStackBuffers[0][511] = 0xcf213844u;
        binaryStackBuffers[1][511] = 0xcf213844u;
        unsigned int* topA = binaryStackBuffers[0];
        unsigned int* topB = binaryStackBuffers[1];

        if (&treeA == &treeB && rootA == rootB) {
            unsigned int unaryStackBuffer[256];
            unaryStackBuffer[255] = 0xcf213844u;
            unsigned int* sameTop = unaryStackBuffer;
            *sameTop++ = rootA;
            do {
                const hkcdSimdTree::Node& node = nodesA[*--sameTop];
                processAA<COMPACT>(nodesA, node, sameTop, topA, topB, query);
                query.flushIfNeeded();
                while (topA > binaryStackBuffers[0]) {
                    const hkcdSimdTree::Node& nodeA = nodesA[*--topA];
                    const hkcdSimdTree::Node& nodeB = nodesA[*--topB];
                    processAB<COMPACT, CM_PNP1, CM_STD, CM_STD>(nodesA, nodeA, topA, nodesA, nodeB, topB, query);
                    query.flushIfNeeded();
                }
            } while (sameTop > unaryStackBuffer);
            if (unaryStackBuffer[255] != 0xcf213844u) { HK_SIMDTREE_ERROR(0xca3f6c0f, "Stack overflow", 0x17b); }
        } else {
            const hkcdSimdTree::Node* nodesB = treeB.m_nodes.begin();
            binaryStackBuffers[0][0] = rootA;
            binaryStackBuffers[1][0] = rootB;
            topA = binaryStackBuffers[0] + 1;
            topB = binaryStackBuffers[1] + 1;
            do {
                const hkcdSimdTree::Node& nodeA = nodesA[*--topA];
                const hkcdSimdTree::Node& nodeB = nodesB[*--topB];
                processAB<COMPACT, CM_STD, CM_STAGE1_COPY, CM_PNP1>(nodesA, nodeA, topA, nodesB, nodeB, topB, query);
                query.flushIfNeeded();
            } while (topA > binaryStackBuffers[0]);
        }
        // Q14: explicit guard temporaries for symbol count alignment.
        const hkUint32 sentinelA = binaryStackBuffers[0][511];
        const bool overflowA = (sentinelA != 0xcf213844u);
        if (overflowA) { HK_SIMDTREE_ERROR(0xca3f6c0f, "Stack overflow", 0x192); }
        const hkUint32 sentinelB = binaryStackBuffers[1][511];
        const bool overflowB = (sentinelB != 0xcf213844u);
        if (overflowB) { HK_SIMDTREE_ERROR(0xca3f6c0f, "Stack overflow", 0x193); }
    }
}
