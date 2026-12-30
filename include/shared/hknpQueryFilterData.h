#pragma once
#include "f4_common.h"

class hknpBody;
struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setFromBody(const hknpBody &);
};
