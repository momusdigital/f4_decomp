// hknpContactImpulseClippedEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpContactSolverEvent.h"

class hkOstream;
class hknpWorld;

struct hknpContactImpulseClippedEvent : public hknpContactSolverEvent
{
public:
    void printCommand(hknpWorld *, hkOstream &) const;

    float m_sumContactImpulseUnclipped;   // 0x20
};   // 0x28
