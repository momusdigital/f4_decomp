// IVisitProcedures: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSProcessContext;
class IProcedure;

class IVisitProcedures
{
public:
    virtual ~IVisitProcedures();
    virtual void Visit(IProcedure *, BGSProcessContext &) const;
};   // 0x8
