// src: rebuilt from the listing, PDB line map and PDB facts (PC_PDB_2019; hknpheightfieldshape.cpp and
// hknpheightfieldshapeutils.inl are not in the SDK tree); hkcdAabbAabbDistanceSquared follows Havok 2014 SDK
// Geometry/Internal/Algorithms/Distance/hkcdDistanceAabbAabb.inl:10-21; center calculation follows Havok 2014 SDK
// Common/Base/Types/Geometry/Aabb/hkAabb.inl:125-129
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape   // hkVector4fComparison_maskToComparison of this unit
#define HKMASKALIGN_SPECIAL_MEMBERS   // the SDK declares the mask table HK_ALIGN16 (hkSseVector4Comparison.inl)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#ifndef HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif
#include "hkPlanarPrelude.h"

// src: hkPlanarPrelude.h:22717-22739 hkVector4f::getComponent(int), best_attempts[0] 2026-12-17
// Q14: selectComponent passes the vector and mask by value and shares the mask across both height reads.
__forceinline hkSimdFloat32 selectComponent(hkVector4f v, hkVector4fComparison lane)
{
    __m128 selected = _mm_and_ps(lane.m_mask, v.m_quad);
    selected = _mm_or_ps(selected, _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(1, 0, 3, 2)));
    selected = _mm_or_ps(selected, _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(2, 3, 0, 1)));
    return hkSimdFloat32::convert(selected);
}

namespace hkAabbUtil {
	void calcAabb(hkTransformf const & BvToWorld, hkAabb const & aabb, hkAabb & aabbOut);   // callee 0x1417c3bd0
}

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Distance/hkcdDistanceAabbAabb.inl:10-21
__forceinline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb& a, hkVector4fParameter center, hkVector4fParameter halfExtents)
{
	hkAabb		aabb;
	aabb.m_min.setSub(a.m_min, halfExtents);
	aabb.m_max.setAdd(a.m_max, halfExtents);

	hkVector4f	projection;
	projection.setMin(aabb.m_max, center);
	projection.setMax(aabb.m_min, projection);

	return projection.distanceToSquared(center);
}

class hknpHeightFieldShape
{
public:
	virtual void FUN_vslot00();   // slots 0..29 are not used here
	virtual void FUN_vslot01();
	virtual void FUN_vslot02();
	virtual void FUN_vslot03();
	virtual void FUN_vslot04();
	virtual void FUN_vslot05();
	virtual void FUN_vslot06();
	virtual void FUN_vslot07();
	virtual void FUN_vslot08();
	virtual void FUN_vslot09();
	virtual void FUN_vslot10();
	virtual void FUN_vslot11();
	virtual void FUN_vslot12();
	virtual void FUN_vslot13();
	virtual void FUN_vslot14();
	virtual void FUN_vslot15();
	virtual void FUN_vslot16();
	virtual void FUN_vslot17();
	virtual void FUN_vslot18();
	virtual void FUN_vslot19();
	virtual void FUN_vslot20();
	virtual void FUN_vslot21();
	virtual void FUN_vslot22();
	virtual void FUN_vslot23();
	virtual void FUN_vslot24();
	virtual void FUN_vslot25();
	virtual void FUN_vslot26();
	virtual void FUN_vslot27();
	virtual void FUN_vslot28();
	virtual void FUN_vslot29();
	virtual void collect4Heights(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkUint32* triangleInfoOut) const;   // slot 30
	virtual void getQuadTreeMinMax(int level, int x, int z, hkVector4f* minYOut, hkVector4f* maxYOut) const;   // slot 31

	char m_pad08[0xa0 - 0x8];
	int m_intSizeX;   // 0xa0
	int m_intSizeZ;   // 0xa4
	char m_padA8[0xe0 - 0xa8];
	int m_minQuadTreeLevel;   // 0xe0
};

