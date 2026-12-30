#include "f4_common.h"

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCapsuleShape
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "types/hkRefCountedProperties.h"

template <typename T>
class hkRelArray
{
public:
	hkUint16 m_size;
	hkUint16 m_offset;

	__forceinline T* begin() { return hkAddByteOffset(reinterpret_cast<T*>(this), m_offset); }
	__forceinline const T* begin() const { return hkAddByteOffsetConst(this, m_offset); }
	__forceinline T& operator[](int i) { return begin()[i]; }
	__forceinline const T& operator[](int i) const { return begin()[i]; }
};

class hknpShape : public hkReferencedObject
{
public:
	hkUint16 m_flags;
	hkUint8 m_type;
	hkUint8 m_numShapeKeyBits;
	hkReal m_convexRadius;
	hkUlong m_userData;
	hkRefCountedProperties* m_propertiesData;
	hkInt32 m_propertiesSize;
	hkInt32 m_propertiesCapacityAndFlags;
};

class hknpConvexShape : public hknpShape
{
public:
	hkRelArray<hkVector4f> m_vertices;
	hkUint32 m_convexPad0;
	hkUint32 m_convexPad1;
	hkUint32 m_convexPad2;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
	hkUint32 m_polytopePad;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
	hkVector4f m_a;
	hkVector4f m_b;

protected:
	void init(const hkVector4f& a, const hkVector4f& b);
};

// src: PC_PDB_2019 0x141658f90
void hknpCapsuleShape::init(const hkVector4f& a, const hkVector4f& b)
{
	m_flags = 0x1c3;
	m_a = a;
	m_b = b;

	hkVector4f axis;
	axis.setSub(b, a);
	const hkSimdFloat32 length = axis.normalizeWithLength<3>();

	hkVector4f center;
	center.setInterpolate(a, b, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

	hkVector4f biVector, bi2Vector;
	hkVector4Util::calculatePerpendicularNormalizedVectors<false>(axis, biVector, bi2Vector);

	hkTransformf transform;
	transform.getRotation().setCols(axis, biVector, bi2Vector);
	transform.setTranslation(center);

	hkReal halfLength = length.getReal() * 0.5f;
	hkReal radiusDelta = m_convexRadius * 0.01f;
	m_convexRadius -= radiusDelta;
	halfLength += radiusDelta;

	hkVector4f halfExtents;
	halfExtents.set(halfLength, radiusDelta, radiusDelta, 0.0f);
	hkVector4f negHalfExtents;
	negHalfExtents.setNeg<4>(halfExtents);

	hkVector4f* vertices = m_vertices.begin();
	for (int i = 0; i < 8; ++i)
	{
		hkVector4fComparison cmp;
		cmp.set(static_cast<hkVector4ComparisonMask::Mask>(i));
		hkVector4f vertex;
		vertex.setSelect(cmp, negHalfExtents, halfExtents);
		vertex.zeroComponent<3>();
		vertices[i].setTransformedPos(transform, vertex);
		vertices[i].setInt24W(i);
	}

	hkVector4f planesTmp[6];
	planesTmp[0].set(0.0f, -1.0f, 0.0f, -radiusDelta);
	planesTmp[1].set(0.0f, 0.0f, 1.0f, -radiusDelta);
	planesTmp[2].set(0.0f, 0.0f, -1.0f, -radiusDelta);
	planesTmp[3].set(0.0f, 1.0f, 0.0f, -radiusDelta);
	planesTmp[4].set(-1.0f, 0.0f, 0.0f, -halfLength);
	planesTmp[5].set(1.0f, 0.0f, 0.0f, -halfLength);

	hkVector4f* __restrict planes = m_planes.begin();
	hkVector4Util::transformPlaneEquations(transform, planesTmp, 6, planes);

	planes[6].set(0.0f, 0.0f, 0.0f, -3.40282e+38f);
	planes[7].set(0.0f, 0.0f, 0.0f, -3.40282e+38f);

	Face* faces = m_faces.begin();
	for (int i = 0; i < 6; ++i)
	{
		faces[i].m_firstIndex = static_cast<hkUint16>(i * 4);
		faces[i].m_minHalfAngle = 4;
		faces[i].m_numIndices = 4;
	}

	hkUint8* indices = m_indices.begin();
	indices[0] = 7; indices[1] = 6; indices[2] = 2; indices[3] = 3;
	indices[4] = 3; indices[5] = 2; indices[6] = 0; indices[7] = 1;
	indices[8] = 7; indices[9] = 5; indices[10] = 4; indices[11] = 6;
	indices[12] = 1; indices[13] = 0; indices[14] = 4; indices[15] = 5;
	indices[16] = 1; indices[17] = 5; indices[18] = 7; indices[19] = 3;
	indices[20] = 2; indices[21] = 6; indices[22] = 4; indices[23] = 0;
}
