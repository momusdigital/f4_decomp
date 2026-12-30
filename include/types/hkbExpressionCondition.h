// hkbExpressionCondition: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"
#include "types/hkbCondition.h"

class hkbContext;

class hkbExpressionCondition : public hkbCondition
{
public:
    virtual ~hkbExpressionCondition();
    void compile(const hkbContext &);

    hkStringPtr m_expression;   // 0x10
    __declspec(align(8)) uint8_t m_compiledExpressionSet[0x8];   // hkRefPtr<hkbCompiledExpressionSet>, 0x18
};   // 0x20
