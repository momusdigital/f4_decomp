// Functions of Havok/common/visualize/shape/hkDisplaySphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141928280  Havok/common/visualize/shape/hkDisplaySphere.cpp:86
// hkGeometry is not in the shared headers. // src: PDB 1.10.155
struct hkGeometryTriangle
{
	union
	{
		struct
		{
			int m_a;
			int m_b;
			int m_c;
		};
		int m_indices[3];
	};
	int m_material;
};

struct hkGeometry : hkReferencedObject
{
	hkArray<hkVector4f> m_vertices;
	hkArray<hkGeometryTriangle> m_triangles;
};

struct hkSphere
{
	hkVector4f m_pos;
};

extern void hkDisplaySphere_buildIcosahedron(hkGeometry& geomOut, const hkSimdFloat32& r);                 // hkDisplaySphere::buildIcosahedron
extern void subdivideRecursive(hkGeometry& geom, int triangleIndex, float radius, int subdivisions); // _subdivideRecursive

class hkDisplaySphere
{
public:
	virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a);

private:
	char m_base[0x68];
	hkSphere m_sphere;
	int m_subdivisions;
};

void hkDisplaySphere::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a) // src: PC_PDB_2019 0x141928280
{
	hkSimdFloat32 r = m_sphere.m_pos.getW();
	hkGeometry tempGeom;
	hkDisplaySphere_buildIcosahedron(tempGeom, r);

	const int triangleCount = tempGeom.m_triangles.getSize();
	for (int i = 0; i < triangleCount; ++i)
		subdivideRecursive(tempGeom, i, m_sphere.m_pos(3), m_subdivisions);

	for (int t = 0; t < tempGeom.m_triangles.getSize(); ++t)
	{
		const hkGeometryTriangle& tri = tempGeom.m_triangles[t];
		const int* first = &tri.m_a;
		for (int j = 0; j < 3; ++j)
		{
			const int next = (j + 1) % 3;
			if (*first < *(&tri.m_a + next))
			{
				lines._pushBack(a, tempGeom.m_vertices[*first]);
				lines._pushBack(a, tempGeom.m_vertices[(&tri.m_a)[next]]);
			}
			++first;
		}
	}
}
