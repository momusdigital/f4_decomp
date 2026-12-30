// Functions of Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x141f82190  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:217
namespace ns_hclConvexGeometryShape_ctor_hkGeometry {
// Layouts: PC_PDB_2019 class records hkGeometry, hkGeometry::Triangle, hclShape, hclConvexGeometryShape (hk2014_1_0_r1 SDK names)
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		// HK_DECLARE_POD_TYPE()
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		int m_a;          // 0x0
		int m_b;          // 0x4
		int m_c;          // 0x8
		int m_material;   // 0xc
	};

	hkArray<hkVector4> m_vertices;   // 0x10
	hkArray<Triangle> m_triangles;   // 0x20
};

enum hclShapeType
{
};

class hclShape : public hkReferencedObject
{
public:
	// src: reasoned name (the base constructor stores the shape type before the derived vtable store)
	hclShape(hclShapeType type) : m_type(type) {}

	hkEnum<hclShapeType, int> m_type;   // 0x10
};

class hclConvexGeometryShape : public hclShape
{
public:
	hclConvexGeometryShape(const hkGeometry& collisionGeometry, hkUint16 gridSize);

	hkArray<hkUint16> m_tetrahedraGrid;         // 0x18
	hkArray<hkUint8> m_gridCells;               // 0x28
	hkArray<hkMatrix4> m_tetrahedraEquations;   // 0x38
	hkTransform m_localFromWorld;               // 0x50
	hkTransform m_worldFromLocal;               // 0x90
	hkAabb m_objAabb;                           // 0xd0
	hkVector4 m_geomCentroid;                   // 0xf0
	hkVector4 m_invCellSize;                    // 0x100
	hkUint16 m_gridRes;                         // 0x110
};

hkBool32 __cdecl hkcdIntersectAabbTriangle(const hkAabb& aabb, const hkVector4& a, const hkVector4& b, const hkVector4& c);

// _getPlaneEquation: the plane through a, b and c, normalized and turned so that inPoint lies on its negative side.
// The body compiles byte for byte to the kept copy 0x141f82f60 under the unit's flags; it is carried because the
// compiler uses a same-unit callee's register footprint when it schedules the caller.
// @f4-second-body 0x141f82f60
static void _getPlaneEquation(const hkVector4* a, const hkVector4* b, const hkVector4* c, const hkVector4* inPoint, hkVector4* plane)
{
	hkVector4 e0; e0.setSub(*b, *a);
	hkVector4 e1; e1.setSub(*c, *b);
	hkVector4 n; n.setCross(e0, e1);
	n.normalizeIfNotZero<3>();
	*plane = n;
	(*plane)(3) = (-n.dot<3>(*a)).getReal();
	plane->setFlipSign(*plane, -plane->dot4xyz1(*inPoint));
}

// _overlapBoxTetrahdron (PC_PDB_2019 callee name; the kept copy 0x141f82e80 has no map name): the box touches one of
// the tetrahedron's faces or lies inside all four planes. Byte for byte the kept copy under the unit's flags.
// @f4-second-body 0x141f82e80
static bool overlapBoxTetrahdron(const hkAabb& box, const hkVector4& a, const hkVector4& b, const hkVector4& c, const hkVector4& d, const hkMatrix4& planes)
{
	if (hkcdIntersectAabbTriangle(box, a, b, c))
	{
		return true;
	}
	if (hkcdIntersectAabbTriangle(box, b, c, d))
	{
		return true;
	}
	if (hkcdIntersectAabbTriangle(box, c, d, a))
	{
		return true;
	}
	if (hkcdIntersectAabbTriangle(box, a, b, d))
	{
		return true;
	}

	hkVector4 dist;
	planes.multiplyVector(box.m_min, dist);
	return dist.lessEqualZero().allAreSet();
}

