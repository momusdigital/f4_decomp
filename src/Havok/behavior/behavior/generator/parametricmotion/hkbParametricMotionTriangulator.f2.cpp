// Functions of Havok/behavior/behavior/generator/parametricmotion/hkbParametricMotionTriangulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkbParametricMotionTriangulator.h"

// @f4 0x141a688e0  Havok/behavior/behavior/generator/parametricmotion/hkbParametricMotionTriangulator.cpp:157
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	hkArray<hkVector4> m_vertices;
	hkArray<Triangle> m_triangles;
};


// src: PC_PDB_2019 0x141a688e0
int hkbParametricMotionTriangulator::findNearestTriangleIndex( const hkVector4& params, const hkGeometry& geometry, hkVector4* arrCoordinatesOut )
{
	int nearestIndex = -1;
	hkReal minDistance = 3.402823466e+38f;

	hkVector4 maxIndex;
	maxIndex.setAll( hkReal(0xffffff) );

	for ( int i = 0; i < geometry.m_triangles.getSize(); i++ )
	{
		const hkGeometry::Triangle& triangle = geometry.m_triangles[i];
		hkVector4 indices;
		indices.set( hkReal(geometry.m_vertices[triangle.m_a].getInt24W()), hkReal(geometry.m_vertices[triangle.m_b].getInt24W()), hkReal(geometry.m_vertices[triangle.m_c].getInt24W()), 0.0f );
		if ( indices.less( maxIndex ).allAreSet() )
		{
			const hkVector4* v[3] = { &geometry.m_vertices[triangle.m_a], &geometry.m_vertices[triangle.m_b], &geometry.m_vertices[triangle.m_c] };
			hkReal distance = 0.0f;
			for ( int j = 0; j < 3; j++ )
			{
				distance += params.distanceToSquared( *v[j] ).getReal();
			}
			distance *= 1.0f / 3.0f;

			if ( distance < minDistance )
			{
				minDistance = distance;
				nearestIndex = i;
			}
		}
	}

	if ( nearestIndex >= 0 )
	{
		const hkGeometry::Triangle& triangle = geometry.m_triangles[nearestIndex];
		arrCoordinatesOut[0] = geometry.m_vertices[triangle.m_a];
		arrCoordinatesOut[1] = geometry.m_vertices[triangle.m_b];
		arrCoordinatesOut[2] = geometry.m_vertices[triangle.m_c];
	}

	return nearestIndex;
}
