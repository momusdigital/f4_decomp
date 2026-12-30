#pragma once
#include "f4_common.h"

// How an actor stands.  src: PC_PDB_2019 ActorStance
class ActorStance {
public:
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};
