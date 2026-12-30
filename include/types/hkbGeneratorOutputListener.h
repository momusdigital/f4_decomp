// hkbGeneratorOutputListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbGeneratorOutput;
class hkbNode;

class hkbGeneratorOutputListener : public hkReferencedObject
{
public:
    virtual ~hkbGeneratorOutputListener();
    virtual void handleOutput(const hkbNode &, const hkbGeneratorOutput &);
};   // 0x10
