// IMovementQueryAnimDeltas: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class NiPoint3;

class BSFixedString;
class IMovementQueryAnimDeltas : public IMovementInterface
{
public:
    virtual ~IMovementQueryAnimDeltas();
    virtual bool GetLastAnimDeltas(NiPoint3 &, NiPoint3 &) const;
    virtual bool GetRemainingDeltas(float, NiPoint3 &, NiPoint3 &) const;
    virtual bool GetGraphMovementDelta(NiPoint3 &) const;
    virtual bool GetGraphRotationDelta(NiPoint3 &) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
};   // 0x8
