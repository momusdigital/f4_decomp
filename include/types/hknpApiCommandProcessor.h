// hknpApiCommandProcessor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSecondaryCommandDispatcher.h"

class hkCommand;
class hkOstream;
class hknpWorld;

class hknpApiCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
    virtual ~hknpApiCommandProcessor();
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;

    hknpWorld *m_world;   // 0x10
};   // 0x18
