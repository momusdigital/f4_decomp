// Functions of Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpDynamicCompoundShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141525e70  Havok/common/base/algorithm/sort/hkSort.inl:155
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkAlgorithm_explicitStackQuickSort_ushort_hkcdDynamicTree_Tree_hknpDynamicCompoundShape {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpDynamicCompoundShape

extern "C" const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0;

namespace hkcdDynamicTree {

struct DynamicStorage16;

struct Codec32 {
    hkVector4 m_min;
    __m128i m_packedMax;

    void getAabb(hkAabb& bounds) const
    {
        // The upper lane stores node metadata rather than a bound.
        const __m128i maxXYZ = _mm_srli_si128(_mm_slli_si128(m_packedMax, 4), 4);
        bounds.m_max.m_quad = _mm_castsi128_ps(maxXYZ);
        bounds.m_min = m_min;
    }
};

template <typename Storage>
struct Tree {
    struct SAHBin {
        struct Sorter {
            int m_axis;
            const hkArrayBase<Codec32>* m_nodes;

            bool operator()(hkUint16 lhs, hkUint16 rhs) const
            {
                hkAabb lhsBounds;
                hkAabb rhsBounds;
                (*m_nodes)[lhs].getAabb(lhsBounds);
                (*m_nodes)[rhs].getAabb(rhsBounds);
                hkVector4 lhsCenter;
                hkVector4 rhsCenter;
                lhsBounds.getCenter2(lhsCenter);
                rhsBounds.getCenter2(rhsCenter);
                const hkSimdFloat32 half = hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
                lhsCenter.mul(half);
                rhsCenter.mul(half);
                return lhsCenter.getComponent(m_axis).isLess(rhsCenter.getComponent(m_axis)) != 0;
            }
        };
    };
};

} // namespace hkcdDynamicTree

namespace hkAlgorithm {

template <typename T, typename Compare>
void _explicitStackQuickSort(T* values, int count, Compare less);

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin::Sorter NodeSorter;

// src: PC_PDB_2019 0x141525e70
template <>
void _explicitStackQuickSort<hkUint16, NodeSorter>(hkUint16* values, int count, NodeSorter less)
{
    if (count <= 1) {
        return;
    }

    hkUint16* firstStack[64];
    hkUint16* lastStack[64];
    int depth = 0;
    firstStack[depth] = values;
    lastStack[depth] = values + (count - 1);

    do {
        hkUint16* first = firstStack[depth];
        hkUint16* last = lastStack[depth];
        for (;;) {
            hkUint16* left = first;
            hkUint16* right = last;
            const hkUint16 pivot = first[(last - first) >> 1];

            do {
                while (less(*left, pivot)) {
                    ++left;
                }
                while (less(pivot, *right)) {
                    --right;
                }
                if (right < left) {
                    break;
                }
                if (right != left) {
                    const hkUint16 saved = *right;
                    *right = *left;
                    *left = saved;
                }
                --right;
                ++left;
            } while (left <= right);

            // Defer the larger partition and sort the smaller one immediately.
            if (first < right) {
                if (left < last) {
                    const ptrdiff_t leftLength = right - first;
                    const ptrdiff_t rightLength = last - left;
                    if (rightLength > leftLength) {
                        firstStack[depth] = left;
                        lastStack[depth] = last;
                        ++depth;
                        last = right;
                        continue;
                    } else {
                        firstStack[depth] = first;
                        lastStack[depth] = right;
                        ++depth;
                        first = left;
                        continue;
                    }
                }
                last = right;
            } else if (left < last) {
                first = left;
            } else {
                break;
            }
        }
    } while (--depth >= 0);
}

} // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_explicitStackQuickSort_ushort_hkcdDynamicTree_Tree_hknpDynamicCompoundShape
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141528fc0  Havok/common/base/algorithm/sort/hkSort.inl:244
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkAlgorithm_explicitStackQuickSort_ushort_hkcdDynamicTree_Tree_hknpDynamicCompoundShape_2 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpDynamicCompoundShape
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

namespace hkcdDynamicTree
{
struct DynamicStorage16
{
    struct Node
    {
        hkVector4 m_min;
        __m128i m_maxAndPayload;

        __forceinline void getAabb(hkAabb& aabb) const
        {
            // The fourth lane is node metadata, not part of the bounds.
            const __m128i maxAndPayload = _mm_load_si128(&m_maxAndPayload);
            aabb.m_max.m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(maxAndPayload, 4), 4));
            aabb.m_min.m_quad = m_min.m_quad;
        }
    };

    hkArray<Node> m_nodes;
};

template <typename Storage>
struct Tree : Storage
{
    struct SAHBin
    {
        struct Sorter
        {
            int m_axis;
            const Tree* m_tree;

            __forceinline bool operator()(hkUint16 first, hkUint16 second) const
            {
                hkAabb firstAabb;
                hkVector4f firstCenter;
                hkAabb secondAabb;
                hkVector4f secondCenter;
                m_tree->m_nodes[first].getAabb(firstAabb);
                m_tree->m_nodes[second].getAabb(secondAabb);
                firstAabb.getCenter(firstCenter);
                secondAabb.getCenter(secondCenter);
                return firstCenter.getComponent(m_axis).isLess(secondCenter.getComponent(m_axis));
            }
        };
    };
};
}

namespace hkAlgorithm
{
template <typename T, typename Compare>
__forceinline void _explicitStackQuickSort(T* values, int count, Compare less)
{
    if (count <= 1) {
        return;
    }

    T* firstStack[64];
    T* lastStack[64];
    int depth = 0;
    firstStack[depth] = values;
    lastStack[depth] = values + (count - 1);

    do {
        T* first = firstStack[depth];
        T* last = lastStack[depth];
        for (;;) {
            T* left = first;
            T* right = last;
            const T pivot = first[(last - first) >> 1];

            do {
                while (less(*left, pivot)) {
                    ++left;
                }
                while (less(pivot, *right)) {
                    --right;
                }
                if (right < left) {
                    break;
                }
                if (right != left) {
                    const T leftValue = *left;
                    const T rightValue = *right;
                    *right = leftValue;
                    *left = rightValue;
                }
                --right;
                ++left;
            } while (left <= right);

            // Defer the larger partition and sort the smaller one immediately.
            if (first < right) {
                if (left < last) {
                    const ptrdiff_t leftLength = right - first;
                    const ptrdiff_t rightLength = last - left;
                    if (rightLength > leftLength) {
                        firstStack[depth] = left;
                        lastStack[depth] = last;
                        ++depth;
                        last = right;
                        continue;
                    } else {
                        firstStack[depth] = first;
                        lastStack[depth] = right;
                        ++depth;
                        first = left;
                        continue;
                    }
                }
                last = right;
            } else if (left < last) {
                first = left;
            } else {
                break;
            }
        }
    } while (--depth >= 0);
}

template <typename T, typename Compare>
void explicitStackQuickSort(T* values, int count, Compare less);

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin::Sorter NodeSorter;

// src: reasoned name, from the decorated specialization at 0x141528fc0
template <>
void explicitStackQuickSort(hkUint16* base, int numMem, NodeSorter cmpLess)
{
    _explicitStackQuickSort(base, numMem, cmpLess);
}
}
}   // namespace ns_hkAlgorithm_explicitStackQuickSort_ushort_hkcdDynamicTree_Tree_hknpDynamicCompoundShape_2
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
