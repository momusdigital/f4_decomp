// src: PC_PDB_2019 0x141ddf230
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
void (hkMatrix4f::*force_emit)(const hkMatrix4f&, const hkMatrix4f&) = &hkMatrix4f::setMulAffine;