namespace hknpHeightFieldShapeUtils
{
	struct QuadTreeWalkerStackElement
	{
		hkAabb m_aabb;   // 0x0
		int m_level;   // 0x20
		int m_x;   // 0x24
		int m_z;   // 0x28
		float m_minSquaredDist;   // 0x2c
	};

	struct NoCacheT {};

	template <typename SHAPE, typename CACHE>
	struct QuadCollector
	{
		const SHAPE* m_shape;

		void collect4Heights(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkUint32* triangleInfoOut);
	};

	// src: PC_PDB_2019 0x1414fa5f0
	// @f4-second-body 0x1414fa5f0
	template <typename SHAPE, typename CACHE>
	__forceinline void QuadCollector<SHAPE, CACHE>::collect4Heights(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkUint32* triangleInfoOut)
	{
		m_shape->collect4Heights(x, z, heightsOut, infoOut, triangleInfoOut);
	}

	template <typename SHAPE, typename CACHE>
	struct TriangleEvaluator
	{
		QuadCollector<SHAPE, CACHE> m_collector;   // 0x0
		char m_pad08[0x10 - 0x8];
		hkVector4f m_heights;   // 0x10
		hkUint16 m_info;   // 0x20
		hkUint32 m_triangleInfo;   // 0x24

		void gatherHeightsAndInfo(int x, int z);
	};

	// src: PC_PDB_2019 0x1414fac00
	// @f4-second-body 0x1414fac00
	template <typename SHAPE, typename CACHE>
	__forceinline void TriangleEvaluator<SHAPE, CACHE>::gatherHeightsAndInfo(int x, int z)
	{
		m_collector.collect4Heights(x, z, &m_heights, &m_info, &m_triangleInfo);
	}

	// src: PC_PDB_2019 0x1414e8130
	// @f4-second-body 0x1414e8130
	__forceinline void sortByX(hkVector4f& a, hkVector4f& b)
	{
		hkVector4f tmpA = a;
		hkVector4f tmpB = b;
		hkVector4fComparison cmp = tmpA.getComponent<0>().less(tmpB.getComponent<0>());
		a.setSelect(cmp, tmpB, tmpA);
		b.setSelect(cmp, tmpA, tmpB);
	}


}

namespace
{
	enum ENodeEval
	{
		NODE_OUTSIDE = 0,
		NODE_INTERNAL = 1,
		NODE_LEAF = 2
	};

	template <int A, int B>
	class QuadTreeWalker
	{
	public:
		enum { TRANSFORM_TO_WORLD = B };
		hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement m_stack[48];   // 0x0
		int m_stackSize;   // 0x900
		const hknpHeightFieldShape* m_shape;   // 0x908
		hkVector4f m_heights;   // 0x910
		hkUint16 m_info;   // 0x920
		hkUint32 m_triangleInfo;   // 0x924
		char m_pad928[0x930 - 0x928];
		hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::NoCacheT> m_evaluator;   // 0x930

		hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& top();

		void calcNextMinMax(int rotOffset, hkVector4f* __restrict minY, hkVector4f* __restrict maxY);

		bool calcClosestDistanceSquaredLowerEstimate(const hkVector4f& intToFloatScale, const hkTransformf& heightfieldToWorld, int lowLevel,
			const hkVector4f& queryCenter, const hkVector4f& queryHalfExtent, const hkSimdFloat32& maxSquaredDist, hkSimdFloat32* distSquaredOut);
	};

