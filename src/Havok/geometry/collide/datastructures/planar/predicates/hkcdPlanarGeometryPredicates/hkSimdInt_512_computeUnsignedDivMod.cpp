#include "hkPlanarPrelude.h"
void (__cdecl *force_emit)(const hkSimdInt<512>&, const hkSimdInt<512>&, hkSimdInt<512>&, hkSimdInt<512>&) = &hkSimdInt<512>::computeUnsignedDivMod;
