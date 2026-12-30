// AnimationGraph: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"

class BGSActionData;

class AnimationGraph : public BSTSingletonSDM<AnimationGraph,BSTSingletonSDMOpStaticBuffer>
{
public:
    bool ProcessEvent(BGSActionData &);
};   // 0x1
