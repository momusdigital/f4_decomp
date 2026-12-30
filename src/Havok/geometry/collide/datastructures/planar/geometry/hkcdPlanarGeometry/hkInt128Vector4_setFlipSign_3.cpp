// src: PC_PDB_2019 0x141f156e0
#include "hkPlanarPrelude.h"

void (hkInt128Vector4::* g_flip3)(
    hkInt128Vector4Parameter,
    hkVector4fComparisonParameter) = &hkInt128Vector4::setFlipSign<3>;
