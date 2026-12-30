#include "f4_common.h"
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#include "hkPlanarPrelude.h"
#undef hkSse_doubleOne
#undef hkSse_D_signMask
#undef hkSse_D_piOver2
#undef hkSse_D_piOver4

// src: PC_PDB_2019 0x141aafde0
typedef hkSimdDouble64 (__cdecl *AcosFunction)(hkSimdDouble64Parameter);
extern AcosFunction const hkVector4UtilAcos = &hkVector4UtilImpl<hkDouble64>::aCos;