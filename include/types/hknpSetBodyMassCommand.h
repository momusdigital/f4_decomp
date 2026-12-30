// hknpSetBodyMassCommand: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpApiCommand.h"

class hkOstream;
class hknpWorld;

struct hknpSetBodyMassCommand : public hknpApiCommand
{
public:
    void printCommand(hknpWorld *, hkOstream &) const;

    float m_massOrNegativeDensity;   // 0xc
};   // 0x10
