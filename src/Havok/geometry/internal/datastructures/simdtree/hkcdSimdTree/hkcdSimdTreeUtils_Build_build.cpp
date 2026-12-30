// src: PC_PDB_2019 0x1418456f0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdSimdTree[64]; extern const int hkcdSimdTreeUtils_Build_createChildren_masks_cst[5]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree
#define g_intVectorConstants g_intVectorConstants_2
#include "hkPlanarPrelude.h"
#undef g_intVectorConstants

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
		virtual void buildBranches(IRunnable* task, int numTasks) = 0;
		virtual void branchCompleted(int branchIdx, int root, int origin, int size) = 0;
		virtual void waitForCompletion() = 0;
	};

	struct BuildContext
	{
		virtual ~BuildContext() {}
		virtual void onBuildHierarchy(bool isParallel, int numBranches, int numNodes) {}
		IParallelBuild* m_parallel;
		int m_numLevelToUnfold;
		int m_log2ClusterSize;
		int m_singlePassThreshold;
		bool m_refitOnly;
		hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
	};

	void clear();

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

		struct IRefit
		{
			virtual ~IRefit() {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const = 0;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const = 0;
		};

		struct EmptyRunnable : hkcdSimdTree::IParallelBuild::IRunnable
		{
			virtual void run();
		};

		struct Task : hkcdSimdTree::IParallelBuild::IRunnable
		{
			virtual void run();
			const IRefit* m_refit;
			hkcdSimdTree::BuildContext* m_context;
			hkcdSimdTree::Node* m_treeNodes;
			hkcdSimdTree::Node* m_branchNodesBase;
			const Range* m_ranges;
			int m_nodeCapacityPerBranch;
			unsigned int* m_nextBranchIndex;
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
			while (l <= r && (*l)(axis) < pivot) { ++l; }
			while (r > l && (*r)(axis) >= pivot) { --r; }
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

		static void splitRangeInTwo(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict left,
			Range* __restrict right);

		static void splitRangeInFourSinglePass(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict outRanges);

		static __forceinline int splitRangeInFour(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict outRanges,
			int minSplitSize,
			bool allowSinglePass)
		{
			int numRanges = 2;
			if (allowSinglePass && (range.m_size >> context.m_log2ClusterSize) >= context.m_singlePassThreshold)
			{
				splitRangeInFourSinglePass(context, range, outRanges);
				numRanges = 4;
			}
			else
			{
				splitRangeInTwo(context, range, &outRanges[0], &outRanges[1]);
				do
				{
					int bestIdx = 0;
					int bestSize = outRanges[0].m_size;
					for (int i = 1; i < numRanges; ++i)
					{
						if (outRanges[i].m_size > bestSize)
						{
							bestSize = outRanges[i].m_size;
							bestIdx = i;
						}
					}
					if (outRanges[bestIdx].m_size > minSplitSize)
					{
						splitRangeInTwo(context, outRanges[bestIdx], &outRanges[bestIdx], &outRanges[numRanges++]);
					}
					else
					{
						break;
					}
				} while (numRanges < 4);
			}
			while (numRanges < 4)
			{
				int idx2 = -1;
				for (int i = 0; i < numRanges; ++i)
				{
					if (outRanges[i].m_size == 2)
					{
						idx2 = i;
						break;
					}
				}
				if (idx2 != -1)
				{
					outRanges[numRanges] = outRanges[idx2];
					outRanges[numRanges].m_size = 1;
					outRanges[numRanges].m_origin += 1;
					outRanges[idx2].m_size = 1;
					++numRanges;
				}
				else
				{
					break;
				}
			}
			return numRanges;
		}

		static __forceinline void createInternals(
			const Range* ranges,
			int numRanges,
			const hkcdSimdTree::Node* base,
			hkcdSimdTree::Node* __restrict node,
			hkcdSimdTree::Node* __restrict& nextNode,
			Range* __restrict outRanges,
			int& numOutRanges)
		{
			hkIntVector data;
			data.setZero();
			for (int i = 0; i < numRanges; ++i)
			{
				int childIndex = (int)(nextNode - base);
				data.setComponent(i, childIndex << 1);
				const Range& r = ranges[i];
				outRanges[numOutRanges++] = Range(r.m_origin, r.m_size, childIndex);
				++nextNode;
			}
			data.store<4, HK_IO_SIMD_ALIGNED>(node->m_data);
		}

		static __forceinline void createChildren(
			const hkcdSimdTree::BuildContext& context,
			const Range* ranges,
			int numRanges,
			const hkcdSimdTree::Node* base,
			hkcdSimdTree::Node* __restrict node,
			hkcdSimdTree::Node* __restrict& nextNode,
			Range* __restrict outRanges,
			int& numOutRanges)
		{
			const int log2ClusterSize = context.m_log2ClusterSize;
			const int clusterSize = 1 << log2ClusterSize;
			const hkVector4f* points = context.m_points.begin();
			hkIntVector data;
			data.setZero();
			for (int i = 0; i < numRanges; ++i)
			{
				const Range* r = &ranges[i];
				const int numClusters = (r->m_size + clusterSize - 1) >> log2ClusterSize;
				if (numClusters > 1)
				{
					const int childIdx = (int)(nextNode - base);
					data.setComponent(i, childIdx << 1);
					if (numClusters > 4 || log2ClusterSize != 0)
					{
						outRanges[numOutRanges++] = Range(r->m_origin, r->m_size, childIdx);
					}
					else
					{
						hkIntVector leafData;
						leafData.set(
							points[r->m_origin].getInt24W(),
							points[r->m_origin + 1].getInt24W(),
							points[r->m_origin + 2].getInt24W(),
							points[r->m_origin + 3].getInt24W());
						hkVector4fComparison mask;
						mask.set((hkVector4ComparisonMask::Mask)hkcdSimdTreeUtils_Build_createChildren_masks_cst[r->m_size]);
						leafData.setShiftLeft32<1>(leafData);
						leafData.setOr(leafData, hkIntVector::getConstant<HK_QUADINT_1>());
						leafData.setSelect(mask, leafData, hkIntVector::getConstant<HK_QUADINT_0>());
						leafData.store<4, HK_IO_SIMD_ALIGNED>(nextNode->m_data);
					}
					++nextNode;
				}
				else
				{
					unsigned int leafId;
					if (log2ClusterSize != 0)
					{
						leafId = (r->m_origin << log2ClusterSize) | (r->m_size - 1);
					}
					else
					{
						leafId = points[r->m_origin].getInt24W();
					}
					data.setComponent(i, (leafId << 1) | 1);
				}
			}
			data.store<4, HK_IO_SIMD_ALIGNED>(node->m_data);
		}

		static __forceinline void buildHierarchy(
			hkcdSimdTree::BuildContext& context,
			const Range& rootRange,
			hkcdSimdTree::Node* base,
			hkcdSimdTree::Node*& nextNode)
		{
			Range stack[256];
			const int minSplitSize = hkMath::max2(4, 1 << context.m_log2ClusterSize);
			int stackSize = 1;
			stack[0] = rootRange;
			if (rootRange.m_size > 4)
			{
				do
				{
					const Range r = stack[--stackSize];
					Range children[4];
					const int numChildren = splitRangeInFour(context, r, children, minSplitSize, true);
					createChildren(context, children, numChildren, base, base + r.m_root, nextNode, stack, stackSize);
				} while (stackSize != 0);
			}
			else
			{
				createChildren(context, stack, 1, base, base + rootRange.m_root, nextNode, stack, stackSize);
			}
		}

		static void build(hkcdSimdTree::BuildContext& context, hkcdSimdTree& tree, const IRefit* refit);
	};
}

