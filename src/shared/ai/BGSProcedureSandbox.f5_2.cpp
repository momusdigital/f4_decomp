// Functions of shared/ai/BGSProcedureSandbox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a5ef40  shared/ai/BGSProcedureSandbox.cpp:147
// src: PC_PDB_2019 0x142a5ef40: fStandingEnterOnlyWeightMultiplier. One definition, two functions: its dynamic initializer 0x142a5ef40 and its atexit
// destructor 0x142bbb850.
SettingT<INISettingCollection> fStandingEnterOnlyWeightMultiplier("fStandingEnterOnlyWeightMultiplier:AI", 0.5f);
