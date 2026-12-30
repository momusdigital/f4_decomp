// bhkIWorldStepListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

class bhkNPCollisionObject;
struct hkTaskGraph;
class hknpSolverData;

class bhkIWorldStepListener
{
public:
    virtual ~bhkIWorldStepListener();
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
    virtual void BeforeWholePhysicsUpdate_FinishImpl();
    virtual void BeforeAnyPhysicsStep_GenerateGraphImpl(int, hkTaskGraph *, float, float);
    virtual void BeforeAnyPhysicsStep_FinishImpl(float, float);
    virtual void BetweenPhysicsCollideAndSolve_GenerateGraphImpl(int, hkTaskGraph *, hknpSolverData *, float, float);
    virtual void BetweenPhysicsCollideAndSolve_FinishImpl(hknpSolverData *, float, float);
    virtual void AfterAnyPhysicsStep_GenerateGraphImpl(int, hkTaskGraph *, float, float);
    virtual void AfterAnyPhysicsStep_FinishImpl(float, float);
    virtual void AfterWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
    virtual void AfterWholePhysicsUpdate_FinishImpl();

    BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator> *pDeferredReleaseColObjs;   // 0x8
};   // 0x10
