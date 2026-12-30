// Functions of Havok/animation/animation/motion/default/hkaDefaultAnimatedReferenceFrame in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkaAnimatedReferenceFrame.h"

// @f4 0x141f9ea30  Havok/animation/animation/motion/default/hkaDefaultAnimatedReferenceFrame.cpp:123

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
public:
    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const;
    virtual float getDuration() const;

protected:
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f> m_referenceFrameSamples;
};

extern const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern const hkVector4f hkMath_hkSse_floatTwo;

static hkSimdFloat32 SampleReciprocal(hkSimdFloat32 value)
{
    const __m128 estimate = _mm_rcp_ps(value.m_real);
    const __m128 error = _mm_sub_ps(hkMath_hkSse_floatTwo.getQuad(), _mm_mul_ps(value.m_real, estimate));
    return hkSimdFloat32::convert(_mm_mul_ps(error, estimate));
}

// src: PDB 1.10.155
void hkaDefaultAnimatedReferenceFrame::getReferenceFrame(float time, hkQsTransformf& frame) const
{
    const hkSimdFloat32 timestamp = hkSimdFloat32::fromFloat(time);
    const int count = m_referenceFrameSamples.getSize();
    const hkSimdFloat32 duration = hkSimdFloat32::fromFloat(m_duration);
    const hkSimdFloat32 interval = SampleReciprocal(hkSimdFloat32::fromInt32(count - 1)) * duration;

    hkVector4f sample;
    if (timestamp.isGreaterEqual(duration)) {
        sample = m_referenceFrameSamples[count - 1];
    } else if (timestamp.isLessZero()) {
        sample = m_referenceFrameSamples[0];
    } else {
        const hkSimdFloat32 sampleIndex = SampleReciprocal(interval) * timestamp;
        int index;
        sampleIndex.storeSaturateInt32(&index);
        hkSimdFloat32 fraction = sampleIndex - hkSimdFloat32::fromInt32(index);
        if (index > count - 2) {
            index = count - 2;
            fraction = sampleIndex - hkSimdFloat32::fromInt32(index);
        }
        sample.setInterpolate(m_referenceFrameSamples[index], m_referenceFrameSamples[index + 1], fraction);
    }
    frame.setTranslation(sample);
    frame.m_rotation.setAxisAngle(m_up, sample.getComponent<3>());
    frame.setScale(g_vectorfConstants_3_m128_f32_0);
}

// @f4 0x141f9f2b0  Havok/animation/animation/motion/default/hkaDefaultAnimatedReferenceFrame.cpp:30
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    float value;
};
float hkaDefaultAnimatedReferenceFrame_getDuration(const Record* record)
{
    return record->value;
}

// @f4 0x141f9f2c0  Havok/animation/animation/motion/default/hkaDefaultAnimatedReferenceFrame.cpp:174
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkaDefaultAnimatedReferenceFrame_project {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2


class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    struct MotionExtractionOptions
    {
        const hkQsTransformf* m_referenceFrameTransforms;
        int m_numReferenceFrameTransforms;
        float m_referenceFrameDuration;
        int m_numSamples;
        hkBool m_allowUpDown;
        hkBool m_allowFrontBack;
        hkBool m_allowRightLeft;
        hkBool m_allowTurning;
        hkVector4f m_up;
        hkVector4f m_forward;
    };

    static void project(const MotionExtractionOptions& options, const hkQsTransformf& transform, const hkVector4f& previousProjection, hkVector4f& projectionOut);

    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_referenceFrameSamples;
};

// src: PC_PDB_2019 0x141f9f2c0
void hkaDefaultAnimatedReferenceFrame::project(const MotionExtractionOptions& options, const hkQsTransformf& transform, const hkVector4f& previousProjection, hkVector4f& projectionOut)
{
    const hkVector4f& forward = options.m_forward;
    const hkVector4f& up = options.m_up;
    const hkVector4f& pos = transform.getTranslation();

    hkVector4f upComponent;
    upComponent.setMul(pos.dot<3>(up), up);

    hkVector4f right;
    right.setCross(up, forward);

    hkVector4f rightComponent;
    rightComponent.setMul(pos.dot<3>(right), right);

    hkVector4f forwardComponent;
    forwardComponent.setMul(pos.dot<3>(forward), forward);

    projectionOut.setZero();

    if (options.m_allowFrontBack)
    {
        projectionOut.add(forwardComponent);
    }
    if (options.m_allowUpDown)
    {
        projectionOut.add(upComponent);
    }
    if (options.m_allowRightLeft)
    {
        projectionOut.add(rightComponent);
    }

    if (options.m_allowTurning)
    {
        hkQuaternionf rest;
        hkSimdFloat32 angle;
        transform.m_rotation.decomposeRestAxis(options.m_up, rest, angle);

        hkSimdFloat32 prevAngle = previousProjection.getComponent<3>();
        if (angle.isOk())
        {
            const hkSimdFloat32 pi = hkSimdFloat32::getConstant<HK_QUADREAL_PI>();
            const hkSimdFloat32 twoPi = hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>();
            while ((angle - prevAngle) > pi)
            {
                angle = angle - twoPi;
            }
            while ((angle - prevAngle) < -pi)
            {
                angle = angle + twoPi;
            }
        }
        projectionOut.setComponent<3>(angle);
    }
    else
    {
        projectionOut.zeroComponent<3>();
    }
}
}   // namespace ns_hkaDefaultAnimatedReferenceFrame_project
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
