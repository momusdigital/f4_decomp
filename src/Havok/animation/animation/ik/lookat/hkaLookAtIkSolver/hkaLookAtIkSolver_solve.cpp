#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: Havok 2014.1.0 SDK, Animation/Animation/Ik/LookAt/hkaLookAtIkSolver.h
class hkaLookAtIkSolver : public hkReferencedObject
{
  public:
    struct Setup
    {
        hkVector4f m_fwdLS;         // 0x00
        hkVector4f m_eyePositionLS; // 0x10
        hkVector4f m_limitAxisMS;   // 0x20
        float m_limitAngle;         // 0x30
    };
    struct RangeLimits
    {
        float m_limitAngleUp;    // 0x00
        float m_limitAngleDown;  // 0x04
        float m_limitAngleLeft;  // 0x08
        float m_limitAngleRight; // 0x0c
        hkVector4f m_upAxisMS;   // 0x10
    };
    static hkBool solve(const Setup &setup, const hkVector4f &targetMS, float gain,
                        hkQsTransformf &boneModelSpaceInOut, const RangeLimits *range);
    static void sphericalFromCartesian(hkVector4f &cartesianInSphericalOut);
    static void cartesianFromSpherical(hkVector4f &sphericalInCartesianOut);
};

// src: PC_PDB_2019 0x142036060
// Q14: Keep the two YZX products separate to preserve the operand order.
// The eye offset and the local forward direction define the eye plane.
static __forceinline hkVector4f eyeNormal(const hkVector4f &eyePosLS, const hkVector4f &fwdEye)
{
    hkVector4f perp;
    hkVector4f forwardYzx;
    forwardYzx.setPermutation<hkVectorPermutation::YZXW>(fwdEye);
    hkVector4f eyeYzx;
    eyeYzx.setPermutation<hkVectorPermutation::YZXW>(eyePosLS);
    hkVector4f negative;
    negative.setMul(eyePosLS, forwardYzx);
    hkVector4f positive;
    positive.setMul(eyeYzx, fwdEye);
    hkVector4f delta;
    delta.setSub(positive, negative);
    perp.setPermutation<hkVectorPermutation::YZXW>(delta);
    return perp;
}

