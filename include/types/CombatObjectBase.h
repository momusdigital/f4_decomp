// CombatObjectBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiRefObject.h"

class CombatObjectBase : public NiRefObject
{
public:
    virtual ~CombatObjectBase();
    virtual unsigned int GetObjectType() const;
    static unsigned int GenerateClassType(const char *);
};   // 0x10
