// Functions of directx/feb10/audio/oapipeline/source/core/oapmatrixmix in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b05910  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:3673
namespace ns_OAPIPELINE_MatrixMixFromInt16DiagonalSafe {


// src: PC_PDB_2019 and the Microsoft XAPO SDK mixer parameter layout.
// src: PC_PDB_2019 0x141b05910
namespace OAPIPELINE {
// src: PC_PDB_2019 OAPIPELINE::EAudioFormat (values unknown; only the field size is used)
enum EAudioFormat { };
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters layout: size 68, uSrcSampleCount at offset 36 (4-byte packing)
#pragma pack(push, 4)
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters
struct SMatrixMixParameters {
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


void MatrixMixFromInt16DiagonalSafe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const short* src = static_cast<const short*>(pMatrixMixParameters->pvSrc);
    float* dst = pMatrixMixParameters->pfl32Dst;
    const unsigned __int64 samples = pMatrixMixParameters->uSrcSampleCount;
    unsigned __int64 channels = pMatrixMixParameters->uSrcChannelCount;
    if (pMatrixMixParameters->fScalarMatrix) channels = 1;
    float fl32MatrixDiagonal[8];
    float fl32RampDiagonal[8];

    switch (channels) {
    case 1:
        fl32MatrixDiagonal[0] = pMatrixMixParameters->pfl32MatrixCoefficients[0] * (1.0f / 32768.0f);
        if (pMatrixMixParameters->pfl32RampCoefficients) {
            fl32RampDiagonal[0] = pMatrixMixParameters->pfl32RampCoefficients[0] * (1.0f / 32768.0f);
        }
        break;
    case 2:
        fl32MatrixDiagonal[0] = pMatrixMixParameters->pfl32MatrixCoefficients[0] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[1] = pMatrixMixParameters->pfl32MatrixCoefficients[3] * (1.0f / 32768.0f);
        if (pMatrixMixParameters->pfl32RampCoefficients) {
            fl32RampDiagonal[0] = pMatrixMixParameters->pfl32RampCoefficients[0] * (1.0f / 32768.0f);
            fl32RampDiagonal[1] = pMatrixMixParameters->pfl32RampCoefficients[3] * (1.0f / 32768.0f);
        }
        break;
    case 3:
        fl32MatrixDiagonal[0] = pMatrixMixParameters->pfl32MatrixCoefficients[0] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[1] = pMatrixMixParameters->pfl32MatrixCoefficients[4] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[2] = pMatrixMixParameters->pfl32MatrixCoefficients[8] * (1.0f / 32768.0f);
        if (pMatrixMixParameters->pfl32RampCoefficients) {
            fl32RampDiagonal[0] = pMatrixMixParameters->pfl32RampCoefficients[0] * (1.0f / 32768.0f);
            fl32RampDiagonal[1] = pMatrixMixParameters->pfl32RampCoefficients[4] * (1.0f / 32768.0f);
            fl32RampDiagonal[2] = pMatrixMixParameters->pfl32RampCoefficients[8] * (1.0f / 32768.0f);
        }
        break;
    case 4:
        fl32MatrixDiagonal[0] = pMatrixMixParameters->pfl32MatrixCoefficients[0] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[1] = pMatrixMixParameters->pfl32MatrixCoefficients[5] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[2] = pMatrixMixParameters->pfl32MatrixCoefficients[10] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[3] = pMatrixMixParameters->pfl32MatrixCoefficients[15] * (1.0f / 32768.0f);
        if (pMatrixMixParameters->pfl32RampCoefficients) {
            fl32RampDiagonal[0] = pMatrixMixParameters->pfl32RampCoefficients[0] * (1.0f / 32768.0f);
            fl32RampDiagonal[1] = pMatrixMixParameters->pfl32RampCoefficients[5] * (1.0f / 32768.0f);
            fl32RampDiagonal[2] = pMatrixMixParameters->pfl32RampCoefficients[10] * (1.0f / 32768.0f);
            fl32RampDiagonal[3] = pMatrixMixParameters->pfl32RampCoefficients[15] * (1.0f / 32768.0f);
        }
        break;
    case 5:
        fl32MatrixDiagonal[0] = pMatrixMixParameters->pfl32MatrixCoefficients[0] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[1] = pMatrixMixParameters->pfl32MatrixCoefficients[6] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[2] = pMatrixMixParameters->pfl32MatrixCoefficients[12] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[3] = pMatrixMixParameters->pfl32MatrixCoefficients[18] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[4] = pMatrixMixParameters->pfl32MatrixCoefficients[24] * (1.0f / 32768.0f);
        if (pMatrixMixParameters->pfl32RampCoefficients) {
            fl32RampDiagonal[0] = pMatrixMixParameters->pfl32RampCoefficients[0] * (1.0f / 32768.0f);
            fl32RampDiagonal[1] = pMatrixMixParameters->pfl32RampCoefficients[6] * (1.0f / 32768.0f);
            fl32RampDiagonal[2] = pMatrixMixParameters->pfl32RampCoefficients[12] * (1.0f / 32768.0f);
            fl32RampDiagonal[3] = pMatrixMixParameters->pfl32RampCoefficients[18] * (1.0f / 32768.0f);
            fl32RampDiagonal[4] = pMatrixMixParameters->pfl32RampCoefficients[24] * (1.0f / 32768.0f);
        }
        break;
    case 6:
        fl32MatrixDiagonal[0] = pMatrixMixParameters->pfl32MatrixCoefficients[0] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[1] = pMatrixMixParameters->pfl32MatrixCoefficients[7] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[2] = pMatrixMixParameters->pfl32MatrixCoefficients[14] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[3] = pMatrixMixParameters->pfl32MatrixCoefficients[21] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[4] = pMatrixMixParameters->pfl32MatrixCoefficients[28] * (1.0f / 32768.0f);
        fl32MatrixDiagonal[5] = pMatrixMixParameters->pfl32MatrixCoefficients[35] * (1.0f / 32768.0f);
        if (pMatrixMixParameters->pfl32RampCoefficients) {
            fl32RampDiagonal[0] = pMatrixMixParameters->pfl32RampCoefficients[0] * (1.0f / 32768.0f);
            fl32RampDiagonal[1] = pMatrixMixParameters->pfl32RampCoefficients[7] * (1.0f / 32768.0f);
            fl32RampDiagonal[2] = pMatrixMixParameters->pfl32RampCoefficients[14] * (1.0f / 32768.0f);
            fl32RampDiagonal[3] = pMatrixMixParameters->pfl32RampCoefficients[21] * (1.0f / 32768.0f);
            fl32RampDiagonal[4] = pMatrixMixParameters->pfl32RampCoefficients[28] * (1.0f / 32768.0f);
            fl32RampDiagonal[5] = pMatrixMixParameters->pfl32RampCoefficients[35] * (1.0f / 32768.0f);
        }
        break;
    }
    const __int64 mix = pMatrixMixParameters->fMixWithDestination;
    unsigned __int64 channel = 0;
    if (!pMatrixMixParameters->pfl32RampCoefficients) {
        for (unsigned __int64 sample = 0; sample < samples; ++sample) {
            const float factor = fl32MatrixDiagonal[channel];
            const float value = factor * src[sample];
            if (mix)
                dst[sample] += value;
            else
                dst[sample] = value;
            if (++channel >= channels)
                channel = 0;
        }
    } else {
        for (unsigned __int64 sample = 0; sample < samples; ++sample) {
            const float factor = fl32MatrixDiagonal[channel];
            const float value = factor * src[sample];
            fl32MatrixDiagonal[channel] += fl32RampDiagonal[channel];
            if (mix)
                dst[sample] += value;
            else
                dst[sample] = value;
            if (++channel >= channels)
                channel = 0;
        }
    }
}
}
}   // namespace ns_OAPIPELINE_MatrixMixFromInt16DiagonalSafe

// @f4 0x141b05f90  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:3484
namespace ns_OAPIPELINE_MatrixMixFromInt16QuadTo5Point1Safe {


// src: PC_PDB_2019 and the Microsoft XAPO SDK mixer parameter layout.
// Matrix coefficients are grouped by output speaker.
namespace OAPIPELINE {
// src: PC_PDB_2019 OAPIPELINE::EAudioFormat (values unknown; only the field size is used)
enum EAudioFormat { };
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters layout: size 68, uSrcSampleCount at offset 36 (4-byte packing)
#pragma pack(push, 4)
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters
struct SMatrixMixParameters {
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


// src: PC_PDB_2019 0x141b05f90
void MatrixMixFromInt16QuadTo5Point1Safe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const short* src = static_cast<const short*>(pMatrixMixParameters->pvSrc);
    float* dst = pMatrixMixParameters->pfl32Dst;
    const float* matrix = pMatrixMixParameters->pfl32MatrixCoefficients;
    const unsigned __int64 samples = pMatrixMixParameters->uSrcSampleCount;
    const __int64 mix = pMatrixMixParameters->fMixWithDestination;
    const float scale = 1.0f / 32768.0f;
    float frontLeftToFrontLeft = matrix[0] * scale;
    float frontRightToFrontLeft = matrix[1] * scale;
    float rearLeftToFrontLeft = matrix[2] * scale;
    float rearRightToFrontLeft = matrix[3] * scale;
    float frontLeftToFrontRight = matrix[4] * scale;
    float frontRightToFrontRight = matrix[5] * scale;
    float rearLeftToFrontRight = matrix[6] * scale;
    float rearRightToFrontRight = matrix[7] * scale;
    float frontLeftToCenter = matrix[8] * scale;
    float frontRightToCenter = matrix[9] * scale;
    float rearLeftToCenter = matrix[10] * scale;
    float rearRightToCenter = matrix[11] * scale;
    float frontLeftToLowFrequency = matrix[12] * scale;
    float frontRightToLowFrequency = matrix[13] * scale;
    float rearLeftToLowFrequency = matrix[14] * scale;
    float rearRightToLowFrequency = matrix[15] * scale;
    float frontLeftToRearLeft = matrix[16] * scale;
    float frontRightToRearLeft = matrix[17] * scale;
    float rearLeftToRearLeft = matrix[18] * scale;
    float rearRightToRearLeft = matrix[19] * scale;
    float frontLeftToRearRight = matrix[20] * scale;
    float frontRightToRearRight = matrix[21] * scale;
    float rearLeftToRearRight = matrix[22] * scale;
    float rearRightToRearRight = matrix[23] * scale;

