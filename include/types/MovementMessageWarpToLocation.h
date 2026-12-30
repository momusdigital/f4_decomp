// MovementMessageWarpToLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "types/MovementMessage.h"

class BSPathingLocation;
class BSPathingStreamWrite;
class NiPoint3;

class MovementMessageWarpToLocation : public MovementMessage
{
public:
    virtual ~MovementMessageWarpToLocation();
    virtual unsigned int GetType() const;
    virtual void Write(BSPathingStreamWrite &) const;
    const BSPathingLocation &QLocation() const;
    const NiPoint3 &QEulerAngles() const;

    BSPathingLocation Location;   // 0x10
    NiPoint3 EulerAngles;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x50
