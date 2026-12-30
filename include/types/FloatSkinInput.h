// FloatSkinInput: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkVector4f;

class FloatSkinInput
{
public:
    static void prefetchNext(const void *, unsigned int);
    static void getCurrentVector(const void *, hkVector4f &);
    static void next(const void *&, unsigned int);
};   // 0x1
