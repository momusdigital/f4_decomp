// BSFixedStringCS: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSFixedStringCS
{
public:
    const char *QString() const;
    unsigned int QLength() const;
    static const BSFixedStringCS &QEmptyString();

    void *pData;   // BSStringPool::Entry *, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QEmpty() const;
};   // 0x8
