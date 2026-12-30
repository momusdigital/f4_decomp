#pragma once
#include "f4_common.h"

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetDimension(unsigned int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Init();
};
