#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141507f00
void hkTransformf::setMulMulInverse(const hkTransformf& wTa, const hkTransformf& wTb)
{
    hkRotationf inverseRotation;
    inverseRotation._setTranspose(wTb.getRotation());
    hkRotationf rotation;
    {
        hkMatrix3f unaliased;
        unaliased.getColumn<0>() = wTa.getColumn<0>();
        unaliased.getColumn<2>() = wTa.getColumn<2>();
        unaliased.getColumn<1>() = wTa.getColumn<1>();
        int i = 2;
        do
        {
            rotation.getColumn(i)._setRotatedDir(unaliased, inverseRotation.getColumn(i));
        } while (--i >= 0);
    }
    hkVector4f offset;
    offset._setRotatedDir(rotation, wTb.getTranslation());
    hkVector4f translation;
    translation.setSub(wTa.getTranslation(), offset);
    set(rotation, translation);
}

