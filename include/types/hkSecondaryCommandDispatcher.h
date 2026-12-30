// hkSecondaryCommandDispatcher: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkCommand;
class hkOstream;

class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
    virtual ~hkSecondaryCommandDispatcher();
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;
};   // 0x10
