// bhkWorldM: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/bhkWorld.h"
#include "types/hkVector4f.h"

class NiPoint3;
class NiRTTI;
class hkVector4f;

class bhkWorldM : public bhkWorld
{
public:
    virtual ~bhkWorldM();
    virtual const NiRTTI *GetRTTI() const;
    bool CheckForMove(const hkVector4f &);
    bool CheckForMove(const NiPoint3 &);
    void CalcNewCenter(hkVector4f &);

    hkVector4f WorldTotalSize;   // 0x180
    hkVector4f BorderSize;   // 0x190
    hkVector4f BroadPhaseSize;   // 0x1a0
};   // 0x1b0
