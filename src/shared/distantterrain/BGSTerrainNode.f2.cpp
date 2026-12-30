// Functions of shared/distantterrain/BGSTerrainNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "types/BGSTerrainManager.h"
#include "types/BGSTerrainChunk.h"
#include "types/BGSDistantObjectBlock.h"
#include "types/BGSDistantTreeBlock.h"
#include "types/BGSTerrainNode.h"

// @f4 0x1407c6070  shared/distantterrain/BGSTerrainNode.cpp:904

namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }
namespace BSResource
{
    template<class Traits> class EntryDB;
    template<class Traits, class Database> struct EntryDBTraits { struct CArgs; };
    template<class Resource, class Args> struct Entry;
    template<class EntryType, class Database> class RHandleType { EntryType* entry; };
    template<class Resource, class Traits> struct TerrainHandleTypes
    {
        typedef EntryDB<Traits> Database;
        typedef typename EntryDBTraits<Traits, Database>::CArgs Args;
        typedef RHandleType<Entry<Resource*, Args>, Database> Handle;
    };
}

extern float BGSTerrainNode_fCellWidth;


// src: PC_PDB_2019 0x1407c6070
bool BGSTerrainNode::GetPointIsInNode(const NiPoint3& aPoint)
{
    const unsigned cells = (uiNodeState >> 21) & 0x3fcu;
    const float cellSize = BGSTerrainNode_fCellWidth;
    const float halfSize = (cellSize * 0.5f) * cells;
    const float centerOffset = cells * cellSize * 0.5f;
    const NiPoint3 center = {sBaseCellX * cellSize + centerOffset, sBaseCellY * cellSize + centerOffset, 0.0f};

    if (fabsf(aPoint.y - center.y) > halfSize)
        return false;
    if (fabsf(aPoint.x - center.x) > halfSize)
        return false;
    return true;
}
