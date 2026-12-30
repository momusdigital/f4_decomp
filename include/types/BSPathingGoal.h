// BSPathingGoal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"

struct BSPathingFaceTarget;
class BSPathingLocation;
class BSPathingStreamWrite;
class NiPoint3;

class BSPathingStreamRead;
class BSPathingGoal
{
public:
    void SetRadiusType(int);
    void SetGoalRadius(float, int);
    void SetGoalRadius(float);
    void SetTargetType(int);
    void SetFaceTarget(const BSPathingFaceTarget &);
    float GetZAngle(const NiPoint3 &, float) const;
    void ComputeTargetAngle(const NiPoint3 &, const NiPoint3 &, float, NiPoint3 &) const;
    void ExtractFaceTarget(BSPathingFaceTarget &) const;
    void SetLocation(const BSPathingLocation &);
    BSPathingLocation &QLocation();
    const BSPathingLocation &QLocation() const;
    void SetAngleToFace(float, float);
    void SetPointToFace(const NiPoint3 &, float);
    float QNormalizedSpeedAtGoal() const;
    void Write(BSPathingStreamWrite &) const;

    NiPoint3 TargetPoint;   // 0x0
    float fTargetAngleTolerance;   // 0xc
    BSPathingLocation Location;   // 0x10
    float fZDelta;   // 0x40
    float fGoalRadius;   // 0x44
    float fNormalizedSpeedAtGoal;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetHeightType(int);
    float GetGoalAngleToFace(float) const;
    void SetLocationUnused();
    void Read(BSPathingStreamRead &);
};   // 0x50
