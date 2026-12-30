// Functions of gamebryo/corelibs/nimain/NiCompUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include "types/NiCompUtility.h"

// @f4 0x1429720f0  gamebryo/corelibs/nimain/NiCompUtility.cpp:55

// src: PC_PDB_2019 0x1429720f0
void NiCompUtility::DecompressFloatArray(short const* psSrcArray,
    unsigned int uiSrcCount, float fOffset, float fHalfRange,
    float* pfDestArray, unsigned int uiDestCount)
{
    float fScale = fHalfRange * (1.0f / 32767.0f);
    for (unsigned int i = 0; i < uiDestCount; ++i)
        pfDestArray[i] = (float)psSrcArray[i] * fScale + fOffset;
}

// @f4 0x142972200  gamebryo/corelibs/nimain/NiCompUtility.cpp:68
// NiCompUtility::GetMinMax  // src: PDB 1.10.155
void NiCompUtility_GetMinMax(const float* pfArray, int uiCount, float* fMin, float* fMax)
{
    unsigned int uiProcessed = 0;
    *fMin = FLT_MAX;
    const float* pfBase = pfArray;
    *fMax = -FLT_MAX;
    unsigned long long ullOffset = uiProcessed;

    if (uiCount >= 4)
    {
        const float* pfBlock = pfArray + 2;
        unsigned int uiBlocks = ((unsigned int)(uiCount - 4) >> 2) + 1;
        size_t uiRemaining = uiBlocks;
        uiProcessed = 4 * uiBlocks;
        ullOffset = 4ULL * uiBlocks;

        do
        {
            if (!(pfBlock[-2] >= *fMin)) *fMin = pfBlock[-2];
            if (pfBlock[-2] > *fMax) *fMax = pfBlock[-2];
            if (!(pfBlock[-1] >= *fMin)) *fMin = pfBlock[-1];
            if (pfBlock[-1] > *fMax) *fMax = pfBlock[-1];
            if (!(pfBlock[0] >= *fMin)) *fMin = pfBlock[0];
            if (pfBlock[0] > *fMax) *fMax = pfBlock[0];
            if (!(pfBlock[1] >= *fMin)) *fMin = pfBlock[1];
            if (pfBlock[1] > *fMax) *fMax = pfBlock[1];
            pfBlock += 4;
            --uiRemaining;
        } while (uiRemaining != 0);
    }

    if (uiProcessed < (unsigned int)uiCount)
    {
        const float* pfTail = pfBase + ullOffset;
        unsigned int uiTail = (unsigned int)uiCount - uiProcessed;
        size_t uiTailCount = uiTail;
        do
        {
            if (!(*pfTail >= *fMin)) *fMin = *pfTail;
            if (*pfTail > *fMax) *fMax = *pfTail;
            ++pfTail;
            --uiTailCount;
        } while (uiTailCount != 0);
    }
}
