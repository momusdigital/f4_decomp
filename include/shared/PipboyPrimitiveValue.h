#pragma once
#include "f4_common.h"

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};
