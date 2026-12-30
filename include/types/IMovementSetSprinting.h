// IMovementSetSprinting: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class BSFixedString;
class IMovementSetSprinting : public IMovementInterface
{
public:
    virtual ~IMovementSetSprinting();
    virtual void SetSprinting(bool);
    virtual bool GetWantSprinting() const;
    virtual void SetCrippled(bool);
    virtual bool CanSprint() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
};   // 0x8
