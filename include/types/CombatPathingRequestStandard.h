// CombatPathingRequestStandard: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatPathingRequest.h"

class CombatPathingRequestStandard : public CombatPathingRequest
{
public:
    virtual ~CombatPathingRequestStandard();
    virtual unsigned int GetBuilderType() const;
    static unsigned int GetClassType();
};   // 0x168
