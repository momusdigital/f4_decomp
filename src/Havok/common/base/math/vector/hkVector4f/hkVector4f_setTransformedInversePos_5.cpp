#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
void (hkVector4f::*force_emit)(const hkQsTransformf&, hkVector4fParameter) = &hkVector4f::_setTransformedInversePos;
