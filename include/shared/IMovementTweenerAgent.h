#pragma once
#include "f4_common.h"

class BSFixedString;
class IMovementTweenerAgent {
public:
    virtual ~IMovementTweenerAgent();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QPipelineStage();
};
