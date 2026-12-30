// IMovementQueryStaticAvoider: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class MovementErrorTracker;

class BSFixedString;
class IMovementQueryStaticAvoider : public IMovementInterface
{
public:
    virtual ~IMovementQueryStaticAvoider();
    virtual const MovementErrorTracker &GetErrorTracker() const;
    virtual bool GetIsBlocked() const;
    virtual bool GetHadTimeToFindErrors() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
};   // 0x8
