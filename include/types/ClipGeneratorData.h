// ClipGeneratorData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class BSFixedString;

class ClipGeneratorData
{
public:
    bool GetClipGeneratorEvent(const BSFixedString &, const float, float &) const;

    BSFixedString BoundAnimationName;   // 0x0
    float Speed;   // 0x8
    float CropStartTime;   // 0xc
    unsigned char EventCount;   // 0x10
    bool Mirrored;   // 0x11
    bool Dynamic;   // 0x12

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const BSFixedString &QBoundAnimation() const;
    float QSpeed() const;
    float QCropStartTime() const;
    bool QMirrored() const;
};   // 0x18
