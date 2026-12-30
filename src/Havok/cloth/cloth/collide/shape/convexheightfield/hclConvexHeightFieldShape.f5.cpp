// Functions of Havok/cloth/cloth/collide/shape/convexheightfield/hclConvexHeightFieldShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hclShape.h"

// @f4 0x141f84130  Havok/cloth/cloth/collide/shape/convexheightfield/hclConvexHeightFieldShape.cpp:237
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS


// src: PDB 1.10.155 (class, members and methods)
class hclConvexHeightFieldShape : public hclShape
{
protected:
	void _getClosestPointWithDist(const hkVector4f& localPos, float radius, hkVector4f& pointOnSurface, hkVector4f& normal) const;
	void _resolve(const hkVector4f& mapSpaceDir, hkUint32& faceIndex, hkUint32& x, hkUint32& y, hkReal& fx, hkReal& fy) const;

	// Q14: stand-in height lookup, grid border of one cell on each side
	__forceinline hkReal _getHeight(int faceIndex, int x, int y) const
	{
		return hkReal(m_heights[m_faces[faceIndex] + (x + 1) * m_resIncBorder + (y + 1)]);
	}

public:
	hkUint16 m_res;
	hkUint16 m_resIncBorder;
	hkUint32 m_unk1c;
	hkVector4f m_floatCorrectionOffset;
	hkArray<hkUint8, hkContainerHeapAllocator> m_heights;
	int m_faces[6];
	hkTransformf m_localToMapTransform;
	hkVector4f m_localToMapScale;
};

// Q14: stand-in body of the face resolver, defined ahead of its caller
void hclConvexHeightFieldShape::_resolve(const hkVector4f& mapSpaceDir, hkUint32& faceIndex, hkUint32& x, hkUint32& y, hkReal& fx, hkReal& fy) const
{
	const int axis = mapSpaceDir.getIndexOfMaxAbsComponent<3>();
	const hkReal axisValue = mapSpaceDir(axis);
	faceIndex = axisValue >= 0.0f ? axis * 2 : axis * 2 + 1;

	hkVector4f scaled;
	scaled.setMul(mapSpaceDir, hkSimdFloat32(1.0f / hkMath::fabs(axisValue)));
	scaled.add(hkVector4f::getConstant<HK_QUADREAL_1>());
	scaled.mul(hkSimdFloat32(0.5f));
	scaled.mul(m_localToMapScale);

	const hkUint32 ix = hkUint32(scaled(0));
	const hkUint32 iy = hkUint32(scaled(1));
	const hkUint32 iz = hkUint32(scaled(2));
	switch (axis)
	{
	case 0:
		x = iz;
		y = iy;
		fx = scaled(2) - hkReal(iz);
		fy = scaled(1) - hkReal(iy);
		break;
	case 1:
		x = ix;
		y = iz;
		fx = scaled(0) - hkReal(ix);
		fy = scaled(2) - hkReal(iz);
		break;
	default:
		x = ix;
		y = iy;
		fx = scaled(0) - hkReal(ix);
		fy = scaled(1) - hkReal(iy);
		break;
	}
}

