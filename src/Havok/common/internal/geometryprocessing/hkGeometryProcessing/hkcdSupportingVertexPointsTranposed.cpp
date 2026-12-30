#include "f4_common.h"
#define g_intVectorConstants g_intVectorConstants_2
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// src: PC_PDB_2019 0x14180f5a0

class hkFourTransposedPointsf
{
	public:
		hkVector4f m_vertices[3];
};


void hkcdSupportingVertexPointsTranposed( const hkFourTransposedPointsf* transposedVertices, int numVertexBatches, hkVector4Parameter direction, hkcdVertex* vertexOut )
{
	const hkSimdReal d0 = direction.getComponent<0>();
	const hkSimdReal d1 = direction.getComponent<1>();
	const hkSimdReal d2 = direction.getComponent<2>();

	hkVector4 bestDot;
	{
		hkVector4 x; x.setMul( d0, transposedVertices[0].m_vertices[0] );
		hkVector4 y; y.setMul( d1, transposedVertices[0].m_vertices[1] );
		bestDot.setAdd( x,y );
		hkVector4 z; z.setMul( d2, transposedVertices[0].m_vertices[2] );
		bestDot.add( z );
	}
	hkIntVector curIndices = hkIntVector::getConstant<HK_QUADINT_0123>();
	hkIntVector bestIndices = curIndices;

	// get max dots four at a time
	for ( int i = 1; i < numVertexBatches; i++ )
	{
		curIndices.setAddS32( curIndices, hkIntVector::getConstant<HK_QUADINT_4>() );

		hkVector4 curDot;

		// calculate the dot product for four vertices
		{
			hkVector4 x; x.setMul( d0, transposedVertices[i].m_vertices[0] );
			hkVector4 y; y.setMul( d1, transposedVertices[i].m_vertices[1] );
			curDot.setAdd( x,y );
			hkVector4 z; z.setMul( d2, transposedVertices[i].m_vertices[2] );
			curDot.add( z );
		}

		const hkVector4Comparison comp = curDot.greater( bestDot );
		bestDot.setSelect(comp, curDot, bestDot);
		bestIndices.setSelect(comp, curIndices, bestIndices);
	}

	// find the best of the 4 we have, break ties to lower indices
	int vertexId = bestIndices.getFirstComponentAtVectorMax(bestDot);

	{
		const hkFourTransposedPointsf* fv = transposedVertices + (unsigned(vertexId)>>2);
		int a = vertexId & 3;
		(*vertexOut)(0) = fv->m_vertices[0](a);
		(*vertexOut)(1) = fv->m_vertices[1](a);
		(*vertexOut)(2) = fv->m_vertices[2](a);
		(*vertexOut).setInt24W( vertexId );
	}
}
