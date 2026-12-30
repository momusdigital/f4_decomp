// BGSPrimitivePlane: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSPrimitive.h"

class BSOcclusionPlane;
class BSPortal;
class NiColorA;
class NiPoint3;

class BGSPrimitivePlane : public BGSPrimitive
{
public:
    virtual ~BGSPrimitivePlane();
    virtual BSOcclusionPlane *MakeOcclusionPlane() const;
    virtual BSPortal *MakePortal() const;
    virtual void SetColor(const NiColorA &);
    virtual void SetRadii(const NiPoint3 &);
    virtual bool IsInside(const NiPoint3 &) const;
};   // 0x20
