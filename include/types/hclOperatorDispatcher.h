// hclOperatorDispatcher: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hclOperator;
class hclOperatorExecutionData;

class hclOperatorDispatcher
{
public:
    static void _dispatchCpu(const hclOperator *, const hclOperatorExecutionData &);
};   // 0x1
