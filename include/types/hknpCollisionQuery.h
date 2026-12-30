// hknpCollisionQuery: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hknpQueryFilterData.h"

struct hknpCollisionQuery
{
public:
    __declspec(align(8)) uint8_t m_filter[0x8];   // hkPadSpu<hknpCollisionFilter *>, 0x0
    hknpQueryFilterData m_filterData;   // 0x8
    unsigned char m_levelOfDetail;   // 0x18
};   // 0x20
