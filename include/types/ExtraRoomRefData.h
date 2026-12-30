// ExtraRoomRefData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;
class RoomRefData;

class ExtraRoomRefData : public BSExtraData
{
public:
    virtual ~ExtraRoomRefData();
    void Clear();
    virtual bool CompareImpl(const BSExtraData &) const;

    RoomRefData *pData;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetRoomLinkedRefData(RoomRefData *);
};   // 0x20
