// Functions of Havok/animation/animation/motion/parameterized/hkaParameterizeAnimationUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkaAnimatedReferenceFrame.h"
#include "types/hkaParameterizeAnimationUtil.h"

// @f4 0x142013880  Havok/animation/animation/motion/parameterized/hkaParameterizeAnimationUtil.cpp:135
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2


template<class T> class hkLocalBuffer {
public:
    __forceinline hkLocalBuffer(int count) : data(hkAllocateStack<T>(count)), size(count) {}
    __forceinline ~hkLocalBuffer() { hkDeallocateStack(data, size); }
    T* data;
    int size;
};

// @f4-second-body 0x142014140
void hkaParameterizeAnimationUtil_projectPointOntoCircle(const hkVector4f& pointIn, const hkVector4f& center, float radius, hkVector4f& pointOut)
{
    pointOut.setSub(pointIn, center);
    pointOut.normalize<3>();
    pointOut.mul(hkSimdFloat32::fromFloat(radius));
    pointOut.add(center);
}


// src: shared symbol map, 0x142013880
hkBool hkaParameterizeAnimationUtil::computeTurnParameters(const hkaAnimatedReferenceFrame* referenceFrame, float sampleRate,
    const hkVector4f& sideAxis, const hkVector4f& forwardAxis, const hkVector4f& upAxis, float& outRotationAngle, float& outRadius,
    hkVector4f& outRadiusDir)
{
    int numPoints = static_cast<int>(referenceFrame->getDuration() / sampleRate);
    hkLocalBuffer<hkVector4f> points(numPoints);
    for (int i = 0; i < numPoints; ++i) {
        hkQsTransformf motion;
        referenceFrame->getReferenceFrame(i * sampleRate, motion);
        points.data[i] = motion.m_translation;
    }
    hkSimdFloat32 length;
    {
        hkVector4f center;
        center.setZero();
        if (fitCircle(points.data, numPoints, sideAxis, forwardAxis, center, outRadius) == HK_FAILURE)
            return false;

        outRadiusDir.setNormalizedEnsureUnitLength<3>(center);
        length.setZero();
        float radius = outRadius;
        hkVector4f previous;
        hkaParameterizeAnimationUtil_projectPointOntoCircle(points.data[0], center, radius, previous);
        for (int i = 1; i < numPoints; ++i) {
            hkVector4f point;
            hkaParameterizeAnimationUtil_projectPointOntoCircle(points.data[i], center, radius, point);
            hkVector4f delta;
            delta.setSub(point, previous);
            length.add(delta.length<3>());
            previous = point;
        }
    }
    hkSimdFloat32 sum, previousAngle;
    sum.setZero();
    previousAngle.setZero();
    for (int i = 0; i < numPoints; ++i) {
        hkQsTransformf motion;
        referenceFrame->getReferenceFrame(i * sampleRate, motion);
        hkQuaternionf restOut;
        hkSimdFloat32 angle;
        motion.m_rotation.decomposeRestAxis(upAxis, restOut, angle);
        const hkSimdFloat32 pi = hkSimdFloat32::getConstant<HK_QUADREAL_PI>();
        const hkSimdFloat32 turn = hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>();
        while ((angle - previousAngle).isGreater(pi))
            angle.sub(turn);
        while ((angle - previousAngle).isLess(-pi))
            angle.add(turn);
        sum.add(angle);
        previousAngle = angle;
    }
    hkSimdFloat32 sign;
    sign.setFlipSign(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), sum.lessEqualZero());
    outRotationAngle = ((length / hkSimdFloat32::fromFloat(outRadius)) * sign).getReal();
    return true;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
