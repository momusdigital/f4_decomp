// IPackageDataAIWorldLocationHandle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IAIWorldLocationHandle.h"
#include "shared/IPackageData.h"

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
public:
    virtual ~IPackageDataAIWorldLocationHandle();
};   // 0x10
