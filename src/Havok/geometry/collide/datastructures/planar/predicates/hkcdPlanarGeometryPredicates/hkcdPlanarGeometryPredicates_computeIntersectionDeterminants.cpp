// src: PC_PDB_2019 0x141ff4720
extern "C" {
    extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates[16 * 4];
    extern __declspec(align(16)) const long long hkVector4dComparison_maskToComparison_hkcdPlanarGeometryPredicates[4 * 2];
}
#define hkVector4dComparison_maskToComparison_hkcdPlanarGeometry hkVector4dComparison_maskToComparison_hkcdPlanarGeometryPredicates
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141ff4720
void __cdecl hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
    const Plane (&planes)[3],
    hkSimdInt<256>* outDetX,
    hkSimdInt<256>* outDetY,
    hkSimdInt<256>* outDetZ,
    hkSimdInt<256>* outDetW)
{
    hkInt64Vector4 iNrm0, iNrmB, iNrmC;
    planes[0].getExactNormal(iNrm0);
    planes[1].getExactNormal(iNrmB);
    planes[2].getExactNormal(iNrmC);

    hkInt128Vector4 nAB; nAB.setCross(iNrm0, iNrmB);
    hkInt128Vector4 nBC; nBC.setCross(iNrmB, iNrmC);
    hkInt128Vector4 nCA; nCA.setCross(iNrmC, iNrm0);

    hkSimdInt<128> iOffset0, iOffset1, iOffset2;
    planes[0].getExactOffset(iOffset0);
    planes[1].getExactOffset(iOffset1);
    planes[2].getExactOffset(iOffset2);

    if ( outDetX )
    {
        hkSimdInt<256> d;
        d.setMul(iOffset0, nBC.m_x);
        d.addMul(iOffset1, nCA.m_x);
        d.addMul(iOffset2, nAB.m_x);
        outDetX->setNeg(d);
    }
    if ( outDetY )
    {
        hkSimdInt<256> d;
        d.setMul(iOffset0, nBC.m_y);
        d.addMul(iOffset1, nCA.m_y);
        d.addMul(iOffset2, nAB.m_y);
        outDetY->setNeg(d);
    }
    if ( outDetZ )
    {
        hkSimdInt<256> d;
        d.setMul(iOffset0, nBC.m_z);
        d.addMul(iOffset1, nCA.m_z);
        d.addMul(iOffset2, nAB.m_z);
        outDetZ->setNeg(d);
    }
    if ( outDetW )
    {
        *outDetW = nBC.dot<3>(iNrm0);
    }
}
