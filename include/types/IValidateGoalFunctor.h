// IValidateGoalFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

class BSPathingLocation;

class IValidateGoalFunctor : public BSIntrusiveRefCounted
{
public:
    virtual ~IValidateGoalFunctor();
    virtual bool ValidateGoalCandidate(const BSPathingLocation &, const BSPathingLocation &) const;
};   // 0x10
