#include "f4_common.h"
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
// src: PC_PDB_2019 0x1419b8fe0
hkSimdFloat32 hkVectorNf::length()const{return lengthSquared().sqrt();}
