// TGA_HEADER: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

#pragma pack(push, 1)
struct TGA_HEADER
{
public:
    unsigned char bIDLength;   // 0x0
    unsigned char bColorMapType;   // 0x1
    unsigned char bImageType;   // 0x2
    unsigned short wColorMapFirst;   // 0x3
    unsigned short wColorMapLength;   // 0x5
    unsigned char bColorMapSize;   // 0x7
    unsigned short wXOrigin;   // 0x8
    unsigned short wYOrigin;   // 0xa
    unsigned short wWidth;   // 0xc
    unsigned short wHeight;   // 0xe
    unsigned char bBitsPerPixel;   // 0x10
    unsigned char bDescriptor;   // 0x11
};   // 0x12
#pragma pack(pop)
