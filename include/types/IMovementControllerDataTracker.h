// IMovementControllerDataTracker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct MovementUpdateDataSmallDelta;

class IMovementControllerDataTracker
{
public:
    virtual ~IMovementControllerDataTracker();
    virtual void TrackData(const MovementUpdateDataSmallDelta &);
};   // 0x8
