#pragma once
#include "f4_common.h"

class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void IncRef();
    unsigned int DecRef();
};
