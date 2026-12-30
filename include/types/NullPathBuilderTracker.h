// NullPathBuilderTracker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonImplicit.h"
#include "types/IPathBuilderTracker.h"

class NullPathBuilderTracker : public IPathBuilderTracker, public BSTSingletonImplicit<NullPathBuilderTracker>
{
public:
    virtual ~NullPathBuilderTracker();
};   // 0x8
