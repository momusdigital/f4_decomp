// CALCED_OBJECT: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ContainerItemExtra.h"
#include "types/INSTANCE_FILTER.h"

class TESBoundObject;

struct CALCED_OBJECT
{
public:
    TESBoundObject *pObject;   // 0x0
    const char *pOverrideName;   // 0x8
    int iCount;   // 0x10
    ContainerItemExtra ItemExtra;   // 0x18
    INSTANCE_FILTER InstanceFilter;   // 0x30
};   // 0x58
