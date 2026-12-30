// IStateMachineCallbackSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbContext;
class hkbStateMachine;

class IStateMachineCallbackSingleton
{
public:
    virtual ~IStateMachineCallbackSingleton();
    virtual void OnActivateImpl(const hkbContext &, const hkbStateMachine &);
    virtual void OnDeactivateImpl(const hkbContext &, const hkbStateMachine &);
};   // 0x8
