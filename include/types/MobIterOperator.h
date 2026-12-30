// MobIterOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;

class MobIterOperator
{
public:
    virtual ~MobIterOperator();
    virtual void Operate(Actor *);

    int eType;   // 0x8
};   // 0x10
