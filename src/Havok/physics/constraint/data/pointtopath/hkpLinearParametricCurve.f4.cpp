// Functions of Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkpParametricCurve.h"

// @f4 0x141f75200  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.cpp:361
// src: PC_PDB_2019 0x141f75200
// Havok/Physics/Constraint/Data/PointToPath/hkpLinearParametricCurve.cpp


class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    hkpLinearParametricCurve();

    void addPoint(const hkVector4f& p);
    virtual hkpParametricCurve* clone();

    hkReal m_smoothingFactor;
    hkBool m_closedLoop;
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArray<hkVector4f> m_points;
    hkArray<hkReal> m_distance;
};

hkpParametricCurve* hkpLinearParametricCurve::clone()
{
    hkpLinearParametricCurve* lpc = new hkpLinearParametricCurve();

    const int numPoints = m_points.getSize();
    for (int i = 0; i < numPoints; i++)
    {
        lpc->addPoint(m_points[i]);
    }

    lpc->m_closedLoop = m_closedLoop;
    lpc->m_dirNotParallelToTangentAlongWholePath.setXYZ_0(m_dirNotParallelToTangentAlongWholePath);
    lpc->m_distance = m_distance;
    lpc->m_smoothingFactor = m_smoothingFactor;

    return lpc;
}
