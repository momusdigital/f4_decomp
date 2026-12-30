// BSUIScaleformData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUIMessageData.h"

class BSFixedString;

class BSUIScaleformData : public IUIMessageData
{
public:
    virtual ~BSUIScaleformData();
    static void SendUIScaleformEvent(const BSFixedString &, void *);

    void *pScaleformEvent;   // Scaleform::GFx::Event *, 0x18
};   // 0x20
