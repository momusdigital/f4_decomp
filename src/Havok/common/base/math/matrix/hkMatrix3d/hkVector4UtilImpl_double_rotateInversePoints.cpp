// src: PC_PDB_2019 0x141ab4400
#include "hkPlanarPrelude.h"

static auto s_fn = &hkVector4UtilImpl<double>::rotateInversePoints;
extern "C" void* g_ref = &s_fn;
