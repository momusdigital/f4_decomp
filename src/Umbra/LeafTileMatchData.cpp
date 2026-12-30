// Functions of Umbra/LeafTileMatchData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1428a41e0
namespace ns_Umbra_LeafTileMatchData_getMatchTreeCount {
struct LocalS { int v00; };
int Umbra_LeafTileMatchData_getMatchTreeCount(LocalS* self) { return self->v00 & 7; }
}   // namespace ns_Umbra_LeafTileMatchData_getMatchTreeCount

// @f4 0x1428a41f0
namespace ns_Umbra_LeafTileMatchData_getMatchTreeOfs {
struct LocalS { int v00; };
int Umbra_LeafTileMatchData_getMatchTreeOfs(LocalS* self) { return self->v00 >> 3; }
}   // namespace ns_Umbra_LeafTileMatchData_getMatchTreeOfs
