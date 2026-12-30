// hknpShapeCastQuery: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hkcdRay.h"
#include "types/hknpCollisionQuery.h"

struct hknpShapeCastQuery : public hknpCollisionQuery
{
public:
    __declspec(align(8)) uint8_t m_shape[0x8];   // hkPadSpu<hknpShape const *>, 0x20
    hkcdRay m_ray;   // 0x30
    __declspec(align(4)) uint8_t m_accuracy[0x4];   // hkPadSpu<float>, 0x60
    __declspec(align(4)) uint8_t m_startTolerance[0x4];   // hkPadSpu<float>, 0x64
    __declspec(align(4)) uint8_t m_hitTolerance[0x4];   // hkPadSpu<float>, 0x68
    __declspec(align(8)) uint8_t m_body[0x8];   // hkPadSpu<hknpBody const *>, 0x70
};   // 0x80
