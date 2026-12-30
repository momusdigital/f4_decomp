// BSGeometryConstructor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSNiLinesConstructor.h"
#include "types/BSNiTriShapeConstructor.h"

class BSShapeConstructor;
class NiColorA;
class NiMatrix3;
class NiNode;
class NiPoint3;

class BSGeometryConstructor
{
public:
    void AddSphere(float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &, const unsigned int);
    void AddCylinder(float, float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddCone(float, float, const NiPoint3 &, const NiPoint3 &, const NiColorA &);
    void AddCone(float, float, float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddWireCone(float, float, const NiPoint3 &, const NiPoint3 &, const NiColorA &);
    void AddRoundedCone(float, float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddCapsule(float, const NiPoint3 &, const NiPoint3 &, const NiColorA &);
    void AddCapsule(float, float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddWireCapsule(float, const NiPoint3 &, const NiPoint3 &, const NiColorA &);
    void AddWireCapsule(float, float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddOrientedWireBox(const NiPoint3 &, const NiPoint3 &, float, float, const NiColorA &, const NiMatrix3 &);
    void AddWireArrow(float, const NiPoint3 &, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddWireArrow(const NiPoint3 &, const NiPoint3 &, float, const NiColorA &, const NiMatrix3 &);
    void AddCircle(float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddQuad(const NiPoint3 *, const NiColorA &);
    void AddQuad(float, float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddDisk(float, float, float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddDisk(float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddShape(BSShapeConstructor &, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddWireShape(BSShapeConstructor &, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddTriangle(const NiPoint3 *, const NiColorA &);
    void AddWireTriangle(const NiPoint3 *, const NiColorA &);
    void AddWireQuad(const NiPoint3 *, const NiColorA &);
    void AddLine(const NiPoint3 &, const NiPoint3 &, const NiColorA &, const NiColorA &);
    void AddLine(const NiPoint3 &, const NiPoint3 &, const NiColorA &);
    void AddAxisArrows(const NiPoint3 &, float);
    void Flush();
    void TransformVertices(NiPoint3 *, unsigned int, const NiPoint3 &, const NiMatrix3 &);

    BSNiTriShapeConstructor TriShapeConstructor;   // 0x0
    BSNiLinesConstructor LinesConstructor;   // 0x28
    NiPointer<NiNode> spParentNode;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddWireSphere(float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &, const unsigned int);
    void AddTube(float, float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddBox(const NiPoint3 &, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddWireBox(const NiPoint3 &, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddOrientedBox(const NiPoint3 &, const NiPoint3 &, float, float, const NiColorA &, const NiMatrix3 &);
    void AddArrow(float, const NiPoint3 &, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void AddArrow(const NiPoint3 &, const NiPoint3 &, float, const NiColorA &, const NiMatrix3 &);
    void AddRing(float, float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &);
    void SetParentNode(NiNode *);
    void FillColorArray(NiColorA *, unsigned int, const NiColorA &);
};   // 0x58
