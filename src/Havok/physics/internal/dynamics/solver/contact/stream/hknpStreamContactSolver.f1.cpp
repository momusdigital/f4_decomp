// Functions of Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416c8370  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1329
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    template <int N>
    __forceinline void calcEffMass(
        hkVector4fParameter jacAngA, hkVector4fParameter invInertiaA,
        hkVector4fParameter jacAngB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor, hkSimdFloat32& jacEffm)
    {
        hkVector4f angA; angA.setMul(jacAngA, jacAngA); angA.zeroComponent<3>();
        hkVector4f effm; effm.setMul(angA, invInertiaA);
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB; angB.setMul(jacAngB, jacAngB); angB.zeroComponent<3>();
            angB.mul(invInertiaB);
            effm.add(angB);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            sm = invInertiaA;
        }
        effm.setW(sm);
        jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm.horizontalAdd<4>());
    }

    template <int N>
    void calcLinearJac(
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
        const hkVector4f& position, const hkVector4f& direction, const hkSimdFloat32& effmFactor,
        hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
    {
        hkVector4f armA; armA.setSub(position, comA);
        hkVector4f angAxisA; angAxisA.setCross(armA, direction);
        hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(orientA, angAxisA);
        *jacAngA = angAxisAL;
        if (N == 0)
        {
            hkVector4f armB; armB.setSub(position, comB);
            hkVector4f angAxisB; angAxisB.setCross(direction, armB);
            hkVector4f angAxisBL; angAxisBL._setRotatedInverseDir(orientB, angAxisB);
            *jacAngB = angAxisBL;
            calcEffMass<N>(angAxisAL, invInertiaA, angAxisBL, invInertiaB, effmFactor, jacEffm);
        }
        else
        {
            jacAngB->setZero();
            calcEffMass<N>(angAxisAL, invInertiaA, *jacAngB, invInertiaB, effmFactor, jacEffm);
        }
    }

    // src: PC_PDB_2019 0x1416c8370
    template void calcLinearJac<1>(
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
        const hkVector4f& position, const hkVector4f& direction, const hkSimdFloat32& effmFactor,
        hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
