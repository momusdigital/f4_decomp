// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkgpMesh
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkgpMesh[16*4]; }

// @f4 0x14196ec90  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.inl:237
#pragma push_macro("HK_MASKTOCMP_F")
// This unit's copy of the comparison mask table.
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkgpMesh


// src: PC_PDB_2019 0x14196ec90
struct hkgpMeshBase
{
	struct Vertex
	{
		hkUint8 m_pad00[0x20];
		hkVector4f m_position;
	};

	struct Triangle
	{
		hkUint8 m_pad00[0x10];
		Vertex* m_vertices[3];

		Vertex* vertex(int i) const { return m_vertices[i]; }
	};
};

struct hkgpMesh
{
	struct IConvexOverlap
	{
		struct IConvexShape
		{
			virtual ~IConvexShape() {}
			virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const = 0;
		};
	};

	struct TriangleShape : public IConvexOverlap::IConvexShape
	{
		hkgpMeshBase::Triangle* m_triangle;

		virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const;
	};
};

// Picks the triangle corner farthest along the direction; its index goes into w.
void hkgpMesh::TriangleShape::getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const
{
	const hkVector4f vtx[3] = { m_triangle->vertex(0)->m_position, m_triangle->vertex(1)->m_position, m_triangle->vertex(2)->m_position };
	hkVector4f dots;
	hkVector4UtilImpl<hkFloat32>::dot3_1vs3(direction, vtx[0], vtx[1], vtx[2], dots);
	const int index = dots.getIndexOfMaxComponent<3>();
	out = vtx[index];
	out.setInt24W(index);
}
#pragma pop_macro("HK_MASKTOCMP_F")