    if (!pMatrixMixParameters->pfl32RampCoefficients) {
        for (unsigned __int64 sample = 0; sample < samples; sample += 4) {
            const float FrontLeft = static_cast<float>(*src++);
            const float FrontRight = static_cast<float>(*src++);
            const float RearLeft = static_cast<float>(*src++);
            const float RearRight = static_cast<float>(*src++);
            if (mix) {
                *dst++ += RearRight * rearRightToFrontLeft + RearLeft * rearLeftToFrontLeft + FrontRight * frontRightToFrontLeft + FrontLeft * frontLeftToFrontLeft;
                *dst++ += RearRight * rearRightToFrontRight + RearLeft * rearLeftToFrontRight + FrontRight * frontRightToFrontRight + FrontLeft * frontLeftToFrontRight;
                *dst++ += RearRight * rearRightToCenter + RearLeft * rearLeftToCenter + FrontRight * frontRightToCenter + FrontLeft * frontLeftToCenter;
                *dst++ += RearRight * rearRightToLowFrequency + RearLeft * rearLeftToLowFrequency + FrontRight * frontRightToLowFrequency + FrontLeft * frontLeftToLowFrequency;
                *dst++ += RearRight * rearRightToRearLeft + RearLeft * rearLeftToRearLeft + FrontRight * frontRightToRearLeft + FrontLeft * frontLeftToRearLeft;
                *dst++ += RearRight * rearRightToRearRight + RearLeft * rearLeftToRearRight + FrontRight * frontRightToRearRight + FrontLeft * frontLeftToRearRight;
            } else {
                *dst++ = RearRight * rearRightToFrontLeft + RearLeft * rearLeftToFrontLeft + FrontRight * frontRightToFrontLeft + FrontLeft * frontLeftToFrontLeft;
                *dst++ = RearRight * rearRightToFrontRight + RearLeft * rearLeftToFrontRight + FrontRight * frontRightToFrontRight + FrontLeft * frontLeftToFrontRight;
                *dst++ = RearRight * rearRightToCenter + RearLeft * rearLeftToCenter + FrontRight * frontRightToCenter + FrontLeft * frontLeftToCenter;
                *dst++ = RearRight * rearRightToLowFrequency + RearLeft * rearLeftToLowFrequency + FrontRight * frontRightToLowFrequency + FrontLeft * frontLeftToLowFrequency;
                *dst++ = RearRight * rearRightToRearLeft + RearLeft * rearLeftToRearLeft + FrontRight * frontRightToRearLeft + FrontLeft * frontLeftToRearLeft;
                *dst++ = RearRight * rearRightToRearRight + RearLeft * rearLeftToRearRight + FrontRight * frontRightToRearRight + FrontLeft * frontLeftToRearRight;
            }
        }
    } else {
        const float* ramp = pMatrixMixParameters->pfl32RampCoefficients;
        const float frontLeftToFrontLeftStep = ramp[0] * scale;
        const float frontRightToFrontLeftStep = ramp[1] * scale;
        const float rearLeftToFrontLeftStep = ramp[2] * scale;
        const float rearRightToFrontLeftStep = ramp[3] * scale;
        const float frontLeftToFrontRightStep = ramp[4] * scale;
        const float frontRightToFrontRightStep = ramp[5] * scale;
        const float rearLeftToFrontRightStep = ramp[6] * scale;
        const float rearRightToFrontRightStep = ramp[7] * scale;
        const float frontLeftToCenterStep = ramp[8] * scale;
        const float frontRightToCenterStep = ramp[9] * scale;
        const float rearLeftToCenterStep = ramp[10] * scale;
        const float rearRightToCenterStep = ramp[11] * scale;
        const float frontLeftToLowFrequencyStep = ramp[12] * scale;
        const float frontRightToLowFrequencyStep = ramp[13] * scale;
        const float rearLeftToLowFrequencyStep = ramp[14] * scale;
        const float rearRightToLowFrequencyStep = ramp[15] * scale;
        const float frontLeftToRearLeftStep = ramp[16] * scale;
        const float frontRightToRearLeftStep = ramp[17] * scale;
        const float rearLeftToRearLeftStep = ramp[18] * scale;
        const float rearRightToRearLeftStep = ramp[19] * scale;
        const float frontLeftToRearRightStep = ramp[20] * scale;
        const float frontRightToRearRightStep = ramp[21] * scale;
        const float rearLeftToRearRightStep = ramp[22] * scale;
        const float rearRightToRearRightStep = ramp[23] * scale;
        for (unsigned __int64 sample = 0; sample < samples; sample += 4) {
            const float FrontLeft = static_cast<float>(*src++);
            const float FrontRight = static_cast<float>(*src++);
            const float RearLeft = static_cast<float>(*src++);
            const float RearRight = static_cast<float>(*src++);
            if (mix) {
                *dst++ += RearRight * rearRightToFrontLeft + RearLeft * rearLeftToFrontLeft + FrontRight * frontRightToFrontLeft + FrontLeft * frontLeftToFrontLeft;
                *dst++ += RearRight * rearRightToFrontRight + RearLeft * rearLeftToFrontRight + FrontRight * frontRightToFrontRight + FrontLeft * frontLeftToFrontRight;
                *dst++ += RearRight * rearRightToCenter + RearLeft * rearLeftToCenter + FrontRight * frontRightToCenter + FrontLeft * frontLeftToCenter;
                *dst++ += RearRight * rearRightToLowFrequency + RearLeft * rearLeftToLowFrequency + FrontRight * frontRightToLowFrequency + FrontLeft * frontLeftToLowFrequency;
                *dst++ += RearRight * rearRightToRearLeft + RearLeft * rearLeftToRearLeft + FrontRight * frontRightToRearLeft + FrontLeft * frontLeftToRearLeft;
                *dst++ += RearRight * rearRightToRearRight + RearLeft * rearLeftToRearRight + FrontRight * frontRightToRearRight + FrontLeft * frontLeftToRearRight;
            } else {
                *dst++ = RearRight * rearRightToFrontLeft + RearLeft * rearLeftToFrontLeft + FrontRight * frontRightToFrontLeft + FrontLeft * frontLeftToFrontLeft;
                *dst++ = RearRight * rearRightToFrontRight + RearLeft * rearLeftToFrontRight + FrontRight * frontRightToFrontRight + FrontLeft * frontLeftToFrontRight;
                *dst++ = RearRight * rearRightToCenter + RearLeft * rearLeftToCenter + FrontRight * frontRightToCenter + FrontLeft * frontLeftToCenter;
                *dst++ = RearRight * rearRightToLowFrequency + RearLeft * rearLeftToLowFrequency + FrontRight * frontRightToLowFrequency + FrontLeft * frontLeftToLowFrequency;
                *dst++ = RearRight * rearRightToRearLeft + RearLeft * rearLeftToRearLeft + FrontRight * frontRightToRearLeft + FrontLeft * frontLeftToRearLeft;
                *dst++ = RearRight * rearRightToRearRight + RearLeft * rearLeftToRearRight + FrontRight * frontRightToRearRight + FrontLeft * frontLeftToRearRight;
            }
            frontLeftToFrontLeft += frontLeftToFrontLeftStep;
            frontRightToFrontLeft += frontRightToFrontLeftStep;
            rearLeftToFrontLeft += rearLeftToFrontLeftStep;
            rearRightToFrontLeft += rearRightToFrontLeftStep;
            frontLeftToFrontRight += frontLeftToFrontRightStep;
            frontRightToFrontRight += frontRightToFrontRightStep;
            rearLeftToFrontRight += rearLeftToFrontRightStep;
            rearRightToFrontRight += rearRightToFrontRightStep;
            frontLeftToCenter += frontLeftToCenterStep;
            frontRightToCenter += frontRightToCenterStep;
            rearLeftToCenter += rearLeftToCenterStep;
            rearRightToCenter += rearRightToCenterStep;
            frontLeftToLowFrequency += frontLeftToLowFrequencyStep;
            frontRightToLowFrequency += frontRightToLowFrequencyStep;
            rearLeftToLowFrequency += rearLeftToLowFrequencyStep;
            rearRightToLowFrequency += rearRightToLowFrequencyStep;
            frontLeftToRearLeft += frontLeftToRearLeftStep;
            frontRightToRearLeft += frontRightToRearLeftStep;
            rearLeftToRearLeft += rearLeftToRearLeftStep;
            rearRightToRearLeft += rearRightToRearLeftStep;
            frontLeftToRearRight += frontLeftToRearRightStep;
            frontRightToRearRight += frontRightToRearRightStep;
            rearLeftToRearRight += rearLeftToRearRightStep;
            rearRightToRearRight += rearRightToRearRightStep;
        }
    }
}
}
}   // namespace ns_OAPIPELINE_MatrixMixFromInt16QuadTo5Point1Safe

