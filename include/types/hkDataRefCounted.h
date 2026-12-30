// hkDataRefCounted: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const;
    void removeReference() const;
    void addExternalReference() const;
    void removeExternalReference() const;
    int getExternalReferenceCount() const;

    unsigned int m_memSizeAndExternalCount;   // 0x8
    int m_count;   // 0xc
};   // 0x10
