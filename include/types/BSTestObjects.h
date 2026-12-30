// BSTestObjects: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiAVObject;
class NiColorA;
class NiPoint3;

class BSTestObjects
{
public:
    static NiAVObject *CreateBox(const NiPoint3 &, const NiPoint3 &, float, float, float, float, const NiColorA *, const NiColorA *);
    static NiAVObject *CreateBox(const NiPoint3 &, float, const NiColorA *);
    static NiAVObject *CreateBox(const NiPoint3 &, const NiColorA *);
    static NiAVObject *CreateSphere(float, unsigned short, unsigned short, const NiColorA *);
    static NiAVObject *CreateCappedCylinder(float, float, float, unsigned short, unsigned short, const NiColorA *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiAVObject *CreateTexturedBox(const NiPoint3 &, const NiPoint3 &, float, float, float, float, const NiColorA *, const NiColorA *);
};   // 0x1