// @f4 0x141b069f0  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:3329
namespace ns_OAPIPELINE_MatrixMixFromInt165Point1ToStereoSafe {
// src: PC_PDB_2019 and the Microsoft XAPO SDK mixer parameter layout.
// The matrix is stored in destination-channel order, six source gains per output.
namespace OAPIPELINE {
// src: PC_PDB_2019 OAPIPELINE::EAudioFormat (values unknown; only the field size is used)
enum EAudioFormat { };
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters layout: size 68, uSrcSampleCount at offset 36 (4-byte packing)
#pragma pack(push, 4)
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters
struct SMatrixMixParameters {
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


// src: PC_PDB_2019 0x141b069f0
void MatrixMixFromInt165Point1ToStereoSafe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const short* src = static_cast<const short*>(pMatrixMixParameters->pvSrc);
    float* dst = pMatrixMixParameters->pfl32Dst;
    const float* matrix = pMatrixMixParameters->pfl32MatrixCoefficients;
    const unsigned __int64 samples = pMatrixMixParameters->uSrcSampleCount;
    const __int64 mix = pMatrixMixParameters->fMixWithDestination;
    const float scale = 1.0f / 32768.0f;
    float w0 = matrix[0] * scale;
    float w1 = matrix[1] * scale;
    float w2 = matrix[2] * scale;
    float w3 = matrix[3] * scale;
    float w4 = matrix[4] * scale;
    float w5 = matrix[5] * scale;
    float w6 = matrix[6] * scale;
    float w7 = matrix[7] * scale;
    float w8 = matrix[8] * scale;
    float w9 = matrix[9] * scale;
    float w10 = matrix[10] * scale;
    float w11 = matrix[11] * scale;
    if (!pMatrixMixParameters->pfl32RampCoefficients) {
        for (unsigned __int64 i = 0; i < samples; i += 6) {
            float frontLeft = static_cast<float>(*src++);
            float frontRight = static_cast<float>(*src++);
            float center = static_cast<float>(*src++);
            float lowFrequency = static_cast<float>(*src++);
            float sideLeft = static_cast<float>(*src++);
            float sideRight = static_cast<float>(*src++);
            if (mix) {
                *dst++ += sideRight * w5 + sideLeft * w4 + lowFrequency * w3 + center * w2 + frontRight * w1 + frontLeft * w0;
                *dst++ += sideRight * w11 + sideLeft * w10 + lowFrequency * w9 + center * w8 + frontRight * w7 + frontLeft * w6;
            } else {
                *dst++ = sideRight * w5 + sideLeft * w4 + lowFrequency * w3 + center * w2 + frontRight * w1 + frontLeft * w0;
                *dst++ = sideRight * w11 + sideLeft * w10 + lowFrequency * w9 + center * w8 + frontRight * w7 + frontLeft * w6;
            }
        }
    } else {
        const float* ramp = pMatrixMixParameters->pfl32RampCoefficients;
        float step0 = ramp[0] * scale;
        float step1 = ramp[1] * scale;
        float step2 = ramp[2] * scale;
        float step3 = ramp[3] * scale;
        float step4 = ramp[4] * scale;
        float step5 = ramp[5] * scale;
        float step6 = ramp[6] * scale;
        float step7 = ramp[7] * scale;
        float step8 = ramp[8] * scale;
        float step9 = ramp[9] * scale;
        float step10 = ramp[10] * scale;
        float step11 = ramp[11] * scale;
        for (unsigned __int64 i = 0; i < samples; i += 6) {
            float frontLeft = static_cast<float>(*src++);
            float frontRight = static_cast<float>(*src++);
            float center = static_cast<float>(*src++);
            float lowFrequency = static_cast<float>(*src++);
            float sideLeft = static_cast<float>(*src++);
            float sideRight = static_cast<float>(*src++);
            if (mix) {
                *dst++ += sideRight * w5 + sideLeft * w4 + lowFrequency * w3 + center * w2 + frontRight * w1 + frontLeft * w0;
                *dst++ += sideRight * w11 + sideLeft * w10 + lowFrequency * w9 + center * w8 + frontRight * w7 + frontLeft * w6;
            } else {
                *dst++ = sideRight * w5 + sideLeft * w4 + lowFrequency * w3 + center * w2 + frontRight * w1 + frontLeft * w0;
                *dst++ = sideRight * w11 + sideLeft * w10 + lowFrequency * w9 + center * w8 + frontRight * w7 + frontLeft * w6;
            }
            w0 += step0;
            w1 += step1;
            w2 += step2;
            w3 += step3;
            w4 += step4;
            w5 += step5;
            w6 += step6;
            w7 += step7;
            w8 += step8;
            w9 += step9;
            w10 += step10;
            w11 += step11;
        }
    }
}
}
}   // namespace ns_OAPIPELINE_MatrixMixFromInt165Point1ToStereoSafe

// @f4 0x141b06ec0  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:3182
namespace ns_OAPIPELINE_MatrixMixFromInt16StereoTo5Point1Safe {
// src: PC_PDB_2019 0x141b06ec0
namespace OAPIPELINE {
// src: PC_PDB_2019 OAPIPELINE::EAudioFormat (values unknown; only the field size is used)
enum EAudioFormat { };
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters layout: size 68, uSrcSampleCount at offset 36 (4-byte packing)
#pragma pack(push, 4)
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters
struct SMatrixMixParameters {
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

void MatrixMixFromInt16StereoTo5Point1Safe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const short* pSrc = (const short*)pMatrixMixParameters->pvSrc; // src: reasoned (int16 stereo source samples, from the function name)
    float* pDst = pMatrixMixParameters->pfl32Dst; // src: reasoned (destination frames, from pfl32Dst)
    const float* m = pMatrixMixParameters->pfl32MatrixCoefficients; // src: reasoned (matrix coefficients; m0..m11 are the scaled copies)
    unsigned __int64 n = pMatrixMixParameters->uSrcSampleCount; // src: reasoned (sample count)
    __int64 mix = pMatrixMixParameters->fMixWithDestination; // src: reasoned (mix flag; the game widens it to 64 bits, movsxd)
    const float s = 1.0f / 32768.0f; // src: reasoned (int16 to float scale, real_38000000)
    float m0 = m[0] * s, m1 = m[1] * s, m2 = m[2] * s, m3 = m[3] * s, m4 = m[4] * s, m5 = m[5] * s;
    float m6 = m[6] * s, m7 = m[7] * s, m8 = m[8] * s, m9 = m[9] * s, m10 = m[10] * s, m11 = m[11] * s;
    if (pMatrixMixParameters->pfl32RampCoefficients == 0) {
        for (unsigned __int64 i = 0; i < n; i += 2) { // src: reasoned (i counts samples, two per stereo frame)
            float L = (float)pSrc[0]; // src: reasoned (left and right samples)
            float R = (float)pSrc[1];
            pSrc += 2;
            if (mix) {
                *pDst++ += L * m0 + R * m1;
                *pDst++ += L * m2 + R * m3;
                *pDst++ += L * m4 + R * m5;
                *pDst++ += L * m6 + R * m7;
                *pDst++ += L * m8 + R * m9;
                *pDst++ += L * m10 + R * m11;
            } else {
                *pDst++ = L * m0 + R * m1;
                *pDst++ = L * m2 + R * m3;
                *pDst++ = L * m4 + R * m5;
                *pDst++ = L * m6 + R * m7;
                *pDst++ = L * m8 + R * m9;
                *pDst++ = L * m10 + R * m11;
            }
        }
    } else {
        const float* r = pMatrixMixParameters->pfl32RampCoefficients; // src: reasoned (ramp steps; d0..d11 are the scaled copies)
        float d0 = r[0] * s, d1 = r[1] * s, d2 = r[2] * s, d3 = r[3] * s, d4 = r[4] * s, d5 = r[5] * s;
        float d6 = r[6] * s, d7 = r[7] * s, d8 = r[8] * s, d9 = r[9] * s, d10 = r[10] * s, d11 = r[11] * s;
        for (unsigned __int64 i = 0; i < n; i += 2) {
            float L = (float)pSrc[0];
            float R = (float)pSrc[1];
            pSrc += 2;
            if (mix) {
                *pDst++ += L * m0 + R * m1;
                *pDst++ += L * m2 + R * m3;
                *pDst++ += L * m4 + R * m5;
                *pDst++ += L * m6 + R * m7;
                *pDst++ += L * m8 + R * m9;
                *pDst++ += L * m10 + R * m11;
            } else {
                *pDst++ = L * m0 + R * m1;
                *pDst++ = L * m2 + R * m3;
                *pDst++ = L * m4 + R * m5;
                *pDst++ = L * m6 + R * m7;
                *pDst++ = L * m8 + R * m9;
                *pDst++ = L * m10 + R * m11;
            }
            m0 += d0; m1 += d1; m2 += d2; m3 += d3; m4 += d4; m5 += d5;
            m6 += d6; m7 += d7; m8 += d8; m9 += d9; m10 += d10; m11 += d11;
        }
    }
}
}
}   // namespace ns_OAPIPELINE_MatrixMixFromInt16StereoTo5Point1Safe

