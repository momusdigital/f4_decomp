// BSGameStreamUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSGameStreamUtility
{
public:
    virtual ~BSGameStreamUtility();
    virtual bool IsChunkInstalled(unsigned int);
    virtual void doInitialize(bool, bool, unsigned int, unsigned int, unsigned int, bool, bool);
    virtual void doDestroy();
    virtual float doGetInstallProgress();
    virtual bool doGetAllGameDataAvailable();
    static BSGameStreamUtility &QInstance();

    bool EmulationMode;   // 0x8
    bool SkipStreamInstall;   // 0x9
    bool HighPriorityInstallation;   // 0xa
    unsigned int FirstChunkId;   // 0xc
    unsigned int LastChunkId;   // 0x10
};   // 0x18
