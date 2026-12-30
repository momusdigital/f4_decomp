// BGSVisitProceduresCheckGuardWarnTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IVisitProcedures.h"

class BGSProcessContext;
class IProcedure;

class BGSVisitProceduresCheckGuardWarnTarget : public IVisitProcedures
{
public:
    virtual ~BGSVisitProceduresCheckGuardWarnTarget();
    virtual void Visit(IProcedure *, BGSProcessContext &) const;
    const bool QResult() const;

    __declspec(align(8)) uint8_t rFormList[0x8];   // BGSListForm &, 0x8
    bool bResult;   // 0x10
};   // 0x18
