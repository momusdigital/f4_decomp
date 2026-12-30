#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
  public:
    enum hkaReferenceFrameTypeEnum
    {
        REFERENCE_FRAME_UNKNOWN
    };
    hkEnum<hkaReferenceFrameTypeEnum, hkInt8> m_frameType;
    hkaAnimatedReferenceFrame(hkaReferenceFrameTypeEnum frameType) : m_frameType(frameType)
    {
    }
    virtual void getReferenceFrame(float, hkQsTransformf &) const = 0;
    virtual void getDeltaReferenceFrame(float, float, int, hkQsTransformf &, float, float) const = 0;
    virtual float getDuration() const = 0;
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
  public:
    struct MotionExtractionOptions
    {
        const hkQsTransformf *m_referenceFrameTransforms;
        int m_numReferenceFrameTransforms;
        float m_referenceFrameDuration;
        int m_numSamples;
        hkBool m_allowUpDown, m_allowFrontBack, m_allowRightLeft, m_allowTurning;
        hkVector4f m_up, m_forward;
    };
    hkaDefaultAnimatedReferenceFrame(const MotionExtractionOptions &, hkaReferenceFrameTypeEnum);
    virtual ~hkaDefaultAnimatedReferenceFrame();
    virtual void getReferenceFrame(float, hkQsTransformf &) const;
    virtual void getDeltaReferenceFrame(float, float, int, hkQsTransformf &, float, float) const;
    virtual float getDuration() const;
    hkVector4f m_up, m_forward;
    float m_duration;
    hkArray<hkVector4f> m_referenceFrameSamples;
};

extern int hkError_messageWarning(int, const char *, const char *, int);
extern const char str_Extracting_turning_motion_on_an_animatio[], str_Motion_Default_hkaDefaultAnimatedReferen[], str_For_best_results_try_moving_the_animatio[];
extern const hkQsTransformf hkQsTransformf_identityStorage_2;
extern hkQsTransformf sampleReferenceFrame(float, const hkQsTransformf *, int, float);

// The static projection call takes the four explicit arguments without an object.
// @f4-second-body 0x141f9f2c0
void hkaDefaultAnimatedReferenceFrame_project(const hkaDefaultAnimatedReferenceFrame::MotionExtractionOptions &options,
                   const hkQsTransformf &transform, const hkVector4f &previousProjection,
                   hkVector4f &projectionOut)
{
    const hkVector4f &forward = options.m_forward;
    const hkVector4f up = options.m_up;
    const hkVector4f &position = transform.m_translation;
    hkVector4f right, upMotion, forwardMotion, rightMotion;
    upMotion.setMul(position.dot<3>(up), up);
    right.setCross(up, forward);
    rightMotion.setMul(position.dot<3>(right), right);
    forwardMotion.setMul(position.dot<3>(forward), forward);
    projectionOut.setZero();
    if (options.m_allowFrontBack) projectionOut.add(forwardMotion);
    if (options.m_allowUpDown) projectionOut.add(upMotion);
    if (options.m_allowRightLeft) projectionOut.add(rightMotion);
    if (options.m_allowTurning) {
        hkQuaternionf rest;
        hkSimdFloat32 angle;
        transform.m_rotation.decomposeRestAxis(options.m_up, rest, angle);
        hkSimdFloat32 previousAngle = previousProjection.getComponent<3>();
        if (angle.isOk()) {
            const hkSimdFloat32 pi = hkSimdFloat32::getConstant<HK_QUADREAL_PI>();
            const hkSimdFloat32 twoPi = hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>();
            while ((angle - previousAngle).isGreater(pi)) angle.sub(twoPi);
            while ((angle - previousAngle).isLess(-pi)) angle.add(twoPi);
        }
        projectionOut.setW(angle);
    } else {
        projectionOut.zeroComponent<3>();
    }
}

// src: PC_PDB_2019 0x141f9e5d0
hkaDefaultAnimatedReferenceFrame::hkaDefaultAnimatedReferenceFrame(const MotionExtractionOptions &options,
                                                                   hkaReferenceFrameTypeEnum frameType)
    : hkaAnimatedReferenceFrame(frameType)
{
    int numSamples = options.m_numSamples;
    if (numSamples == -1)
        numSamples = options.m_numReferenceFrameTransforms;
    m_up = options.m_up;
    m_forward = options.m_forward;
    m_duration = options.m_referenceFrameDuration;
    hkSimdFloat32 step =
        hkSimdFloat32::fromFloat(m_duration) * hkSimdFloat32::fromInt32(numSamples - 1).reciprocal();
    const hkQsTransformf rootReferenceFrame = options.m_referenceFrameTransforms[0];
    hkVector4f previousProjection;
    {
        hkVector4f initialProjection;
        previousProjection.setZero();
        hkaDefaultAnimatedReferenceFrame_project(options, hkQsTransformf_identityStorage_2, previousProjection, initialProjection);
        previousProjection = initialProjection;
    }
    if (options.m_allowTurning)
    {
        hkVector4f right;
        right.setCross(options.m_up, options.m_forward);
        hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(0.01f);
        hkSimdFloat32 forwardError, rightError;
        forwardError.setAbs(previousProjection.dot<3>(options.m_forward));
        rightError.setAbs(previousProjection.dot<3>(right));
        if (forwardError.isGreater(tolerance) || rightError.isGreater(tolerance))
        {
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << str_Extracting_turning_motion_on_an_animatio;
                hkError_messageWarning(0xabba9245, assertBuf, str_Motion_Default_hkaDefaultAnimatedReferen, 89);
            }
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Some misalignment (" << forwardError.getReal() << ", " << rightError.getReal()
                     << ") found.";
                hkError_messageWarning(0xabba9245, assertBuf, str_Motion_Default_hkaDefaultAnimatedReferen, 90);
            }
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << str_For_best_results_try_moving_the_animatio;
                hkError_messageWarning(0xabba9245, assertBuf, str_Motion_Default_hkaDefaultAnimatedReferen, 91);
            }
        }
    }
    m_referenceFrameSamples.setSize(numSamples);
    for (int i = 0; i < numSamples; ++i)
    {
        hkSimdFloat32 time = hkSimdFloat32::fromInt32(i) * step;
        const hkQsTransformf rootPose =
            sampleReferenceFrame(time.getReal(), options.m_referenceFrameTransforms,
                                 options.m_numReferenceFrameTransforms, options.m_referenceFrameDuration);
        hkQsTransformf diff;
        diff.m_rotation.setMulInverse(rootPose.m_rotation, rootReferenceFrame.m_rotation);
        diff.m_translation.setSub(rootPose.m_translation, rootReferenceFrame.m_translation);
        diff.m_scale.setXYZ_0(hkVector4f::getConstant<HK_QUADREAL_1>());
        hkVector4f newProjection;
        hkaDefaultAnimatedReferenceFrame_project(options, diff, previousProjection, newProjection);
        previousProjection = newProjection;
        m_referenceFrameSamples[i] = newProjection;
    }
}
