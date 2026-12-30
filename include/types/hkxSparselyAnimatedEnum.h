// hkxSparselyAnimatedEnum: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkxSparselyAnimatedInt.h"

class hkxSparselyAnimatedEnum : public hkxSparselyAnimatedInt
{
public:
    virtual ~hkxSparselyAnimatedEnum();

    __declspec(align(8)) uint8_t m_enum[0x8];   // hkRefPtr<hkxEnum>, 0x30
};   // 0x38
