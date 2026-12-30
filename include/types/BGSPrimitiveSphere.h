// BGSPrimitiveSphere: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSPrimitive.h"

class NiColorA;
class NiPoint3;

class BGSPrimitiveSphere : public BGSPrimitive
{
public:
    virtual ~BGSPrimitiveSphere();
    virtual void SetColor(const NiColorA &);
    virtual void SetRadii(const NiPoint3 &);
    void SetRadius(float);
    virtual bool IsInside(const NiPoint3 &) const;
};   // 0x20
