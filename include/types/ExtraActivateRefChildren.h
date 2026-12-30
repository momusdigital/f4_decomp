// ExtraActivateRefChildren: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"

struct REF_ACTIVATE_DATA;

class ExtraActivateRefChildren : public BSExtraData
{
public:
    virtual ~ExtraActivateRefChildren();

    BSSimpleList<REF_ACTIVATE_DATA *> ChildList;   // 0x18
    float fActivateChildrenTimer;   // 0x28
};   // 0x30
