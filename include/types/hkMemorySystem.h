// hkMemorySystem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkDebugMemorySystem;
class hkMemoryAllocator;
class hkMemoryRouter;
class hkMemorySnapshot;
class hkOstream;
struct hkResult;

class hkMemorySystem
{
public:
    // src: PC_PDB_2019
    enum FlagBits
    {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY,
        FLAG_ALL,
        FLAG_ROUTER = 1,
        FLAG_FRAME,
    };

    virtual ~hkMemorySystem();
    virtual void mainInit();
    virtual void mainQuit();
    virtual void threadInit();
    virtual void threadQuit();
    virtual hkResult setHeapSoftLimit(int);
    virtual int getHeapSoftLimit() const;
    virtual bool solverCanAllocSingleBlock(int);
    virtual bool heapCanAllocTotal(int);
    virtual void printStatistics(hkOstream &) const;
    virtual void getMemoryStatistics();
    virtual hkMemoryAllocator *getUncachedLockedHeapAllocator();
    virtual void garbageCollectThread(hkMemoryRouter &);
    virtual void garbageCollectShared();
    virtual void garbageCollect();
    virtual void advanceFrame();
    virtual hkDebugMemorySystem *getDebugInterface();
    virtual hkResult getMemorySnapshot(hkMemorySnapshot &) const;
    virtual hkResult getAllocationCallStack(const void *, unsigned __int64 *, int &, unsigned __int64 &);
    virtual void setHeapScrubValues(unsigned int, unsigned int);
    virtual unsigned int isOk() const;
    static hkMemorySystem &getInstance();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void replaceInstance(hkMemorySystem *);
    static hkMemorySystem *getInstancePtr();
};   // 0x8
