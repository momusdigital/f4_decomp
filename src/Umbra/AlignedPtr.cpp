// Functions of Umbra/AlignedPtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stdlib.h>

// @f4 0x1428a2e10
void* Umbra_AlignedPtr_Umbra_ImpTile_ctor(void** self) { *self = NULL; return self; }

// @f4 0x1428a3230
void* Umbra_AlignedPtr_Umbra_ImpTile_operator_assign(void** self, void* value) { *self = value; return self; }
