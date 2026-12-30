#define hkVector4dComparison_maskToComparison_hkcdPlanarGeometry hkVector4dComparison_maskToComparison_hkcdPlanarGeometryPredicates
#include "f4_common.h"
extern "C" __declspec(align(16)) const __int64 hkVector4dComparison_maskToComparison_hkcdPlanarGeometryPredicates[4 * 2]; // Four comparison masks, each with two double lanes.
#include "hkPlanarPrelude.h"

namespace hkcdPlanarGeometryPredicatesImpl
{
    // src: PC_PDB_2019 0x141ff7120
    hkBool32 __cdecl approxCompareFractions(
        hkSimdDouble64Parameter origA, hkSimdDouble64Parameter origB,
        hkSimdDouble64Parameter origC, hkSimdDouble64Parameter origD,
        hkSimdDouble64Parameter errAC, hkSimdDouble64Parameter errBD, int& cmpOut)
    {
        const hkSimdDouble64 eps = hkSimdDouble64::fromFloat(1.0 / (1 << 24));

        hkVector4dComparison maskYZ;
        maskYZ.set<hkVector4ComparisonMask::MASK_YZ>();
        hkVector4dComparison maskXW;
        maskXW.set<hkVector4ComparisonMask::MASK_XW>();
        hkVector4d vErrAC;
        vErrAC.setAll(errAC);
        vErrAC.setFlipSign(vErrAC, maskYZ);
        hkVector4d vErrBD;
        vErrBD.setAll(errBD);
        vErrBD.setFlipSign(vErrBD, maskXW);
        const hkVector4d& vMax = hkVector4d::getConstant<HK_QUADREAL_MAX>();

        hkSimdDouble64 loAB, hiAB;
        {
            hkVector4d num;
            num.setAll(origA);
            num.add(vErrAC);
            hkVector4d den;
            den.setAll(origB);
            den.add(vErrBD);
            hkVector4d q;
            q.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(num, den);
            hkVector4d huge = vMax;
            huge.setFlipSign(huge, num.lessZero());
            q.setSelect(den.equalZero(), huge, q);
            loAB = q.horizontalMin<4>();
            loAB.setSubMul(loAB, loAB, eps);
            hiAB = q.horizontalMax<4>();
            hiAB.setAddMul(hiAB, hiAB, eps);
        }

        hkSimdDouble64 loCD, hiCD;
        {
            hkVector4d num;
            num.setAll(origC);
            num.add(vErrAC);
            hkVector4d den;
            den.setAll(origD);
            den.add(vErrBD);
            hkVector4d q;
            q.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(num, den);
            hkVector4d huge = vMax;
            huge.setFlipSign(huge, num.lessZero());
            q.setSelect(den.equalZero(), huge, q);
            loCD = q.horizontalMin<4>();
            hiCD = q.horizontalMax<4>();
            hiCD.setAddMul(hiCD, hiCD, eps);
        }

        if (hiCD.less(loAB).anyIsSet())
        {
            cmpOut = 1;
            return 1;
        }
        if (hiAB.less(loCD - loCD * eps).anyIsSet())
        {
            cmpOut = -1;
            return 1;
        }
        return 0;
    }
}
