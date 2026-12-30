// hkServerProcessHandler: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkProcess.h"
#include "types/hkProcessHandler.h"

class hkProcess;
struct hkResult;

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    virtual ~hkServerProcessHandler();
    virtual void consumeCommand(unsigned char);
    virtual hkResult registerProcess(const char *, int);
    virtual hkResult selectProcess(int);
    virtual hkResult createProcess(int);
    virtual hkResult deleteProcess(int);
    virtual int getProcessId(const char *);
    virtual const char *getProcessName(int);
    virtual hkProcess *getProcessByName(const char *);
    virtual int getProcessTag();
    hkResult registerAllAvailableProcesss();
    int findProcessByTag(int);

    __declspec(align(8)) uint8_t m_commandRouter[0x28];   // hkCommandRouter, 0x48
    __declspec(align(8)) uint8_t m_processList[0x10];   // hkArray<hkProcess *,hkContainerHeapAllocator>, 0x70
    __declspec(align(8)) uint8_t m_contexts[0x10];   // hkArray<hkProcessContext *,hkContainerHeapAllocator>, 0x80
};   // 0x90
