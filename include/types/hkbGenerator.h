// hkbGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkbNode.h"

class hkClass;
class hkbContext;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;

class hkbGenerator : public hkbNode
{
public:
    virtual ~hkbGenerator();
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    virtual void setLocalTime(const hkbContext &, float);
    virtual void startEcho(float);
    virtual void preUpdate(const hkbContext &, float);
    virtual void computePartitionInfo();
    static const hkClass &staticClass();
    hkbGeneratorSyncInfo &accessSyncInfo();
    const hkbGeneratorSyncInfo &getSyncInfo() const;
    hkbGeneratorPartitionInfo &accessPartitionInfo();
    const hkbGeneratorPartitionInfo &getPartitionInfo() const;

    hkbGeneratorPartitionInfo m_partitionInfo;   // 0x50
    hkbGeneratorSyncInfo *m_syncInfo;   // 0x78
    signed char m_pad[4];   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void discardSyncInfo();
};   // 0x88