// @f4 0x141b073d0  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:3057
#pragma push_macro("OAPIPELINE_INT16_SCALE")
namespace ns_OAPIPELINE_MatrixMixFromInt16MonoTo5Point1Safe {
namespace OAPIPELINE {

// OAPIPELINE::EAudioFormat: a four-byte enumeration whose values this code does not read.
typedef int32_t EAudioFormat;

#pragma pack(push, 1)

// Parameters of the matrix mixes.  src: PC_PDB_2019 (OAPIPELINE::SMatrixMixParameters)
struct SMatrixMixParameters {
    const void* pvSrc;
    float* pfl32Dst;
    const float* pfl32MatrixCoefficients;
    const float* pfl32RampCoefficients;
    EAudioFormat nSrcFormatType;
    size_t uSrcSampleCount;
    size_t uSrcChannelCount;
    size_t uDstChannelCount;
    int fMixWithDestination;
    int fScalarMatrix;
};

#pragma pack(pop)

// A 16-bit sample is scaled into the float range of the mixes (the compiler keeps it as its literal 0x38000000).
// src: reasoned from the constant the code loads
#define OAPIPELINE_INT16_SCALE (1.0f / 32768.0f)

// Mixes 16-bit mono samples to 5.1 float output: every output sample is the source sample scaled by the channel's
// matrix coefficient, added to the destination when fMixWithDestination is set.  With ramp coefficients every
// coefficient advances by its ramp step after each frame.
// src: PC_PDB_2019 0x141b073d0
void MatrixMixFromInt16MonoTo5Point1Safe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const int16_t* pn16Src = static_cast<const int16_t*>(pMatrixMixParameters->pvSrc);
    float* pfl32Dst = pMatrixMixParameters->pfl32Dst;
    size_t uFrameCount = pMatrixMixParameters->uSrcSampleCount;
    const intptr_t fMixWithDestination = pMatrixMixParameters->fMixWithDestination;
    const float* pfl32MatrixCoefficients = pMatrixMixParameters->pfl32MatrixCoefficients;
    float fl32Coefficient0 = pfl32MatrixCoefficients[0] * OAPIPELINE_INT16_SCALE;
    float fl32Coefficient1 = pfl32MatrixCoefficients[1] * OAPIPELINE_INT16_SCALE;
    float fl32Coefficient2 = pfl32MatrixCoefficients[2] * OAPIPELINE_INT16_SCALE;
    float fl32Coefficient3 = pfl32MatrixCoefficients[3] * OAPIPELINE_INT16_SCALE;
    float fl32Coefficient4 = pfl32MatrixCoefficients[4] * OAPIPELINE_INT16_SCALE;
    float fl32Coefficient5 = pfl32MatrixCoefficients[5] * OAPIPELINE_INT16_SCALE;
    const float* pfl32RampCoefficients = pMatrixMixParameters->pfl32RampCoefficients;

    if (pfl32RampCoefficients == 0) {
        while (uFrameCount) {
            uFrameCount--;
            float fl32Sample = (float)*pn16Src++;
            if (fMixWithDestination) {
                *pfl32Dst++ += fl32Sample * fl32Coefficient0;
                *pfl32Dst++ += fl32Sample * fl32Coefficient1;
                *pfl32Dst++ += fl32Sample * fl32Coefficient2;
                *pfl32Dst++ += fl32Sample * fl32Coefficient3;
                *pfl32Dst++ += fl32Sample * fl32Coefficient4;
                *pfl32Dst++ += fl32Sample * fl32Coefficient5;
            } else {
                *pfl32Dst++ = fl32Sample * fl32Coefficient0;
                *pfl32Dst++ = fl32Sample * fl32Coefficient1;
                *pfl32Dst++ = fl32Sample * fl32Coefficient2;
                *pfl32Dst++ = fl32Sample * fl32Coefficient3;
                *pfl32Dst++ = fl32Sample * fl32Coefficient4;
                *pfl32Dst++ = fl32Sample * fl32Coefficient5;
            }
        }
    } else {
        float fl32Ramp0 = pfl32RampCoefficients[0] * OAPIPELINE_INT16_SCALE;
        float fl32Ramp1 = pfl32RampCoefficients[1] * OAPIPELINE_INT16_SCALE;
        float fl32Ramp2 = pfl32RampCoefficients[2] * OAPIPELINE_INT16_SCALE;
        float fl32Ramp3 = pfl32RampCoefficients[3] * OAPIPELINE_INT16_SCALE;
        float fl32Ramp4 = pfl32RampCoefficients[4] * OAPIPELINE_INT16_SCALE;
        float fl32Ramp5 = pfl32RampCoefficients[5] * OAPIPELINE_INT16_SCALE;
        while (uFrameCount) {
            uFrameCount--;
            float fl32Sample = (float)*pn16Src++;
            if (fMixWithDestination) {
                *pfl32Dst++ += fl32Sample * fl32Coefficient0;
                *pfl32Dst++ += fl32Sample * fl32Coefficient1;
                *pfl32Dst++ += fl32Sample * fl32Coefficient2;
                *pfl32Dst++ += fl32Sample * fl32Coefficient3;
                *pfl32Dst++ += fl32Sample * fl32Coefficient4;
                *pfl32Dst++ += fl32Sample * fl32Coefficient5;
            } else {
                *pfl32Dst++ = fl32Sample * fl32Coefficient0;
                *pfl32Dst++ = fl32Sample * fl32Coefficient1;
                *pfl32Dst++ = fl32Sample * fl32Coefficient2;
                *pfl32Dst++ = fl32Sample * fl32Coefficient3;
                *pfl32Dst++ = fl32Sample * fl32Coefficient4;
                *pfl32Dst++ = fl32Sample * fl32Coefficient5;
            }

            fl32Coefficient0 += fl32Ramp0; fl32Coefficient1 += fl32Ramp1; fl32Coefficient2 += fl32Ramp2;
            fl32Coefficient3 += fl32Ramp3; fl32Coefficient4 += fl32Ramp4; fl32Coefficient5 += fl32Ramp5;
        }
    }
}

}
}   // namespace ns_OAPIPELINE_MatrixMixFromInt16MonoTo5Point1Safe
#pragma pop_macro("OAPIPELINE_INT16_SCALE")

// @f4 0x141b076e0  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:2960
namespace ns_OAPIPELINE_MatrixMixFromInt16MonoToStereoSafe {
namespace OAPIPELINE
{
#pragma pack(push, 4)
    struct SMatrixMixParameters
    {
        const void* input;            // 00 interleaved input samples
        float* output;                // 08 interleaved output samples
        const float* coefficients;    // 10 level matrix, one entry per output and input channel
        const float* coefficientDeltas; // 18 change of each level per frame, null for constant levels
        int inputFormat;              // 20
        size_t frameCount;            // 24
        size_t inputChannels;         // 2C
        size_t outputChannels;        // 34
        int accumulate;               // 3C add to the output instead of overwriting it
    };
#pragma pack(pop)

    // src: reasoned name (one input channel to two output channels, next to MatrixMixFromInt16MonoTo5Point1Safe)
    void MatrixMixFromInt16MonoToStereoSafe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
    {
        const float kInt16Scale = 3.0517578125e-05f;
        const short* input = static_cast<const short*>(pMatrixMixParameters->input);
        float* output = pMatrixMixParameters->output;
        size_t framesLeft = pMatrixMixParameters->frameCount;
        const ptrdiff_t accumulate = pMatrixMixParameters->accumulate;
        float left = pMatrixMixParameters->coefficients[0] * kInt16Scale;
        float right = pMatrixMixParameters->coefficients[1] * kInt16Scale;
        if (pMatrixMixParameters->coefficientDeltas == 0)
        {
            while (framesLeft != 0)
            {
                const float sample = static_cast<float>(*input);
                --framesLeft;
                ++input;
                if (accumulate)
                {
                    *output++ += sample * left;
                    *output++ += sample * right;
                }
                else
                {
                    *output++ = sample * left;
                    *output++ = sample * right;
                }
            }
        }
        else
        {
            const float leftDelta = pMatrixMixParameters->coefficientDeltas[0] * kInt16Scale;
            const float rightDelta = pMatrixMixParameters->coefficientDeltas[1] * kInt16Scale;
            while (framesLeft != 0)
            {
                const float sample = static_cast<float>(*input);
                --framesLeft;
                ++input;
                if (accumulate)
                {
                    *output++ += sample * left;
                    *output++ += sample * right;
                }
                else
                {
                    *output++ = sample * left;
                    *output++ = sample * right;
                }
                left += leftDelta;
                right += rightDelta;
            }
        }
    }
}
}   // namespace ns_OAPIPELINE_MatrixMixFromInt16MonoToStereoSafe

// @f4 0x141b079c0  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:1155
namespace ns_OAPIPELINE_MatrixMixFromFl32DiagonalSafe {
// src: PC_PDB_2019 and the Microsoft XAPO SDK mixer parameter layout.
// src: PC_PDB_2019 0x141b079c0
namespace OAPIPELINE {
// src: PC_PDB_2019 OAPIPELINE::EAudioFormat (values unknown; only the field size is used)
enum EAudioFormat { };
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters layout: size 68, uSrcSampleCount at offset 36 (4-byte packing)
#pragma pack(push, 4)
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters
struct SMatrixMixParameters {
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


void MatrixMixFromFl32DiagonalSafe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const float* src = static_cast<const float*>(pMatrixMixParameters->pvSrc);
    float* dst = pMatrixMixParameters->pfl32Dst;
    const unsigned __int64 samples = pMatrixMixParameters->uSrcSampleCount;
    unsigned __int64 channels = pMatrixMixParameters->uSrcChannelCount;
    if (pMatrixMixParameters->fScalarMatrix) channels = 1;
    float fl32MatrixDiagonal[8];
    float fl32RampDiagonal[8];

