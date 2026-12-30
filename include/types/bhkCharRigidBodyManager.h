// bhkCharRigidBodyManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/bhkIWorldStepListener.h"

class bhkCharRigidBodyController;
struct hkTaskGraph;

class bhkCharRigidBodyManager : public bhkIWorldStepListener
{
public:
    virtual ~bhkCharRigidBodyManager();
    bool RegisterCharRigidBodyController(bhkCharRigidBodyController *);
    bool UnregisterCharRigidBodyController(bhkCharRigidBodyController *);
    bool IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController *) const;
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);

    BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator> RigidBodyControllersA;   // 0x10
    __declspec(align(8)) uint8_t mRigidBodyControllerIndex[0x30];   // BSTHashMap<bhkCharRigidBodyController *,unsigned int,BSTDefaultScatterTable>, 0x28
    __declspec(align(8)) uint8_t DeferredCommandsA[0x18];   // BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocat, 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UnregisterAllCharRigidBodyControllers();
};   // 0x70
