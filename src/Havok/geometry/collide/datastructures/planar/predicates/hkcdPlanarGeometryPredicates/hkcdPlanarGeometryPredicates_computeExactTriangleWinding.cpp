// src: PC_PDB_2019 0x141ff69c0 (hkcdPlanarGeometryPredicates::computeExactTriangleWinding)
// src: PC_PDB_2019 0x141ff4720 (hkcdPlanarGeometryPredicates::computeIntersectionDeterminants)
// src: Havok 2014.1.0 SDK hkcdPlanarGeometryPredicates.h:115-120,151; hkInt128Vector4.inl; hkPlanarPrelude.h
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

// @f4-second-body 0x141ff4720
void __cdecl hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
    const Plane (&planes)[3],
    hkSimdInt<256>* detX,
    hkSimdInt<256>* detY,
    hkSimdInt<256>* detZ,
    hkSimdInt<256>* detW)
{
    hkInt64Vector4 nA, nB, nC;
    planes[0].getExactNormal(nA);
    planes[1].getExactNormal(nB);
    planes[2].getExactNormal(nC);

    hkInt128Vector4 nAB; nAB.setCross(nA, nB);
    hkInt128Vector4 nBC; nBC.setCross(nB, nC);
    hkInt128Vector4 nCA; nCA.setCross(nC, nA);

    hkSimdInt<128> oA, oB, oC;
    planes[0].getExactOffset(oA);
    planes[1].getExactOffset(oB);
    planes[2].getExactOffset(oC);

    if (detX)
    {
        hkSimdInt<256> px;
        px.setMul(oA, nBC.m_x);
        px.addMul(oB, nCA.m_x);
        px.addMul(oC, nAB.m_x);
        detX->setNeg(px);
    }
    if (detY)
    {
        hkSimdInt<256> py;
        py.setMul(oA, nBC.m_y);
        py.addMul(oB, nCA.m_y);
        py.addMul(oC, nAB.m_y);
        detY->setNeg(py);
    }
    if (detZ)
    {
        hkSimdInt<256> pz;
        pz.setMul(oA, nBC.m_z);
        pz.addMul(oB, nCA.m_z);
        pz.addMul(oC, nAB.m_z);
        detZ->setNeg(pz);
    }
    if (detW)
    {
        *detW = nBC.dot<3>(nA);
    }
}

hkcdPlanarGeometryPredicates::Winding __cdecl hkcdPlanarGeometryPredicates::computeExactTriangleWinding(
    const Plane (&planesA)[3],
    const Plane (&planesB)[3],
    const Plane (&planesC)[3],
    const Plane& supportPlane,
    int axisX, int axisY, int axisZ)
{
    hkSimdInt<256> dAX, dAY, ad;
    hkSimdInt<256> dBX, dBY, dB;
    hkSimdInt<256> dCX, dCY, dC;
    {
        hkSimdInt<256>* detPtrs[3] = { 0 };
        detPtrs[axisX] = &dAX;
        detPtrs[axisY] = &dAY;
        computeIntersectionDeterminants(planesA, detPtrs[0], detPtrs[1], detPtrs[2], &ad);

        detPtrs[axisX] = &dBX;
        detPtrs[axisY] = &dBY;
        computeIntersectionDeterminants(planesB, detPtrs[0], detPtrs[1], detPtrs[2], &dB);

        detPtrs[axisX] = &dCX;
        detPtrs[axisY] = &dCY;
        computeIntersectionDeterminants(planesC, detPtrs[0], detPtrs[1], detPtrs[2], &dC);
    }

    const int lhsSign = hkSimdInt<256>::compareFractions(dAX, ad, dBX, dB) * hkSimdInt<256>::compareFractions(dBY, dB, dCY, dC);
    const int rhsSign = hkSimdInt<256>::compareFractions(dAY, ad, dBY, dB) * hkSimdInt<256>::compareFractions(dBX, dB, dCX, dC);

    int negateWinding = 0;
    {
        const int rhsZero = 1 - (rhsSign & 1);
        const int lhsZero = 1 - (lhsSign & 1);
        const int rhsNeg = (rhsSign >> 1) & 1;
        const int lhsNeg = (lhsSign >> 1) & 1;
        const int key = (rhsZero << 3) | (rhsNeg << 2) | (lhsZero << 1) | lhsNeg;
        const int tableEntry = (0x5252ae03 >> (key << 1)) & 3;

        hkInt64Vector4 normal;
        supportPlane.getExactNormal(normal);
        negateWinding = static_cast<int>((normal.getComponent(axisZ) >> 63L) & 1);

        if (tableEntry != 3)
        {
            const Winding w = static_cast<Winding>(tableEntry - 1);
            return negateWinding ? static_cast<Winding>(-w) : w;
        }

        negateWinding = (key == 5) ? (1 - negateWinding) : negateWinding;
    }

    {
        hkSimdInt<512> topL;
        topL.setMul(dB, dAX);
        topL.subMul(ad, dBX);
        topL.setAbs(topL);

        hkSimdInt<512> botL;
        botL.setMul(dB, dAY);
        botL.subMul(ad, dBY);
        botL.setAbs(botL);

        hkSimdInt<512> bcX;
        bcX.setMul(dC, dBX);
        bcX.subMul(dB, dCX);
        bcX.setAbs(bcX);

        hkSimdInt<512> bcY;
        bcY.setMul(dC, dBY);
        bcY.subMul(dB, dCY);
        bcY.setAbs(bcY);

        const Winding w = static_cast<Winding>(hkSimdInt<512>::compareFractions(topL, botL, bcX, bcY));
        return negateWinding ? static_cast<Winding>(-w) : w;
    }
}
