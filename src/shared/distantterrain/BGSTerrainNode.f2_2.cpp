// Functions of shared/distantterrain/BGSTerrainNode in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x1407c7210  shared/distantterrain/BGSTerrainNode.cpp:764
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BGSTerrainManager: the lowest LOD at 0x20, the forced LOD at 0xa8/0xac; layout from its use)
class BGSTerrainManager
{
public:
    char cData00[0x20];
    unsigned int uiMinLOD;        // 0x20
    char cData24[0xa8 - 0x24];
    bool bForceLOD;               // 0xa8
    unsigned int uiForcedLOD;     // 0xac
};

extern float BGSTerrainNode_fCellWidth;   // the size of one cell
extern float BGSTerrainNode_Settings_fSplitDistanceMult;   // the split distance multiplier

// src: PC_PDB_2019 (BGSTerrainNode: pManager at 0x00, uiNodeState at 0x40, the base cell at 0x48)
class BGSTerrainNode
{
public:
    bool ShouldSplitTerrain(const NiPoint3& aViewPosition);
    // The node's size in cells, from its state.
    unsigned int GetSize() const { return (uiNodeState >> 21) & 0x3fc; }
    // Whether the node is marked to split regardless of distance.
    bool GetAlwaysSplit() const { return (uiNodeState >> 14) & 1; }

private:
    float GetRangeSq(const NiPoint3& aViewPosition);

public:
    BGSTerrainManager* pManager;     // 0x00
    char cData08[0x40 - 0x08];
    unsigned int uiNodeState;        // 0x40
    unsigned int uiNodeNumber;       // 0x44
    short sBaseCellX;                // 0x48
    short sBaseCellY;                // 0x4a
};

// src: PC_PDB_2019 0x1407c7210
bool BGSTerrainNode::ShouldSplitTerrain(const NiPoint3& aViewPosition)
{
    const unsigned int uiSize = GetSize();
    if (uiSize == pManager->uiMinLOD)
        return false;
    if (pManager->bForceLOD)
    {
        if (uiSize != pManager->uiForcedLOD)
            return true;
        return false;
    }
    if (GetAlwaysSplit())
        return true;
    const float fCellSize = BGSTerrainNode_fCellWidth;
    const NiPoint3 kMin(sBaseCellX * fCellSize, sBaseCellY * fCellSize, 0.0f);
    const float fHalfSize = uiSize * fCellSize * 0.5f;
    const NiPoint3 kCenter = kMin + NiPoint3(fHalfSize, fHalfSize, 0.0f);
    const NiPoint3 kDiff = kCenter - kMin;
    const float fSplitDistance = sqrtf(kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z) * BGSTerrainNode_Settings_fSplitDistanceMult;
    return GetRangeSq(aViewPosition) < fSplitDistance * fSplitDistance;
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
