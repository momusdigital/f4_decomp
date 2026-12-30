// GroundPathRayValidator: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ISmoothingRayValidator.h"

struct BSFastNavmeshEdgeLocation;
struct BSPathSmootherPOV;

struct GroundPathRayValidator : public ISmoothingRayValidator
{
public:
    virtual ~GroundPathRayValidator();
    virtual bool ValidateZDelta(const BSPathSmootherPOV &, const BSPathSmootherPOV &);
    virtual bool ValidateCastResult(const BSPathSmootherPOV &, const BSFastNavmeshEdgeLocation &);

    float fGoalZDelta;   // 0x8
};   // 0x10
