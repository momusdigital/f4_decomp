// KeywordDispelFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSKeyword;

class KeywordDispelFunctor
{
public:
    __declspec(align(8)) uint8_t spThisEffect[0x8];   // BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, 0x0
    BGSKeyword *pCurrentKeyword;   // 0x8
};   // 0x10
