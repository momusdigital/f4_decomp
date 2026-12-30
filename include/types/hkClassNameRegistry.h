// hkClassNameRegistry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;

class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual ~hkClassNameRegistry();
    virtual const char *getName() const;
    virtual const hkClass *getClassByName(const char *) const;
    virtual void getClasses();
};   // 0x10
