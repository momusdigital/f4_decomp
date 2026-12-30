// hkThreadPool: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkJobQueue;
class hkTaskQueue;

class hkThreadPool : public hkReferencedObject
{
public:
    virtual ~hkThreadPool();
    virtual void processJobQueue(hkJobQueue *, int);
    virtual void processTaskQueue(hkTaskQueue *, int);
    virtual bool isProcessing() const;
    virtual void waitForCompletion();
    virtual int getNumThreads() const;
    virtual void setNumThreads(int);
    virtual void appendTimerData();
    virtual void clearTimerData();
    virtual void gcThreadMemoryOnNextCompletion();
};   // 0x10
