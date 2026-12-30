// hknpPostCollideTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkTask.h"

class hknpSolverData;
class hknpWorld;

class hknpPostCollideTask : public hkTask
{
public:
    virtual ~hknpPostCollideTask();

    const hknpWorld *m_world;   // 0x10
    hknpSolverData *m_solverData;   // 0x18
};   // 0x20
