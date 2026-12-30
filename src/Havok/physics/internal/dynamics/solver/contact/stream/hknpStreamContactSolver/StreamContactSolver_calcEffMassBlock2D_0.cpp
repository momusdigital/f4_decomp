#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline const hkSimdFloat32 getEffMassSr() const
    {
        return m_angular[0].getW();
    }
};

namespace StreamContactSolver
{
    __forceinline const hkSimdFloat32 reciprocal(hkSimdFloat32Parameter x)
    {
        hkSimdFloat32 r; r.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(x);
        return r;
    }

    template <int N>
    __forceinline const hkSimdFloat32 calcNonDiag(
        hkVector4fParameter invInertiaA, const hkp1Lin2AngJacobian& jacA,
        hkVector4fParameter invInertiaB, const hkp1Lin2AngJacobian& jacB)
    {
        hkVector4f lin; lin.setMul(jacA.m_linear0, jacB.m_linear0);
        hkVector4f angA; angA.setMul(jacA.m_angular[0], jacB.m_angular[0]);
        angA.mul(invInertiaA);
        hkVector4f linA; linA.setMul(lin, invInertiaA.getW());
        if (N == 0)
        {
            hkVector4f angB; angB.setMul(jacA.m_angular[1], jacB.m_angular[1]);
            angB.mul(invInertiaB);
            angA.add(angB);
            hkVector4f linB; linB.setMul(lin, invInertiaB.getW());
            linA.add(linB);
        }
        angA.add(linA);
        return angA.horizontalAdd<3>();
    }

    template <int N>
    void calcEffMassBlock2D(
        const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA,
        const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB,
        const hkSimdFloat32& effmFactor,
        hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD)
    {
        const hkSimdFloat32 nonDiag = calcNonDiag<N>(invInertiaA, jacA, invInertiaB, jacB);
        const hkSimdFloat32 a = effmFactor * reciprocal(jacA.getEffMassSr());
        const hkSimdFloat32 b = effmFactor * reciprocal(jacB.getEffMassSr());
        const hkSimdFloat32 det = a * b - nonDiag * nonDiag;
        hkSimdFloat32 idet; idet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);
        invA = idet * b;
        invC = idet * a;
        invD = -nonDiag * idet;
    }

    // src: PC_PDB_2019 0x1416c7ea0
    template void calcEffMassBlock2D<0>(
        const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA,
        const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB,
        const hkSimdFloat32& effmFactor,
        hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD);
}
