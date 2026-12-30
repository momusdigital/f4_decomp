// IRaceSubGraphDataFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct SubGraphData;

class IRaceSubGraphDataFunctor
{
public:
    virtual int ForEachOperator(const SubGraphData &);
};   // 0x8
