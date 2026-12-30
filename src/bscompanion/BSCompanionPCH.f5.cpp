// Functions of bscompanion/BSCompanionPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aeca30  bscompanion/BSCompanionPCH.cpp:14
// src: PC_PDB_2019 0x142aeca30: fKeepAliveReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aeca30 and its atexit
// destructor 0x142bfd190.
SettingT<INISettingCollection> fKeepAliveReceiveTimeoutMs("fKeepAliveReceiveTimeoutMs:Companion", 10000.0f);
