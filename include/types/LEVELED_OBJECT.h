// LEVELED_OBJECT: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class ContainerItemExtra;
class TESForm;

struct LEVELED_OBJECT
{
public:
    void Swap(LEVELED_OBJECT &);

    TESForm *pForm;   // 0x0
    ContainerItemExtra *pItemExtra;   // 0x8
    unsigned short sCount;   // 0x10
    unsigned short sLevel;   // 0x12
    unsigned char cChanceNone;   // 0x14
};   // 0x18
