// BGSPackageFlagOverrides: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESFile;

class BGSPackageFlagOverrides
{
public:
    void Load(TESFile *);
    void Load_DEPRECATED(TESFile *);

    unsigned int iPackageFlagsOverrideToTrue;   // 0x0
    unsigned int iPackageFlagsOverrideToFalse;   // 0x4
    unsigned short iInterruptFlagsOverrideToTrue;   // 0x8
    unsigned short iInterruptFlagsOverrideToFalse;   // 0xa
    unsigned char ucPreferredSpeed;   // 0xc
};   // 0x10
