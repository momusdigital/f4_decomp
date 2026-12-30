// hknpEventSignal: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkSignal2.h"
#include "types/hknpEvent.h"
#include "types/hknpEventHandlerInput.h"

struct __declspec(align(8)) hknpEventSignal : public hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>
{
public:
};   // 0x8
