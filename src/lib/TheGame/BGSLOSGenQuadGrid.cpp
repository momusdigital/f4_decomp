// Functions of lib/TheGame/BGSLOSGenQuadGrid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142a6b9f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenQuadGrid {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenQuadGrid;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenQuadGrid(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenQuadGrid);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenQuadGrid

// @f4 0x142a6ba00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenQuadGrid {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenQuadGrid;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenQuadGrid(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenQuadGrid);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenQuadGrid

// @f4 0x142a6ba10  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSLOSGenQuadGrid;
extern float DEG_1_BGSLOSGenQuadGrid;

void init_DEG_1_BGSLOSGenQuadGrid()
{
    DEG_1_BGSLOSGenQuadGrid = DEG_TO_RAD_BGSLOSGenQuadGrid;
}

// @f4 0x142a6ba30  bscore/bscoremath.h:58
namespace ns_init_DEG_360_BGSLOSGenQuadGrid {
extern float DEG_1_BGSLOSGenQuadGrid;
extern float DEG_360_BGSLOSGenQuadGrid;

// Derives one global setting from another at startup.
void init_DEG_360_BGSLOSGenQuadGrid()
{
    DEG_360_BGSLOSGenQuadGrid = DEG_1_BGSLOSGenQuadGrid * 360.0f;
}
}   // namespace ns_init_DEG_360_BGSLOSGenQuadGrid

// @f4 0x142bc23c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenQuadGrid()
{
}

// @f4 0x142bc23d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenQuadGrid {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenQuadGrid()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenQuadGrid
