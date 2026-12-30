// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdSimdTree[64]; }

// @f4 0x14183ef50  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:388
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetClusterAabb_GetLeafAabbFromICustomRefit {
// src: PC_PDB_2019 0x14183ef50
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree


struct hkIntSpaceUtil
{
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;

	__forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
	{
		hkIntVector iZero; iZero.setZero();
		hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);

		hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
		hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);

		hkVector4f mi; iMi.convertS32ToF32(mi);
		hkVector4f ma; iMa.convertS32ToF32(ma);

		mi.mul(m_bitScaleInv);
		ma.mul(m_bitScaleInv);
		mi.sub(m_bitOffsetLow);
		ma.sub(m_bitOffsetLow);

		aabbOut.m_min = mi;
		aabbOut.m_max = ma;
	}
};

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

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

	struct ICustomRefit
	{
		virtual ~ICustomRefit() {}
		virtual void getLeafAabb(hkUint32 leafId, hkAabb* __restrict outAabb) const = 0;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct GetLeafAabbFromAabbs
		{
			__forceinline GetLeafAabbFromAabbs(const hkAabb* aabbs) : m_aabbs(aabbs) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				*outAabb = m_aabbs[leafId];
			}
			const hkAabb* m_aabbs;
		};

		struct GetLeafAabbFromAabbs16
		{
			__forceinline GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkUint8* aabbs, int stride)
				: m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_intSpace.restoreAabb(*reinterpret_cast<const hkAabb16*>(m_aabbs + leafId * m_stride), *outAabb);
			}
			const hkIntSpaceUtil m_intSpace;
			const hkUint8* m_aabbs;
			const int m_stride;
		};

		struct GetLeafAabbFromSpheres
		{
			__forceinline GetLeafAabbFromSpheres(const hkVector4f* spheres) : m_spheres(spheres) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				const hkVector4f& s = m_spheres[leafId];
				outAabb->m_min.setSub(s, s.getW());
				outAabb->m_max.setAdd(s, s.getW());
			}
			const hkVector4f* m_spheres;
		};

		struct GetLeafAabbFromICustomRefit
		{
			__forceinline GetLeafAabbFromICustomRefit(const hkcdSimdTree::ICustomRefit* customRefit) : m_customRefit(customRefit) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_customRefit->getLeafAabb(leafId, outAabb);
			}
			const hkcdSimdTree::ICustomRefit* m_customRefit;
		};

		struct IRefit
		{
			template <typename GET_LEAF_AABB>
			struct GetClusterAabb
			{
				__forceinline GetClusterAabb(const GET_LEAF_AABB& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
					: m_getLeafAabb(getLeafAabb), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterSizeMask((1u << log2ClusterSize) - 1u) {}

				__forceinline void operator()(hkUint32 leafData, hkAabb* __restrict outAabb) const
				{
					const int count = (int)(leafData & m_clusterSizeMask) + 1;
					const int origin = (int)(leafData >> m_log2ClusterSize);
					m_getLeafAabb(m_points[origin].getInt24W(), outAabb);
					for (int i = 1; i < count; ++i)
					{
						hkAabb aabb;
						m_getLeafAabb(m_points[origin + i].getInt24W(), &aabb);
						outAabb->includeAabb(aabb);
					}
				}

				const GET_LEAF_AABB m_getLeafAabb;
				const hkVector4f* m_points;
				const int m_log2ClusterSize;
				const hkUint32 m_clusterSizeMask;
			};

			virtual ~IRefit() {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const = 0;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const = 0;

		protected:
			template <int I, typename GET_LEAF_AABB>
			static __forceinline void _getAabb(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node,
				hkAabb* __restrict outAabb)
			{
				if (node->m_data[I] != 0)
				{
					if (node->m_data[I] & 1)
					{
						getLeafAabb(node->m_data[I] >> 1, outAabb);
					}
					else
					{
						base[node->m_data[I] >> 1].getCompoundAabb(outAabb);
					}
				}
				else
				{
					outAabb->m_min = hkVector4f::getConstant<HK_QUADREAL_MAX>();
					outAabb->m_max.setNeg<4>(outAabb->m_min);
				}
			}

			template <typename GET_LEAF_AABB>
			static void _refitNode(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node);

			template <typename GET_LEAF_AABB>
			static void _refitBranch(
				const GET_LEAF_AABB& getLeafAabb,
				hkcdSimdTree::Node* __restrict nodes,
				int firstNode,
				int numNodes);
		};

		template <typename GET_LEAF_AABB>
		struct RefitT : IRefit
		{
			__forceinline RefitT(const GET_LEAF_AABB& getLeafAabb) : m_getLeafAabb(getLeafAabb) {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const;
			const GET_LEAF_AABB m_getLeafAabb;
		};
	};
}

template <typename GET_LEAF_AABB>
__forceinline void hkcdSimdTreeUtils::Build::IRefit::_refitNode(
	const GET_LEAF_AABB& getLeafAabb,
	const hkcdSimdTree::Node* base,
	hkcdSimdTree::Node* __restrict node)
{
	hkAabb a0, a1, a2, a3;
	_getAabb<0>(getLeafAabb, base, node, &a0);
	_getAabb<1>(getLeafAabb, base, node, &a1);
	_getAabb<2>(getLeafAabb, base, node, &a2);
	_getAabb<3>(getLeafAabb, base, node, &a3);
	_MM_TRANSPOSE4_PS(a0.m_min.m_quad, a1.m_min.m_quad, a2.m_min.m_quad, a3.m_min.m_quad);
	_MM_TRANSPOSE4_PS(a0.m_max.m_quad, a1.m_max.m_quad, a2.m_max.m_quad, a3.m_max.m_quad);
	node->m_lx = a0.m_min;
	node->m_hx = a0.m_max;
	node->m_ly = a1.m_min;
	node->m_hy = a1.m_max;
	node->m_lz = a2.m_min;
	node->m_hz = a2.m_max;
}

template <>
void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit>>(
	const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit>& getLeafAabb,
	hkcdSimdTree::Node* __restrict nodes,
	int firstNode,
	int numNodes)
{
	if (numNodes != 0)
	{
		hkcdSimdTree::Node* first = nodes + firstNode;
		hkcdSimdTree::Node* cur = nodes + firstNode + numNodes - 1;
		do
		{
			_refitNode(getLeafAabb, nodes, cur);
			--cur;
		} while (cur >= first);
	}
}
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetClusterAabb_GetLeafAabbFromICustomRefit
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1418409f0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:388
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromICustomRefit {
// src: PC_PDB_2019 0x1418409f0
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree


struct hkIntSpaceUtil
{
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;

	__forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
	{
		hkIntVector iZero; iZero.setZero();
		hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);

		hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
		hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);

		hkVector4f mi; iMi.convertS32ToF32(mi);
		hkVector4f ma; iMa.convertS32ToF32(ma);

		mi.mul(m_bitScaleInv);
		ma.mul(m_bitScaleInv);
		mi.sub(m_bitOffsetLow);
		ma.sub(m_bitOffsetLow);

		aabbOut.m_min = mi;
		aabbOut.m_max = ma;
	}
};

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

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

	struct ICustomRefit
	{
		virtual ~ICustomRefit() {}
		virtual void getLeafAabb(hkUint32 leafId, hkAabb* __restrict outAabb) const = 0;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct GetLeafAabbFromAabbs
		{
			__forceinline GetLeafAabbFromAabbs(const hkAabb* aabbs) : m_aabbs(aabbs) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				*outAabb = m_aabbs[leafId];
			}
			const hkAabb* m_aabbs;
		};

		struct GetLeafAabbFromAabbs16
		{
			__forceinline GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkUint8* aabbs, int stride)
				: m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_intSpace.restoreAabb(*reinterpret_cast<const hkAabb16*>(m_aabbs + leafId * m_stride), *outAabb);
			}
			const hkIntSpaceUtil m_intSpace;
			const hkUint8* m_aabbs;
			const int m_stride;
		};

		struct GetLeafAabbFromSpheres
		{
			__forceinline GetLeafAabbFromSpheres(const hkVector4f* spheres) : m_spheres(spheres) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				const hkVector4f& s = m_spheres[leafId];
				outAabb->m_min.setSub(s, s.getW());
				outAabb->m_max.setAdd(s, s.getW());
			}
			const hkVector4f* m_spheres;
		};

		struct GetLeafAabbFromICustomRefit
		{
			__forceinline GetLeafAabbFromICustomRefit(const hkcdSimdTree::ICustomRefit* customRefit) : m_customRefit(customRefit) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_customRefit->getLeafAabb(leafId, outAabb);
			}
			const hkcdSimdTree::ICustomRefit* m_customRefit;
		};

		struct IRefit
		{
			template <typename GET_LEAF_AABB>
			struct GetClusterAabb
			{
				__forceinline GetClusterAabb(const GET_LEAF_AABB& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
					: m_getLeafAabb(getLeafAabb), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterSizeMask((1u << log2ClusterSize) - 1u) {}

				__forceinline void operator()(hkUint32 leafData, hkAabb* __restrict outAabb) const
				{
					const int count = (int)(leafData & m_clusterSizeMask) + 1;
					const int origin = (int)(leafData >> m_log2ClusterSize);
					m_getLeafAabb(m_points[origin].getInt24W(), outAabb);
					for (int i = 1; i < count; ++i)
					{
						hkAabb aabb;
						m_getLeafAabb(m_points[origin + i].getInt24W(), &aabb);
						outAabb->includeAabb(aabb);
					}
				}

				const GET_LEAF_AABB m_getLeafAabb;
				const hkVector4f* m_points;
				const int m_log2ClusterSize;
				const hkUint32 m_clusterSizeMask;
			};

			virtual ~IRefit() {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const = 0;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const = 0;

		protected:
			template <int I, typename GET_LEAF_AABB>
			static __forceinline void _getAabb(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node,
				hkAabb* __restrict outAabb)
			{
				if (node->m_data[I] != 0)
				{
					if (node->m_data[I] & 1)
					{
						getLeafAabb(node->m_data[I] >> 1, outAabb);
					}
					else
					{
						base[node->m_data[I] >> 1].getCompoundAabb(outAabb);
					}
				}
				else
				{
					outAabb->m_min = hkVector4f::getConstant<HK_QUADREAL_MAX>();
					outAabb->m_max.setNeg<4>(outAabb->m_min);
				}
			}

			template <typename GET_LEAF_AABB>
			static void _refitNode(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node);

			template <typename GET_LEAF_AABB>
			static void _refitBranch(
				const GET_LEAF_AABB& getLeafAabb,
				hkcdSimdTree::Node* __restrict nodes,
				int firstNode,
				int numNodes);
		};

		template <typename GET_LEAF_AABB>
		struct RefitT : IRefit
		{
			__forceinline RefitT(const GET_LEAF_AABB& getLeafAabb) : m_getLeafAabb(getLeafAabb) {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const;
			const GET_LEAF_AABB m_getLeafAabb;
		};
	};
}

template <typename GET_LEAF_AABB>
__forceinline void hkcdSimdTreeUtils::Build::IRefit::_refitNode(
	const GET_LEAF_AABB& getLeafAabb,
	const hkcdSimdTree::Node* base,
	hkcdSimdTree::Node* __restrict node)
{
	hkAabb a0, a1, a2, a3;
	_getAabb<0>(getLeafAabb, base, node, &a0);
	_getAabb<1>(getLeafAabb, base, node, &a1);
	_getAabb<2>(getLeafAabb, base, node, &a2);
	_getAabb<3>(getLeafAabb, base, node, &a3);
	_MM_TRANSPOSE4_PS(a0.m_min.m_quad, a1.m_min.m_quad, a2.m_min.m_quad, a3.m_min.m_quad);
	_MM_TRANSPOSE4_PS(a0.m_max.m_quad, a1.m_max.m_quad, a2.m_max.m_quad, a3.m_max.m_quad);
	node->m_lx = a0.m_min;
	node->m_hx = a0.m_max;
	node->m_ly = a1.m_min;
	node->m_hy = a1.m_max;
	node->m_lz = a2.m_min;
	node->m_hz = a2.m_max;
}

template <>
void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit>(
	const hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit& getLeafAabb,
	hkcdSimdTree::Node* __restrict nodes,
	int firstNode,
	int numNodes)
{
	if (numNodes != 0)
	{
		hkcdSimdTree::Node* first = nodes + firstNode;
		hkcdSimdTree::Node* cur = nodes + firstNode + numNodes - 1;
		do
		{
			_refitNode(getLeafAabb, nodes, cur);
			--cur;
		} while (cur >= first);
	}
}
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_GetLeafAabbFromICustomRefit
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141842400  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:370
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetClusterAabb_GetLeafAabbFromICustomRefit {
// src: PC_PDB_2019 0x141842400
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree


struct hkIntSpaceUtil
{
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;

	__forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
	{
		hkIntVector iZero; iZero.setZero();
		hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);

		hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
		hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);

		hkVector4f mi; iMi.convertS32ToF32(mi);
		hkVector4f ma; iMa.convertS32ToF32(ma);

		mi.mul(m_bitScaleInv);
		ma.mul(m_bitScaleInv);
		mi.sub(m_bitOffsetLow);
		ma.sub(m_bitOffsetLow);

		aabbOut.m_min = mi;
		aabbOut.m_max = ma;
	}
};

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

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

	struct ICustomRefit
	{
		virtual ~ICustomRefit() {}
		virtual void getLeafAabb(hkUint32 leafId, hkAabb* __restrict outAabb) const = 0;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct GetLeafAabbFromAabbs
		{
			__forceinline GetLeafAabbFromAabbs(const hkAabb* aabbs) : m_aabbs(aabbs) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				*outAabb = m_aabbs[leafId];
			}
			const hkAabb* m_aabbs;
		};

		struct GetLeafAabbFromAabbs16
		{
			__forceinline GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkUint8* aabbs, int stride)
				: m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_intSpace.restoreAabb(*reinterpret_cast<const hkAabb16*>(m_aabbs + leafId * m_stride), *outAabb);
			}
			const hkIntSpaceUtil m_intSpace;
			const hkUint8* m_aabbs;
			const int m_stride;
		};

		struct GetLeafAabbFromSpheres
		{
			__forceinline GetLeafAabbFromSpheres(const hkVector4f* spheres) : m_spheres(spheres) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				const hkVector4f& s = m_spheres[leafId];
				outAabb->m_min.setSub(s, s.getW());
				outAabb->m_max.setAdd(s, s.getW());
			}
			const hkVector4f* m_spheres;
		};

		struct GetLeafAabbFromICustomRefit
		{
			__forceinline GetLeafAabbFromICustomRefit(const hkcdSimdTree::ICustomRefit* customRefit) : m_customRefit(customRefit) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_customRefit->getLeafAabb(leafId, outAabb);
			}
			const hkcdSimdTree::ICustomRefit* m_customRefit;
		};

		struct IRefit
		{
			template <typename GET_LEAF_AABB>
			struct GetClusterAabb
			{
				__forceinline GetClusterAabb(const GET_LEAF_AABB& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
					: m_getLeafAabb(getLeafAabb), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterSizeMask((1u << log2ClusterSize) - 1u) {}

				__forceinline void operator()(hkUint32 leafData, hkAabb* __restrict outAabb) const
				{
					const int count = (int)(leafData & m_clusterSizeMask) + 1;
					const int origin = (int)(leafData >> m_log2ClusterSize);
					m_getLeafAabb(m_points[origin].getInt24W(), outAabb);
					for (int i = 1; i < count; ++i)
					{
						hkAabb aabb;
						m_getLeafAabb(m_points[origin + i].getInt24W(), &aabb);
						outAabb->includeAabb(aabb);
					}
				}

				const GET_LEAF_AABB m_getLeafAabb;
				const hkVector4f* m_points;
				const int m_log2ClusterSize;
				const hkUint32 m_clusterSizeMask;
			};

			virtual ~IRefit() {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const = 0;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const = 0;

		protected:
			template <int I, typename GET_LEAF_AABB>
			static __forceinline void _getAabb(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node,
				hkAabb* __restrict outAabb)
			{
				if (node->m_data[I] != 0)
				{
					if (node->m_data[I] & 1)
					{
						getLeafAabb(node->m_data[I] >> 1, outAabb);
					}
					else
					{
						base[node->m_data[I] >> 1].getCompoundAabb(outAabb);
					}
				}
				else
				{
					outAabb->m_min = hkVector4f::getConstant<HK_QUADREAL_MAX>();
					outAabb->m_max.setNeg<4>(outAabb->m_min);
				}
			}

			template <typename GET_LEAF_AABB>
			static void _refitNode(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node);

			template <typename GET_LEAF_AABB>
			static void _refitBranch(
				const GET_LEAF_AABB& getLeafAabb,
				hkcdSimdTree::Node* __restrict nodes,
				int firstNode,
				int numNodes);
		};

		template <typename GET_LEAF_AABB>
		struct RefitT : IRefit
		{
			__forceinline RefitT(const GET_LEAF_AABB& getLeafAabb) : m_getLeafAabb(getLeafAabb) {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const;
			const GET_LEAF_AABB m_getLeafAabb;
		};
	};
}

template <>
void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit>>(
	const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit>& getLeafAabb,
	const hkcdSimdTree::Node* base,
	hkcdSimdTree::Node* __restrict node)
{
	hkAabb a0, a1, a2, a3;
	_getAabb<0>(getLeafAabb, base, node, &a0);
	_getAabb<1>(getLeafAabb, base, node, &a1);
	_getAabb<2>(getLeafAabb, base, node, &a2);
	_getAabb<3>(getLeafAabb, base, node, &a3);
	_MM_TRANSPOSE4_PS(a0.m_min.m_quad, a1.m_min.m_quad, a2.m_min.m_quad, a3.m_min.m_quad);
	_MM_TRANSPOSE4_PS(a0.m_max.m_quad, a1.m_max.m_quad, a2.m_max.m_quad, a3.m_max.m_quad);
	node->m_lx = a0.m_min;
	node->m_hx = a0.m_max;
	node->m_ly = a1.m_min;
	node->m_hy = a1.m_max;
	node->m_lz = a2.m_min;
	node->m_hz = a2.m_max;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetClusterAabb_GetLeafAabbFromICustomRefit
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141843240  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:370
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetLeafAabbFromAabbs16 {
// src: PC_PDB_2019 0x141843240
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree


struct hkIntSpaceUtil
{
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;

	__forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
	{
		hkIntVector iZero; iZero.setZero();
		hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);

		hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
		hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);

		hkVector4f mi; iMi.convertS32ToF32(mi);
		hkVector4f ma; iMa.convertS32ToF32(ma);

		mi.mul(m_bitScaleInv);
		ma.mul(m_bitScaleInv);
		mi.sub(m_bitOffsetLow);
		ma.sub(m_bitOffsetLow);

		aabbOut.m_min = mi;
		aabbOut.m_max = ma;
	}
};

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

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

	struct ICustomRefit
	{
		virtual ~ICustomRefit() {}
		virtual void getLeafAabb(hkUint32 leafId, hkAabb* __restrict outAabb) const = 0;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct GetLeafAabbFromAabbs
		{
			__forceinline GetLeafAabbFromAabbs(const hkAabb* aabbs) : m_aabbs(aabbs) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				*outAabb = m_aabbs[leafId];
			}
			const hkAabb* m_aabbs;
		};

		struct GetLeafAabbFromAabbs16
		{
			__forceinline GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkUint8* aabbs, int stride)
				: m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_intSpace.restoreAabb(*reinterpret_cast<const hkAabb16*>(m_aabbs + leafId * m_stride), *outAabb);
			}
			const hkIntSpaceUtil m_intSpace;
			const hkUint8* m_aabbs;
			const int m_stride;
		};

		struct GetLeafAabbFromSpheres
		{
			__forceinline GetLeafAabbFromSpheres(const hkVector4f* spheres) : m_spheres(spheres) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				const hkVector4f& s = m_spheres[leafId];
				outAabb->m_min.setSub(s, s.getW());
				outAabb->m_max.setAdd(s, s.getW());
			}
			const hkVector4f* m_spheres;
		};

		struct GetLeafAabbFromICustomRefit
		{
			__forceinline GetLeafAabbFromICustomRefit(const hkcdSimdTree::ICustomRefit* customRefit) : m_customRefit(customRefit) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_customRefit->getLeafAabb(leafId, outAabb);
			}
			const hkcdSimdTree::ICustomRefit* m_customRefit;
		};

		struct IRefit
		{
			template <typename GET_LEAF_AABB>
			struct GetClusterAabb
			{
				__forceinline GetClusterAabb(const GET_LEAF_AABB& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
					: m_getLeafAabb(getLeafAabb), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterSizeMask((1u << log2ClusterSize) - 1u) {}

				__forceinline void operator()(hkUint32 leafData, hkAabb* __restrict outAabb) const
				{
					const int count = (int)(leafData & m_clusterSizeMask) + 1;
					const int origin = (int)(leafData >> m_log2ClusterSize);
					m_getLeafAabb(m_points[origin].getInt24W(), outAabb);
					for (int i = 1; i < count; ++i)
					{
						hkAabb aabb;
						m_getLeafAabb(m_points[origin + i].getInt24W(), &aabb);
						outAabb->includeAabb(aabb);
					}
				}

				const GET_LEAF_AABB m_getLeafAabb;
				const hkVector4f* m_points;
				const int m_log2ClusterSize;
				const hkUint32 m_clusterSizeMask;
			};

			virtual ~IRefit() {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const = 0;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const = 0;

		protected:
			template <int I, typename GET_LEAF_AABB>
			static __forceinline void _getAabb(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node,
				hkAabb* __restrict outAabb)
			{
				if (node->m_data[I] != 0)
				{
					if (node->m_data[I] & 1)
					{
						getLeafAabb(node->m_data[I] >> 1, outAabb);
					}
					else
					{
						base[node->m_data[I] >> 1].getCompoundAabb(outAabb);
					}
				}
				else
				{
					outAabb->m_min = hkVector4f::getConstant<HK_QUADREAL_MAX>();
					outAabb->m_max.setNeg<4>(outAabb->m_min);
				}
			}

			template <typename GET_LEAF_AABB>
			static void _refitNode(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node);

			template <typename GET_LEAF_AABB>
			static void _refitBranch(
				const GET_LEAF_AABB& getLeafAabb,
				hkcdSimdTree::Node* __restrict nodes,
				int firstNode,
				int numNodes);
		};

		template <typename GET_LEAF_AABB>
		struct RefitT : IRefit
		{
			__forceinline RefitT(const GET_LEAF_AABB& getLeafAabb) : m_getLeafAabb(getLeafAabb) {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const;
			const GET_LEAF_AABB m_getLeafAabb;
		};
	};
}

template <>
void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>(
	const hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16& getLeafAabb,
	const hkcdSimdTree::Node* base,
	hkcdSimdTree::Node* __restrict node)
{
	hkAabb a0, a1, a2, a3;
	_getAabb<0>(getLeafAabb, base, node, &a0);
	_getAabb<1>(getLeafAabb, base, node, &a1);
	_getAabb<2>(getLeafAabb, base, node, &a2);
	_getAabb<3>(getLeafAabb, base, node, &a3);
	_MM_TRANSPOSE4_PS(a0.m_min.m_quad, a1.m_min.m_quad, a2.m_min.m_quad, a3.m_min.m_quad);
	_MM_TRANSPOSE4_PS(a0.m_max.m_quad, a1.m_max.m_quad, a2.m_max.m_quad, a3.m_max.m_quad);
	node->m_lx = a0.m_min;
	node->m_hx = a0.m_max;
	node->m_ly = a1.m_min;
	node->m_hy = a1.m_max;
	node->m_lz = a2.m_min;
	node->m_hz = a2.m_max;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetLeafAabbFromAabbs16
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141843d10  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:370
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetLeafAabbFromICustomRefit {
// src: PC_PDB_2019 0x141843d10
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree


struct hkIntSpaceUtil
{
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;

	__forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
	{
		hkIntVector iZero; iZero.setZero();
		hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);

		hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
		hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);

		hkVector4f mi; iMi.convertS32ToF32(mi);
		hkVector4f ma; iMa.convertS32ToF32(ma);

		mi.mul(m_bitScaleInv);
		ma.mul(m_bitScaleInv);
		mi.sub(m_bitOffsetLow);
		ma.sub(m_bitOffsetLow);

		aabbOut.m_min = mi;
		aabbOut.m_max = ma;
	}
};

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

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

	struct ICustomRefit
	{
		virtual ~ICustomRefit() {}
		virtual void getLeafAabb(hkUint32 leafId, hkAabb* __restrict outAabb) const = 0;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct GetLeafAabbFromAabbs
		{
			__forceinline GetLeafAabbFromAabbs(const hkAabb* aabbs) : m_aabbs(aabbs) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				*outAabb = m_aabbs[leafId];
			}
			const hkAabb* m_aabbs;
		};

		struct GetLeafAabbFromAabbs16
		{
			__forceinline GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkUint8* aabbs, int stride)
				: m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_intSpace.restoreAabb(*reinterpret_cast<const hkAabb16*>(m_aabbs + leafId * m_stride), *outAabb);
			}
			const hkIntSpaceUtil m_intSpace;
			const hkUint8* m_aabbs;
			const int m_stride;
		};

		struct GetLeafAabbFromSpheres
		{
			__forceinline GetLeafAabbFromSpheres(const hkVector4f* spheres) : m_spheres(spheres) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				const hkVector4f& s = m_spheres[leafId];
				outAabb->m_min.setSub(s, s.getW());
				outAabb->m_max.setAdd(s, s.getW());
			}
			const hkVector4f* m_spheres;
		};

		struct GetLeafAabbFromICustomRefit
		{
			__forceinline GetLeafAabbFromICustomRefit(const hkcdSimdTree::ICustomRefit* customRefit) : m_customRefit(customRefit) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_customRefit->getLeafAabb(leafId, outAabb);
			}
			const hkcdSimdTree::ICustomRefit* m_customRefit;
		};

		struct IRefit
		{
			template <typename GET_LEAF_AABB>
			struct GetClusterAabb
			{
				__forceinline GetClusterAabb(const GET_LEAF_AABB& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
					: m_getLeafAabb(getLeafAabb), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterSizeMask((1u << log2ClusterSize) - 1u) {}

				__forceinline void operator()(hkUint32 leafData, hkAabb* __restrict outAabb) const
				{
					const int count = (int)(leafData & m_clusterSizeMask) + 1;
					const int origin = (int)(leafData >> m_log2ClusterSize);
					m_getLeafAabb(m_points[origin].getInt24W(), outAabb);
					for (int i = 1; i < count; ++i)
					{
						hkAabb aabb;
						m_getLeafAabb(m_points[origin + i].getInt24W(), &aabb);
						outAabb->includeAabb(aabb);
					}
				}

				const GET_LEAF_AABB m_getLeafAabb;
				const hkVector4f* m_points;
				const int m_log2ClusterSize;
				const hkUint32 m_clusterSizeMask;
			};

			virtual ~IRefit() {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const = 0;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const = 0;

		protected:
			template <int I, typename GET_LEAF_AABB>
			static __forceinline void _getAabb(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node,
				hkAabb* __restrict outAabb)
			{
				if (node->m_data[I] != 0)
				{
					if (node->m_data[I] & 1)
					{
						getLeafAabb(node->m_data[I] >> 1, outAabb);
					}
					else
					{
						base[node->m_data[I] >> 1].getCompoundAabb(outAabb);
					}
				}
				else
				{
					outAabb->m_min = hkVector4f::getConstant<HK_QUADREAL_MAX>();
					outAabb->m_max.setNeg<4>(outAabb->m_min);
				}
			}

			template <typename GET_LEAF_AABB>
			static void _refitNode(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node);

			template <typename GET_LEAF_AABB>
			static void _refitBranch(
				const GET_LEAF_AABB& getLeafAabb,
				hkcdSimdTree::Node* __restrict nodes,
				int firstNode,
				int numNodes);
		};

		template <typename GET_LEAF_AABB>
		struct RefitT : IRefit
		{
			__forceinline RefitT(const GET_LEAF_AABB& getLeafAabb) : m_getLeafAabb(getLeafAabb) {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const;
			const GET_LEAF_AABB m_getLeafAabb;
		};
	};
}

template <>
void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit>(
	const hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit& getLeafAabb,
	const hkcdSimdTree::Node* base,
	hkcdSimdTree::Node* __restrict node)
{
	hkAabb a0, a1, a2, a3;
	_getAabb<0>(getLeafAabb, base, node, &a0);
	_getAabb<1>(getLeafAabb, base, node, &a1);
	_getAabb<2>(getLeafAabb, base, node, &a2);
	_getAabb<3>(getLeafAabb, base, node, &a3);
	_MM_TRANSPOSE4_PS(a0.m_min.m_quad, a1.m_min.m_quad, a2.m_min.m_quad, a3.m_min.m_quad);
	_MM_TRANSPOSE4_PS(a0.m_max.m_quad, a1.m_max.m_quad, a2.m_max.m_quad, a3.m_max.m_quad);
	node->m_lx = a0.m_min;
	node->m_hx = a0.m_max;
	node->m_ly = a1.m_min;
	node->m_hy = a1.m_max;
	node->m_lz = a2.m_min;
	node->m_hz = a2.m_max;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_GetLeafAabbFromICustomRefit
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1418477b0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:414
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitNode_GetLeafAabbFromAabbs16 {
// src: PC_PDB_2019 0x1418477b0
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree


struct hkIntSpaceUtil
{
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;

	__forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
	{
		hkIntVector iZero; iZero.setZero();
		hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);

		hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
		hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);

		hkVector4f mi; iMi.convertS32ToF32(mi);
		hkVector4f ma; iMa.convertS32ToF32(ma);

		mi.mul(m_bitScaleInv);
		ma.mul(m_bitScaleInv);
		mi.sub(m_bitOffsetLow);
		ma.sub(m_bitOffsetLow);

		aabbOut.m_min = mi;
		aabbOut.m_max = ma;
	}
};

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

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

	struct ICustomRefit
	{
		virtual ~ICustomRefit() {}
		virtual void getLeafAabb(hkUint32 leafId, hkAabb* __restrict outAabb) const = 0;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct GetLeafAabbFromAabbs
		{
			__forceinline GetLeafAabbFromAabbs(const hkAabb* aabbs) : m_aabbs(aabbs) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				*outAabb = m_aabbs[leafId];
			}
			const hkAabb* m_aabbs;
		};

		struct GetLeafAabbFromAabbs16
		{
			__forceinline GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkUint8* aabbs, int stride)
				: m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_intSpace.restoreAabb(*reinterpret_cast<const hkAabb16*>(m_aabbs + leafId * m_stride), *outAabb);
			}
			const hkIntSpaceUtil m_intSpace;
			const hkUint8* m_aabbs;
			const int m_stride;
		};

		struct GetLeafAabbFromSpheres
		{
			__forceinline GetLeafAabbFromSpheres(const hkVector4f* spheres) : m_spheres(spheres) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				const hkVector4f& s = m_spheres[leafId];
				outAabb->m_min.setSub(s, s.getW());
				outAabb->m_max.setAdd(s, s.getW());
			}
			const hkVector4f* m_spheres;
		};

		struct GetLeafAabbFromICustomRefit
		{
			__forceinline GetLeafAabbFromICustomRefit(const hkcdSimdTree::ICustomRefit* customRefit) : m_customRefit(customRefit) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_customRefit->getLeafAabb(leafId, outAabb);
			}
			const hkcdSimdTree::ICustomRefit* m_customRefit;
		};

		struct IRefit
		{
			template <typename GET_LEAF_AABB>
			struct GetClusterAabb
			{
				__forceinline GetClusterAabb(const GET_LEAF_AABB& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
					: m_getLeafAabb(getLeafAabb), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterSizeMask((1u << log2ClusterSize) - 1u) {}

				__forceinline void operator()(hkUint32 leafData, hkAabb* __restrict outAabb) const
				{
					const int count = (int)(leafData & m_clusterSizeMask) + 1;
					const int origin = (int)(leafData >> m_log2ClusterSize);
					m_getLeafAabb(m_points[origin].getInt24W(), outAabb);
					for (int i = 1; i < count; ++i)
					{
						hkAabb aabb;
						m_getLeafAabb(m_points[origin + i].getInt24W(), &aabb);
						outAabb->includeAabb(aabb);
					}
				}

				const GET_LEAF_AABB m_getLeafAabb;
				const hkVector4f* m_points;
				const int m_log2ClusterSize;
				const hkUint32 m_clusterSizeMask;
			};

			virtual ~IRefit() {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const = 0;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const = 0;

		protected:
			template <int I, typename GET_LEAF_AABB>
			static __forceinline void _getAabb(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node,
				hkAabb* __restrict outAabb)
			{
				if (node->m_data[I] != 0)
				{
					if (node->m_data[I] & 1)
					{
						getLeafAabb(node->m_data[I] >> 1, outAabb);
					}
					else
					{
						base[node->m_data[I] >> 1].getCompoundAabb(outAabb);
					}
				}
				else
				{
					outAabb->m_min = hkVector4f::getConstant<HK_QUADREAL_MAX>();
					outAabb->m_max.setNeg<4>(outAabb->m_min);
				}
			}

			template <typename GET_LEAF_AABB>
			static void _refitNode(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node);

			template <typename GET_LEAF_AABB>
			static void _refitBranch(
				const GET_LEAF_AABB& getLeafAabb,
				hkcdSimdTree::Node* __restrict nodes,
				int firstNode,
				int numNodes);
		};

		template <typename GET_LEAF_AABB>
		struct RefitT : IRefit
		{
			__forceinline RefitT(const GET_LEAF_AABB& getLeafAabb) : m_getLeafAabb(getLeafAabb) {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const;
			const GET_LEAF_AABB m_getLeafAabb;
		};
	};
}

template <typename GET_LEAF_AABB>
__forceinline void hkcdSimdTreeUtils::Build::IRefit::_refitNode(
	const GET_LEAF_AABB& getLeafAabb,
	const hkcdSimdTree::Node* base,
	hkcdSimdTree::Node* __restrict node)
{
	hkAabb a0, a1, a2, a3;
	_getAabb<0>(getLeafAabb, base, node, &a0);
	_getAabb<1>(getLeafAabb, base, node, &a1);
	_getAabb<2>(getLeafAabb, base, node, &a2);
	_getAabb<3>(getLeafAabb, base, node, &a3);
	_MM_TRANSPOSE4_PS(a0.m_min.m_quad, a1.m_min.m_quad, a2.m_min.m_quad, a3.m_min.m_quad);
	_MM_TRANSPOSE4_PS(a0.m_max.m_quad, a1.m_max.m_quad, a2.m_max.m_quad, a3.m_max.m_quad);
	node->m_lx = a0.m_min;
	node->m_hx = a0.m_max;
	node->m_ly = a1.m_min;
	node->m_hy = a1.m_max;
	node->m_lz = a2.m_min;
	node->m_hz = a2.m_max;
}

template <>
void hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>::refitNode(
	const hkVector4f* points,
	int log2ClusterSize,
	const hkcdSimdTree::Node* nodes,
	hkcdSimdTree::Node* __restrict node) const
{
	if (log2ClusterSize != 0)
	{
		_refitNode(GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>(m_getLeafAabb, points, log2ClusterSize), nodes, node);
	}
	else
	{
		_refitNode(m_getLeafAabb, nodes, node);
	}
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitNode_GetLeafAabbFromAabbs16
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141848530  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:414
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitNode_GetLeafAabbFromAabbs {
// src: PC_PDB_2019 0x141848530
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree


struct hkIntSpaceUtil
{
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;

	__forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
	{
		hkIntVector iZero; iZero.setZero();
		hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);

		hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
		hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);

		hkVector4f mi; iMi.convertS32ToF32(mi);
		hkVector4f ma; iMa.convertS32ToF32(ma);

		mi.mul(m_bitScaleInv);
		ma.mul(m_bitScaleInv);
		mi.sub(m_bitOffsetLow);
		ma.sub(m_bitOffsetLow);

		aabbOut.m_min = mi;
		aabbOut.m_max = ma;
	}
};

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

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

	struct ICustomRefit
	{
		virtual ~ICustomRefit() {}
		virtual void getLeafAabb(hkUint32 leafId, hkAabb* __restrict outAabb) const = 0;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct GetLeafAabbFromAabbs
		{
			__forceinline GetLeafAabbFromAabbs(const hkAabb* aabbs) : m_aabbs(aabbs) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				*outAabb = m_aabbs[leafId];
			}
			const hkAabb* m_aabbs;
		};

		struct GetLeafAabbFromAabbs16
		{
			__forceinline GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkUint8* aabbs, int stride)
				: m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_intSpace.restoreAabb(*reinterpret_cast<const hkAabb16*>(m_aabbs + leafId * m_stride), *outAabb);
			}
			const hkIntSpaceUtil m_intSpace;
			const hkUint8* m_aabbs;
			const int m_stride;
		};

		struct GetLeafAabbFromSpheres
		{
			__forceinline GetLeafAabbFromSpheres(const hkVector4f* spheres) : m_spheres(spheres) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				const hkVector4f& s = m_spheres[leafId];
				outAabb->m_min.setSub(s, s.getW());
				outAabb->m_max.setAdd(s, s.getW());
			}
			const hkVector4f* m_spheres;
		};

		struct GetLeafAabbFromICustomRefit
		{
			__forceinline GetLeafAabbFromICustomRefit(const hkcdSimdTree::ICustomRefit* customRefit) : m_customRefit(customRefit) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_customRefit->getLeafAabb(leafId, outAabb);
			}
			const hkcdSimdTree::ICustomRefit* m_customRefit;
		};

		struct IRefit
		{
			template <typename GET_LEAF_AABB>
			struct GetClusterAabb
			{
				__forceinline GetClusterAabb(const GET_LEAF_AABB& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
					: m_getLeafAabb(getLeafAabb), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterSizeMask((1u << log2ClusterSize) - 1u) {}

				__forceinline void operator()(hkUint32 leafData, hkAabb* __restrict outAabb) const
				{
					const int count = (int)(leafData & m_clusterSizeMask) + 1;
					const int origin = (int)(leafData >> m_log2ClusterSize);
					m_getLeafAabb(m_points[origin].getInt24W(), outAabb);
					for (int i = 1; i < count; ++i)
					{
						hkAabb aabb;
						m_getLeafAabb(m_points[origin + i].getInt24W(), &aabb);
						outAabb->m_min.setMin(outAabb->m_min, aabb.m_min);
						outAabb->m_max.setMax(outAabb->m_max, aabb.m_max);
					}
				}

				const GET_LEAF_AABB m_getLeafAabb;
				const hkVector4f* m_points;
				const int m_log2ClusterSize;
				const hkUint32 m_clusterSizeMask;
			};

			virtual ~IRefit() {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const = 0;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const = 0;

		protected:
			template <int I, typename GET_LEAF_AABB>
			static __forceinline void _getAabb(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node,
				hkAabb* __restrict outAabb)
			{
				if (node->m_data[I] != 0)
				{
					if (node->m_data[I] & 1)
					{
						getLeafAabb(node->m_data[I] >> 1, outAabb);
					}
					else
					{
						base[node->m_data[I] >> 1].getCompoundAabb(outAabb);
					}
				}
				else
				{
					outAabb->m_min = hkVector4f::getConstant<HK_QUADREAL_MAX>();
					outAabb->m_max.setNeg<4>(outAabb->m_min);
				}
			}

			template <typename GET_LEAF_AABB>
			static void _refitNode(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node);

			template <typename GET_LEAF_AABB>
			static void _refitBranch(
				const GET_LEAF_AABB& getLeafAabb,
				hkcdSimdTree::Node* __restrict nodes,
				int firstNode,
				int numNodes);
		};

		template <typename GET_LEAF_AABB>
		struct RefitT : IRefit
		{
			__forceinline RefitT(const GET_LEAF_AABB& getLeafAabb) : m_getLeafAabb(getLeafAabb) {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const;
			const GET_LEAF_AABB m_getLeafAabb;
		};
	};
}

template <typename GET_LEAF_AABB>
__forceinline void hkcdSimdTreeUtils::Build::IRefit::_refitNode(
	const GET_LEAF_AABB& getLeafAabb,
	const hkcdSimdTree::Node* base,
	hkcdSimdTree::Node* __restrict node)
{
	hkAabb a0, a1, a2, a3;
	_getAabb<0>(getLeafAabb, base, node, &a0);
	_getAabb<1>(getLeafAabb, base, node, &a1);
	_getAabb<2>(getLeafAabb, base, node, &a2);
	_getAabb<3>(getLeafAabb, base, node, &a3);
	_MM_TRANSPOSE4_PS(a0.m_min.m_quad, a1.m_min.m_quad, a2.m_min.m_quad, a3.m_min.m_quad);
	_MM_TRANSPOSE4_PS(a0.m_max.m_quad, a1.m_max.m_quad, a2.m_max.m_quad, a3.m_max.m_quad);
	node->m_lx = a0.m_min;
	node->m_hx = a0.m_max;
	node->m_ly = a1.m_min;
	node->m_hy = a1.m_max;
	node->m_lz = a2.m_min;
	node->m_hz = a2.m_max;
}

template <>
void hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs>::refitNode(
	const hkVector4f* points,
	int log2ClusterSize,
	const hkcdSimdTree::Node* nodes,
	hkcdSimdTree::Node* __restrict node) const
{
	if (log2ClusterSize != 0)
	{
		_refitNode(GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs>(m_getLeafAabb, points, log2ClusterSize), nodes, node);
	}
	else
	{
		_refitNode(m_getLeafAabb, nodes, node);
	}
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitNode_GetLeafAabbFromAabbs
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141849080  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:414
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitNode_GetLeafAabbFromICustomRefit {
// src: PC_PDB_2019 0x141849080
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree


struct hkIntSpaceUtil
{
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;

	__forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
	{
		hkIntVector iZero; iZero.setZero();
		hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);

		hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
		hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);

		hkVector4f mi; iMi.convertS32ToF32(mi);
		hkVector4f ma; iMa.convertS32ToF32(ma);

		mi.mul(m_bitScaleInv);
		ma.mul(m_bitScaleInv);
		mi.sub(m_bitOffsetLow);
		ma.sub(m_bitOffsetLow);

		aabbOut.m_min = mi;
		aabbOut.m_max = ma;
	}
};

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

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

	struct ICustomRefit
	{
		virtual ~ICustomRefit() {}
		virtual void getLeafAabb(hkUint32 leafId, hkAabb* __restrict outAabb) const = 0;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct GetLeafAabbFromAabbs
		{
			__forceinline GetLeafAabbFromAabbs(const hkAabb* aabbs) : m_aabbs(aabbs) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				*outAabb = m_aabbs[leafId];
			}
			const hkAabb* m_aabbs;
		};

		struct GetLeafAabbFromAabbs16
		{
			__forceinline GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkUint8* aabbs, int stride)
				: m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_intSpace.restoreAabb(*reinterpret_cast<const hkAabb16*>(m_aabbs + leafId * m_stride), *outAabb);
			}
			const hkIntSpaceUtil m_intSpace;
			const hkUint8* m_aabbs;
			const int m_stride;
		};

		struct GetLeafAabbFromSpheres
		{
			__forceinline GetLeafAabbFromSpheres(const hkVector4f* spheres) : m_spheres(spheres) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				const hkVector4f& s = m_spheres[leafId];
				outAabb->m_min.setSub(s, s.getW());
				outAabb->m_max.setAdd(s, s.getW());
			}
			const hkVector4f* m_spheres;
		};

		struct GetLeafAabbFromICustomRefit
		{
			__forceinline GetLeafAabbFromICustomRefit(const hkcdSimdTree::ICustomRefit* customRefit) : m_customRefit(customRefit) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_customRefit->getLeafAabb(leafId, outAabb);
			}
			const hkcdSimdTree::ICustomRefit* m_customRefit;
		};

		struct IRefit
		{
			template <typename GET_LEAF_AABB>
			struct GetClusterAabb
			{
				__forceinline GetClusterAabb(const GET_LEAF_AABB& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
					: m_getLeafAabb(getLeafAabb), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterSizeMask((1u << log2ClusterSize) - 1u) {}

				__forceinline void operator()(hkUint32 leafData, hkAabb* __restrict outAabb) const
				{
					const int count = (int)(leafData & m_clusterSizeMask) + 1;
					const int origin = (int)(leafData >> m_log2ClusterSize);
					m_getLeafAabb(m_points[origin].getInt24W(), outAabb);
					for (int i = 1; i < count; ++i)
					{
						hkAabb aabb;
						m_getLeafAabb(m_points[origin + i].getInt24W(), &aabb);
						outAabb->includeAabb(aabb);
					}
				}

				const GET_LEAF_AABB m_getLeafAabb;
				const hkVector4f* m_points;
				const int m_log2ClusterSize;
				const hkUint32 m_clusterSizeMask;
			};

			virtual ~IRefit() {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const = 0;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const = 0;

		protected:
			template <int I, typename GET_LEAF_AABB>
			static __forceinline void _getAabb(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node,
				hkAabb* __restrict outAabb)
			{
				if (node->m_data[I] != 0)
				{
					if (node->m_data[I] & 1)
					{
						getLeafAabb(node->m_data[I] >> 1, outAabb);
					}
					else
					{
						base[node->m_data[I] >> 1].getCompoundAabb(outAabb);
					}
				}
				else
				{
					outAabb->m_min = hkVector4f::getConstant<HK_QUADREAL_MAX>();
					outAabb->m_max.setNeg<4>(outAabb->m_min);
				}
			}

			template <typename GET_LEAF_AABB>
			static void _refitNode(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node);

			template <typename GET_LEAF_AABB>
			static void _refitBranch(
				const GET_LEAF_AABB& getLeafAabb,
				hkcdSimdTree::Node* __restrict nodes,
				int firstNode,
				int numNodes);
		};

		template <typename GET_LEAF_AABB>
		struct RefitT : IRefit
		{
			__forceinline RefitT(const GET_LEAF_AABB& getLeafAabb) : m_getLeafAabb(getLeafAabb) {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const;
			const GET_LEAF_AABB m_getLeafAabb;
		};
	};
}

template <typename GET_LEAF_AABB>
__forceinline void hkcdSimdTreeUtils::Build::IRefit::_refitNode(
	const GET_LEAF_AABB& getLeafAabb,
	const hkcdSimdTree::Node* base,
	hkcdSimdTree::Node* __restrict node)
{
	hkAabb a0, a1, a2, a3;
	_getAabb<0>(getLeafAabb, base, node, &a0);
	_getAabb<1>(getLeafAabb, base, node, &a1);
	_getAabb<2>(getLeafAabb, base, node, &a2);
	_getAabb<3>(getLeafAabb, base, node, &a3);
	_MM_TRANSPOSE4_PS(a0.m_min.m_quad, a1.m_min.m_quad, a2.m_min.m_quad, a3.m_min.m_quad);
	_MM_TRANSPOSE4_PS(a0.m_max.m_quad, a1.m_max.m_quad, a2.m_max.m_quad, a3.m_max.m_quad);
	node->m_lx = a0.m_min;
	node->m_hx = a0.m_max;
	node->m_ly = a1.m_min;
	node->m_hy = a1.m_max;
	node->m_lz = a2.m_min;
	node->m_hz = a2.m_max;
}

template <>
void hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit>::refitNode(
	const hkVector4f* points,
	int log2ClusterSize,
	const hkcdSimdTree::Node* nodes,
	hkcdSimdTree::Node* __restrict node) const
{
	if (log2ClusterSize != 0)
	{
		_refitNode(GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit>(m_getLeafAabb, points, log2ClusterSize), nodes, node);
	}
	else
	{
		_refitNode(m_getLeafAabb, nodes, node);
	}
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitNode_GetLeafAabbFromICustomRefit
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141849d50  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:414
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitNode_GetLeafAabbFromSpheres {
// src: PC_PDB_2019 0x141849d50
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree


struct hkIntSpaceUtil
{
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;

	__forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
	{
		hkIntVector iZero; iZero.setZero();
		hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);

		hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
		hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);

		hkVector4f mi; iMi.convertS32ToF32(mi);
		hkVector4f ma; iMa.convertS32ToF32(ma);

		mi.mul(m_bitScaleInv);
		ma.mul(m_bitScaleInv);
		mi.sub(m_bitOffsetLow);
		ma.sub(m_bitOffsetLow);

		aabbOut.m_min = mi;
		aabbOut.m_max = ma;
	}
};

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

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

	struct ICustomRefit
	{
		virtual ~ICustomRefit() {}
		virtual void getLeafAabb(hkUint32 leafId, hkAabb* __restrict outAabb) const = 0;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct GetLeafAabbFromAabbs
		{
			__forceinline GetLeafAabbFromAabbs(const hkAabb* aabbs) : m_aabbs(aabbs) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				*outAabb = m_aabbs[leafId];
			}
			const hkAabb* m_aabbs;
		};

		struct GetLeafAabbFromAabbs16
		{
			__forceinline GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkUint8* aabbs, int stride)
				: m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_intSpace.restoreAabb(*reinterpret_cast<const hkAabb16*>(m_aabbs + leafId * m_stride), *outAabb);
			}
			const hkIntSpaceUtil m_intSpace;
			const hkUint8* m_aabbs;
			const int m_stride;
		};

		struct GetLeafAabbFromSpheres
		{
			__forceinline GetLeafAabbFromSpheres(const hkVector4f* spheres) : m_spheres(spheres) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				const hkVector4f& s = m_spheres[leafId];
				outAabb->m_min.setSub(s, s.getW());
				outAabb->m_max.setAdd(s, s.getW());
			}
			const hkVector4f* m_spheres;
		};

		struct GetLeafAabbFromICustomRefit
		{
			__forceinline GetLeafAabbFromICustomRefit(const hkcdSimdTree::ICustomRefit* customRefit) : m_customRefit(customRefit) {}
			__forceinline void operator()(hkUint32 leafId, hkAabb* __restrict outAabb) const
			{
				m_customRefit->getLeafAabb(leafId, outAabb);
			}
			const hkcdSimdTree::ICustomRefit* m_customRefit;
		};

		struct IRefit
		{
			template <typename GET_LEAF_AABB>
			struct GetClusterAabb
			{
				__forceinline GetClusterAabb(const GET_LEAF_AABB& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
					: m_getLeafAabb(getLeafAabb), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterSizeMask((1u << log2ClusterSize) - 1u) {}

				__forceinline void operator()(hkUint32 leafData, hkAabb* __restrict outAabb) const
				{
					const int count = (int)(leafData & m_clusterSizeMask) + 1;
					const int origin = (int)(leafData >> m_log2ClusterSize);
					m_getLeafAabb(m_points[origin].getInt24W(), outAabb);
					for (int i = 1; i < count; ++i)
					{
						hkAabb aabb;
						m_getLeafAabb(m_points[origin + i].getInt24W(), &aabb);
						outAabb->includeAabb(aabb);
					}
				}

				const GET_LEAF_AABB m_getLeafAabb;
				const hkVector4f* m_points;
				const int m_log2ClusterSize;
				const hkUint32 m_clusterSizeMask;
			};

			virtual ~IRefit() {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const = 0;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const = 0;

		protected:
			template <int I, typename GET_LEAF_AABB>
			static __forceinline void _getAabb(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node,
				hkAabb* __restrict outAabb)
			{
				if (node->m_data[I] != 0)
				{
					if (node->m_data[I] & 1)
					{
						getLeafAabb(node->m_data[I] >> 1, outAabb);
					}
					else
					{
						base[node->m_data[I] >> 1].getCompoundAabb(outAabb);
					}
				}
				else
				{
					outAabb->m_min = hkVector4f::getConstant<HK_QUADREAL_MAX>();
					outAabb->m_max.setNeg<4>(outAabb->m_min);
				}
			}

			template <typename GET_LEAF_AABB>
			static void _refitNode(
				const GET_LEAF_AABB& getLeafAabb,
				const hkcdSimdTree::Node* base,
				hkcdSimdTree::Node* __restrict node);

			template <typename GET_LEAF_AABB>
			static void _refitBranch(
				const GET_LEAF_AABB& getLeafAabb,
				hkcdSimdTree::Node* __restrict nodes,
				int firstNode,
				int numNodes);
		};

		template <typename GET_LEAF_AABB>
		struct RefitT : IRefit
		{
			__forceinline RefitT(const GET_LEAF_AABB& getLeafAabb) : m_getLeafAabb(getLeafAabb) {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const;
			const GET_LEAF_AABB m_getLeafAabb;
		};
	};
}

template <typename GET_LEAF_AABB>
__forceinline void hkcdSimdTreeUtils::Build::IRefit::_refitNode(
	const GET_LEAF_AABB& getLeafAabb,
	const hkcdSimdTree::Node* base,
	hkcdSimdTree::Node* __restrict node)
{
	hkAabb a0, a1, a2, a3;
	_getAabb<0>(getLeafAabb, base, node, &a0);
	_getAabb<1>(getLeafAabb, base, node, &a1);
	_getAabb<2>(getLeafAabb, base, node, &a2);
	_getAabb<3>(getLeafAabb, base, node, &a3);
	_MM_TRANSPOSE4_PS(a0.m_min.m_quad, a1.m_min.m_quad, a2.m_min.m_quad, a3.m_min.m_quad);
	_MM_TRANSPOSE4_PS(a0.m_max.m_quad, a1.m_max.m_quad, a2.m_max.m_quad, a3.m_max.m_quad);
	node->m_lx = a0.m_min;
	node->m_hx = a0.m_max;
	node->m_ly = a1.m_min;
	node->m_hy = a1.m_max;
	node->m_lz = a2.m_min;
	node->m_hz = a2.m_max;
}

template <>
void hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres>::refitNode(
	const hkVector4f* points,
	int log2ClusterSize,
	const hkcdSimdTree::Node* nodes,
	hkcdSimdTree::Node* __restrict node) const
{
	if (log2ClusterSize != 0)
	{
		_refitNode(GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres>(m_getLeafAabb, points, log2ClusterSize), nodes, node);
	}
	else
	{
		_refitNode(m_getLeafAabb, nodes, node);
	}
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitNode_GetLeafAabbFromSpheres
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
