// NiUpdateData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiCamera;

class NiUpdateData
{
public:
    void Reset();
    bool GetFlag(unsigned int) const;
    void SetFlag(unsigned int, bool);
    void SetCamera(NiCamera *);

    float fTime;   // 0x0
    NiCamera *pCamera;   // 0x8
    unsigned int Flags;   // 0x10
    unsigned int RenderObjects;   // 0x14
    unsigned int FadeNodeDepth;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QRenderObjects() const;
    unsigned int QFadeNodeDepth() const;
};   // 0x20
