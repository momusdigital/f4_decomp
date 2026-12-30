// hknpRayCastQueryResult: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCollisionResult.h"

class hkVector4f;
struct hknpBodyId;

struct hknpRayCastQueryResult : public hknpCollisionResult
{
public:
    const hkVector4f &getPosition() const;
    const hkVector4f &getSurfaceNormal() const;
    hknpBodyId getBodyId() const;
    unsigned int getShapeKey() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int getShapeCollisionFilterInfo() const;
};   // 0x60
