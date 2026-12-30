// IPathSmootherTracker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct AngleSinCosArc;
class NiPoint3;
struct Sphere;

class IPathSmootherTracker
{
public:
    virtual ~IPathSmootherTracker();
    virtual void AddPOV(const Sphere &);
    virtual void AddRayTest(const NiPoint3 &, const NiPoint3 &, bool);
    virtual void AddArcTest(const Sphere &, const AngleSinCosArc &, bool);
};   // 0x8
