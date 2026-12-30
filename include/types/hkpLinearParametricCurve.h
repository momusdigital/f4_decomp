// hkpLinearParametricCurve: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"
#include "types/hkpParametricCurve.h"

class hkTransformf;
class hkVector4f;
class hkpParametricCurve;

class hkClass;
class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    virtual ~hkpLinearParametricCurve();
    virtual void getPoint(float, hkVector4f &) const;
    virtual float getNearestPoint(float, const hkVector4f &, hkVector4f &) const;
    virtual void getTangent(float, hkVector4f &) const;
    virtual float getStart() const;
    virtual float getLengthFromStart(float) const;
    virtual void getBinormal(float, hkVector4f &) const;
    void addPoint(const hkVector4f &);
    virtual void transformPoints(const hkTransformf &);
    virtual hkpParametricCurve *clone();

    float m_smoothingFactor;   // 0x10
    hkBool m_closedLoop;   // 0x14
    hkVector4f m_dirNotParallelToTangentAlongWholePath;   // 0x20
    __declspec(align(8)) uint8_t m_points[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_distance[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x50