// src: PC_PDB_2019 0x141f84130
void hclConvexHeightFieldShape::_getClosestPointWithDist(const hkVector4f& localPos, float radius, hkVector4f& pointOnSurface, hkVector4f& normal) const
{
	hkVector4f mapPosNoScale;
	mapPosNoScale.setTransformedPos(m_localToMapTransform, localPos);

	hkVector4f mapDir = mapPosNoScale;
	mapDir.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

	hkVector4f mapToLocalScale;
	mapToLocalScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(m_localToMapScale);

	hkUint32 faceIndex;
	hkUint32 x = 0;
	hkUint32 y = 0;
	hkReal fx = -1.0f;
	hkReal fy = -1.0f;
	_resolve(mapDir, faceIndex, x, y, fx, fy);

	int dx = 1;
	int dy = 1;
	hkReal sign = 1.0f;
	if (fx < 0.5f)
	{
		dx = -1;
		sign = -1.0f;
	}
	else
	{
		fx = 1.0f - fx;
	}
	if (fy < 0.5f)
	{
		dy = -1;
		sign *= -1.0f;
	}
	else
	{
		fy = 1.0f - fy;
	}

	const hkReal heightScale = mapToLocalScale(3);
	const hkReal h0 = _getHeight(faceIndex, x, y) * heightScale;
	// Q14: weights scaled after the first height read: each weight becomes the destination of its product with it
	const hkReal wx = fx * 2.0f;
	const hkReal wy = fy * 2.0f;
	const hkReal weightedY = h0 * wy;
	const hkReal h1 = _getHeight(faceIndex, x, y + dy) * heightScale;
	const hkReal heightY = (1.0f - wy) * h1 + weightedY;
	const hkReal h2 = _getHeight(faceIndex, x + dx, y) * heightScale;
	const hkReal heightX = (1.0f - wx) * h2 + h0 * wx;
	const hkReal height = (heightY + heightX) * 0.5f;

	pointOnSurface.setMul(mapDir, hkSimdFloat32(height));
	pointOnSurface.setTransformedInversePos(m_localToMapTransform, pointOnSurface);

	const hkReal cellSize = 1.0f / hkReal(m_res);
	const hkReal step = cellSize * 2.0f;
	const hkReal u = hkReal(x) * step - 1.0f + cellSize;
	const hkReal v = hkReal(y) * step - 1.0f + cellSize;

	hkVector4f p0;
	hkVector4f p1;
	hkVector4f p2;
	switch (faceIndex)
	{
	case 0:
		p0.set(1.0f, v, u, 0.0f);
		p2.set(1.0f, v, u + hkReal(dx) * step, 0.0f);
		p1.set(1.0f, v + hkReal(dy) * step, u, 0.0f);
		sign *= -1.0f;
		break;
	case 1:
		p0.set(-1.0f, v, u, 0.0f);
		p2.set(-1.0f, v, u + hkReal(dx) * step, 0.0f);
		p1.set(-1.0f, v + hkReal(dy) * step, u, 0.0f);
		break;
	case 2:
		p0.set(u, 1.0f, v, 0.0f);
		p2.set(u + hkReal(dx) * step, 1.0f, v, 0.0f);
		p1.set(u, 1.0f, v + hkReal(dy) * step, 0.0f);
		sign *= -1.0f;
		break;
	case 3:
		p0.set(u, -1.0f, v, 0.0f);
		p2.set(u + hkReal(dx) * step, -1.0f, v, 0.0f);
		p1.set(u, -1.0f, v + hkReal(dy) * step, 0.0f);
		break;
	case 4:
		p0.set(u, v, 1.0f, 0.0f);
		p2.set(u + hkReal(dx) * step, v, 1.0f, 0.0f);
		p1.set(u, v + hkReal(dy) * step, 1.0f, 0.0f);
		break;
	default:
		p0.set(u, v, -1.0f, 0.0f);
		p2.set(u + hkReal(dx) * step, v, -1.0f, 0.0f);
		p1.set(u, v + hkReal(dy) * step, -1.0f, 0.0f);
		sign *= -1.0f;
		break;
	}
	p0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
	p1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
	p2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
	// Q14: third corner scaled and differenced before the second, for register order
	p0.mul(hkSimdFloat32(h0));
	p2.mul(hkSimdFloat32(h2));
	p1.mul(hkSimdFloat32(h1));

	hkVector4f e2; e2.setSub(p2, p0);
	hkVector4f e1; e1.setSub(p1, p0);

	hkVector4f localNormal;
	localNormal.setCross(e2, e1);
	localNormal.mul(hkSimdFloat32(sign));
	localNormal.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

	normal.setRotatedInverseDir(m_localToMapTransform.getRotation(), localNormal);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
