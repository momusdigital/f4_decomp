// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfcb20
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkgpMesh_IConvexOverlap_vftable;
extern void* gIConvexOverlapImpl;

void atexit_gIConvexOverlapImpl()
{
    gIConvexOverlapImpl = &hkgpMesh_IConvexOverlap_vftable;
}
