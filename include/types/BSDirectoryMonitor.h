// BSDirectoryMonitor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSThread;

class BSDirectoryMonitor
{
public:
    BSThread *pThread;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void StopMonitoring();
};   // 0x8
