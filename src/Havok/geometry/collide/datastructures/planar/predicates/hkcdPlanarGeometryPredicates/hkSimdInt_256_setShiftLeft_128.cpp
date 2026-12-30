#include "hkPlanarPrelude.h"
void (hkSimdInt<256>::*force_emit)(const hkSimdInt<256>&) = &hkSimdInt<256>::setShiftLeft<128>;
