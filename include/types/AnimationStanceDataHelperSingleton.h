// AnimationStanceDataHelperSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"

struct SubgraphIdentifier;

class AnimationStanceDataHelperSingleton : public BSTSingletonSDM<AnimationStanceDataHelperSingleton,BSTSingletonSDMOpStaticBuffer>
{
public:
    void RemoveStanceDataForSubgraph(const SubgraphIdentifier &);

    __declspec(align(8)) uint8_t StanceDataMap[0x30];   // BSTHashMap<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiv, 0x8
    BSReadWriteLock InternalsLock;   // 0x38
};   // 0x40
