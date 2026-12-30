#include "f4_common.h"

#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_piOver2 hkMath_hkSse_piOver2
#include "hkPlanarPrelude.h"

typedef hkSimdFloat32 (*PF_)(hkSimdFloat32 const &);
PF_ volatile keep_fn = &hkVector4UtilImpl<float>::aCos;
