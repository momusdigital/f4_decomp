// ProcessObjectsCheck: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiAVObject;
class ProcessObjectsLocal;

class ProcessObjectsCheck
{
public:
    bool CheckFinished();
    void Set(NiAVObject *);

    ProcessObjectsLocal *pProcess;   // 0x0
    bool bRunning;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Run();
    bool QReady() const;
};   // 0x10
