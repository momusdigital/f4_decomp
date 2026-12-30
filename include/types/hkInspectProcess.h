// hkInspectProcess: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkProcess.h"

class hkClass;
class hkVisualDebugger;

class hkInspectProcess : public hkReferencedObject, public hkProcess
{
public:
    virtual ~hkInspectProcess();
    virtual void consumeCommand(unsigned char);
    virtual int getProcessTag();
    virtual void step(float);
    int addTopLevelObject(void *, const hkClass &, unsigned __int64);
    int removeTopLevelObject(void *);

    __declspec(align(8)) uint8_t m_autoUpdateList[0x10];   // hkArray<hkInspectProcess::ObjectPair,hkContainerHeapAllocator>, 0x40
    hkVisualDebugger *m_vdb;   // 0x50
    void *m_cache;   // hkPlatformObjectWriter::Cache *, 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void registerProcess();
};   // 0x60
