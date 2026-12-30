// BSPathingFaceTarget: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BSPathingStreamRead;
struct IMovementState;
class NiPoint3;
class NiPoint3A;

class BSPathingStreamWrite;
struct BSPathingFaceTarget
{
public:
    // src: PC_PDB_2019
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_NONE,
        FACE_TARGET_ANGLE,
        FACE_TARGET_POINT,
        FACE_TARGET_POINT_HEADING,
    };

    void Read(BSPathingStreamRead &);
    bool HasFaceTarget() const;
    void ComputeTargetAngle(const NiPoint3A &, const NiPoint3A &, const NiPoint3A &, const NiPoint3A &, NiPoint3 &, bool) const;
    void ComputeTargetAngle(const IMovementState &, NiPoint3 &) const;
    bool IsWithinTolerance(const IMovementState &) const;

    int eType;   // 0x0
    NiPoint3 Point;   // 0x4
    float fAngle;   // 0x10
    float fAngleToleranceCCW;   // 0x14
    float fAngleToleranceCW;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Write(BSPathingStreamWrite &) const;
};   // 0x1c
