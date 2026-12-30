#pragma once
#include "f4_common.h"

// stand-in: BSISoundDescriptor
class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetMultiResolves() const;
};
