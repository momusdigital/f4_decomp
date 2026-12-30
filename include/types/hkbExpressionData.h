// hkbExpressionData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkStringPtr.h"

struct hkbExpressionData
{
public:
    hkStringPtr m_expression;   // 0x0
    int m_assignmentVariableIndex;   // 0x8
    int m_assignmentEventIndex;   // 0xc
    uint8_t m_eventMode[0x1];   // hkEnum<enum hkbExpressionData::ExpressionEventMode,signed char>, 0x10
    hkBool m_raisedEvent;   // 0x11
    hkBool m_wasTrueInPreviousFrame;   // 0x12
};   // 0x18
