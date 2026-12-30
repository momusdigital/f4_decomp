// IStringForwarder: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class IStringForwarder
{
public:
    virtual ~IStringForwarder();
    virtual void Forward(const char *) const;
};   // 0x8
