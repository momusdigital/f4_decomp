// bhkMultithreadedSystem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "Setting.h"
#include "shared/BSEventFlag.h"

class hkJobQueue;
class hkThreadPool;

class bhkMultithreadedSystem : public BSTSingletonSDM<bhkMultithreadedSystem,BSTSingletonSDMOpStaticBuffer>
{
public:
    void InitMTSystem(const unsigned int &, bool);
    void QuitMTSystem();

    SettingT<INISettingCollection> iNumThreads;   // 0x8
    unsigned int uiMTResourceOwner;   // 0x20
    hkJobQueue *pJobQueue;   // 0x28
    hkThreadPool *pJobThreadPool;   // 0x30
    BSEventFlag JobsComplete;   // 0x38
    void *pJobList;   // BSJobs::JobList *, 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AcquireMTResources(bool);
    void WaitJobsComplete();
    unsigned int QMaxNumHavokJobThreads() const;
};   // 0x48
