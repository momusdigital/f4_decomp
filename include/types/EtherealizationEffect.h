// EtherealizationEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActiveEffect.h"

class EtherealizationEffect : public ActiveEffect
{
public:
    virtual ~EtherealizationEffect();
    virtual void Start();
    virtual void Finish();
};   // 0x98