	// src: PC_PDB_2019 0x1414fa340
	// @f4-second-body 0x1414fa340
	template <int A, int B>
	__forceinline void QuadTreeWalker<A, B>::calcNextMinMax(int rotOffset, hkVector4f* __restrict minY, hkVector4f* __restrict maxY)
	{
		minY->setAll(m_stack[m_stackSize - 1].m_aabb.m_min.getComponent<1>());
		maxY->setAll(m_stack[m_stackSize - 1].m_aabb.m_max.getComponent<1>());
		int nextlevel = top().m_level - 1;
		if (nextlevel >= m_shape->m_minQuadTreeLevel)
		{
			m_shape->getQuadTreeMinMax(nextlevel, top().m_x, top().m_z, minY, maxY);
			switch (rotOffset)
			{
			case 1:
				minY->setPermutation<hkVectorPermutation::YZWX>(*minY);
				maxY->setPermutation<hkVectorPermutation::YZWX>(*maxY);
				break;
			case 2:
				minY->setPermutation<hkVectorPermutation::ZWXY>(*minY);
				maxY->setPermutation<hkVectorPermutation::ZWXY>(*maxY);
				break;
			case 3:
				minY->setPermutation<hkVectorPermutation::WXYZ>(*minY);
				maxY->setPermutation<hkVectorPermutation::WXYZ>(*maxY);
				break;
			default:
				break;
			}
		}
	}

	// src: PC_PDB_2019 0x1414fe250
	// @f4-second-body 0x1414fe250
	template <int A, int B>
	__forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& QuadTreeWalker<A, B>::top()
	{
		return m_stack[m_stackSize - 1];
	}

	// src: PC_PDB_2019 `anonymous namespace'::QuadTreeWalker<0,0>::calcClosestDistanceSquaredLowerEstimate (hknpHeightFieldShape.cpp:280-336)
	template <int A, int B>
	bool QuadTreeWalker<A, B>::calcClosestDistanceSquaredLowerEstimate(const hkVector4f& intToFloatScale, const hkTransformf& heightfieldToWorld, int lowLevel,
		const hkVector4f& queryCenter, const hkVector4f& queryHalfExtent, const hkSimdFloat32& maxSquaredDist, hkSimdFloat32* distSquaredOut)
	{
		hkSimdFloat32 maxCurrentSquaredDist = maxSquaredDist;
		bool res = false;
		while (m_stackSize)
		{
			// src: PC_PDB_2019 evalTop inlined at hknpHeightFieldShape.cpp:285, shared attempt 17 Dec (node and level)
			ENodeEval nodeEval;
			const hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& node = *(m_stack + m_stackSize - 1);
			const int level = node.m_level;
			if (level == 0)
			{
				if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ)
				{
					m_evaluator.gatherHeightsAndInfo(node.m_x, node.m_z);
					m_heights = m_evaluator.m_heights;
					m_info = m_evaluator.m_info;
					m_triangleInfo = m_evaluator.m_triangleInfo;
					nodeEval = NODE_LEAF;
				}
				else nodeEval = NODE_OUTSIDE;
			}
			else nodeEval = NODE_INTERNAL;
			if (nodeEval == NODE_LEAF || level <= lowLevel)
			{
				hkAabb scaledAabb;
				scaledAabb = (m_stack + m_stackSize - 1)->m_aabb;
				if (nodeEval == NODE_LEAF)
				{
					scaledAabb.m_min.setComponent<1>(m_heights.horizontalMin<4>());
					scaledAabb.m_max.setComponent<1>(m_heights.horizontalMax<4>());
				}
				scaledAabb.m_min.setMul(intToFloatScale, scaledAabb.m_min);
				scaledAabb.m_max.setMul(intToFloatScale, scaledAabb.m_max);

				hkSimdFloat32 dist;
				if (TRANSFORM_TO_WORLD)
				{
					hkAabb scaledAabbWs;
					hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWs);
					dist = hkcdAabbAabbDistanceSquared(scaledAabbWs, queryCenter, queryHalfExtent);
				}
				else
				{
					dist = hkcdAabbAabbDistanceSquared(scaledAabb, queryCenter, queryHalfExtent);
				}

				if (dist < maxCurrentSquaredDist)
				{
					maxCurrentSquaredDist = dist;
					res = true;
					if (dist.isLessEqualZero())
					{
						break;
					}
				}
				m_stackSize--;
			}
			else if (nodeEval == NODE_OUTSIDE)
			{
				m_stackSize--;
			}
			else
			{
				hkVector4f maxY;
				hkVector4f minY;
				calcNextMinMax(0, &minY, &maxY);
				// src: PC_PDB_2019 descendQuadTreeWithClosestPoint<0> inlined at hknpHeightFieldShape.cpp:331
				const int nextlevel = top().m_level - 1;
				const int parentIndex = m_stackSize - 1;
				const int z = top().m_z;
				const int x = top().m_x;
				m_stackSize--;

				hkVector4fComparison mask[4];
				mask[0].set(hkVector4ComparisonMask::MASK_NONE);
				mask[1].set(hkVector4ComparisonMask::MASK_X);
				mask[2].set(hkVector4ComparisonMask::MASK_XZ);
				mask[3].set(hkVector4ComparisonMask::MASK_Z);

				// Q14: read the parent maximum before the minimum for the two child selections.
				const hkVector4f parentMax = m_stack[parentIndex].m_aabb.m_max;
				const hkVector4f parentMin = m_stack[parentIndex].m_aabb.m_min;
				hkVector4f center;
				center.setAdd(parentMin, parentMax);
				center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

				hkAabb subAabb[4];
				hkVector4f distSquared[4];
				for (int i = 0; i < 4; i++)
				{
					const hkVector4fComparison& quadrant = mask[i];
					subAabb[i].m_min.setSelect(quadrant, center, parentMin);
					subAabb[i].m_max.setSelect(quadrant, parentMax, center);
					hkVector4fComparison yMask; yMask.set((hkVector4ComparisonMask::Mask)(hkVector4ComparisonMask::MASK_X << i));
					subAabb[i].m_min.setComponent<1>(selectComponent(minY, yMask));
					subAabb[i].m_max.setComponent<1>(selectComponent(maxY, yMask));

					hkAabb scaledAabb;
					scaledAabb.m_min.setMul(intToFloatScale, subAabb[i].m_min);
					scaledAabb.m_max.setMul(intToFloatScale, subAabb[i].m_max);

					if (TRANSFORM_TO_WORLD)
					{
						hkAabb scaledAabbWS;
						hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWS);
						distSquared[i].setAll(hkcdAabbAabbDistanceSquared(scaledAabbWS, queryCenter, queryHalfExtent));
					}
					else
					{
						distSquared[i].setAll(hkcdAabbAabbDistanceSquared(scaledAabb, queryCenter, queryHalfExtent));
					}
					distSquared[i].setInt24W(i);
				}

