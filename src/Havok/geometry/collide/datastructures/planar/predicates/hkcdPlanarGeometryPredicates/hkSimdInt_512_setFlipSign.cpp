#include "hkPlanarPrelude.h"
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<512>&, hkVector4fComparisonParameter) = &hkSimdInt<512>::setFlipSign;
