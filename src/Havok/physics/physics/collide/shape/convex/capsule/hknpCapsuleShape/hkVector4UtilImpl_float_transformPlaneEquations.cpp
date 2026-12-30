// src: PC_PDB_2019 0x141659910
#include "hkPlanarPrelude.h"

static auto s_fn = &hkVector4UtilImpl<float>::transformPlaneEquations;
extern "C" void* g_ref = &s_fn;
