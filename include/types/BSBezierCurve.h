// BSBezierCurve: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiPointer.h"

class NiNode;
class NiPoint3;

class BSBezierCurve
{
public:
    NiPoint3 GetPosition(float) const;
    void GetPositionAtDistance(float, NiPoint3 &) const;
    void GetTangentAtDistance(float, NiPoint3 &) const;
    float QApproximateLength() const;
    void AddSamplePoint(const NiPoint3 &);
    void GenerateDebugGeometry(NiPointer<NiNode> &, float, unsigned int, float) const;
    float GetBernsteinValue(unsigned int, unsigned int, float) const;

    BSTArray<NiPoint3,BSTArrayHeapAllocator> PointsA;   // 0x0
    __declspec(align(8)) uint8_t SamplesA[0x18];   // BSTArray<BSBezierCurve::Sample,BSTArrayHeapAllocator>, 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void GenerateCurve(const BSTArray<NiPoint3,BSTArrayHeapAllocator> &, unsigned int);
    void Clear();
    unsigned int QNumPoints() const;
    const NiPoint3 &QPoint(unsigned int) const;
};   // 0x30
