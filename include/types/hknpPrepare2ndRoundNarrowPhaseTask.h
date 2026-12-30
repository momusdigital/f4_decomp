// hknpPrepare2ndRoundNarrowPhaseTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkTask.h"

class hknpNarrowPhaseTask;

class hknpPrepare2ndRoundNarrowPhaseTask : public hkTask
{
public:
    virtual ~hknpPrepare2ndRoundNarrowPhaseTask();
    void setOutputTasks(hknpNarrowPhaseTask *, hknpNarrowPhaseTask *);
    virtual void process();

    __declspec(align(8)) uint8_t m_simulationContext[0x8];   // hknpSimulationContext &, 0x10
    __declspec(align(8)) uint8_t m_newBodyPairsStream[0x8];   // hkBlockStream<hknpBodyIdPair> &, 0x18
    void *m_constraintStates;   // hknpConstraintAtomSolverSetup::ConstraintStates *, 0x20
    hknpNarrowPhaseTask *m_2ndRoundNarrowPhaseTask;   // 0x28
    __declspec(align(8)) uint8_t m_commandRange[0x20];   // hkBlockStreamBase::LinkedRange, 0x30
    void *m_reactivatedConstraintGroups;   // hknpConstraintAtomSolverSetup::ConstraintGroups *, 0x50
    bool m_runningInParallelWithFirstRound;   // 0x58
};   // 0x60
