// hknpValidateTriggerEventCommand: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpContactSolverEvent.h"

class hkOstream;
class hknpWorld;

struct hknpValidateTriggerEventCommand : public hknpContactSolverEvent
{
public:
    void printCommand(hknpWorld *, hkOstream &) const;
};   // 0x20
