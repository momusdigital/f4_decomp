// hkVectorSort::sort<HK_SORT_DESCENDING, hkVector4f, hkIntVector, hkIntVector>  // src: PC_PDB_2019 0x1418619e0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/Vector/hkVectorSort.h and hkVectorSort.inl).
// Sorts the four keys in descending order with a three-stage compare-exchange network and carries the two value
// vectors along with them.
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first
#include "hkPlanarPrelude.h"

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkVectorSort.h (the comparison and the member this file defines);
// a private stand-in until include/ has the struct
struct hkVectorSort
{
    /// Compare two hkIntVector.
    template <hkMathSortDir ORDER>
    static __forceinline hkVector4Comparison vectorCompareT(const hkIntVector& a, const hkIntVector& b) { return (ORDER == HK_SORT_ASCENDING) ? a.compareLessThanS32(b) : b.compareLessThanS32(a); }

    /// Compare two hkVector4.
    template <hkMathSortDir ORDER>
    static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b) { return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a); }

    /// Sort a key and value pair of vectors.
    template <hkMathSortDir ORDER, typename KEYS, typename VALUES0, typename VALUES1>
    static __forceinline void sort(const KEYS& keys, const VALUES0& values0, const VALUES1& values1, KEYS* __restrict keysOut, VALUES0* __restrict values0Out, VALUES1* __restrict values1Out);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkVectorSort.inl
template <hkMathSortDir ORDER, typename KEYS, typename VALUES0, typename VALUES1>
__forceinline void hkVectorSort::sort(const KEYS& keys, const VALUES0& values0, const VALUES1& values1, KEYS* __restrict keysOut, VALUES0* __restrict values0Out, VALUES1* __restrict values1Out)
{
    // Compare exchange [XY,ZW]
    VALUES0 yxwz_v0; yxwz_v0.template setPermutation<hkVectorPermutation::YXWZ>(values0);
    VALUES1 yxwz_v1; yxwz_v1.template setPermutation<hkVectorPermutation::YXWZ>(values1);
    KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
    KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
    KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);

    hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);

    KEYS k1; k1.setSelect(c1, yxwz_k, keys);
    VALUES0 v10; v10.setSelect(c1, yxwz_v0, values0);
    VALUES1 v11; v11.setSelect(c1, yxwz_v1, values1);

    // Compare exchange [XZ,YW]
    VALUES0 zwxy_v0; zwxy_v0.template setPermutation<hkVectorPermutation::ZWXY>(v10);
    VALUES1 zwxy_v1; zwxy_v1.template setPermutation<hkVectorPermutation::ZWXY>(v11);
    KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
    KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
    KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);

    hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);

    KEYS k2; k2.setSelect(c2, zwxy_k, k1);
    VALUES0 v20; v20.setSelect(c2, zwxy_v0, v10);
    VALUES1 v21; v21.setSelect(c2, zwxy_v1, v11);

    // Compare exchange [YZ]
    VALUES0 xzyw_v0; xzyw_v0.template setPermutation<hkVectorPermutation::XZYW>(v20);
    VALUES1 xzyw_v1; xzyw_v1.template setPermutation<hkVectorPermutation::XZYW>(v21);
    KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
    KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
    KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);

    hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);

    KEYS k3; k3.setSelect(c3, xzyw_k, k2);
    VALUES0 v30; v30.setSelect(c3, xzyw_v0, v20);
    VALUES1 v31; v31.setSelect(c3, xzyw_v1, v21);

    // Store results.
    *keysOut = k3;
    *values0Out = v30;
    *values1Out = v31;
}

template void hkVectorSort::sort<HK_SORT_DESCENDING, hkVector4f, hkIntVector, hkIntVector>(const hkVector4f& keys, const hkIntVector& values0, const hkIntVector& values1,
                                                                                         hkVector4f* __restrict keysOut, hkIntVector* __restrict values0Out, hkIntVector* __restrict values1Out);
