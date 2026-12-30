// BSTaskletManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSCountedSemaphore.h"

class BSTaskletData;
class BSTaskletGroupData;
class BSTaskletManagerCallback;

class BSTaskletGroup;
class BSTaskletManager
{
public:
    virtual ~BSTaskletManager();
    virtual void SetTaskletThreadPriority(unsigned int, int);
    virtual void ShutdownAllTasks();
    virtual bool IsTaskletThread(unsigned int);
    virtual bool CreateTaskGroupData(BSTaskletGroupData *&);
    virtual bool OpenTaskGroupData(BSTaskletGroupData *);
    virtual bool AttachTaskData(BSTaskletGroupData *, BSTaskletData *, bool);
    virtual bool CloseTaskGroupData(BSTaskletGroupData *);
    virtual void DestroyTaskGroupData(BSTaskletGroupData *);
    virtual void InstanceAvailable();
    static BSTaskletManager &QInstance();
    static bool RegisterOnStartupCallback(BSTaskletManagerCallback *);
    static bool RegisterOnExitCallback(BSTaskletManagerCallback *);
    void SignalInstanceAvailable();

    bool bAvailable;   // 0x8
    bool bSignaled;   // 0x9
    BSCountedSemaphore InstanceSema;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CreateTaskGroup(BSTaskletGroup &);
    void DestroyTaskGroup(BSTaskletGroup &, bool);
    void OnStartup();
    void OnExit();
};   // 0x20
