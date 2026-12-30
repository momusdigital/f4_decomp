// BSFixedStringWCS: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSFixedStringWCS
{
public:
    const wchar_t *QString() const;
    unsigned int QLength() const;

    void *pData;   // BSStringPool::Entry *, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedStringWCS &QEmptyString();
};   // 0x8
