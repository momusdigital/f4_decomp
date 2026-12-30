// hkbModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbNode.h"

class hkbContext;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;

class hkbModifier : public hkbNode
{
public:
    virtual ~hkbModifier();
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    virtual void modifySyncInfo(const hkbContext &, hkbGeneratorSyncInfo &);
    virtual void modifyPartitionInfo(const hkbContext &, hkbGeneratorPartitionInfo &);

    hkBool m_enable;   // 0x50
    hkBool m_padModifier[3];   // 0x51
};   // 0x58
