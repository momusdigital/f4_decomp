#include "hkPlanarPrelude.h"
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<256>&, const hkSimdInt<256>&) = &hkSimdInt<512>::setUnsignedAdd;
