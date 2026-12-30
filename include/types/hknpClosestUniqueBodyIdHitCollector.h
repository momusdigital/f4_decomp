// hknpClosestUniqueBodyIdHitCollector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hknpUniqueBodyIdHitCollector.h"

class hkVector4f;
struct hknpCollisionResult;

class hknpClosestUniqueBodyIdHitCollector : public hknpUniqueBodyIdHitCollector
{
public:
    virtual ~hknpClosestUniqueBodyIdHitCollector();
    virtual void addHit(const hknpCollisionResult &);
    void SetCenter(const hkVector4f &);

    hkVector4f Center;   // 0x400
};   // 0x410
