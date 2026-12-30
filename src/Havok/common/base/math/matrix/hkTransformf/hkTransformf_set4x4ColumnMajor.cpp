// permuter: matched under flags: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
void hkTransformf::set4x4ColumnMajor(const hkFloat32* __restrict p)
{
	hkVector4f c0, c1, c2, c3;
	c0.load<4>(p);
	c1.load<4>(p + 4);
	c2.load<4>(p + 8);
	c0.zeroComponent<3>();
	c3.load<4>(p + 12);
	c1.zeroComponent<3>();
	c2.zeroComponent<3>();
	m_rotation.getColumn<0>() = c0;
	c3.setComponent<0x3>(1.0f);
	hkTransformf* dst;
	dst = this;
	dst->m_rotation.setCols(c0, c1, c2);
	(&dst->m_translation)[0] = c3;
}
