// src: PC_PDB_2019 0x141ab00c0
#include "hkPlanarPrelude.h"

static auto s_fn = &hkVector4UtilImpl<double>::calculatePerpendicularVector;
extern "C" void* g_ref = &s_fn;