// src: PC_PDB_2019 0x141f82190
hclConvexGeometryShape::hclConvexGeometryShape(const hkGeometry& collisionGeometry, hkUint16 gridSize)
	: hclShape(static_cast<hclShapeType>(9))   // the type value this constructor stores; its enumerator name is not in the symbols
{
	m_objAabb.setEmpty();
	for (int i = 0; i < collisionGeometry.m_vertices.getSize(); i++)
	{
		m_objAabb.includePoint(collisionGeometry.m_vertices[i]);
	}

	m_geomCentroid.setZero();
	for (int i = 0; i < collisionGeometry.m_vertices.getSize(); i++)
	{
		m_geomCentroid.add(collisionGeometry.m_vertices[i]);
	}
	const hkSimdReal invNumVertices = 1.0f / hkReal(collisionGeometry.m_vertices.getSize());
	m_geomCentroid.mul(invNumVertices);

	m_tetrahedraEquations.setSize(collisionGeometry.m_triangles.getSize());
	for (int i = 0; i < collisionGeometry.m_triangles.getSize(); i++)
	{
		const hkGeometry::Triangle& tri = collisionGeometry.m_triangles[i];
		const hkVector4& v0 = collisionGeometry.m_vertices[tri.m_a];
		const hkVector4& v1 = collisionGeometry.m_vertices[tri.m_b];
		const hkVector4& v2 = collisionGeometry.m_vertices[tri.m_c];

		hkVector4 inPoint;
		inPoint.setAdd(v0, v1);
		inPoint.add(v2);
		inPoint.add(m_geomCentroid);
		inPoint.mul(hkSimdReal::convert(_mm_set1_ps(0.25f)));   // the unit's four-float 0.25 constant (xmm_3e8000003e8000003e8000003e800000)

		hkVector4 E0, E1, E2, E3;
		_getPlaneEquation(&v0, &v1, &v2, &inPoint, &E0);
		_getPlaneEquation(&v0, &v1, &m_geomCentroid, &inPoint, &E1);
		_getPlaneEquation(&v1, &v2, &m_geomCentroid, &inPoint, &E2);
		_getPlaneEquation(&v2, &v0, &m_geomCentroid, &inPoint, &E3);
		m_tetrahedraEquations[i].setRows(E0, E1, E2, E3);
	}

	m_gridRes = (gridSize < 1) ? 1 : gridSize;
	if (m_gridRes > 1)
	{
		m_tetrahedraGrid.setSize(m_gridRes * m_gridRes * m_gridRes);

		hkVector4 extents;
		m_objAabb.getExtents(extents);
		const hkReal invGridRes = 1.0f / hkReal(m_gridRes);
		const hkReal cellSizeX = extents(0) * invGridRes + FLT_EPSILON;
		const hkReal cellSizeY = extents(1) * invGridRes + FLT_EPSILON;
		const hkReal cellSizeZ = extents(2) * invGridRes + FLT_EPSILON;
		m_invCellSize.set(1.0f / cellSizeX, 1.0f / cellSizeY, 1.0f / cellSizeZ, 0.0f);

		m_gridCells.pushBack(0);
		for (hkUint32 i = 0; i < m_gridRes; i++)
		{
			const hkReal x = hkReal(i) * cellSizeX + m_objAabb.m_min(0);
			for (hkUint32 j = 0; j < m_gridRes; j++)
			{
				const hkReal y = hkReal(j) * cellSizeY + m_objAabb.m_min(1);
				for (hkUint32 k = 0; k < m_gridRes; k++)
				{
					const hkReal z = hkReal(k) * cellSizeZ + m_objAabb.m_min(2);

					hkAabb cellAabb;
					cellAabb.m_min.set(x, y, z, 0.0f);
					cellAabb.m_max.set(cellSizeX, cellSizeY, cellSizeZ, 0.0f);
					cellAabb.m_max.add(cellAabb.m_min);

					m_tetrahedraGrid[(i * m_gridRes + j) * m_gridRes + k] = hkUint16(m_gridCells.getSize() - 1);

					for (int t = 0; t < collisionGeometry.m_triangles.getSize(); t++)
					{
						const hkGeometry::Triangle& tri = collisionGeometry.m_triangles[t];
						const hkVector4& v0 = collisionGeometry.m_vertices[tri.m_a];
						const hkVector4& v1 = collisionGeometry.m_vertices[tri.m_b];
						const hkVector4& v2 = collisionGeometry.m_vertices[tri.m_c];

						hkAabb tetraAabb;
						tetraAabb.setEmpty();
						tetraAabb.includePoint(v0);
						tetraAabb.includePoint(v1);
						tetraAabb.includePoint(v2);
						tetraAabb.includePoint(m_geomCentroid);

						if (tetraAabb.overlaps(cellAabb))
						{
							if (overlapBoxTetrahdron(cellAabb, v0, v1, v2, m_geomCentroid, m_tetrahedraEquations[t]))
							{
								m_gridCells[m_gridCells.getSize() - 1] = hkUint8(t);
								m_gridCells.pushBack(0);
							}
						}
					}
				}
			}
		}
		m_tetrahedraGrid.pushBack(hkUint16(m_gridCells.getSize() - 1));
	}

	m_localFromWorld.setIdentity();
	m_worldFromLocal.setIdentity();
}
}   // namespace ns_hclConvexGeometryShape_ctor_hkGeometry