				hknpHeightFieldShapeUtils::sortByX(distSquared[0], distSquared[2]);
				hknpHeightFieldShapeUtils::sortByX(distSquared[1], distSquared[3]);
				hknpHeightFieldShapeUtils::sortByX(distSquared[0], distSquared[1]);
				hknpHeightFieldShapeUtils::sortByX(distSquared[2], distSquared[3]);
				hknpHeightFieldShapeUtils::sortByX(distSquared[1], distSquared[2]);

				for (int i = 0; i < 4; i++)
				{
					hkSimdFloat32 distSq = distSquared[i].getComponent<0>();
					if (distSq > maxCurrentSquaredDist)
					{
						continue;
					}
					int index = distSquared[i].getInt16W();
					hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& newElement = m_stack[m_stackSize++];
					distSq.store<1>(&newElement.m_minSquaredDist);
					newElement.m_level = nextlevel;
					newElement.m_x = x * 2 + (((index + 1) >> 1) & 1);
					newElement.m_z = z * 2 + ((index >> 1) & 1);
					newElement.m_aabb.m_min = subAabb[index].m_min;
					newElement.m_aabb.m_max = subAabb[index].m_max;
				}
			}
		}
		*distSquaredOut = maxCurrentSquaredDist;
		return res;
	}

	template bool QuadTreeWalker<0, 0>::calcClosestDistanceSquaredLowerEstimate(const hkVector4f& intToFloatScale, const hkTransformf& heightfieldToWorld, int lowLevel,
		const hkVector4f& queryCenter, const hkVector4f& queryHalfExtent, const hkSimdFloat32& maxSquaredDist, hkSimdFloat32* distSquaredOut);
}
