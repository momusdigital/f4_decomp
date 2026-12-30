#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141ab19e0
void hkMatrix3d::setMulInverseMul(const hkRotationd& bTa, const hkMatrix3d& bTc)
{
    hkMatrix3d inverse;
    inverse._setTranspose(bTa);
    const hkVector4d& xAxis = inverse.getColumn<0>();
    const hkVector4d& yAxis = inverse.getColumn<1>();
    const hkVector4d& zAxis = inverse.getColumn<2>();
    for (int i = 0; i < 3; ++i) {
        const hkVector4d column = bTc.getColumn(i);
        hkVector4d scaledX;
        hkVector4d scaledY;
        hkVector4d scaledZ;
        scaledX.setMul(column.getComponent<0>(), xAxis);
        scaledY.setMul(column.getComponent<1>(), yAxis);
        scaledZ.setMul(column.getComponent<2>(), zAxis);
        hkVector4d rotated;
        rotated.setAdd(scaledY, scaledX);
        rotated.add(scaledZ);
        getColumn(i) = rotated;
    }
}
