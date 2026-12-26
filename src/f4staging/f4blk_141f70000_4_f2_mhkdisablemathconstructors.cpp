// src/f4staging/f4blk_141f70000_4_f2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f74670
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f74670 {
// src: rebuilt from the listing and PDB layouts; hkpLinearParametricCurve::getNearestPoint (no .cpp in the 2014 SDK; header hkpLinearParametricCurve.h layout and virtual order)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkpLinearParametricCurve;
class hkpParametricCurve;
// havok/source/physics/constraint/data/pointtopath/hkpparametriccurve.h:16  (size 0x10)
class hkpParametricCurve : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkpParametricCurve member (folded code or pure virtual)
};
// Havok/physics/constraint/data/pointtopath/hkplinearparametriccurve.h:17  (size 0x50)
class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    // virtual list not emitted: base hkpParametricCurve: slot 4 (+0x20) holds _purecall, not a hkpParametricCurve member (folded code or pure virtual)
    virtual void getPoint(float t, hkVector4f & pointOnCurve) const;
    virtual float getNearestPoint(float t, hkVector4f const & nearPoint, hkVector4f & pointOnCurve) const;   // the target
    float m_smoothingFactor;   // 0x10
    hkBool m_closedLoop;   // 0x14
    hkVector4f m_dirNotParallelToTangentAlongWholePath;   // 0x20
    hkArray<hkVector4f,hkContainerHeapAllocator> m_points;   // 0x30
    hkArray<float,hkContainerHeapAllocator> m_distance;   // 0x40
};

float hkpLinearParametricCurve::getNearestPoint(float t, hkVector4f const & nearPoint, hkVector4f & pointOnCurve) const
{
    int ia = hkMath::max2(0, hkMath::hkFloatToInt(t));
    int ib = ia + 1;

    if (ib >= m_points.getSize())
    {
        ib = m_points.getSize() - 1;
        ia = ib - 1;
    }

    hkSimdFloat32 nearProjAB; nearProjAB.setZero();

    while (1)
    {
        hkVector4f tangentAB; tangentAB.setSub(m_points[ib], m_points[ia]);

        hkVector4f fromA; fromA.setSub(nearPoint, m_points[ia]);

        nearProjAB = tangentAB.dot<3>(fromA);
        const hkSimdFloat32 tanLenSqrd = tangentAB.dot<3>(tangentAB);
        nearProjAB.div(tanLenSqrd);

        if (nearProjAB.isLessZero())
        {
            if (ia == 0)
            {
                break;
            }
            else
            {
                ia--;
                ib--;
                continue;
            }
        }

        hkVector4f fromB; fromB.setSub(nearPoint, m_points[ib]);
        const hkSimdFloat32 checkEndAB = tangentAB.dot<3>(fromB);

        if (checkEndAB.isLessEqualZero())
        {
            break;
        }

        int ic = ib + 1;
        if (ic >= m_points.getSize())
        {
            break;
        }

        hkVector4f tangentBC; tangentBC.setSub(m_points[ic], m_points[ib]);

        const hkSimdFloat32 nearProjBC = tangentBC.dot<3>(fromB);
        if (nearProjBC.isGreaterZero())
        {
            ia++;
            ib++;
            continue;
        }

        {
            tangentAB.normalize<3>();
            tangentBC.normalize<3>();

            const hkSimdFloat32 angleToAB = fromB.dot<3>(tangentAB);
            const hkSimdFloat32 angleToBC = fromB.dot<3>(tangentBC);

            if (-angleToBC > angleToAB)
            {
                nearProjAB.setFromFloat(0.99f);
                break;
            }
            else
            {
                ia++;
                ib++;
                tangentAB = tangentBC;
                nearProjAB.setFromFloat(0.01f);
                break;
            }
        }
    }

    pointOnCurve.setInterpolate(m_points[ia], m_points[ib], nearProjAB);

    float new_parametric_value = float(ia) + nearProjAB.getReal();

    if (m_closedLoop)
    {
        float endPoint = float(m_points.getSize() - 1);
        if (new_parametric_value < 0.25f)
        {
            new_parametric_value = endPoint - (1.0f - new_parametric_value);
            new_parametric_value = getNearestPoint(new_parametric_value, nearPoint, pointOnCurve);
        }
        else if (new_parametric_value > endPoint - 0.25f)
        {
            new_parametric_value = 1.0f - (endPoint - new_parametric_value);
            new_parametric_value = getNearestPoint(new_parametric_value, nearPoint, pointOnCurve);
        }
    }

    return new_parametric_value;
}
}   // namespace f4m_141f74670
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
