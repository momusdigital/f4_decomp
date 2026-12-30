#include "hkPlanarPrelude.h"
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<512>&, int) = &hkSimdInt<512>::setShiftRight;
