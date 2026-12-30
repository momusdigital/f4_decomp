#pragma once
#include "f4_common.h"

class BSEventFlag {
public:
    void* hEvent;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Signal() const;
    unsigned int Wait(unsigned int, bool) const;
    void Reset() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Test() const;
};
