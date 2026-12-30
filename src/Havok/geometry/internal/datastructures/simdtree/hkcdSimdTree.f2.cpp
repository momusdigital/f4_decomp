// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdSimdTree[64]; }

// @f4 0x14184b570  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:518
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_splitRangeInFourSinglePass {
// src: PC_PDB_2019 0x14184b570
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
};

struct hkcdSimdTree : hkBaseObject
{
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];
	};

	struct IParallelBuild
	{
		struct IRunnable
		{
			virtual ~IRunnable() {}
			virtual void run() = 0;
		};
		virtual ~IParallelBuild() {}
		virtual void buildBranches(IRunnable** tasks, int numTasks) = 0;
		virtual void branchCompleted() = 0;
		virtual void waitForCompletion() = 0;
	};

	struct BuildContext
	{
		virtual ~BuildContext() {}
		virtual void onBuildHierarchy() {}
		IParallelBuild* m_parallel;
		int m_numLevelToUnfold;
		int m_log2ClusterSize;
		int m_singlePassThreshold;
		bool m_refitOnly;
		hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct Range
		{
			__forceinline Range() {}
			__forceinline Range(int origin, int size, int root) : m_origin(origin), m_size(size), m_root(root) {}
			int m_origin;
			int m_size;
			int m_root;
		};

		static __forceinline void computeMeansAndBounds(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			hkVector4f* __restrict meanOut,
			hkAabb* __restrict boundsOut)
		{
			hkAabb bounds;
			bounds.setEmpty();
			hkVector4f mean;
			mean.setZero();
			hkVector4f* points = context.m_points.begin() + range.m_origin;
			for (int i = 0; i < range.m_size; ++i)
			{
				mean.add(points[i]);
				bounds.includePoint(points[i]);
			}
			const hkReal invSize = 1.0f / (hkReal)range.m_size;
			meanOut->setMul(mean, hkSimdFloat32::fromFloat(invSize));
			*boundsOut = bounds;
		}

		static __forceinline void splitRange(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			int axis,
			hkReal pivot,
			int minSize,
			Range* __restrict left,
			Range* __restrict right)
		{
			const int origin = range.m_origin;
			const int size = range.m_size;
			hkVector4f* l = context.m_points.begin() + origin;
			hkVector4f* r = l + size - 1;
			hkVector4f* base = l;
			while (l <= r && (*l)(axis) < pivot)
			{
				++l;
			}
			while (r > l && (*r)(axis) >= pivot)
			{
				--r;
			}
			if (l < r)
			{
				do
				{
					hkMath::swap(*l, *r);
					do { ++l; } while (l < r && (*l)(axis) < pivot);
					do { --r; } while (r > l && (*r)(axis) >= pivot);
				} while (l < r);
			}
			left->m_origin = origin;
			left->m_size = (int)(l - base);
			right->m_origin = left->m_origin + left->m_size;
			right->m_size = size - left->m_size;
			if (left->m_size < minSize || right->m_size < minSize)
			{
				left->m_size = size >> 1;
				right->m_origin = left->m_origin + left->m_size;
				right->m_size = size - left->m_size;
			}
		}

		static void createInternals(
			const Range* ranges,
			int numRanges,
			const hkcdSimdTree::Node* base,
			hkcdSimdTree::Node* __restrict node,
			hkcdSimdTree::Node* __restrict& nextNode,
			Range* __restrict outRanges,
			int& numOutRanges);

		static void splitRangeInFourSinglePass(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict outRanges);

		static void splitRangeInTwo(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict left,
			Range* __restrict right);
	};
}

void hkcdSimdTreeUtils::Build::splitRangeInFourSinglePass(
	hkcdSimdTree::BuildContext& context,
	const Range& range,
	Range* __restrict ranges)
{
	hkVector4f means;
	means.setZero();
	hkAabb bounds;
	computeMeansAndBounds(context, range, &means, &bounds);
	hkVector4f extents;
	extents.setSub(bounds.m_max, bounds.m_min);
	const int axisIndex = extents.getIndexOfMaxComponent<3>();
	const hkReal axisValue0 = means(axisIndex);
	const hkReal axisValue1 = (bounds.m_min(axisIndex) + axisValue0) / 2.0f;
	const hkReal axisValue2 = (bounds.m_max(axisIndex) + axisValue0) / 2.0f;
	Range half[2];
	splitRange(context, range, axisIndex, axisValue0, 2, &half[0], &half[1]);
	splitRange(context, half[0], axisIndex, axisValue1, 1, &ranges[0], &ranges[1]);
	splitRange(context, half[1], axisIndex, axisValue2, 1, &ranges[2], &ranges[3]);
}
}   // namespace ns_hkcdSimdTreeUtils_Build_splitRangeInFourSinglePass
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14184bba0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:493
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_splitRangeInTwo {
// src: PC_PDB_2019 0x14184bba0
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
};

