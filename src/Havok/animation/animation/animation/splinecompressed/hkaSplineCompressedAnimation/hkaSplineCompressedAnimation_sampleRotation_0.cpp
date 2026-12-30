#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkaAnimatedReferenceFrame.h"
#include "types/hkaAnimation.h"

class hkaAnnotationTrack;




class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7510
template <>
void hkaSplineCompressedAnimation::sampleRotation<0>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<0>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
