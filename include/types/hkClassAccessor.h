// hkClassAccessor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVariant.h"

class hkClassMember;
class hkClassMemberAccessor;
class hkClassAccessor
{
public:
    void *getAddress() const;

    hkVariant m_variant;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkClassMemberAccessor member(const hkClassMember *) const;
    hkClassMemberAccessor member(const char *) const;
};   // 0x10
