// Functions of Havok/common/base/math/vector/hkFourTransposedPointsf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141802530  Havok/common/base/math/vector/hkFourTransposedPointsf.cpp:33
namespace ns_hkFourTransposedPointsf_setRotatedDir {
class hkFourTransposedPointsf
{
public:
    void setRotatedDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v);

private:
    hkVector4f m_vertices[3];
};

// src: PC_PDB_2019 0x141802530
void hkFourTransposedPointsf::setRotatedDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v)
{
    const hkVector4f& col0 = m.getColumn<0>();
    const hkVector4f& col1 = m.getColumn<1>();
    const hkVector4f& col2 = m.getColumn<2>();
    const hkVector4f& x = v.m_vertices[0];
    const hkVector4f& y = v.m_vertices[1];
    const hkVector4f& z = v.m_vertices[2];

    hkVector4f resultX;
    resultX.setMul(x, col0.getComponent<0>());
    resultX.addMul(col1.getComponent<0>(), y);
    resultX.addMul(col2.getComponent<0>(), z);

    hkVector4f resultY;
    resultY.setMul(x, col0.getComponent<1>());
    resultY.addMul(col1.getComponent<1>(), y);
    resultY.addMul(col2.getComponent<1>(), z);

    hkVector4f resultZ;
    resultZ.setMul(x, col0.getComponent<2>());
    resultZ.addMul(col1.getComponent<2>(), y);
    resultZ.addMul(col2.getComponent<2>(), z);

    m_vertices[0] = resultX;
    m_vertices[1] = resultY;
    m_vertices[2] = resultZ;
}
}   // namespace ns_hkFourTransposedPointsf_setRotatedDir

// @f4 0x1418029a0  Havok/common/base/math/vector/hkFourTransposedPointsf.inl:529
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
    void _setRotatedDir(hkMatrix3f const& m, hkFourTransposedPointsf const& v);
};

// src: PC_PDB_2019 0x1418029a0
void hkFourTransposedPointsf::_setRotatedDir(hkMatrix3f const& m, hkFourTransposedPointsf const& v)
{
    const hkVector4f& c0 = m.getColumn<0>();
    const hkVector4f& c1 = m.getColumn<1>();
    const hkVector4f& c2 = m.getColumn<2>();
    const hkVector4f& v0 = v.m_vertices[0];
    const hkVector4f& v1 = v.m_vertices[1];
    const hkVector4f& v2 = v.m_vertices[2];
    hkVector4f r0, r1, r2;
    r0.setMul(v0, c0.getComponent<0>());
    r0.addMul(v1, c1.getComponent<0>());
    r0.addMul(v2, c2.getComponent<0>());
    r1.setMul(v0, c0.getComponent<1>());
    r1.addMul(v1, c1.getComponent<1>());
    r1.addMul(v2, c2.getComponent<1>());
    r2.setMul(v0, c0.getComponent<2>());
    r2.addMul(v1, c1.getComponent<2>());
    r2.addMul(v2, c2.getComponent<2>());
    m_vertices[0] = r0;
    m_vertices[1] = r1;
    m_vertices[2] = r2;
}
