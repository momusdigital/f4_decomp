// hkArrayUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkMemoryAllocator;
struct hkResult;

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator &, void *, int, int);
    static void _reserveMore(hkMemoryAllocator &, void *, int);
    static void _reduce(hkMemoryAllocator &, void *, int, char *, int);
};   // 0x1