hkBool hkaLookAtIkSolver::solve(const Setup &setup, const hkVector4f &targetMS, float gain,
                                hkQsTransformf &boneModelSpaceInOut, const RangeLimits *range)
{
    hkSimdFloat32 limitAngle = hkSimdFloat32::fromFloat(setup.m_limitAngle);
    if (range != 0)
    {
        hkSimdFloat32 limit;
        limitAngle.setFromFloat(range->m_limitAngleLeft);

        limitAngle.setAbs(limitAngle);
        limit.setFromFloat(range->m_limitAngleRight);
        limit.setAbs(limit);
        limitAngle.setMax(limitAngle, limit);
        limit.setFromFloat(range->m_limitAngleUp);
        limit.setAbs(limit);
        limitAngle.setMax(limitAngle, limit);
        limit.setFromFloat(range->m_limitAngleDown);
        limit.setAbs(limit);
        limitAngle.setMax(limitAngle, limit);
    }

    hkBool result = true;
    hkSimdFloat32 zero;
    zero.setZero();

    hkVector4f vec;
    vec.setSub(targetMS, boneModelSpaceInOut.m_translation);
    {
        const hkSimdFloat32 targetDist = vec.normalizeWithLength<3>();

        const hkVector4f &limitAxis = setup.m_limitAxisMS;
        if (limitAxis.dot<3>(vec) < hkSimdFloat32::fromFloat(hkMath::cos(limitAngle.getReal())))
        {
            hkVector4f cross;
            cross.setCross(limitAxis, vec);
            cross.normalize<3>();
            hkQuaternionf q;
            q.setAxisAngle(cross, limitAngle);
            result = false;

            // Rotate the limit axis onto the cone boundary. The three terms below
            // carry half the rotated vector until the final doubling.
            const hkVector4f &imag = q.getImag();
            hkVector4f imagYzx;
            imagYzx.setPermutation<hkVectorPermutation::YZXW>(imag);
            hkVector4f dirYzx;
            dirYzx.setPermutation<hkVectorPermutation::YZXW>(limitAxis);
            const hkSimdFloat32 dot = imag.dot<3>(limitAxis);
            hkVector4f axial;
            axial.setMul(imag, dot);
            const hkSimdFloat32 real = q.m_vec.getComponent<3>();
            const hkSimdFloat32 factor = real * real - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkVector4f positive;
            positive.setMul(dirYzx, imag);
            hkVector4f radial;
            radial.setMul(limitAxis, factor);
            hkVector4f negative;
            negative.setMul(imagYzx, limitAxis);
            hkVector4f axisCross;
            axisCross.setSub(positive, negative);
            axisCross.setPermutation<hkVectorPermutation::YZXW>(axisCross);
            hkVector4f lateral;
            lateral.setMul(axisCross, real);
            vec.setAdd(radial, axial);
            vec.add(lateral);
            vec.add(vec);
        }

        if (range)
        {
            hkVector4f side;
            // Save the direction for the comparison after the range clamp.
            const hkVector4f unclampedVec = vec;
            hkVector4f upAxis;
            upAxis.load<4, HK_IO_SIMD_ALIGNED>(&range->m_upAxisMS(0));
            side.setCross(upAxis, limitAxis);
            hkMatrix3f frame;
            frame.setCols(limitAxis, side, upAxis);

            hkVector4f limitedVec;
            hkMatrix3f inverse;
            inverse._setTranspose(frame);
            limitedVec._setRotatedDir(inverse, vec);
            sphericalFromCartesian(limitedVec);
            hkVector4f maxAngles;
            maxAngles.set(3.40282e+38f, range->m_limitAngleLeft, range->m_limitAngleUp, 0.0f);
            hkVector4f minAngles;
            minAngles.set(-3.40282e+38f, range->m_limitAngleRight, range->m_limitAngleDown, 0.0f);
            limitedVec.setMin(limitedVec, maxAngles);
            limitedVec.setMax(limitedVec, minAngles);
            cartesianFromSpherical(limitedVec);

            vec._setRotatedDir(frame, limitedVec);
            if (!vec.allEqual<3>(unclampedVec, hkSimdFloat32(1e-3f)))
            {
                result = false;
            }
        }

        {
            hkVector4f fwdMS;
            hkQuaternionf qCorrection;
            {
                auto bodyOrientation = boneModelSpaceInOut.m_rotation;
                fwdMS._setRotatedDir(bodyOrientation, setup.m_fwdLS);
            }

            {
                hkVector4f crossCorrection;
                crossCorrection.setCross(fwdMS, vec);
                hkSimdFloat32 sinAngle = crossCorrection.normalizeWithLength<3>();
                hkSimdFloat32 angle = hkSimdFloat32::fromFloat(hkMath::asin(sinAngle.getReal()) * gain);
                hkSimdFloat32 magnitude;
                magnitude.setAbs(sinAngle);
                if (magnitude < hkSimdFloat32::fromFloat(1e-6f))
                {
                    qCorrection.setIdentity();
                }
                else
                {
                    qCorrection.setAxisAngle(crossCorrection, angle);
                }
            }

            const hkVector4f &eyePosLS = setup.m_eyePositionLS;
            if (eyePosLS.lengthSquared<3>() > zero)
            {
                const hkVector4f &fwdEye = setup.m_fwdLS;
                hkVector4f perp;
                perp = eyeNormal(eyePosLS, fwdEye);
                perp.normalize<3>();
                perp.setCross(perp, fwdEye);
                perp.normalize<3>();
                const hkSimdFloat32 eyeDist = perp.dot<3>(eyePosLS) * perp.lengthInverse<3>();

                // Retain the expanded expression when correcting for the eye offset.
                const hkSimdFloat32 targetDist2 = targetDist * targetDist;
                const hkSimdFloat32 eyeDist2 = eyeDist * eyeDist;
                hkSimdFloat32 diff2;
                diff2.setSub(targetDist2, eyeDist2);
                diff2.setAbs(diff2);
                const hkSimdFloat32 side = diff2.sqrt();
                const hkSimdFloat32 side2 = side * side;
                hkSimdFloat32 sum;
                sum = -hkSimdFloat32::getConstant<HK_QUADREAL_2>() * targetDist2 * side2 +
                      hkSimdFloat32::getConstant<HK_QUADREAL_2>() * side2 * eyeDist2 +
                      targetDist2 * targetDist2 +
                      hkSimdFloat32::getConstant<HK_QUADREAL_2>() * targetDist2 * eyeDist2 + side2 * side2 +
                      eyeDist2 * eyeDist2;
                sum.setAbs(sum);
                const hkSimdFloat32 invTwo = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
                const hkSimdFloat32 radius = sum.sqrt() * invTwo / side;
                hkSimdFloat32 cosEye = eyeDist / radius;
                cosEye.setClamped(cosEye, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(),
                                  hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                hkSimdFloat32 origin;
                origin.setZero();
                const hkVector4fComparison validRadius = radius.notEqual(origin);
                hkSimdFloat32 eyeAngle;
                eyeAngle.setFromFloat(hkMath::acos(cosEye.getReal()));
                eyeAngle.zeroIfFalse(validRadius);
                const hkQuaternionf eyeOrientation = boneModelSpaceInOut.m_rotation;
                hkVector4f eyeMS;
                eyeMS._setRotatedDir(eyeOrientation, eyePosLS);
                hkVector4f axis;
                axis.setCross(fwdMS, eyeMS);
                axis.normalize<3>();
                hkQuaternionf q;
                q.setAxisAngle(axis, -eyeAngle);
                qCorrection.setMul(qCorrection, q);
            }

            boneModelSpaceInOut.m_rotation.setMul(qCorrection, boneModelSpaceInOut.m_rotation);
        }
    }
    return result;
}
