// hkbCompiledExpressionSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkStringBuf;
class hkbContext;

class hkbCompiledExpressionSet : public hkReferencedObject
{
public:
    virtual ~hkbCompiledExpressionSet();
    bool addExpression(const char *, void *, void *, hkStringBuf &);
    bool evaluateExpression(const hkbContext &, int, float &) const;
    bool isNextCharacterOperand(const hkStringBuf &, int);
    bool isOperatorLeftAssociative(int);
    bool isTokenFunction(int);
    int getPrecedence(int);
    int getFunctionArgumentCount(int);

    __declspec(align(8)) uint8_t m_rpn[0x10];   // hkArray<hkbCompiledExpressionSet::Token,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_expressionToRpnIndex[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x20
    signed char m_numExpressions;   // 0x30
};   // 0x38
