// ExtraRoom: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPointer.h"
#include "types/BSMultiBoundRoom.h"

class ExtraRoom : public BSExtraData
{
public:
    virtual ~ExtraRoom();

    NiPointer<BSMultiBoundRoom> spRoom;   // 0x18
};   // 0x20
