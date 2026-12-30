// UniqueBehaviorServerHelper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"

class UniqueBehaviorServerHelper : public BSTSingletonSDM<UniqueBehaviorServerHelper,BSTSingletonSDMOpStaticBuffer>
{
public:
    BSSpinLock InternalsLock;   // 0x4
    __declspec(align(8)) uint8_t UniqueBehaviorMap[0x30];   // BSTHashMap<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTDefaultScat, 0x10
    __declspec(align(8)) uint8_t UniqueBehaviorToOriginalMap[0x30];   // BSTHashMap<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTDefaultScatterTable>, 0x40
};   // 0x70