    switch (channels) {
    case 1:
        fl32MatrixDiagonal[0] = pMatrixMixParameters->pfl32MatrixCoefficients[0];
        if (pMatrixMixParameters->pfl32RampCoefficients) {
            fl32RampDiagonal[0] = pMatrixMixParameters->pfl32RampCoefficients[0];
        }
        break;
    case 2:
        fl32MatrixDiagonal[0] = pMatrixMixParameters->pfl32MatrixCoefficients[0];
        fl32MatrixDiagonal[1] = pMatrixMixParameters->pfl32MatrixCoefficients[3];
        if (pMatrixMixParameters->pfl32RampCoefficients) {
            fl32RampDiagonal[0] = pMatrixMixParameters->pfl32RampCoefficients[0];
            fl32RampDiagonal[1] = pMatrixMixParameters->pfl32RampCoefficients[3];
        }
        break;
    case 3:
        fl32MatrixDiagonal[0] = pMatrixMixParameters->pfl32MatrixCoefficients[0];
        fl32MatrixDiagonal[1] = pMatrixMixParameters->pfl32MatrixCoefficients[4];
        fl32MatrixDiagonal[2] = pMatrixMixParameters->pfl32MatrixCoefficients[8];
        if (pMatrixMixParameters->pfl32RampCoefficients) {
            fl32RampDiagonal[0] = pMatrixMixParameters->pfl32RampCoefficients[0];
            fl32RampDiagonal[1] = pMatrixMixParameters->pfl32RampCoefficients[4];
            fl32RampDiagonal[2] = pMatrixMixParameters->pfl32RampCoefficients[8];
        }
        break;
    case 4:
        fl32MatrixDiagonal[0] = pMatrixMixParameters->pfl32MatrixCoefficients[0];
        fl32MatrixDiagonal[1] = pMatrixMixParameters->pfl32MatrixCoefficients[5];
        fl32MatrixDiagonal[2] = pMatrixMixParameters->pfl32MatrixCoefficients[10];
        fl32MatrixDiagonal[3] = pMatrixMixParameters->pfl32MatrixCoefficients[15];
        if (pMatrixMixParameters->pfl32RampCoefficients) {
            fl32RampDiagonal[0] = pMatrixMixParameters->pfl32RampCoefficients[0];
            fl32RampDiagonal[1] = pMatrixMixParameters->pfl32RampCoefficients[5];
            fl32RampDiagonal[2] = pMatrixMixParameters->pfl32RampCoefficients[10];
            fl32RampDiagonal[3] = pMatrixMixParameters->pfl32RampCoefficients[15];
        }
        break;
    case 5:
        fl32MatrixDiagonal[0] = pMatrixMixParameters->pfl32MatrixCoefficients[0];
        fl32MatrixDiagonal[1] = pMatrixMixParameters->pfl32MatrixCoefficients[6];
        fl32MatrixDiagonal[2] = pMatrixMixParameters->pfl32MatrixCoefficients[12];
        fl32MatrixDiagonal[3] = pMatrixMixParameters->pfl32MatrixCoefficients[18];
        fl32MatrixDiagonal[4] = pMatrixMixParameters->pfl32MatrixCoefficients[24];
        if (pMatrixMixParameters->pfl32RampCoefficients) {
            fl32RampDiagonal[0] = pMatrixMixParameters->pfl32RampCoefficients[0];
            fl32RampDiagonal[1] = pMatrixMixParameters->pfl32RampCoefficients[6];
            fl32RampDiagonal[2] = pMatrixMixParameters->pfl32RampCoefficients[12];
            fl32RampDiagonal[3] = pMatrixMixParameters->pfl32RampCoefficients[18];
            fl32RampDiagonal[4] = pMatrixMixParameters->pfl32RampCoefficients[24];
        }
        break;
    case 6:
        fl32MatrixDiagonal[0] = pMatrixMixParameters->pfl32MatrixCoefficients[0];
        fl32MatrixDiagonal[1] = pMatrixMixParameters->pfl32MatrixCoefficients[7];
        fl32MatrixDiagonal[2] = pMatrixMixParameters->pfl32MatrixCoefficients[14];
        fl32MatrixDiagonal[3] = pMatrixMixParameters->pfl32MatrixCoefficients[21];
        fl32MatrixDiagonal[4] = pMatrixMixParameters->pfl32MatrixCoefficients[28];
        fl32MatrixDiagonal[5] = pMatrixMixParameters->pfl32MatrixCoefficients[35];
        if (pMatrixMixParameters->pfl32RampCoefficients) {
            fl32RampDiagonal[0] = pMatrixMixParameters->pfl32RampCoefficients[0];
            fl32RampDiagonal[1] = pMatrixMixParameters->pfl32RampCoefficients[7];
            fl32RampDiagonal[2] = pMatrixMixParameters->pfl32RampCoefficients[14];
            fl32RampDiagonal[3] = pMatrixMixParameters->pfl32RampCoefficients[21];
            fl32RampDiagonal[4] = pMatrixMixParameters->pfl32RampCoefficients[28];
            fl32RampDiagonal[5] = pMatrixMixParameters->pfl32RampCoefficients[35];
        }
        break;
    }
    const __int64 mix = pMatrixMixParameters->fMixWithDestination;
    unsigned __int64 channel = 0;
    if (!pMatrixMixParameters->pfl32RampCoefficients) {
        for (unsigned __int64 sample = 0; sample < samples; ++sample) {
            const float factor = fl32MatrixDiagonal[channel];
            const float value = factor * src[sample];
            if (mix)
                dst[sample] += value;
            else
                dst[sample] = value;
            if (++channel >= channels)
                channel = 0;
        }
    } else {
        for (unsigned __int64 sample = 0; sample < samples; ++sample) {
            const float factor = fl32MatrixDiagonal[channel];
            const float value = factor * src[sample];
            fl32MatrixDiagonal[channel] += fl32RampDiagonal[channel];
            if (mix)
                dst[sample] += value;
            else
                dst[sample] = value;
            if (++channel >= channels)
                channel = 0;
        }
    }
}
}
}   // namespace ns_OAPIPELINE_MatrixMixFromFl32DiagonalSafe

// @f4 0x141b07f60  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:968
namespace ns_OAPIPELINE_MatrixMixFromFl32QuadTo5Point1Safe {
// src: PC_PDB_2019 and the Microsoft XAPO SDK mixer parameter layout.
// Matrix coefficients are grouped by output speaker.
namespace OAPIPELINE {
// src: PC_PDB_2019 OAPIPELINE::EAudioFormat (values unknown; only the field size is used)
enum EAudioFormat { };
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters layout: size 68, uSrcSampleCount at offset 36 (4-byte packing)
#pragma pack(push, 4)
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters
struct SMatrixMixParameters {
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


// src: PC_PDB_2019 0x141b07f60
void MatrixMixFromFl32QuadTo5Point1Safe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const float* src = static_cast<const float*>(pMatrixMixParameters->pvSrc);
    float* __restrict dst = pMatrixMixParameters->pfl32Dst;
    const float* matrix = pMatrixMixParameters->pfl32MatrixCoefficients;
    const unsigned __int64 samples = pMatrixMixParameters->uSrcSampleCount;
    const __int64 mix = pMatrixMixParameters->fMixWithDestination;
    float frontLeftToFrontLeft = matrix[0];
    float frontRightToFrontLeft = matrix[1];
    float rearLeftToFrontLeft = matrix[2];
    float rearRightToFrontLeft = matrix[3];
    float frontLeftToFrontRight = matrix[4];
    float frontRightToFrontRight = matrix[5];
    float rearLeftToFrontRight = matrix[6];
    float rearRightToFrontRight = matrix[7];
    float frontLeftToCenter = matrix[8];
    float frontRightToCenter = matrix[9];
    float rearLeftToCenter = matrix[10];
    float rearRightToCenter = matrix[11];
    float frontLeftToLowFrequency = matrix[12];
    float frontRightToLowFrequency = matrix[13];
    float rearLeftToLowFrequency = matrix[14];
    float rearRightToLowFrequency = matrix[15];
    float frontLeftToRearLeft = matrix[16];
    float frontRightToRearLeft = matrix[17];
    float rearLeftToRearLeft = matrix[18];
    float rearRightToRearLeft = matrix[19];
    float frontLeftToRearRight = matrix[20];
    float frontRightToRearRight = matrix[21];
    float rearLeftToRearRight = matrix[22];
    float rearRightToRearRight = matrix[23];

