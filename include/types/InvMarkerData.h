// InvMarkerData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiStream;
class InvMarkerData
{
public:
    unsigned short ClampRotation(float);
    void SetYRot(float);
    void SetZRot(float);

    float fScale;   // 0x0
    unsigned short usXRot;   // 0x4
    unsigned short usYRot;   // 0x6
    unsigned short usZRot;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetXRot(float);
    void SetScale(float);
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
};   // 0xc
