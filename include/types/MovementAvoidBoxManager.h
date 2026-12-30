// MovementAvoidBoxManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

class MovementAvoidBoxOperation;
class MovementAvoidBoxQuery;
class MovementAvoidBoxResultSignal;

class MovementAvoidBoxManager : public BSTSingletonSDM<MovementAvoidBoxManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    bool AddOperation(unsigned int, const MovementAvoidBoxQuery &, MovementAvoidBoxResultSignal &);
    bool RemoveOperation(unsigned int);
    void Update();

    BSSpinLock PendingOperationsLock;   // 0x4
    BSTArray<MovementAvoidBoxOperation,BSTArrayHeapAllocator> PendingOperationsA;   // 0x10
};   // 0x28
