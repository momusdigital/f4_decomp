// Functions of gamebryo/corelibs/nimain/NiCompUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142971ef0  gamebryo/corelibs/nimain/NiCompUtility.cpp:24
void* NiMalloc(size_t stSizeInBytes);

class NiCompUtility
{
public:
    class NiCompArray
    {
    public:
        short* m_asArray;
        float m_fOffset;
        float m_fHalfRange;
        unsigned int m_uiNumValues;
    };

    static NiCompArray CompressFloatArray(const float* pfSrcArray, unsigned int uiSrcCount);

protected:
    static void GetMinMax(const float* pfSrcArray, unsigned int uiSrcCount, float& fMin, float& fMax);
};

// src: PC_PDB_2019 0x142971ef0
NiCompUtility::NiCompArray NiCompUtility::CompressFloatArray(const float* pfSrcArray, unsigned int uiSrcCount)
{
    float fMin, fMax;
    GetMinMax(pfSrcArray, uiSrcCount, fMin, fMax);

    float fOffset = (fMin + fMax) * 0.5f;
    float fHalfRange = (fMax - fMin) * 0.5f;

    NiCompArray kArray;
    kArray.m_asArray = (short*)NiMalloc(uiSrcCount * sizeof(short));
    kArray.m_fOffset = fOffset;
    kArray.m_fHalfRange = fHalfRange;
    kArray.m_uiNumValues = uiSrcCount;

    for (unsigned int i = 0; i < uiSrcCount; i++)
    {
        float fValue = (pfSrcArray[i] - fOffset) * (1.0f / fHalfRange) * 32767.0f;
        if (fValue < -32767.0f)
            fValue = -32767.0f;
        else if (fValue > 32767.0f)
            fValue = 32767.0f;
        kArray.m_asArray[i] = (short)fValue;
    }

    return kArray;
}
