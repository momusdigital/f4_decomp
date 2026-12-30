// Functions of directx/feb10/audio/oapipeline/source/core/oapmatrixmix in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b077cc  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:2840
namespace ns_OAPIPELINE_MatrixMixFromInt16GeneralSafe {
// OAPIPELINE::MatrixMixFromInt16GeneralSafe (xapobase:oapmatrixmix.obj)
// src: Skyrim TESV.map (name); kit symbol map (decorated name); layout inferred from the listing.
typedef unsigned __int64 UINT64;
typedef unsigned int UINT32;
typedef int BOOL;

namespace OAPIPELINE
{
#pragma pack(push, 4)
    struct SMatrixMixParameters
    {
        const void* pInput;          // 0x00
        float* pOutput;              // 0x08
        const float* pLevelMatrix;   // 0x10
        const float* pDeltaMatrix;   // 0x18
        UINT32 uReserved;            // 0x20
        UINT64 uInputSampleCount;    // 0x24
        UINT64 uInputChannelCount;   // 0x2c
        UINT64 uOutputChannelCount;  // 0x34
        BOOL bAccumulate;            // 0x3c
        BOOL bSingleChannel;         // 0x40
    };
#pragma pack(pop)

    void MatrixMixFromInt16GeneralSafe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
    {
        const short* __restrict pInput = (const short*)pMatrixMixParameters->pInput;
        float* __restrict pOutput = pMatrixMixParameters->pOutput;
        const UINT64 sampleCount = pMatrixMixParameters->uInputSampleCount;
        UINT64 inChannels = pMatrixMixParameters->uInputChannelCount;
        UINT64 outChannels = pMatrixMixParameters->uOutputChannelCount;
        if (pMatrixMixParameters->bSingleChannel)
        {
            outChannels = 1;
            inChannels = 1;
        }
        const float* pDelta = pMatrixMixParameters->pDeltaMatrix;
        const BOOL bAccumulate = pMatrixMixParameters->bAccumulate;

        if (pDelta == 0)
        {
            for (UINT64 frame = 0; frame < sampleCount / inChannels; frame++)
            {
                const float* pLevel = pMatrixMixParameters->pLevelMatrix;
                for (UINT64 out = 0; out < outChannels; out++)
                {
                    float sum = (float)pInput[0] * *pLevel++ * (1.0f / 32768.0f);
                    for (UINT64 in = 1; in < inChannels; in++)
                    {
                        sum += (float)pInput[in] * *pLevel++ * (1.0f / 32768.0f);
                    }
                    if (bAccumulate)
                    {
                        pOutput[out] += sum;
                    }
                    else
                    {
                        pOutput[out] = sum;
                    }
                }
                pInput += inChannels;
                pOutput += outChannels;
            }
        }
        else
        {
            for (UINT64 frame = 0; frame < sampleCount / inChannels; frame++)
            {
                const float* pLevel = pMatrixMixParameters->pLevelMatrix;
                const float* pStep = pDelta;
                for (UINT64 out = 0; out < outChannels; out++)
                {
                    float sum = ((float)frame * *pStep++ + *pLevel++) * (float)pInput[0] * (1.0f / 32768.0f);
                    for (UINT64 in = 1; in < inChannels; in++)
                    {
                        sum += ((float)frame * *pStep++ + *pLevel++) * (float)pInput[in] * (1.0f / 32768.0f);
                    }
                    if (bAccumulate)
                    {
                        pOutput[out] += sum;
                    }
                    else
                    {
                        pOutput[out] = sum;
                    }
                }
                pInput += inChannels;
                pOutput += outChannels;
            }
        }
    }
}
}   // namespace ns_OAPIPELINE_MatrixMixFromInt16GeneralSafe

