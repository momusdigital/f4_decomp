// PipboyThrottleManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class IPipboyThrottledValue;

class PipboyThrottleManager
{
public:
    void Register(IPipboyThrottledValue *, unsigned int);
    void Update();

    __declspec(align(8)) uint8_t ValueMap[0x30];   // BSTHashMap<unsigned int,IPipboyThrottledValue *,BSTDefaultScatterTable>, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Unregister(IPipboyThrottledValue *, unsigned int);
};   // 0x30
