// hknpCollisionResult: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

struct hknpRayCastQueryResult;
struct hknpCollisionResult
{
public:
    void clear();

    hkVector4f m_position;   // 0x0
    hkVector4f m_normal;   // 0x10
    __declspec(align(4)) uint8_t m_fraction[0x4];   // hkPadSpu<float>, 0x20
    __declspec(align(8)) uint8_t m_queryBodyInfo[0x18];   // hknpCollisionResult::BodyInfo, 0x28
    __declspec(align(8)) uint8_t m_hitBodyInfo[0x18];   // hknpCollisionResult::BodyInfo, 0x40
    int m_queryType;   // 0x58
    __declspec(align(4)) uint8_t m_hitResult[0x4];   // hkPadSpu<unsigned int>, 0x5c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const hknpRayCastQueryResult &asRayCast() const;
};   // 0x60
