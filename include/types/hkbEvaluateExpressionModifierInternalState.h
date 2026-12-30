// hkbEvaluateExpressionModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbEvaluateExpressionModifierInternalState();

    __declspec(align(8)) uint8_t m_internalExpressionsData[0x10];   // hkArray<hkbEvaluateExpressionModifier::InternalExpressionData,hkContainerHeapAllocator>, 0x10
};   // 0x20
