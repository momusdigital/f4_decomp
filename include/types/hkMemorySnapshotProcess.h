// hkMemorySnapshotProcess: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkProcess.h"

class hkMemorySnapshotProcess : public hkReferencedObject, public hkProcess
{
public:
    virtual ~hkMemorySnapshotProcess();
    static void registerProcess();
    virtual int getProcessTag();
    virtual void step(float);
};   // 0x40
