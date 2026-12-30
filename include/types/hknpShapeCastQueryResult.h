// hknpShapeCastQueryResult: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCollisionResult.h"

class hkVector4f;
struct hknpBodyId;

struct hknpShapeCastQueryResult : public hknpCollisionResult
{
public:
    const hkVector4f &getHitShapeContactNormal() const;
    hknpBodyId getHitBodyId() const;
    unsigned int getHitShapeKey() const;
};   // 0x60
