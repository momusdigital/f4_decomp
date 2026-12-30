#pragma once
#include "f4_common.h"

class BSFixedString;
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const BSFixedString &GetDBDataType() const;
};
