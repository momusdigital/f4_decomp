#pragma once
#include "f4_common.h"

// A map from keys to small values, stored compactly.  src: PC_PDB_2019 (class name)
template <class T>
class hknpSparseCompactMap {
public:
    // src: PC_PDB_2019 (bound name)
    ~hknpSparseCompactMap();
    unsigned char pad00[0x28];
};
