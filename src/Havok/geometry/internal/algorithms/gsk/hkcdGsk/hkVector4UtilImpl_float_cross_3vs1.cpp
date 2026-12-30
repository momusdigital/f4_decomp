// src: PC_PDB_2019 0x1415172d0
#include "hkPlanarPrelude.h"

static auto s_fn = &hkVector4UtilImpl<float>::cross_3vs1;
extern "C" void* g_ref = &s_fn;
