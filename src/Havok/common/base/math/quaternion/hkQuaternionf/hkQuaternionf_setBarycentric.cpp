// src: rebuilt from the listing, the PDB line map and layouts; hkQuaternionf.cpp (setBarycentric body) is not in the SDK source tree, only the declaration at hkQuaternionf.h:156
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkQuaternionf
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_2
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkQuaternionf[16*4];
#include "hkPlanarPrelude.h"

void hkQuaternionf::setBarycentric(const hkQuaternionf* __restrict qVerts, hkVector4fParameter vLambda)
{
    hkVector4f p1; p1.setPermutation<hkVectorPermutation::YZXW>(vLambda);
    hkVector4f p2; p2.setPermutation<hkVectorPermutation::ZXYW>(vLambda);
    hkVector4f sum; sum.setAdd(p1, p2);
    const int i = sum.getIndexOfMaxAbsComponent<3>();
    const int j = (1 << i) & 3;
    const int k = (1 << j) & 3;
    const hkSimdFloat32 l12 = sum.getComponent(i);
    const hkSimdFloat32 l2 = p2.getComponent(i);
    hkSimdFloat32 al; al.setAbs(l12);
    hkSimdFloat32 u;
    u.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(l2, l12);
    hkSimdFloat32 zero; zero.setZero();
    u.setSelect(al.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), u, zero);

    const hkVector4f vi = qVerts[i].m_vec;
    const hkVector4f vj = qVerts[j].m_vec;
    hkVector4f vk = qVerts[k].m_vec;
    hkQuaternionf q0;
    hkQuaternionf qC;
    {
        hkQuaternionf q1; q1.m_vec = vj;
        qC.m_vec = vk;
        q0.m_vec.setFlipSign(vi, vi.dot<4>(vj));
        q0.setSlerp(q0, q1, l12);
    }
    {
        hkQuaternionf qB;
        vk.mul(vi);
        qB.m_vec.setFlipSign(vi, vk.horizontalAdd<4>());
        qB.setSlerp(qB, qC, l12);
        q0.m_vec.setFlipSign(q0.m_vec, q0.m_vec.dot<4>(qB.m_vec));
        setSlerp(q0, qB, u);
    }
}
