#pragma once
#include "f4_common.h"

// A shape's diagonal mass, inertia and the frame they are in.  src: modding community (Buffout 4 PDB); fields not
// needed here
struct hkMassProperties;
struct __declspec(align(16)) hkDiagonalizedMassProperties {
    unsigned char pad00[0x40];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void pack(const hkMassProperties &);
    void unpack(hkMassProperties *) const;
};
