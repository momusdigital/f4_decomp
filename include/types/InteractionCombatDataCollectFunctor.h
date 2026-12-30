// InteractionCombatDataCollectFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/SubgraphIdentifier.h"
#include "types/IAnimationEventDataForEachFunctor.h"

struct ImportantEventData;

class InteractionCombatDataCollectFunctor : public IAnimationEventDataForEachFunctor
{
public:
    virtual ~InteractionCombatDataCollectFunctor();
    virtual int AnimationEventDataOperator(const ImportantEventData &);

    SubgraphIdentifier Identifier;   // 0x8
    __declspec(align(8)) uint8_t rCombatData[0x8];   // BSScrapArray<InteractionUtils::InteractionCombatData> &, 0x10
    bool bSuccess;   // 0x18
};   // 0x20
