#include "hkPlanarPrelude.h"
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<512>&, const hkSimdInt<512>&) = &hkSimdInt<512>::setUnsignedMul;
