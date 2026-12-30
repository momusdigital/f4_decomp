// MovementCorrection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BSPathingStreamRead;
struct IMovementState;
struct IdleResultMovementData;
struct MovementCorrectionData;
class NiPoint3;

class BSPathingStreamWrite;
class MovementCorrection
{
public:
    void SetupCorrectionTargetPosVelAndIdle(const IdleResultMovementData &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    void SetupCorrectionFixedDelta(const IdleResultMovementData &, const NiPoint3 &, const NiPoint3 &);
    void SetupCorrectionUpdateToFaceTarget(const IdleResultMovementData &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    void Read(BSPathingStreamRead &);
    bool SetTargetLocation(const NiPoint3 &);
    bool ComputeCorrectionTargetPosVelAndIdle(const IMovementState &, MovementCorrectionData &) const;

    int eCorrectionType;   // 0x0
    NiPoint3 Parameters[10];   // 0x4
    float fCorrectionStartTime;   // 0x7c
    float fCorrectionEndTime;   // 0x80
    float fCorrectionStartRotateTime;   // 0x84
    float fCorrectionEndRotateTime;   // 0x88
    float fTotalTime;   // 0x8c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearCorrection();
    bool ComputeCorrection(const IMovementState &, MovementCorrectionData &) const;
    void Write(BSPathingStreamWrite &) const;
    bool ComputeCorrectionFixedDelta(const IMovementState &, MovementCorrectionData &) const;
};   // 0x90