// @f4 0x141b0937c  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:334
namespace ns_OAPIPELINE_MatrixMixFromFl32GeneralSafe {
namespace OAPIPELINE {

enum EAudioFormat {};

#pragma pack(push, 4)
struct SMatrixMixParameters
{
    const void* pvSrc;
    float* pfl32Dst;
    const float* pfl32MatrixCoefficients;
    const float* pfl32RampCoefficients;
    EAudioFormat nSrcFormatType;
    unsigned __int64 uSrcSampleCount;
    unsigned __int64 uSrcChannelCount;
    unsigned __int64 uDstChannelCount;
    int fMixWithDestination;
    int fScalarMatrix;
};
#pragma pack(pop)

// src: PC_PDB_2019 0x141b0937c; Skyrim TESV.map (xapobase:oapmatrixmix.obj)
void MatrixMixFromFl32GeneralSafe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const float* __restrict pfl32Src = static_cast<const float*>(pMatrixMixParameters->pvSrc);
    float* __restrict pfl32Dst = pMatrixMixParameters->pfl32Dst;
    const unsigned __int64 uSrcSampleCount = pMatrixMixParameters->uSrcSampleCount;
    unsigned __int64 uSrcChannelCount = pMatrixMixParameters->uSrcChannelCount;
    unsigned __int64 uDstChannelCount = pMatrixMixParameters->uDstChannelCount;
    if (pMatrixMixParameters->fScalarMatrix)
    {
        uDstChannelCount = 1;
        uSrcChannelCount = 1;
    }
    const float* pfl32Ramp = pMatrixMixParameters->pfl32RampCoefficients;
    const int fMixWithDestination = pMatrixMixParameters->fMixWithDestination;

    if (pfl32Ramp == 0)
    {
        for (unsigned __int64 frame = 0; frame < uSrcSampleCount / uSrcChannelCount; frame++)
        {
            const float* pfl32Matrix = pMatrixMixParameters->pfl32MatrixCoefficients;
            for (unsigned __int64 out = 0; out < uDstChannelCount; out++)
            {
                float sum = pfl32Src[0] * *pfl32Matrix++;
                for (unsigned __int64 in = 1; in < uSrcChannelCount; in++)
                {
                    sum += pfl32Src[in] * *pfl32Matrix++;
                }
                if (fMixWithDestination)
                {
                    pfl32Dst[out] += sum;
                }
                else
                {
                    pfl32Dst[out] = sum;
                }
            }
            pfl32Src += uSrcChannelCount;
            pfl32Dst += uDstChannelCount;
        }
    }
    else
    {
        for (unsigned __int64 frame = 0; frame < uSrcSampleCount / uSrcChannelCount; frame++)
        {
            const float* pfl32Matrix = pMatrixMixParameters->pfl32MatrixCoefficients;
            const float* pfl32Step = pfl32Ramp;
            for (unsigned __int64 out = 0; out < uDstChannelCount; out++)
            {
                float coeff = (float)frame * *pfl32Step++;
                float sum = (coeff + *pfl32Matrix++) * pfl32Src[0];
                for (unsigned __int64 in = 1; in < uSrcChannelCount; in++)
                {
                    sum += ((float)frame * *pfl32Step++ + *pfl32Matrix++) * pfl32Src[in];
                }
                if (fMixWithDestination)
                {
                    pfl32Dst[out] += sum;
                }
                else
                {
                    pfl32Dst[out] = sum;
                }
            }
            pfl32Src += uSrcChannelCount;
            pfl32Dst += uDstChannelCount;
        }
    }
}

} // namespace OAPIPELINE
}   // namespace ns_OAPIPELINE_MatrixMixFromFl32GeneralSafe

// @f4 0x141b09a54  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:117
namespace ns_OAPIPELINE_GetOptimalMatrixMixFunction {
namespace OAPIPELINE
{
    struct SMatrixMixParameters;

