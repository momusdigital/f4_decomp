#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x14169c580
void hkMatrix3f::setCrossSkewSymmetric(hkVector4fParameter r)
{
    hkSimdFloat32 zero;
    zero.setZero();

    hkSimdFloat32 rx = r.getComponent<0>();
    hkSimdFloat32 ry = r.getComponent<1>();
    hkSimdFloat32 rz = r.getComponent<2>();

    m_col0.set(zero, rz, -ry, zero);
    m_col1.set(-rz, zero, rx, zero);
    m_col2.set(ry, -rx, zero, zero);
}