inline void hkcdSimdTreeUtils::Build::splitRangeInTwo(
	hkcdSimdTree::BuildContext& context,
	const Range& range,
	Range* __restrict left,
	Range* __restrict right)
{
	hkVector4f mean;
	mean.setZero();
	hkAabb bounds;
	computeMeansAndBounds(context, range, &mean, &bounds);
	hkVector4f extents;
	extents.setSub(bounds.m_max, bounds.m_min);
	const int axis = extents.getIndexOfMaxComponent<3>();
	splitRange(context, range, axis, mean(axis), 1, left, right);
}

inline void hkcdSimdTreeUtils::Build::splitRangeInFourSinglePass(
	hkcdSimdTree::BuildContext& context,
	const Range& range,
	Range* __restrict outRanges)
{
	hkVector4f mean;
	mean.setZero();
	hkAabb bounds;
	computeMeansAndBounds(context, range, &mean, &bounds);
	hkVector4f extents;
	extents.setSub(bounds.m_max, bounds.m_min);
	const int axis = extents.getIndexOfMaxComponent<3>();
	const hkReal p0 = mean(axis);
	const hkReal p1 = (bounds.m_min(axis) + p0) / 2.0f;
	const hkReal p2 = (bounds.m_max(axis) + p0) / 2.0f;
	Range half[2];
	splitRange(context, range, axis, p0, 2, &half[0], &half[1]);
	splitRange(context, half[0], axis, p1, 1, &outRanges[0], &outRanges[1]);
	splitRange(context, half[1], axis, p2, 1, &outRanges[2], &outRanges[3]);
}