// @f4 0x141f82ae0  Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape.cpp:367
namespace ns_hclConvexGeometryShape_getGeometry {
// Layouts: PC_PDB_2019 class records hkGeometry, hkGeometry::Triangle, hclShape, hclConvexGeometryShape (hk2014_1_0_r1 SDK names)
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		// HK_DECLARE_POD_TYPE()
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		inline void set(int a, int b, int c, int material = -1)
		{
			m_a = a;
			m_b = b;
			m_c = c;
			m_material = material;
		}

		int m_a;          // 0x0
		int m_b;          // 0x4
		int m_c;          // 0x8
		int m_material;   // 0xc
	};

	hkArray<hkVector4> m_vertices;   // 0x10
	hkArray<Triangle> m_triangles;   // 0x20
};

class hkGeometryUtils
{
public:
	static void __cdecl weldVertices(hkGeometry& meshGeometry, hkReal threshold = 1e-3f);
};

enum hclShapeType
{
};

class hclShape : public hkReferencedObject
{
public:
	hkEnum<hclShapeType, int> m_type;   // 0x10
};

class hclConvexGeometryShape : public hclShape
{
public:
	void getGeometry(hkGeometry& geometry) const;

	hkArray<hkUint16> m_tetrahedraGrid;         // 0x18
	hkArray<hkUint8> m_gridCells;               // 0x28
	hkArray<hkMatrix4> m_tetrahedraEquations;   // 0x38
	hkTransform m_localFromWorld;               // 0x50
	hkTransform m_worldFromLocal;               // 0x90
	hkAabb m_objAabb;                           // 0xd0
	hkVector4 m_geomCentroid;                   // 0xf0
	hkVector4 m_invCellSize;                    // 0x100
	hkUint16 m_gridRes;                         // 0x110
};

// _intersectPlanes: the point where three planes meet; static in this unit (its kept copy 0x141f83080 has no map
// name), left unchanged when the planes have no single intersection.  src: PC_PDB_2019 (callee name _intersectPlanes)
// The body compiles byte for byte to the kept copy 0x141f83080 under the unit's flags; it is defined here (not just
// declared) because the compiler uses a same-unit static callee's footprint when it schedules the caller.
static void intersectPlanes(const hkVector4& plane0, const hkVector4& plane1, const hkVector4& plane2, hkVector4& intersectPoint)
{
	// Q14: the right-hand side is built before the matrix and the inversion result is kept in a local, as the kept copy does
	hkVector4 d;
	d.set((-plane0.getW()).getReal(), (-plane1.getW()).getReal(), (-plane2.getW()).getReal(), 0.0f);
	hkMatrix3 m;
	m.setRows(plane0, plane1, plane2);
	hkResult res = m.invert(FLT_EPSILON);
	if (res == HK_SUCCESS)
	{
		intersectPoint._setRotatedDir(m, d);
	}
}

// src: PC_PDB_2019 0x141f82ae0
void hclConvexGeometryShape::getGeometry(hkGeometry& geometry) const
{
	for (int i = 0; i < m_tetrahedraEquations.getSize(); i++)
	{
		hkVector4 intersectionPoint;
		intersectionPoint.setAll(0.0f);

		hkVector4 p0, p1, p2, p3;
		m_tetrahedraEquations[i].getRows(p0, p1, p2, p3);

		intersectPlanes(p0, p1, p2, intersectionPoint);
		geometry.m_vertices.pushBack(intersectionPoint);
		const int a = geometry.m_vertices.getSize() - 1;

		intersectPlanes(p0, p2, p3, intersectionPoint);
		geometry.m_vertices.pushBack(intersectionPoint);
		const int b = geometry.m_vertices.getSize() - 1;

		intersectPlanes(p0, p1, p3, intersectionPoint);
		geometry.m_vertices.pushBack(intersectionPoint);
		const int c = geometry.m_vertices.getSize() - 1;

		hkGeometry::Triangle triangle;
		triangle.set(a, b, c);
		geometry.m_triangles.pushBack(triangle);
	}

	hkGeometryUtils::weldVertices(geometry);
}
}   // namespace ns_hclConvexGeometryShape_getGeometry
