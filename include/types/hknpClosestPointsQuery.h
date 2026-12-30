// hknpClosestPointsQuery: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCollisionQuery.h"

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
public:
    __declspec(align(8)) uint8_t m_shape[0x8];   // hkPadSpu<hknpShape const *>, 0x20
    __declspec(align(4)) uint8_t m_maxDistance[0x4];   // hkPadSpu<float>, 0x28
    __declspec(align(8)) uint8_t m_body[0x8];   // hkPadSpu<hknpBody const *>, 0x30
};   // 0x38