void hkcdSimdTreeUtils::Build::build(hkcdSimdTree::BuildContext& context, hkcdSimdTree& tree, const IRefit* refit)
{
	if (context.m_refitOnly)
	{
		if (context.m_parallel != 0)
		{
			do
			{
				char assertBuf[0x200];
				hkErrStream ostr(assertBuf, 0x200);
				ostr << "Refit not supported with multithreading.";
				if (hkError::messageError((int)0xb4529be7, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", 0x311))
				{
					__debugbreak();
				}
			} while (0);
		}
		refit->refitBranch(context.m_points.begin(), context.m_log2ClusterSize, tree.m_nodes.begin(), 1, tree.m_nodes.getSize() - 1);
		return;
	}
	tree.clear();
	const int numLeaves = context.m_points.getSize();
	if (numLeaves == 0)
	{
		return;
	}
	const int minParallelLeaves = hkMath::max2(128, 1 << (context.m_log2ClusterSize + 4));
	if (context.m_parallel != 0 && numLeaves > minParallelLeaves)
	{
		const int maxBranches = 64;
		const int numTopNodes = (int)hkMath::pow(4.0f, (hkReal)context.m_numLevelToUnfold);
		hkcdSimdTree::Node* nodes = tree.m_nodes.expandBy(numTopNodes);
		hkcdSimdTree::Node* firstTopNode = nodes;
		Range rangeStacksBuffers[2][maxBranches];
		Range* level0 = rangeStacksBuffers[0];
		Range* level1 = rangeStacksBuffers[1];
		int level0_size = 1;
		int level1_size = 0;
		level0[0] = Range(0, numLeaves, 1);
		for (int level = 0; level < context.m_numLevelToUnfold; ++level)
		{
			for (int i = 0; i < level0_size; ++i)
			{
				Range subRanges[4];
				const int numChildren = splitRangeInFour(context, level0[i], subRanges, 4, false);
				createInternals(subRanges, numChildren, tree.m_nodes.begin(), &tree.m_nodes[level0[i].m_root], nodes, level1, level1_size);
			}
			hkMath::swap(level0, level1);
			level0_size = level1_size;
			level1_size = 0;
		}
		const int numNodesToRefit = (int)(nodes - firstTopNode) + 1;
		int maxBranchSize = 0;
		for (int i = 0; i < level0_size; ++i)
		{
			maxBranchSize = hkMath::max2(maxBranchSize, level0[i].m_size);
		}
		const int capacityPerBranch = (maxBranchSize + 0x43) & ~3;
		hkcdSimdTree::Node* branchNodes = tree.m_nodes.expandBy(capacityPerBranch * level0_size);
		unsigned int nextBranchIndex = 0;
		Task task;
		task.m_refit = refit;
		task.m_context = &context;
		task.m_treeNodes = tree.m_nodes.begin();
		task.m_branchNodesBase = branchNodes;
		task.m_ranges = level0;
		task.m_nodeCapacityPerBranch = capacityPerBranch;
		task.m_nextBranchIndex = &nextBranchIndex;
		context.onBuildHierarchy(true, level0_size, tree.m_nodes.getSize());
		context.m_parallel->buildBranches(&task, level0_size);
		context.m_parallel->waitForCompletion();
		refit->refitBranch(context.m_points.begin(), context.m_log2ClusterSize, tree.m_nodes.begin(), 1, numNodesToRefit);
	}
	else
	{
		const int capacity = ((numLeaves / 2) + 0x43) & ~3;
		hkcdSimdTree::Node* nodes = tree.m_nodes.expandBy(capacity);
		context.onBuildHierarchy(false, 1, tree.m_nodes.getSize());
		buildHierarchy(context, Range(0, numLeaves, 1), tree.m_nodes.begin(), nodes);
		tree.m_nodes.setSize((int)(nodes - tree.m_nodes.begin()));
		refit->refitBranch(context.m_points.begin(), context.m_log2ClusterSize, tree.m_nodes.begin(), 1, tree.m_nodes.getSize() - 1);
		if (context.m_parallel != 0)
		{
			EmptyRunnable emptyTask;
			context.m_parallel->buildBranches(&emptyTask, 1);
			context.m_parallel->branchCompleted(0, 1, 0, numLeaves);
			context.m_parallel->waitForCompletion();
		}
	}
}
