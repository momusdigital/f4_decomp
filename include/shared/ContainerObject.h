#pragma once
#include "f4_common.h"

class TESBoundObject;

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};
