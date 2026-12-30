// IPackageDataTypeCheck: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSFixedString;

class IPackageDataTypeCheck
{
public:
    virtual ~IPackageDataTypeCheck();
    virtual const BSFixedString &GetTypeName() const;
    virtual const BSFixedString &GetDefaultTypeName() const;
};   // 0x8
