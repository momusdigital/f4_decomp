// src: PC_PDB_2019 0x14169c810
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
void hkMatrix3f::invertSymmetric() { hkMatrix3f tmp(*this); setInverseSymmetric(tmp); }
