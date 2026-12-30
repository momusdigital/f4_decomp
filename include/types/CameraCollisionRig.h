// CameraCollisionRig: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class CameraCollisionRigImpl;
class NiPoint2;
class NiPoint3;

class CameraCollisionRig
{
public:
    void Init();
    void Destroy();
    void SamplePoints(const NiPoint3 &, const NiPoint3 &);
    NiPoint2 CalculateAdjustment();
    void SetCollisionGroup(unsigned int);
    void Reset();

    CameraCollisionRigImpl *pImpl;   // 0x0
};   // 0x8
