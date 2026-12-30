// BSSystemMonitorMessageTextureInfoSendPacket: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSSystemMonitorMessage.h"

class BSSystemMonitorMessageTextureInfoSendPacket : public BSSystemMonitorMessage
{
public:
    unsigned int NumInfo;   // 0xc
    __declspec(align(8)) uint8_t InfoA[0x5200];   // BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo[20992], 0x10
};   // 0x5210
