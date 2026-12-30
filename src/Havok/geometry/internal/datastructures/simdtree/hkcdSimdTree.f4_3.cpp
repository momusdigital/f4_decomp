// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdSimdTree.h"

// @f4 0x141838820  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1095
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree

extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
extern const int masks[4];


// src: PC_PDB_2019 0x141838820
void hkcdSimdTree::runDiagnostics()
{
    hkIntVector values;
    values.set(1, 2, 3, 4);
    for (int type = 0; type < 16; ++type) {
        const int mask = type & 15;
        hkVector4fComparison comp;
        comp.set(static_cast<hkVector4ComparisonMask::Mask>(mask));

        hkIntVector compactedValues = values;
        hkVector4f sortKeys = hkVector4f::getConstant<HK_QUADREAL_8421>();
        sortKeys.zeroIfFalse(comp);
        {
            hkVector4f low, high, otherValues;
            hkIntVector otherIndices;
            low.setPermutation<hkVectorPermutation::XXZZ>(sortKeys);
            high.setPermutation<hkVectorPermutation::YYWW>(sortKeys);
            const hkVector4fComparison swap = low.less(high);
            otherIndices.setPermutation<hkVectorPermutation::YXWZ>(compactedValues);
            otherValues.setPermutation<hkVectorPermutation::YXWZ>(sortKeys);
            sortKeys.setSelect(swap, otherValues, sortKeys);
            compactedValues.setSelect(swap, otherIndices, compactedValues);
        }
        {
            hkVector4f low, high, otherValues;
            hkIntVector otherIndices;
            low.setPermutation<hkVectorPermutation::XYXY>(sortKeys);
            high.setPermutation<hkVectorPermutation::ZWZW>(sortKeys);
            const hkVector4fComparison swap = low.less(high);
            otherIndices.setPermutation<hkVectorPermutation::ZWXY>(compactedValues);
            otherValues.setPermutation<hkVectorPermutation::ZWXY>(sortKeys);
            sortKeys.setSelect(swap, otherValues, sortKeys);
            compactedValues.setSelect(swap, otherIndices, compactedValues);
        }
        {
            hkVector4f low, high;
            hkIntVector otherIndices;
            low.setPermutation<hkVectorPermutation::XYYW>(sortKeys);
            high.setPermutation<hkVectorPermutation::XZZW>(sortKeys);
            const hkVector4fComparison swap = low.less(high);
            otherIndices.setPermutation<hkVectorPermutation::XZYW>(compactedValues);
            compactedValues.setSelect(swap, otherIndices, compactedValues);
        }
        const int numBits = hkcdSimdTreeUtils_Tables_g_maskToBitCount[comp.getMask()];
        int numBitsCheck = 0;
        for (int temp = mask; temp; temp >>= 1) {
            if (temp & 1)
                ++numBitsCheck;
        }
        if (numBits != numBitsCheck) {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Invalid bit count";
            if (hkError::messageError(0x516d29ff, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", 1116))
                __debugbreak();
        }
        int j = 0;
        for (int lane = 0; lane < 4; ++lane) {
            if (mask & masks[lane]) {
                const int index = compactedValues.m_quad.m128i_i32[j++];
                if (values.m_quad.m128i_i32[lane] != index) {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Invalid element";
                    if (hkError::messageError(0x51ad29ff, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", 1125))
                        __debugbreak();
                }
            }
        }
        if (j != numBits) {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unmatched elements and bit count";
            if (hkError::messageError(0x54ad29ff, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", 1130))
                __debugbreak();
        }
    }
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
