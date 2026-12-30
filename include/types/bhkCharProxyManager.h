// bhkCharProxyManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/bhkIWorldStepListener.h"

class bhkCharProxyController;
struct hkTaskGraph;

class bhkCharProxyManager : public bhkIWorldStepListener
{
public:
    virtual ~bhkCharProxyManager();
    bool RegisterCharProxyController(bhkCharProxyController *);
    bool UnregisterCharProxyController(bhkCharProxyController *);
    bool IsCharProxyControllerRegistered(bhkCharProxyController *) const;
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
    virtual void BeforeWholePhysicsUpdate_FinishImpl();

    BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator> ProxyControllersA;   // 0x10
    __declspec(align(8)) uint8_t mProxyControllerIndex[0x30];   // BSTHashMap<bhkCharProxyController *,unsigned int,BSTDefaultScatterTable>, 0x28
    __declspec(align(8)) uint8_t DeferredCommandsA[0x18];   // BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<1, 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UnregisterAllCharProxyControllers();
};   // 0x70
