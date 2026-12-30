// Functions of Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include <type_traits>
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/hclConstraintSet.h"

// @f4 0x141fb8760  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:337
extern "C" const hkVector4f zeroVector_hclLandscapeUtil;

class hclSimClothData;

class hclSimClothInstance : public hkReferencedObject
{
public:
	const hclSimClothData* m_simClothData;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
};


class hclStandardLinkConstraintSet : public hclConstraintSet
{
public:
	struct Link
	{
		hkUint16 m_particleA;
		hkUint16 m_particleB;
		hkReal m_restLength;
		hkReal m_stiffness;
	};

	hkArray<Link, hkContainerHeapAllocator> m_links;
};

class hclLandscapeUtil
{
public:
	static void releaseStuckParticles(
		const hclSimClothInstance* __restrict simClothInstance,
		const hclStandardLinkConstraintSet* constraintSet,
		const hkSimdFloat32& stretchFactorSquared,
		hkVector4f* __restrict contactPlanes);
};

// src: PC_PDB_2019 0x141fb8760
void hclLandscapeUtil::releaseStuckParticles(
	const hclSimClothInstance* __restrict simClothInstance,
	const hclStandardLinkConstraintSet* constraintSet,
	const hkSimdFloat32& stretchFactorSquared,
	hkVector4f* __restrict contactPlanes)
{
	int numLinks = constraintSet->m_links.getSize();
	const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
	const hclStandardLinkConstraintSet::Link* link = constraintSet->m_links.begin();

	for (int i = 0; i < numLinks; ++i)
	{
		const hkUint16 indexB = link->m_particleB;
		const hkUint16 indexA = link->m_particleA;
		hkVector4f delta;
		delta.setSub(positions[indexB], positions[indexA]);
		const hkReal restLength = link->m_restLength;
		++link;

		const hkSimdFloat32 distSq = delta.lengthSquared<3>();
		const hkSimdFloat32 restSq = hkSimdFloat32::convert(_mm_set1_ps(restLength * restLength));
		const hkSimdFloat32 limit = restSq * stretchFactorSquared;
		const hkVector4fComparison mask = limit.less(distSq);
		const hkVector4f zeroVector = zeroVector_hclLandscapeUtil;

		contactPlanes[indexA].setSelect(mask, zeroVector, contactPlanes[indexA]);
		contactPlanes[indexB].setSelect(mask, zeroVector, contactPlanes[indexB]);
	}
}
