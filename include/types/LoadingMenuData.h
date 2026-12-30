// LoadingMenuData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/IUIMessageData.h"

class BGSLocation;

class LoadingMenuData : public IUIMessageData
{
public:
    virtual ~LoadingMenuData();

    BSFixedString strAction;   // 0x18
    BGSLocation *pLocation;   // 0x20
    bool bInterior;   // 0x28
};   // 0x30
