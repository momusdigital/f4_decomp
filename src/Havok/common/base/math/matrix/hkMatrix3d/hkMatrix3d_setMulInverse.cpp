#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x141ab1840
void hkMatrix3d::setMulInverse(const hkMatrix3d& aTb,const hkRotationd& cTb){
 hkMatrix3d transposed;transposed._setTranspose(cTb);
 hkMatrix3d result;
 for(int i=2;i>=0;--i) result.getColumn(i)._setRotatedDir(aTb,transposed.getColumn(i));
 *this=result;
}

