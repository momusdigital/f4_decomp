// CheckParameterReachedFunctor: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ICheckEndReachedFunctor.h"

struct PathFollowerStateUpdateData;

struct CheckParameterReachedFunctor : public ICheckEndReachedFunctor
{
public:
    virtual ~CheckParameterReachedFunctor();
    virtual bool IsEndReached(const PathFollowerStateUpdateData &) const;

    float fParameter;   // 0x8
};   // 0x10