    void MatrixMixFromFl32MonoTo5Point1Safe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromFl32StereoTo5Point1Safe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromFl325Point1ToStereoSafe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromFl32QuadTo5Point1Safe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromFl32GeneralSafe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromFl32DiagonalSafe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromInt16MonoTo5Point1Safe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromInt16StereoTo5Point1Safe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromInt165Point1ToStereoSafe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromInt16QuadTo5Point1Safe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromInt16GeneralSafe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromInt16DiagonalSafe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromIntGeneralSafe(const SMatrixMixParameters* __restrict params);
}

typedef void (*MatrixMixFunction)(const OAPIPELINE::SMatrixMixParameters* __restrict params);

// Mix of one input channel into two output channels, for float and for 16 bit input.
void OAPIPELINE_MatrixMixFromFl32MonoToStereoSafe(const OAPIPELINE::SMatrixMixParameters* __restrict params);
void OAPIPELINE_MatrixMixFromInt16MonoToStereoSafe(const OAPIPELINE::SMatrixMixParameters* __restrict params);

// Sample formats of the matrix mixer input.
enum MatrixMixInputFormat
{
    kInputUnsigned8 = 0,
    kInputInt16 = 1,
    kInputInt20Packed = 2,
    kInputInt24Packed = 3,
    kInputInt20In32 = 4,
    kInputInt24In32 = 5,
    kInputInt32 = 6,
    kInputFloat32 = 7
};

// Chooses the mixing function for an input format and a pair of channel counts, null for an unknown format.
// Bit 1 of the flags asks for the diagonal mix, which exists for up to six channels.
MatrixMixFunction OAPIPELINE_GetOptimalMatrixMixFunction(MatrixMixInputFormat nSrcFormatType, size_t uSrcChannelCount, size_t uDstChannelCount, unsigned int u32HintFlags)
{
    MatrixMixFunction mixFunction = 0;
    switch (nSrcFormatType)
    {
    case kInputFloat32:
        if (uSrcChannelCount == 1 && uDstChannelCount == 2)
        {
            mixFunction = OAPIPELINE_MatrixMixFromFl32MonoToStereoSafe;
        }
        else if (uSrcChannelCount == 1 && uDstChannelCount == 6)
        {
            mixFunction = OAPIPELINE::MatrixMixFromFl32MonoTo5Point1Safe;
        }
        else if (uSrcChannelCount == 2 && uDstChannelCount == 6)
        {
            mixFunction = OAPIPELINE::MatrixMixFromFl32StereoTo5Point1Safe;
        }
        else if (uSrcChannelCount == 6 && uDstChannelCount == 2)
        {
            mixFunction = OAPIPELINE::MatrixMixFromFl325Point1ToStereoSafe;
        }
        else if (uSrcChannelCount == 4 && uDstChannelCount == 6)
        {
            mixFunction = OAPIPELINE::MatrixMixFromFl32QuadTo5Point1Safe;
        }
        else if ((u32HintFlags & 2) != 0)
        {
            mixFunction = uSrcChannelCount <= 6 ? OAPIPELINE::MatrixMixFromFl32DiagonalSafe : OAPIPELINE::MatrixMixFromFl32GeneralSafe;
        }
        else
        {
            mixFunction = OAPIPELINE::MatrixMixFromFl32GeneralSafe;
        }
        break;
    case kInputInt16:
        if (uSrcChannelCount == 1 && uDstChannelCount == 2)
        {
            mixFunction = OAPIPELINE_MatrixMixFromInt16MonoToStereoSafe;
        }
        else if (uSrcChannelCount == 1 && uDstChannelCount == 6)
        {
            mixFunction = OAPIPELINE::MatrixMixFromInt16MonoTo5Point1Safe;
        }
        else if (uSrcChannelCount == 2 && uDstChannelCount == 6)
        {
            mixFunction = OAPIPELINE::MatrixMixFromInt16StereoTo5Point1Safe;
        }
        else if (uSrcChannelCount == 6 && uDstChannelCount == 2)
        {
            mixFunction = OAPIPELINE::MatrixMixFromInt165Point1ToStereoSafe;
        }
        else if (uSrcChannelCount == 4 && uDstChannelCount == 6)
        {
            mixFunction = OAPIPELINE::MatrixMixFromInt16QuadTo5Point1Safe;
        }
        else if ((u32HintFlags & 2) != 0)
        {
            mixFunction = uSrcChannelCount <= 6 ? OAPIPELINE::MatrixMixFromInt16DiagonalSafe : OAPIPELINE::MatrixMixFromInt16GeneralSafe;
        }
        else
        {
            mixFunction = OAPIPELINE::MatrixMixFromInt16GeneralSafe;
        }
        break;
    case kInputUnsigned8:
    case kInputInt20Packed:
    case kInputInt24Packed:
    case kInputInt20In32:
    case kInputInt24In32:
    case kInputInt32:
        mixFunction = OAPIPELINE::MatrixMixFromIntGeneralSafe;
        break;
    }
    return mixFunction;
}
}   // namespace ns_OAPIPELINE_GetOptimalMatrixMixFunction