    if (!pMatrixMixParameters->pfl32RampCoefficients) {
        for (unsigned __int64 sample = 0; sample < samples; sample += 4) {
            const float FrontLeft = *src++;
            const float FrontRight = *src++;
            const float RearLeft = *src++;
            const float RearRight = *src++;
            if (mix) {
                *dst++ += RearRight * rearRightToFrontLeft + RearLeft * rearLeftToFrontLeft + FrontRight * frontRightToFrontLeft + FrontLeft * frontLeftToFrontLeft;
                *dst++ += RearRight * rearRightToFrontRight + RearLeft * rearLeftToFrontRight + FrontRight * frontRightToFrontRight + FrontLeft * frontLeftToFrontRight;
                *dst++ += RearRight * rearRightToCenter + RearLeft * rearLeftToCenter + FrontRight * frontRightToCenter + FrontLeft * frontLeftToCenter;
                *dst++ += RearRight * rearRightToLowFrequency + RearLeft * rearLeftToLowFrequency + FrontRight * frontRightToLowFrequency + FrontLeft * frontLeftToLowFrequency;
                *dst++ += RearRight * rearRightToRearLeft + RearLeft * rearLeftToRearLeft + FrontRight * frontRightToRearLeft + FrontLeft * frontLeftToRearLeft;
                *dst++ += RearRight * rearRightToRearRight + RearLeft * rearLeftToRearRight + FrontRight * frontRightToRearRight + FrontLeft * frontLeftToRearRight;
            } else {
                *dst++ = RearRight * rearRightToFrontLeft + RearLeft * rearLeftToFrontLeft + FrontRight * frontRightToFrontLeft + FrontLeft * frontLeftToFrontLeft;
                *dst++ = RearRight * rearRightToFrontRight + RearLeft * rearLeftToFrontRight + FrontRight * frontRightToFrontRight + FrontLeft * frontLeftToFrontRight;
                *dst++ = RearRight * rearRightToCenter + RearLeft * rearLeftToCenter + FrontRight * frontRightToCenter + FrontLeft * frontLeftToCenter;
                *dst++ = RearRight * rearRightToLowFrequency + RearLeft * rearLeftToLowFrequency + FrontRight * frontRightToLowFrequency + FrontLeft * frontLeftToLowFrequency;
                *dst++ = RearRight * rearRightToRearLeft + RearLeft * rearLeftToRearLeft + FrontRight * frontRightToRearLeft + FrontLeft * frontLeftToRearLeft;
                *dst++ = RearRight * rearRightToRearRight + RearLeft * rearLeftToRearRight + FrontRight * frontRightToRearRight + FrontLeft * frontLeftToRearRight;
            }
        }
    } else {
        const float* ramp = pMatrixMixParameters->pfl32RampCoefficients;
        const float frontLeftToFrontLeftStep = ramp[0];
        const float frontRightToFrontLeftStep = ramp[1];
        const float rearLeftToFrontLeftStep = ramp[2];
        const float rearRightToFrontLeftStep = ramp[3];
        const float frontLeftToFrontRightStep = ramp[4];
        const float frontRightToFrontRightStep = ramp[5];
        const float rearLeftToFrontRightStep = ramp[6];
        const float rearRightToFrontRightStep = ramp[7];
        const float frontLeftToCenterStep = ramp[8];
        const float frontRightToCenterStep = ramp[9];
        const float rearLeftToCenterStep = ramp[10];
        const float rearRightToCenterStep = ramp[11];
        const float frontLeftToLowFrequencyStep = ramp[12];
        const float frontRightToLowFrequencyStep = ramp[13];
        const float rearLeftToLowFrequencyStep = ramp[14];
        const float rearRightToLowFrequencyStep = ramp[15];
        const float frontLeftToRearLeftStep = ramp[16];
        const float frontRightToRearLeftStep = ramp[17];
        const float rearLeftToRearLeftStep = ramp[18];
        const float rearRightToRearLeftStep = ramp[19];
        const float frontLeftToRearRightStep = ramp[20];
        const float frontRightToRearRightStep = ramp[21];
        const float rearLeftToRearRightStep = ramp[22];
        const float rearRightToRearRightStep = ramp[23];
        for (unsigned __int64 sample = 0; sample < samples; sample += 4) {
            const float FrontLeft = *src++;
            const float FrontRight = *src++;
            const float RearLeft = *src++;
            const float RearRight = *src++;
            if (mix) {
                *dst++ += RearRight * rearRightToFrontLeft + RearLeft * rearLeftToFrontLeft + FrontRight * frontRightToFrontLeft + FrontLeft * frontLeftToFrontLeft;
                *dst++ += RearRight * rearRightToFrontRight + RearLeft * rearLeftToFrontRight + FrontRight * frontRightToFrontRight + FrontLeft * frontLeftToFrontRight;
                *dst++ += RearRight * rearRightToCenter + RearLeft * rearLeftToCenter + FrontRight * frontRightToCenter + FrontLeft * frontLeftToCenter;
                *dst++ += RearRight * rearRightToLowFrequency + RearLeft * rearLeftToLowFrequency + FrontRight * frontRightToLowFrequency + FrontLeft * frontLeftToLowFrequency;
                *dst++ += RearRight * rearRightToRearLeft + RearLeft * rearLeftToRearLeft + FrontRight * frontRightToRearLeft + FrontLeft * frontLeftToRearLeft;
                *dst++ += RearRight * rearRightToRearRight + RearLeft * rearLeftToRearRight + FrontRight * frontRightToRearRight + FrontLeft * frontLeftToRearRight;
            } else {
                *dst++ = RearRight * rearRightToFrontLeft + RearLeft * rearLeftToFrontLeft + FrontRight * frontRightToFrontLeft + FrontLeft * frontLeftToFrontLeft;
                *dst++ = RearRight * rearRightToFrontRight + RearLeft * rearLeftToFrontRight + FrontRight * frontRightToFrontRight + FrontLeft * frontLeftToFrontRight;
                *dst++ = RearRight * rearRightToCenter + RearLeft * rearLeftToCenter + FrontRight * frontRightToCenter + FrontLeft * frontLeftToCenter;
                *dst++ = RearRight * rearRightToLowFrequency + RearLeft * rearLeftToLowFrequency + FrontRight * frontRightToLowFrequency + FrontLeft * frontLeftToLowFrequency;
                *dst++ = RearRight * rearRightToRearLeft + RearLeft * rearLeftToRearLeft + FrontRight * frontRightToRearLeft + FrontLeft * frontLeftToRearLeft;
                *dst++ = RearRight * rearRightToRearRight + RearLeft * rearLeftToRearRight + FrontRight * frontRightToRearRight + FrontLeft * frontLeftToRearRight;
            }
            frontLeftToFrontLeft += frontLeftToFrontLeftStep;
            frontRightToFrontLeft += frontRightToFrontLeftStep;
            rearLeftToFrontLeft += rearLeftToFrontLeftStep;
            rearRightToFrontLeft += rearRightToFrontLeftStep;
            frontLeftToFrontRight += frontLeftToFrontRightStep;
            frontRightToFrontRight += frontRightToFrontRightStep;
            rearLeftToFrontRight += rearLeftToFrontRightStep;
            rearRightToFrontRight += rearRightToFrontRightStep;
            frontLeftToCenter += frontLeftToCenterStep;
            frontRightToCenter += frontRightToCenterStep;
            rearLeftToCenter += rearLeftToCenterStep;
            rearRightToCenter += rearRightToCenterStep;
            frontLeftToLowFrequency += frontLeftToLowFrequencyStep;
            frontRightToLowFrequency += frontRightToLowFrequencyStep;
            rearLeftToLowFrequency += rearLeftToLowFrequencyStep;
            rearRightToLowFrequency += rearRightToLowFrequencyStep;
            frontLeftToRearLeft += frontLeftToRearLeftStep;
            frontRightToRearLeft += frontRightToRearLeftStep;
            rearLeftToRearLeft += rearLeftToRearLeftStep;
            rearRightToRearLeft += rearRightToRearLeftStep;
            frontLeftToRearRight += frontLeftToRearRightStep;
            frontRightToRearRight += frontRightToRearRightStep;
            rearLeftToRearRight += rearLeftToRearRightStep;
            rearRightToRearRight += rearRightToRearRightStep;
        }
    }
}
}
}   // namespace ns_OAPIPELINE_MatrixMixFromFl32QuadTo5Point1Safe

// @f4 0x141b08820  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:815
namespace ns_OAPIPELINE_MatrixMixFromFl325Point1ToStereoSafe {
namespace OAPIPELINE {

enum EAudioFormat {};

#pragma pack(push, 1)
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

// src: PC_PDB_2019 0x141b08820
void MatrixMixFromFl325Point1ToStereoSafe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const float* pfl32Src = static_cast<const float*>(pMatrixMixParameters->pvSrc);
    float* __restrict pfl32Dst = pMatrixMixParameters->pfl32Dst;
    const float* pfl32Matrix = pMatrixMixParameters->pfl32MatrixCoefficients;
    const float* pfl32Ramp = pMatrixMixParameters->pfl32RampCoefficients;
    unsigned __int64 uSrcSampleCount = pMatrixMixParameters->uSrcSampleCount;
    int fMixWithDestination = pMatrixMixParameters->fMixWithDestination;

    float c0 = pfl32Matrix[0];
    float c1 = pfl32Matrix[1];
    float c2 = pfl32Matrix[2];
    float c3 = pfl32Matrix[3];
    float c4 = pfl32Matrix[4];
    float c5 = pfl32Matrix[5];
    float c6 = pfl32Matrix[6];
    float c7 = pfl32Matrix[7];
    float c8 = pfl32Matrix[8];
    float c9 = pfl32Matrix[9];
    float c10 = pfl32Matrix[10];
    float c11 = pfl32Matrix[11];

