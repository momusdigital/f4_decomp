// BGSPrimitiveBox: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSPrimitive.h"

class BSMultiBoundShape;
class BSOcclusionBox;
class NiColorA;
class NiPoint3;

class BGSPrimitiveBox : public BGSPrimitive
{
public:
    virtual ~BGSPrimitiveBox();
    virtual BSOcclusionBox *MakeOcclusionBox(const NiPoint3 &) const;
    virtual void SetColor(const NiColorA &);
    virtual void SetRadii(const NiPoint3 &);
    virtual bool IsInside(const NiPoint3 &) const;
    virtual BSMultiBoundShape *MakeMultiBoundShape(const NiPoint3 &) const;
};   // 0x20
