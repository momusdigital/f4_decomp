#pragma once
#include "f4_common.h"

class hkbBehaviorGraph;
class IBehaviorGraphSymbolSwapSingleton {
public:
    virtual ~IBehaviorGraphSymbolSwapSingleton();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int GetExternalEventID(hkbBehaviorGraph &, hkbBehaviorGraph &, int);
};
