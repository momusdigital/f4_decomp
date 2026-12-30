#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141ff4570
hkBool32 hkcdPlanarGeometryPredicates::edgeOnPlane(PlaneParam edgePlaneA, PlaneParam edgePlaneB, PlaneParam planeC)
{
	// Fast reject: a determinant clearly away from zero means the edge is not on the plane
	{
		ApproxVertex fDets;
		computeIntersectionDeterminants(edgePlaneA.getApproxEquation(), edgePlaneB.getApproxEquation(), planeC.getApproxEquation(), fDets);

		hkVector4d absDets;	absDets.setAbs(fDets.m_val);
		hkVector4d tol;		tol.set(19.0, 19.0, 19.0, 19.0f * 0.000000059604644775390625f);
		if (absDets.greaterEqual(tol).anyIsSet())
		{
			return false;
		}
	}

	// Exact test
	{
		Plane planes[3] = { edgePlaneA, edgePlaneB, planeC };
		hkSimdInt<256> dets[4];
		computeIntersectionDeterminants(planes, &dets[0], &dets[1], &dets[2], &dets[3]);

		dets[0].setOr(dets[0], dets[1]);
		dets[0].setOr(dets[0], dets[2]);
		dets[0].setOr(dets[0], dets[3]);
		return dets[0].equalZero().anyIsSet();
	}
}
