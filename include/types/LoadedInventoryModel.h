// LoadedInventoryModel: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BaseLoadedInventoryModel.h"

class NiCamera;
class NiNode;

struct LoadedInventoryModel : public BaseLoadedInventoryModel
{
public:
    void Update();

    __declspec(align(8)) uint8_t LocationRotationInterp[0x48];   // BSTInterpolator<RotationPositionInfo,EaseInEaseOutInterpolator,GetCurrentRotationPositionF, 0x40
    NiNode *pLightOffsetNode;   // 0x88
    unsigned __int64 ItemHash;   // 0x90
    NiCamera *pRenderCamera;   // 0x98
};   // 0xa0
