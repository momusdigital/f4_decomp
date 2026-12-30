// ISmoothingRayValidator: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSFastNavmeshEdgeLocation;
struct BSPathSmootherPOV;

struct ISmoothingRayValidator
{
public:
    virtual ~ISmoothingRayValidator();
    virtual bool ValidateZDelta(const BSPathSmootherPOV &, const BSPathSmootherPOV &);
    virtual bool ValidateCastResult(const BSPathSmootherPOV &, const BSFastNavmeshEdgeLocation &);
};   // 0x8
