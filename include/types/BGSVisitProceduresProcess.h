// BGSVisitProceduresProcess: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IVisitProcedures.h"

class BGSProcessContext;
class IProcedure;

class BGSVisitProceduresProcess : public IVisitProcedures
{
public:
    virtual ~BGSVisitProceduresProcess();
    virtual void Visit(IProcedure *, BGSProcessContext &) const;

    bool bMaintainSpeedThroughGoal;   // 0x8
};   // 0x10
