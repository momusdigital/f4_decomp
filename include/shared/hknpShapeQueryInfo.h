#pragma once
#include "f4_common.h"

class hknpBody;
struct hknpShapeQueryInfo {
    uint8_t unk00[0x60];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setFromInfo(const hknpShapeQueryInfo &);
    void setFromBody(const hknpBody &);
};
