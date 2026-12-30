#pragma once
#include "f4_common.h"

class CombatPathBuilder {
public:
    // src: PC_PDB_2019
    enum STATE
    {
        NORMAL,
        RESUMING,
        RETRYING,
        WAITING,
        SUCCESS,
        FAILURE,
    };

    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};
