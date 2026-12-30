// Functions of Havok/cloth/cloth/collide/shape/taperedcapsule/hclTaperedCapsuleShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f8e070  Havok/cloth/cloth/collide/shape/taperedcapsule/hclTaperedCapsuleShape.cpp:19
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern int hkError_messageWarning(int, const char*, const char*, int);

enum hclShapeType { HCL_SHAPE_TAPERED_CAPSULE = 3 };
class hclShape : public hkReferencedObject {
protected:
    hkEnum<hclShapeType,int> m_type;
    explicit hclShape(hclShapeType type) : m_type(type) {}
};
class hclTaperedCapsuleShape : public hclShape {
    hkVector4f m_small, m_big, m_coneApex, m_coneAxis;
    hkVector4f m_lVec, m_dVec, m_tanThetaVecNeg;
    float m_smallRadius, m_bigRadius, m_l, m_d;
    float m_cosTheta, m_sinTheta, m_tanTheta, m_tanThetaSqr;
public:
    hclTaperedCapsuleShape(const hkVector4f& start, const hkVector4f& end, float startRadius, float endRadius);
    virtual ~hclTaperedCapsuleShape();
};

// src: PC_PDB_2019 0x141f8e070
hclTaperedCapsuleShape::hclTaperedCapsuleShape(const hkVector4f& start, const hkVector4f& end, float startRadius, float endRadius)
    : hclShape(HCL_SHAPE_TAPERED_CAPSULE)
{
    if (startRadius > endRadius) {
        m_big = start;
        m_small = end;
        m_bigRadius = startRadius;
        m_smallRadius = endRadius;
    } else {
        m_big = end;
        m_small = start;
        m_bigRadius = endRadius;
        m_smallRadius = startRadius;
    }
    if ((m_bigRadius-m_smallRadius)/m_bigRadius < 0.02f) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Invalid tapered capsule: radii must differ by more than 2 percent.";
        hkError_messageWarning(0x49f8d103, assertBuf, "Collide\\Shape\\TaperedCapsule\\hclTaperedCapsuleShape.cpp", 37);
    }
    m_coneAxis.setSub(m_big,m_small);
    m_l = m_coneAxis.normalizeWithLength<3>().getReal() + 1.1920928955078125e-7f;
    m_lVec.setAll(m_l);
    const float r = m_smallRadius, R = m_bigRadius, delta = R-r;
    const float h = (m_l*m_l - delta*delta)*R/(m_l*delta);
    m_sinTheta = delta/m_l;
    if (m_sinTheta > 1.0f) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Invalid tapered capsule: R - r < l.";
        hkError_messageWarning(0x540bdaa8, assertBuf, "Collide\\Shape\\TaperedCapsule\\hclTaperedCapsuleShape.cpp", 53);
    }
    m_d = r/m_sinTheta;
    m_dVec.setAll(m_d);
    m_coneApex.setSubMul(m_small,m_dVec,m_coneAxis);
    const float radius = hkMath::sqrt(h*R*m_sinTheta);
    m_tanTheta = radius/h;
    m_tanThetaSqr = m_tanTheta*m_tanTheta;
    m_tanThetaVecNeg.setAll(m_tanTheta);
    m_tanThetaVecNeg.setNeg<4>(m_tanThetaVecNeg);
    m_cosTheta = h/hkMath::sqrt(radius*radius+h*h);
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