    if (!pfl32Ramp) {
        for (unsigned __int64 u = 0; u < uSrcSampleCount; u += 6) {
            float x0 = *pfl32Src++;
            float x1 = *pfl32Src++;
            float x2 = *pfl32Src++;
            float x3 = *pfl32Src++;
            float x4 = *pfl32Src++;
            float x5 = *pfl32Src++;

            if (fMixWithDestination) {
                *pfl32Dst++ += x5 * c5 + x4 * c4 + x3 * c3 + x2 * c2 + x1 * c1 + x0 * c0;
                *pfl32Dst++ += x5 * c11 + x4 * c10 + x3 * c9 + x2 * c8 + x1 * c7 + x0 * c6;
            } else {
                *pfl32Dst++ = x5 * c5 + x4 * c4 + x3 * c3 + x2 * c2 + x1 * c1 + x0 * c0;
                *pfl32Dst++ = x5 * c11 + x4 * c10 + x3 * c9 + x2 * c8 + x1 * c7 + x0 * c6;
            }
        }
    } else {
        float r7 = pfl32Ramp[7];
        float r8 = pfl32Ramp[8];
        float r9 = pfl32Ramp[9];
        float r10 = pfl32Ramp[10];
        float r11 = pfl32Ramp[11];

        for (unsigned __int64 u = 0; u < uSrcSampleCount; u += 6) {
            float x0 = *pfl32Src++;
            float x1 = *pfl32Src++;
            float x2 = *pfl32Src++;
            float x3 = *pfl32Src++;
            float x4 = *pfl32Src++;
            float x5 = *pfl32Src++;

            if (fMixWithDestination) {
                *pfl32Dst++ += x5 * c5 + x4 * c4 + x3 * c3 + x2 * c2 + x1 * c1 + x0 * c0;
                *pfl32Dst++ += x5 * c11 + x4 * c10 + x3 * c9 + x2 * c8 + x1 * c7 + x0 * c6;
            } else {
                *pfl32Dst++ = x5 * c5 + x4 * c4 + x3 * c3 + x2 * c2 + x1 * c1 + x0 * c0;
                *pfl32Dst++ = x5 * c11 + x4 * c10 + x3 * c9 + x2 * c8 + x1 * c7 + x0 * c6;
            }
            c0 += pfl32Ramp[0];
            c1 += pfl32Ramp[1];
            c2 += pfl32Ramp[2];
            c3 += pfl32Ramp[3];
            c4 += pfl32Ramp[4];
            c5 += pfl32Ramp[5];
            c6 += pfl32Ramp[6];
            c7 += r7;
            c8 += r8;
            c9 += r9;
            c10 += r10;
            c11 += r11;
        }
    }
}

} // namespace OAPIPELINE
}   // namespace ns_OAPIPELINE_MatrixMixFromFl325Point1ToStereoSafe

// @f4 0x141b08be0  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:670
namespace ns_OAPIPELINE_MatrixMixFromFl32StereoTo5Point1Safe {
namespace OAPIPELINE {

// OAPIPELINE::EAudioFormat: a four-byte enumeration whose values this code does not read.
typedef int32_t EAudioFormat;

#pragma pack(push, 1)

// Parameters of the matrix mixes.  src: PC_PDB_2019 (OAPIPELINE::SMatrixMixParameters)
struct SMatrixMixParameters {
    const void* pvSrc;
    float* pfl32Dst;
    const float* pfl32MatrixCoefficients;
    const float* pfl32RampCoefficients;
    EAudioFormat nSrcFormatType;
    size_t uSrcSampleCount;
    size_t uSrcChannelCount;
    size_t uDstChannelCount;
    int fMixWithDestination;
    int fScalarMatrix;
};

#pragma pack(pop)

// The gains of one output channel over a stereo input frame.
struct StereoGain {
    float left, right;
};

// One row of the mixing matrix for each of the six output channels.
struct MixGains {
    StereoGain channel[6];
};

// Mixes interleaved stereo float samples to 5.1: every output sample is the left and right input sample scaled by
// that channel's two matrix coefficients, added to the destination when fMixWithDestination is set.  With ramp
// coefficients every coefficient advances by its ramp step after each frame.
// src: PC_PDB_2019 0x141b08be0
void MatrixMixFromFl32StereoTo5Point1Safe(const SMatrixMixParameters* pMatrixMixParameters)
{
    const float* __restrict input = static_cast<const float*>(pMatrixMixParameters->pvSrc);
    float* __restrict output = pMatrixMixParameters->pfl32Dst;
    const MixGains* __restrict matrix = reinterpret_cast<const MixGains*>(pMatrixMixParameters->pfl32MatrixCoefficients);
    const MixGains* __restrict step = reinterpret_cast<const MixGains*>(pMatrixMixParameters->pfl32RampCoefficients);

    const size_t sampleCount = pMatrixMixParameters->uSrcSampleCount;
    const intptr_t fMixWithDestination = pMatrixMixParameters->fMixWithDestination;

    float frontLeftL = matrix->channel[0].left;
    float frontLeftR = matrix->channel[0].right;
    float frontRightL = matrix->channel[1].left;
    float frontRightR = matrix->channel[1].right;
    float centerL = matrix->channel[2].left;
    float centerR = matrix->channel[2].right;
    float lfeL = matrix->channel[3].left;
    float lfeR = matrix->channel[3].right;
    float backLeftL = matrix->channel[4].left;
    float backLeftR = matrix->channel[4].right;
    float backRightL = matrix->channel[5].left;
    float backRightR = matrix->channel[5].right;

    if (!step) {
        for (size_t i = 0; i < sampleCount; i += 2) {
            const float left = *input++;
            const float right = *input++;

            if (fMixWithDestination) {
                *output++ += left * frontLeftL + right * frontLeftR;
                *output++ += left * frontRightL + right * frontRightR;
                *output++ += left * centerL + right * centerR;
                *output++ += left * lfeL + right * lfeR;
                *output++ += left * backLeftL + right * backLeftR;
                *output++ += left * backRightL + right * backRightR;
            } else {
                *output++ = left * frontLeftL + right * frontLeftR;
                *output++ = left * frontRightL + right * frontRightR;
                *output++ = left * centerL + right * centerR;
                *output++ = left * lfeL + right * lfeR;
                *output++ = left * backLeftL + right * backLeftR;
                *output++ = left * backRightL + right * backRightR;
            }
        }
    } else {
        const float frontLeftLStep = step->channel[0].left;
        const float frontLeftRStep = step->channel[0].right;
        const float frontRightLStep = step->channel[1].left;
        const float frontRightRStep = step->channel[1].right;
        const float centerLStep = step->channel[2].left;
        const float centerRStep = step->channel[2].right;
        const float lfeLStep = step->channel[3].left;
        const float lfeRStep = step->channel[3].right;
        const float backLeftLStep = step->channel[4].left;
        const float backLeftRStep = step->channel[4].right;
        const float backRightLStep = step->channel[5].left;
        const float backRightRStep = step->channel[5].right;

        for (size_t i = 0; i < sampleCount; i += 2) {
            const float left = *input++;
            const float right = *input++;

            if (fMixWithDestination) {
                *output++ += left * frontLeftL + right * frontLeftR;
                *output++ += left * frontRightL + right * frontRightR;
                *output++ += left * centerL + right * centerR;
                *output++ += left * lfeL + right * lfeR;
                *output++ += left * backLeftL + right * backLeftR;
                *output++ += left * backRightL + right * backRightR;
            } else {
                *output++ = left * frontLeftL + right * frontLeftR;
                *output++ = left * frontRightL + right * frontRightR;
                *output++ = left * centerL + right * centerR;
                *output++ = left * lfeL + right * lfeR;
                *output++ = left * backLeftL + right * backLeftR;
                *output++ = left * backRightL + right * backRightR;
            }

            frontLeftL += frontLeftLStep;
            frontLeftR += frontLeftRStep;
            frontRightL += frontRightLStep;
            frontRightR += frontRightRStep;
            centerL += centerLStep;
            centerR += centerRStep;
            lfeL += lfeLStep;
            lfeR += lfeRStep;
            backLeftL += backLeftLStep;
            backLeftR += backLeftRStep;
            backRightL += backRightLStep;
            backRightR += backRightRStep;
        }
    }
}

}
}   // namespace ns_OAPIPELINE_MatrixMixFromFl32StereoTo5Point1Safe

// @f4 0x141b08fe0  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:547
namespace ns_OAPIPELINE_MatrixMixFromFl32MonoTo5Point1Safe {
// src: PC_PDB_2019 0x141b08fe0 OAPIPELINE::MatrixMixFromFl32MonoTo5Point1Safe
// DirectX SDK XAPO code (oapmatrixmix), Visual C++ 2005 SP1 /O2 /MD. Stand-in parameter layout.

namespace OAPIPELINE {

#pragma pack(push, 1)
struct SMatrixMixParameters {
    const float* pSrc;      // +0x00
    float* pDst;            // +0x08
    const float* pMatrix;   // +0x10
    const float* pDelta;    // +0x18
    uint32_t reserved;      // +0x20
    uint64_t cSamples;      // +0x24
    uint64_t cInChannels;   // +0x2c
    uint64_t cOutChannels;  // +0x34
    int32_t bAccumulate;    // +0x3c
    int32_t bMono;          // +0x40
};
#pragma pack(pop)

void MatrixMixFromFl32MonoTo5Point1Safe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const float* src = pMatrixMixParameters->pSrc;
    float* dst = pMatrixMixParameters->pDst;
    size_t frames = pMatrixMixParameters->cSamples;
    size_t acc = pMatrixMixParameters->bAccumulate;
    const float* m = pMatrixMixParameters->pMatrix;
    float m0 = m[0], m1 = m[1], m2 = m[2], m3 = m[3], m4 = m[4], m5 = m[5];
    const float* d = pMatrixMixParameters->pDelta;   // Q14: read after the coefficients, as the original loads it
    if (d == 0) {
        while (frames) {
            float s = *src++;
            frames--;
            if (acc) {
                *dst++ += s * m0;
                *dst++ += s * m1;
                *dst++ += s * m2;
                *dst++ += s * m3;
                *dst++ += s * m4;
                *dst++ += s * m5;
            } else {
                *dst++ = s * m0;
                *dst++ = s * m1;
                *dst++ = s * m2;
                *dst++ = s * m3;
                *dst++ = s * m4;
                *dst++ = s * m5;
            }
        }
    } else {
        float d0 = d[0], d1 = d[1], d2 = d[2], d3 = d[3], d4 = d[4], d5 = d[5];
        while (frames) {
            float s = *src++;
            frames--;
            if (acc) {
                *dst++ += s * m0;
                *dst++ += s * m1;
                *dst++ += s * m2;
                *dst++ += s * m3;
                *dst++ += s * m4;
                *dst++ += s * m5;
            } else {
                *dst++ = s * m0;
                *dst++ = s * m1;
                *dst++ = s * m2;
                *dst++ = s * m3;
                *dst++ = s * m4;
                *dst++ = s * m5;
            }

            m0 += d0; m1 += d1; m2 += d2; m3 += d3; m4 += d4; m5 += d5;
        }
    }
}

}
}   // namespace ns_OAPIPELINE_MatrixMixFromFl32MonoTo5Point1Safe

