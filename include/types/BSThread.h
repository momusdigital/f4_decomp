// BSThread: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSCriticalSection.h"

class BSThread
{
public:
    // src: PC_PDB_2019
    enum StackSize
    {
        SS_16K = 0x4000,
        SS_32K = 0x8000,
        SS_64K = 0x10000,
        SS_128K = 0x20000,
        SS_256K = 0x40000,
        SS_512K = 0x80000,
        SS_1024K = 0x100000,
        INHERIT_MAIN = 0,
        SMALL_STACK_SIZE = 0x4000,
        MEDIUM_STACK_SIZE = 0x8000,
        LARGE_STACK_SIZE = 0x10000,
        MAINTHREAD_STACK_SIZE = 0x20000,
        VERY_LARGE_STACK_SIZE = 0x40000,
    };

    virtual ~BSThread();
    virtual unsigned int ThreadProc();
    bool Initialize(int, const char *);
    void Close();
    void SetThreadProcessor(unsigned int);
    void SetThreadPriority(int);
    void SetName(const char *);

    BSCriticalSection CriticalSection;   // 0x8
    void *m_ThreadHandle;   // 0x30
    void *m_ParentHandle;   // 0x38
    unsigned int m_ThreadID;   // 0x40
    unsigned int m_ParentID;   // 0x44
    bool bThreadIsActive;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Exit(unsigned __int64);
    unsigned int CallThreadProc();
};   // 0x50
