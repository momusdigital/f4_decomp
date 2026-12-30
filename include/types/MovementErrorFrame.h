// MovementErrorFrame: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BSPathingStreamRead;

class BSPathingStreamWrite;
class NiPoint3;
struct MovementErrorFrame
{
public:
    float GetErrorAmountXY() const;
    void Read(BSPathingStreamRead &);

    NiPoint3 PredictedLocation;   // 0x0
    NiPoint3 ActualLocation;   // 0xc
    NiPoint3 PredictedDisplacement;   // 0x18
    NiPoint3 ActualDisplacement;   // 0x24
    float fFrameDelta;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void GetErrorDelta(NiPoint3 &) const;
    float GetErrorAmount() const;
    void Write(BSPathingStreamWrite &) const;
};   // 0x34
