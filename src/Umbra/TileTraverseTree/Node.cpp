// Functions of Umbra/TileTraverseTree/Node in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142911c90
struct LocalS { unsigned short v00; };
void Umbra_TileTraverseTree_Node_clear(LocalS* self) { self->v00 = 0; }
