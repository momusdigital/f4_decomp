// ExtraRefrPath: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPoint3.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class NiPoint3;

class ExtraRefrPath : public BSExtraData
{
public:
    virtual ~ExtraRefrPath();
    void SetupSpline(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float, float, float);
    bool ComputeNextPosition(const NiPoint3 &, float, NiPoint3 &, NiPoint3 &, bool &);
    void LoadGame(BGSLoadFormBuffer *);
    void SaveGame(BGSSaveFormBuffer *) const;

    NiPoint3 StartPos;   // 0x18
    NiPoint3 StartTangent;   // 0x24
    NiPoint3 StartEuler;   // 0x30
    NiPoint3 GoalPos;   // 0x3c
    NiPoint3 GoalTangent;   // 0x48
    NiPoint3 GoalEuler;   // 0x54
    float fSpeed;   // 0x60
    float fMaxRotSpeed;   // 0x64
    float fCurrentParameter;   // 0x68
    int eType;   // 0x6c
};   // 0x70