// @f4 0x141b092b0  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:452
namespace ns_OAPIPELINE_MatrixMixFromFl32MonoToStereoSafe {
namespace OAPIPELINE
{
#pragma pack(push, 4)
    struct SMatrixMixParameters
    {
        const void* input;            // 00 interleaved input samples
        float* output;                // 08 interleaved output samples
        const float* coefficients;    // 10 level matrix, one entry per output and input channel
        const float* coefficientDeltas; // 18 change of each level per frame, null for constant levels
        int inputFormat;              // 20
        size_t frameCount;            // 24
        size_t inputChannels;         // 2C
        size_t outputChannels;        // 34
        int accumulate;               // 3C add to the output instead of overwriting it
    };
#pragma pack(pop)

    // src: reasoned name (one input channel to two output channels, next to MatrixMixFromFl32MonoTo5Point1Safe)
    void MatrixMixFromFl32MonoToStereoSafe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
    {
        const float* input = static_cast<const float*>(pMatrixMixParameters->input);
        float* output = pMatrixMixParameters->output;
        size_t framesLeft = pMatrixMixParameters->frameCount;
        float left = pMatrixMixParameters->coefficients[0];
        float right = pMatrixMixParameters->coefficients[1];
        const ptrdiff_t accumulate = pMatrixMixParameters->accumulate;
        if (pMatrixMixParameters->coefficientDeltas == 0)
        {
            while (framesLeft != 0)
            {
                const float sample = *input;
                --framesLeft;
                ++input;
                if (accumulate)
                {
                    *output++ += sample * left;
                    *output++ += sample * right;
                }
                else
                {
                    *output++ = sample * left;
                    *output++ = sample * right;
                }
            }
        }
        else
        {
            const float leftDelta = pMatrixMixParameters->coefficientDeltas[0];
            const float rightDelta = pMatrixMixParameters->coefficientDeltas[1];
            while (framesLeft != 0)
            {
                const float sample = *input;
                --framesLeft;
                ++input;
                if (accumulate)
                {
                    *output++ += sample * left;
                    *output++ += sample * right;
                }
                else
                {
                    *output++ = sample * left;
                    *output++ = sample * right;
                }
                left += leftDelta;
                right += rightDelta;
            }
        }
    }
}
}   // namespace ns_OAPIPELINE_MatrixMixFromFl32MonoToStereoSafe

// @f4 0x141b09530  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:5211
namespace ns_OAPIPELINE_MatrixMixFromIntGeneralSafe {
// OAPIPELINE::MatrixMixFromIntGeneralSafe (xapobase:oapmatrixmix.obj)
// src: Skyrim TESV.map (names); kit symbol map (decorated name); layout as in the verified sister 0x141b077cc.
// The seven FUN_ placeholders are OAPIPELINE::ConvertFromInt8/16/20In24/24In24/20In32/24In32/32 (PDB 1.10.155);
// the kit map does not bind those names. Neither jump table in the game has a range check (both switches have no default path).
typedef unsigned __int64 UINT64;
typedef unsigned int UINT32;
typedef unsigned char BYTE;
typedef int BOOL;

float OAPIPELINE_ConvertFromInt8(const BYTE* pSample);
float OAPIPELINE_ConvertFromInt16(const BYTE* pSample);
float OAPIPELINE_ConvertFromInt20In24(const BYTE* pSample);
float OAPIPELINE_ConvertFromInt24In24(const BYTE* pSample);
float OAPIPELINE_ConvertFromInt20In32(const BYTE* pSample);
float OAPIPELINE_ConvertFromInt24In32(const BYTE* pSample);
float OAPIPELINE_ConvertFromInt32(const BYTE* pSample);

namespace OAPIPELINE
{
#pragma pack(push, 4)
    struct SMatrixMixParameters
    {
        const void* pInput;          // 0x00
        float* pOutput;              // 0x08
        const float* pLevelMatrix;   // 0x10
        const float* pDeltaMatrix;   // 0x18
        UINT32 uInputFormat;         // 0x20
        UINT64 uInputSampleCount;    // 0x24
        UINT64 uInputChannelCount;   // 0x2c
        UINT64 uOutputChannelCount;  // 0x34
        BOOL bAccumulate;            // 0x3c
        BOOL bSingleChannel;         // 0x40
    };
#pragma pack(pop)

    typedef float (*PFNCONVERT)(const BYTE* pSample);

    void MatrixMixFromIntGeneralSafe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
    {
        const BYTE* pInput = (const BYTE*)pMatrixMixParameters->pInput;
        float* pOutput = pMatrixMixParameters->pOutput;
        const UINT64 sampleCount = pMatrixMixParameters->uInputSampleCount;
        UINT64 inChannels = pMatrixMixParameters->uInputChannelCount;
        UINT64 outChannels = pMatrixMixParameters->uOutputChannelCount;
        UINT64 sampleSize = 1;
        PFNCONVERT pfnConvert;
        if (pMatrixMixParameters->bSingleChannel)
        {
            outChannels = 1;
            inChannels = 1;
        }

        const int format = (int)pMatrixMixParameters->uInputFormat;
        switch (format)
        {
        case 0:
            pfnConvert = OAPIPELINE_ConvertFromInt8;
            break;
        case 1:
            sampleSize = 2;
            pfnConvert = OAPIPELINE_ConvertFromInt16;
            break;
        case 2:
            sampleSize = 3;
            pfnConvert = OAPIPELINE_ConvertFromInt20In24;
            break;
        case 4:
            sampleSize = 3;
            pfnConvert = OAPIPELINE_ConvertFromInt24In24;
            break;
        case 3:
            sampleSize = 4;
            pfnConvert = OAPIPELINE_ConvertFromInt20In32;
            break;
        case 5:
            sampleSize = 4;
            pfnConvert = OAPIPELINE_ConvertFromInt24In32;
            break;
        case 6:
            sampleSize = 4;
            pfnConvert = OAPIPELINE_ConvertFromInt32;
            break;
        default:
            __assume(0);
        }

        const BOOL bAccumulate = pMatrixMixParameters->bAccumulate;

        if (pMatrixMixParameters->pDeltaMatrix == 0)
        {
            for (UINT64 frame = 0; frame < sampleCount / inChannels; frame++)
            {
                const float* pLevel = pMatrixMixParameters->pLevelMatrix;
                for (UINT64 out = 0; out < outChannels; out++)
                {
                    float sum = 0.0f;
                    for (UINT64 in = 0; in < inChannels; in++)
                    {
                        const UINT64 offset = in * 3;
                        switch (format)
                        {
                        case 0:
                            sum += ((float)pInput[in] - 128.0f) * *pLevel++ * (1.0f / 128.0f);
                            break;
                        case 1:
                            sum += (float)((const short*)pInput)[in] * *pLevel++ * (1.0f / 32768.0f);
                            break;
                        case 2:
                            sum += (float)(((((pInput[offset + 2] << 8) | pInput[offset + 1]) << 8 | pInput[offset]) << 8) >> 12) * *pLevel++ * (1.0f / 524288.0f);
                            break;
                        case 4:
                            sum += (float)(((((pInput[offset + 2] << 8) | pInput[offset + 1]) << 8 | pInput[offset]) << 8) >> 8) * *pLevel++ * (1.0f / 8388608.0f);
                            break;
                        case 3:
                            sum += (float)(((const int*)pInput)[in] >> 12) * *pLevel++ * (1.0f / 524288.0f);
                            break;
                        case 5:
                            sum += (float)(((const int*)pInput)[in] >> 8) * *pLevel++ * (1.0f / 8388608.0f);
                            break;
                        case 6:
                            sum += (float)((const int*)pInput)[in] * *pLevel++ * (1.0f / 2147483648.0f);
                            break;
                        default:
                            __assume(0);
                        }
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
                pInput += sampleSize * inChannels;
                pOutput += outChannels;
            }
        }
        else
        {
            for (UINT64 frame = 0; frame < sampleCount / inChannels; frame++)
            {
                const float* pLevel = pMatrixMixParameters->pLevelMatrix;
                const float* pStep = pMatrixMixParameters->pDeltaMatrix;
                for (UINT64 out = 0; out < outChannels; out++)
                {
                    float sum = pfnConvert(pInput) * (*pLevel++ + (float)frame * *pStep++);
                    for (UINT64 in = 1; in < inChannels; in++)
                    {
                        sum += pfnConvert(pInput + in * sampleSize) * (*pLevel++ + (float)frame * *pStep++);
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
                pInput += sampleSize * inChannels;
                pOutput += outChannels;
            }
        }
    }
}
}   // namespace ns_OAPIPELINE_MatrixMixFromIntGeneralSafe
