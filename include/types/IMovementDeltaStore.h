// IMovementDeltaStore: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class NiPoint3;

class IMovementDeltaStore : public IMovementInterface
{
public:
    virtual ~IMovementDeltaStore();
    virtual void StoreLastRequestedDelta(const NiPoint3 &);
};   // 0x8
