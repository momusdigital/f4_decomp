#pragma once
#include "f4_common.h"

class BSFixedString;
class IMovementQueryFlight { public: virtual ~IMovementQueryFlight();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
};
