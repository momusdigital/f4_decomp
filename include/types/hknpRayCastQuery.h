// hknpRayCastQuery: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hkcdRay.h"
#include "types/hknpCollisionQuery.h"

struct hknpRayCastQuery : public hknpCollisionQuery
{
public:
    hkcdRay m_ray;   // 0x20
    __declspec(align(4)) uint8_t m_flags[0x4];   // hkFlags<enum hkcdRayQueryFlags::Enum,unsigned int>, 0x50
};   // 0x60
