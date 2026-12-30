#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "types/hkaAnimation.h"



class hkaSplineCompressedAnimation : public hkaAnimation
{
private:
    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;

    template <int N>
    void readNURBSCurve(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime, float frameDuration, float u, unsigned char mask, const hkVector4f& I, hkVector4f& out) const;
    template <int N>
    void sampleTranslation(float time, unsigned char quantizedTime, unsigned char mask, const unsigned char* __restrict& dataInOut, hkVector4f& out) const;
};

// src: PC_PDB_2019 0x141ec7690
template <>
void hkaSplineCompressedAnimation::sampleTranslation<0>(float time, unsigned char quantizedTime, unsigned char mask, const unsigned char* __restrict& dataInOut, hkVector4f& out) const
{
    if (mask == 0)
        out.m_quad = _mm_setzero_ps();
    else
    {
        hkVector4f I;
        I.m_quad = _mm_setzero_ps();
        readNURBSCurve<0>(dataInOut, quantizedTime, m_frameDuration, time, mask, I, out);
    }
    dataInOut = (const unsigned char*)(((size_t)dataInOut + 3) & ~(size_t)3);
}
