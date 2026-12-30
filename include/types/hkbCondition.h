// hkbCondition: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbContext;

class hkbCondition : public hkReferencedObject
{
public:
    virtual ~hkbCondition();
    virtual bool isTrue(const hkbContext &) const;
    virtual bool requiresLua() const;
};   // 0x10
