// hknpPointQuery: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hknpCollisionQuery.h"

struct hknpPointQuery : public hknpCollisionQuery
{
public:
    hkVector4f m_point;   // 0x20
    __declspec(align(4)) uint8_t m_maxDistance[0x4];   // hkPadSpu<float>, 0x30
};   // 0x40
