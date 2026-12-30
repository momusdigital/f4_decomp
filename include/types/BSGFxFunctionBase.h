// BSGFxFunctionBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFixedStringCS.h"

class BSGFxFunctionBase
{
public:
    virtual ~BSGFxFunctionBase();
    virtual void CallFlashFunction();

    __declspec(align(8)) uint8_t pHandler[0x8];   // Scaleform::Ptr<BSGFxFunctionHandler>, 0x8
    BSFixedStringCS FuncName;   // 0x10
    __declspec(align(8)) uint8_t rOwner[0x8];   // UsesBSGFXFunctionHandler &, 0x18
};   // 0x20
