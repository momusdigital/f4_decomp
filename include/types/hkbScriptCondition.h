// hkbScriptCondition: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"
#include "types/hkbCondition.h"

class hkbContext;

class hkbScriptCondition : public hkbCondition
{
public:
    virtual ~hkbScriptCondition();
    virtual bool isTrue(const hkbContext &) const;

    hkStringPtr m_conditionScript;   // 0x10
};   // 0x18
