// src: PC_PDB_2019 0x140069660
#include "hkPlanarPrelude.h"

static auto s_fn = &hkVector4UtilImpl<float>::rotatePoints;
extern "C" void* g_ref = &s_fn;
