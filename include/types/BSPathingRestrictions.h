// BSPathingRestrictions: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSPathingSearchAreaRestrictions.h"

class BSPathingAvoidNodeArray;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class BSPathingRestrictions
{
public:
    void Write(BSPathingStreamWrite &) const;
    void Read(BSPathingStreamRead &);

    NiPointer<BSPathingAvoidNodeArray> spAvoidNodeArray;   // 0x0
    BSPathingSearchAreaRestrictions AreaRestrictions;   // 0x8
};   // 0x18
