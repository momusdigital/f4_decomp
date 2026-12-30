#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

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
        if (N == 0)
        {
            hkVector4f angB; angB.setMul(jacAngB, jacAngB); angB.zeroComponent<3>();
            angB.mul(invInertiaB);
            effm.add(angB);
        }
        jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm.horizontalAdd<3>());
    }

    template <int N>
    void calcAngularJac(
        const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkRotationf& orientB, const hkVector4f& invInertiaB,
        const hkVector4f& direction, const hkSimdFloat32& effmFactor,
        hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
    {
        hkVector4f negDir; negDir.setNeg<4>(direction);
        hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(orientA, direction);
        *jacAngA = angAxisAL;
        hkVector4f angAxisBL;
        if (N == 0)
        {
            angAxisBL._setRotatedInverseDir(orientB, negDir);
        }
        else
        {
            angAxisBL.setZero();
        }
        *jacAngB = angAxisBL;
        calcEffMass<N>(angAxisAL, invInertiaA, angAxisBL, invInertiaB, effmFactor, jacEffm);
    }

    // src: PC_PDB_2019 0x1416c7a70
    template void calcAngularJac<0>(
        const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkRotationf& orientB, const hkVector4f& invInertiaB,
        const hkVector4f& direction, const hkSimdFloat32& effmFactor,
        hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm);
}
