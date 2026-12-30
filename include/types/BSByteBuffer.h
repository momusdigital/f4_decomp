// BSByteBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class BSByteBuffer
{
public:
    virtual ~BSByteBuffer();
    void Write(const void *, unsigned __int64);
    void Clear();
    void HandleExpansion(unsigned __int64);
    void ExpandBy(unsigned __int64);

    BSFixedString Name;   // 0x8
    float ExpansionFactor;   // 0x10
    unsigned char *pData;   // 0x18
    unsigned __int64 Capacity;   // 0x20
    unsigned __int64 Offset;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyDataTo(unsigned char *, unsigned __int64) const;
};   // 0x30
