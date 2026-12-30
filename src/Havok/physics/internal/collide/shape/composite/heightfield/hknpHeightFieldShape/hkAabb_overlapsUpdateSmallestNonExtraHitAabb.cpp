// src: PC_PDB_2019 0x1414fdd30
#include "hkPlanarPrelude.h"

static auto s_fn = &hkAabb::overlapsUpdateSmallestNonExtraHitAabb;
extern "C" void* g_ref = &s_fn;
