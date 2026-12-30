// IGamebryoSequenceGeneratorHolderSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSGamebryoSequenceGenerator;

class IGamebryoSequenceGeneratorHolderSingleton
{
public:
    virtual ~IGamebryoSequenceGeneratorHolderSingleton();
    virtual void ActivateSequenceImpl();
    virtual bool DeactivateSequenceImpl(const BGSGamebryoSequenceGenerator &);
    virtual bool UpdateSequenceImpl(const BGSGamebryoSequenceGenerator &, float &);
    static bool UpdateSequence(const BGSGamebryoSequenceGenerator &, float &);
};   // 0x8
