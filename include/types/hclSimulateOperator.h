// hclSimulateOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"
#include "types/hkBool.h"

class hclClothInstance;
class hclOperatorExecutionData;
class hclSimClothInstance;
struct hkResult;
class hkTransformf;
class hkVector4f;

class hclSimulateOperator : public hclOperator
{
public:
    virtual ~hclSimulateOperator();
    virtual void notifyPreExecution(const hclOperatorExecutionData &) const;
    virtual unsigned int _prepareOperatorTempMemory(const hclClothInstance *, void *) const;
    hkResult executeCpu(hclClothInstance *, float) const;
    void _collideAndSolveTaskCpu(const hclClothInstance *, hclSimClothInstance *, float) const;
    void _integrateTaskCpu(hclClothInstance *, hclSimClothInstance *, float) const;
    void _solveTaskCpu(const hclClothInstance *, hclSimClothInstance *, float, unsigned int) const;
    void _solveTaskOrderedCpu(const hclClothInstance *, hclSimClothInstance *, float, unsigned int) const;
    void _updateNormalsCpu(hclSimClothInstance *) const;
    void _computeContactPlanesCpu(hclSimClothInstance *, hkVector4f *) const;
    void _releaseStuckParticlesCpu(hclSimClothInstance *, hkVector4f *) const;
    void _transferMotionTaskCpu(hclSimClothInstance *, const hkTransformf &, const hkTransformf &, float) const;

    unsigned int m_simClothIndex;   // 0x20
    unsigned int m_subSteps;   // 0x24
    int m_numberOfSolveIterations;   // 0x28
    __declspec(align(8)) uint8_t m_constraintExecution[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x30
    hkBool m_adaptConstraintStiffness;   // 0x40
};   // 0x48
