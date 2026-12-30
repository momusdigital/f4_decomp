// hkProcessHandler: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkProcess;
struct hkResult;

class hkProcessHandler
{
public:
    virtual ~hkProcessHandler();
    virtual hkResult registerProcess(const char *, int);
    virtual int getProcessId(const char *);
    virtual const char *getProcessName(int);
    virtual hkProcess *getProcessByName(const char *);
    virtual void getProcessesByType();
    virtual hkResult selectProcess(int);
    virtual hkResult createProcess(int);
    virtual hkResult deleteProcess(int);
};   // 0x8
