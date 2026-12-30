// Functions of Havok/geometry/internal/algorithms/raycast/hkcdRayCastTriangle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417b9770  Havok/geometry/internal/algorithms/raycast/hkcdRayCastTriangle.cpp:84
// src: PC_PDB_2019 0x1417b9770
// Four points of a bundle stored transposed, i.e. (xxxx, yyyy, zzzz).
class hkFourTransposedPointsf
{
	public:
		hkVector4f m_vertices[4];

			// Sets this = v - a
		void setSub(const hkFourTransposedPointsf& v, hkVector4fParameter a)
		{
			hkVector4f ax;	ax.setAll(a.getComponent<0>());
			hkVector4f ay;	ay.setAll(a.getComponent<1>());
			hkVector4f az;	az.setAll(a.getComponent<2>());

			m_vertices[0].setSub(v.m_vertices[0], ax);
			m_vertices[1].setSub(v.m_vertices[1], ay);
			m_vertices[2].setSub(v.m_vertices[2], az);
		}

			// Sets this = cross(n, v)
		void setCross(hkVector4fParameter n, const hkFourTransposedPointsf& v)
		{
			const hkSimdFloat32 nx = n.getComponent<0>();
			const hkSimdFloat32 ny = n.getComponent<1>();
			const hkSimdFloat32 nz = n.getComponent<2>();

			hkVector4f nzY;	nzY.setMul(v.m_vertices[1], nz);
			hkVector4f v0;	v0.setMul(v.m_vertices[2], ny);
			hkVector4f v1;	v1.setMul(v.m_vertices[0], nz);
			hkVector4f v2;	v2.setMul(v.m_vertices[1], nx);

			v0.sub(nzY);					// ny * z0123 - nz * y0123
			v1.subMul(v.m_vertices[2], nx);		// nz * x0123 - nx * z0123
			v2.subMul(v.m_vertices[0], ny);		// nx * y0123 - ny * x0123

			m_vertices[0] = v0;
			m_vertices[1] = v1;
			m_vertices[2] = v2;
		}

			// Returns the dot3 of this and a
		void dot3(const hkFourTransposedPointsf& a, hkVector4f& dotOut) const
		{
			hkVector4f vx;	vx.setMul(m_vertices[0], a.m_vertices[0]);
			vx.addMul(m_vertices[1], a.m_vertices[1]);
			vx.addMul(m_vertices[2], a.m_vertices[2]);
			dotOut = vx;
		}
};

// src: PC_PDB_2019 0x1417b9770
// Edge dots of the hit points vI against the edge AB, n * ((A - I) x (B - I)).
void hkcdHelperEdgeDots(
	hkVector4Parameter vA, hkVector4Parameter vB, const hkFourTransposedPointsf& vI, hkVector4Parameter vN,
	hkVector4f& vDotsOut )
{
	hkFourTransposedPointsf vAI, vBI;

	vAI.setSub(vI, vA);
	vAI.setCross(vN, vAI);
	vBI.setSub(vI, vB);

	vBI.dot3(vAI, vDotsOut);
}
