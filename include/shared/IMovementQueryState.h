#pragma once
#include "f4_common.h"

class BSFixedString;
class IMovementQueryState { public: virtual ~IMovementQueryState();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
};
