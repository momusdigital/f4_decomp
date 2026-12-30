// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdSimdTree[64]; }

// @f4 0x141837e80  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:971
#pragma push_macro("HKCD_CHECK_ERROR")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
// src: PC_PDB_2019 0x141837e80
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

	__forceinline void getAabb(int index, hkAabb* __restrict out) const
	{
		out->m_min.set(
			m_lx.getComponent(index),
			m_ly.getComponent(index),
			m_lz.getComponent(index),
			hkSimdFloat32::getConstant<HK_QUADREAL_0>());
		out->m_max.set(
			m_hx.getComponent(index),
			m_hy.getComponent(index),
			m_hz.getComponent(index),
			hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	}

	__forceinline void getCompoundAabb(hkAabb* __restrict out) const
	{
		out->m_min.set(
			m_lx.horizontalMin<4>(),
			m_ly.horizontalMin<4>(),
			m_lz.horizontalMin<4>(),
			hkSimdFloat32::getConstant<HK_QUADREAL_0>());
		out->m_max.set(
			m_hx.horizontalMax<4>(),
			m_hy.horizontalMax<4>(),
			m_hz.horizontalMax<4>(),
			hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	}
};

struct hkcdSimdTree : hkBaseObject
{
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];
	};

	virtual void checkIntegrity() const;

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

static inline bool isLeafOrEmpty(hkUint32 d)
{
	return d == 0 ? true : ((d & 1) != 0);
}

#define HKCD_CHECK_ERROR(id, line, msg) do { char assertBuf[0x200]; hkErrStream ostr(assertBuf, 0x200); ostr << msg; if (hkError::messageError((int)(id), assertBuf, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", (line))) { __debugbreak(); } } while (0)

void hkcdSimdTree::checkIntegrity() const
{
	if (m_nodes[0].m_lx.lessEqual(m_nodes[0].m_hx).anyIsSet() ||
		m_nodes[0].m_ly.lessEqual(m_nodes[0].m_hy).anyIsSet() ||
		m_nodes[0].m_lz.lessEqual(m_nodes[0].m_hz).anyIsSet() ||
		m_nodes[0].m_data[0] != 0 ||
		m_nodes[0].m_data[1] != 0 ||
		m_nodes[0].m_data[2] != 0 ||
		m_nodes[0].m_data[3] != 0)
	{
		HKCD_CHECK_ERROR(0x237bbedd, 0x3d1, "Node 0 must be invalid.");
	}

	hkInplaceArray<int, 64> stack;
	stack.pushBack(1);
	hkArray<bool> visited;
	visited.setSize(m_nodes.getSize(), false);

	do
	{
		const int nodeIndex = stack.back();
		stack.popBack();
		const Node& node = m_nodes[nodeIndex];
		visited[nodeIndex] = true;

		hkIntVector data;
		data.load<4>(node.m_data);
		hkVector4fComparison emptyData = data.equalZeroS32();
		hkVector4fComparison used;
		used.setNot(emptyData);

		hkVector4fComparison badX, badY, badZ;
		badX.setAnd(node.m_lx.greater(node.m_hx), used);
		badY.setAnd(node.m_ly.greater(node.m_hy), used);
		badZ.setAnd(node.m_lz.greater(node.m_hz), used);
		if (badX.anyIsSet<hkVector4ComparisonMask::MASK_XYZW>() ||
			badY.anyIsSet<hkVector4ComparisonMask::MASK_XYZW>() ||
			badZ.anyIsSet<hkVector4ComparisonMask::MASK_XYZW>())
		{
			HKCD_CHECK_ERROR(0x237bbadd, 0x3ea, "Invalid used AABBs bound.");
		}

		hkVector4fComparison emptyBadX, emptyBadY, emptyBadZ;
		emptyBadX.setAnd(node.m_hx.greater(node.m_lx), emptyData);
		emptyBadY.setAnd(node.m_hy.greater(node.m_ly), emptyData);
		emptyBadZ.setAnd(node.m_hz.greater(node.m_lz), emptyData);
		if (emptyBadX.anyIsSet<hkVector4ComparisonMask::MASK_XYZW>() ||
			emptyBadY.anyIsSet<hkVector4ComparisonMask::MASK_XYZW>() ||
			emptyBadZ.anyIsSet<hkVector4ComparisonMask::MASK_XYZW>())
		{
			HKCD_CHECK_ERROR(0x247bbadd, 0x3f4, "Invalid empty AABBs bound.");
		}

		for (int i = 0; i < 4; ++i)
		{
			const hkUint32 d = node.m_data[i];
			if (!isLeafOrEmpty(d))
			{
				const hkUint32 childIdx = d >> 1;
				if (childIdx >= (hkUint32)m_nodes.getSize())
				{
					HKCD_CHECK_ERROR(0xb36bb5df, 0x400, "Node index out-of-range.");
				}
				const Node& child = m_nodes[childIdx];
				hkAabb storedAabb;
				node.getAabb(i, &storedAabb);
				hkAabb childAabb;
				child.getCompoundAabb(&childAabb);
				if (storedAabb.m_min.notEqual(childAabb.m_min).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>() ||
					storedAabb.m_max.notEqual(childAabb.m_max).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
				{
					HKCD_CHECK_ERROR(0x236bbadd, 0x40c, "Invalid AABB.");
				}
				stack.pushBack((int)childIdx);
			}
		}
	} while (stack.getSize() != 0);

	for (int i = 0; i < m_nodes.getSize(); ++i)
	{
		if (visited[i])
		{
			const Node& node = m_nodes[i];
			hkIntVector data;
			data.load<4>(node.m_data);
			hkVector4fComparison validData = data.greaterZeroS32();
			hkVector4fComparison validX = node.m_lx.lessEqual(node.m_hx);
			hkVector4fComparison validY = node.m_ly.lessEqual(node.m_hy);
			hkVector4fComparison validZ = node.m_lz.lessEqual(node.m_hz);
			if (validData.getMask() != validX.getMask() ||
				validData.getMask() != validY.getMask() ||
				validData.getMask() != validZ.getMask() ||
				validX.getMask() != validY.getMask() ||
				validY.getMask() != validZ.getMask() ||
				validZ.getMask() != validX.getMask())
			{
				HKCD_CHECK_ERROR(0x2369b5de, 0x425, "Inconsistent node state.");
			}
		}
	}
}
#pragma pop_macro("HKCD_CHECK_ERROR")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
