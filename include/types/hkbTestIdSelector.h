// hkbTestIdSelector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"
#include "types/hkbCustomIdSelector.h"

class hkbTestIdSelector : public hkbCustomIdSelector
{
public:
    virtual ~hkbTestIdSelector();
    virtual bool canSelect(int);

    int m_int;   // 0x10
    float m_real;   // 0x14
    hkStringPtr m_string;   // 0x18
};   // 0x20