struct hkcdSimdTree : hkBaseObject
{
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];
	};

	struct IParallelBuild
	{
		struct IRunnable
		{
			virtual ~IRunnable() {}
			virtual void run() = 0;
		};
		virtual ~IParallelBuild() {}
		virtual void buildBranches(IRunnable** tasks, int numTasks) = 0;
		virtual void branchCompleted() = 0;
		virtual void waitForCompletion() = 0;
	};

	struct BuildContext
	{
		virtual ~BuildContext() {}
		virtual void onBuildHierarchy() {}
		IParallelBuild* m_parallel;
		int m_numLevelToUnfold;
		int m_log2ClusterSize;
		int m_singlePassThreshold;
		bool m_refitOnly;
		hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct Range
		{
			__forceinline Range() {}
			__forceinline Range(int origin, int size, int root) : m_origin(origin), m_size(size), m_root(root) {}
			int m_origin;
			int m_size;
			int m_root;
		};

		static __forceinline void computeMeansAndBounds(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			hkVector4f* __restrict meanOut,
			hkAabb* __restrict boundsOut)
		{
			hkAabb bounds;
			bounds.setEmpty();
			hkVector4f mean;
			mean.setZero();
			hkVector4f* points = context.m_points.begin() + range.m_origin;
			for (int i = 0; i < range.m_size; ++i)
			{
				mean.add(points[i]);
				bounds.includePoint(points[i]);
			}
			const hkReal invSize = 1.0f / (hkReal)range.m_size;
			meanOut->setMul(mean, hkSimdFloat32::fromFloat(invSize));
			*boundsOut = bounds;
		}

		static __forceinline void splitRange(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			int axis,
			hkReal pivot,
			int minSize,
			Range* __restrict left,
			Range* __restrict right)
		{
			const int origin = range.m_origin;
			const int size = range.m_size;
			hkVector4f* l = context.m_points.begin() + origin;
			hkVector4f* r = l + size - 1;
			hkVector4f* base = l;
			while (l <= r && (*l)(axis) < pivot)
			{
				++l;
			}
			while (r > l && (*r)(axis) >= pivot)
			{
				--r;
			}
			if (l < r)
			{
				do
				{
					hkMath::swap(*l, *r);
					do { ++l; } while (l < r && (*l)(axis) < pivot);
					do { --r; } while (r > l && (*r)(axis) >= pivot);
				} while (l < r);
			}
			left->m_origin = origin;
			left->m_size = (int)(l - base);
			right->m_origin = origin + left->m_size;
			right->m_size = size - left->m_size;
			if (left->m_size < minSize || right->m_size < minSize)
			{
				left->m_size = size >> 1;
				right->m_origin = origin + left->m_size;
				right->m_size = size - left->m_size;
			}
		}

		static void createInternals(
			const Range* ranges,
			int numRanges,
			const hkcdSimdTree::Node* base,
			hkcdSimdTree::Node* __restrict node,
			hkcdSimdTree::Node* __restrict& nextNode,
			Range* __restrict outRanges,
			int& numOutRanges);

		static void splitRangeInTwo(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict left,
			Range* __restrict right);
	};
}

void hkcdSimdTreeUtils::Build::splitRangeInTwo(
	hkcdSimdTree::BuildContext& context,
	const Range& range,
	Range* __restrict lRange,
	Range* __restrict rRange)
{
	hkVector4f means;
	means.setZero();
	hkAabb bounds;
	computeMeansAndBounds(context, range, &means, &bounds);
	hkVector4f extents;
	extents.setSub(bounds.m_max, bounds.m_min);
	const int axisIndex = extents.getIndexOfMaxComponent<3>();
	splitRange(context, range, axisIndex, means(axisIndex), 1, lRange, rRange);
}
}   // namespace ns_hkcdSimdTreeUtils_Build_splitRangeInTwo
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
