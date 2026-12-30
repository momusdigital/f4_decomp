// bhkAutoWorldMark: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hknpBSWorld;

class bhkAutoWorldMark
{
public:
    // src: PC_PDB_2019
    enum MarkType
    {
        Read,
        Write,
        Empty,
    };

    void MarkWorld() const;
    void UnmarkWorld() const;

    const hknpBSWorld *pWorld;   // 0x0
    int eMark;   // 0x8
};   // 0x10
