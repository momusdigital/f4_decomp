// BGSPrimitive: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"

class BGSPrimitiveBox;
class BGSPrimitiveLine;
class BGSPrimitivePlane;
class BGSPrimitiveSphere;
class BSFadeNode;
class BSMultiBoundShape;
class NiColorA;
class NiPoint2;
class NiPoint3;

class BGSPrimitiveEllipsoid;
class BGSPrimitive
{
public:
    // src: PC_PDB_2019
    enum PRIMITIVE_TYPE
    {
        PRIMITIVE_NONE,
        PRIMITIVE_BOX,
        PRIMITIVE_SPHERE,
        PRIMITIVE_PLANE,
        PRIMITIVE_LINE,
        PRIMITIVE_ELLIPSOID,
    };

    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA &);
    virtual void SetRadii(const NiPoint3 &);
    virtual bool IsInside(const NiPoint3 &) const;
    virtual BSMultiBoundShape *MakeMultiBoundShape(const NiPoint3 &) const;
    static BGSPrimitive *CreateAbstract(int, const NiPoint3 &, const NiColorA &);
    static BGSPrimitivePlane *CreatePlane(const NiPoint2 &, const NiColorA &);
    static BGSPrimitiveBox *CreateBox(const NiPoint3 &, const NiColorA &);
    static BGSPrimitiveSphere *CreateSphere(float, const NiColorA &);
    static BGSPrimitiveLine *CreateLine(float, const NiColorA &);
    void ClearGeometryData();
    NiPoint3 GetRadii() const;

    int eType;   // 0x8
    NiPoint3 Radii;   // 0xc
    NiPointer<BSFadeNode> spNode;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static BGSPrimitive *Copy(const BGSPrimitive *);
    static BGSPrimitiveEllipsoid *CreateEllipsoid(const NiPoint3 &, const NiColorA &);
    bool Compare(BGSPrimitive *) const;
    const NiPoint3 &QRadii() const;
};   // 0x20
