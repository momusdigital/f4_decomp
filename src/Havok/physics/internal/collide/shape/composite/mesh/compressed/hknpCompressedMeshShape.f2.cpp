// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415bced0  Havok/common/base/algorithm/sort/hkSort.inl:92
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PC_PDB_2019 0x1415bced0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct InternalEdgeSortingStruct
{
	unsigned int m_edge;
	float m_value;

	bool operator<(const InternalEdgeSortingStruct& other) const
	{
		return m_value < other.m_value;
	}
};

namespace hkAlgorithm
{
	template<typename T>
	struct less
	{
		// hk2014_1_0_r1/Source/Common/Base/Algorithm/Sort/hkSort.h:73
		inline unsigned int operator()(const T& a, const T& b) const
		{
			return a < b;
		}
	};
}

// hk2014_1_0_r1/Source/Common/Base/Algorithm/Sort/hkSort.inl:91
void hkAlgorithm_quickSortRecursive_InternalEdgeSortingStruct(
	InternalEdgeSortingStruct* pArr,
	int d,
	int h,
	hkAlgorithm::less<InternalEdgeSortingStruct> cmpLess)
{
	int i, j;
	__declspec(align(16)) InternalEdgeSortingStruct str;
begin:
	i = h;
	j = d;

	str = pArr[(d + h) >> 1];

	do
	{
		while (cmpLess(pArr[j], str))
		{
			j++;
		}
		while (cmpLess(str, pArr[i]))
		{
			i--;
		}

		if (i >= j)
		{
			if (i != j)
			{
				__declspec(align(16)) InternalEdgeSortingStruct zal;
				InternalEdgeSortingStruct& pi = pArr[i];
				InternalEdgeSortingStruct& pj = pArr[j];
				zal = pi;
				pi = pj;
				pj = zal;
			}

			i--;
			j++;
		}
	} while (j <= i);

	if (d < i)
	{
		hkAlgorithm_quickSortRecursive_InternalEdgeSortingStruct(pArr, d, i, cmpLess);
	}

	if (j < h)
	{
		d = j;
		goto begin;
	}
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bcfb0  Havok/common/base/algorithm/sort/hkSort.inl:92
// src: PDB 1.10.155

struct Quad {
    float a;
    float b;
    float score;
};
struct LessQuad {
    __forceinline bool operator()(const Quad& a, const Quad& b) const {
        return a.score < b.score;
    }
};

void quickSortRecursive(Quad* pArr, int d, int h, LessQuad cmpLess) {
    int i, j;
    __declspec(align(16)) Quad str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;
        if (i >= j) {
            if (i != j) {
                Quad& a = pArr[i];
                Quad& b = pArr[j];
                __declspec(align(16)) Quad t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) quickSortRecursive(pArr, d, i, cmpLess);
    if (j < h) { d = j; goto begin; }
}
