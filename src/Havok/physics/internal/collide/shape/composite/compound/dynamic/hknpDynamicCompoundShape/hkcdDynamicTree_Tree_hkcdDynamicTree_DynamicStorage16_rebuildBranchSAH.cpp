// The game's Havok build has no math constructors, and its hkSimdFloat32 compares through members.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#include "hkPlanarPrelude.h"

// The function's table of grandchild indices, one row per arrangement: { 2, 1, 3 }, { 3, 1, 2 }.
extern const int hkcdDynamicTree_Tree_B_lut_DynamicStorage16[2][3];

// src: PDB 1.10.155
// hkArray<unsigned short>::swap, which has no name in the shared map. Its body stands here because the compiler must
// see that it keeps no pointer to the arrays; without it 7814 bytes differ.
void hkArray_unsigned_short_hkContainerHeapAllocator_swap(hkArray<hkUint16>* self, hkArray<hkUint16>& other)
{
	self->swap(other);
}

namespace hkAlgorithm
{
	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
	template <typename ElementT, typename LessT>
	void explicitStackQuickSort(ElementT* pArr, int iSize, LessT cmpLess);
}

namespace hkVector4UtilInternal
{
	inline hkSimdFloat32 surfaceArea2(const hkAabb& aabb)
	{
		hkVector4f l; l.setSub(aabb.m_max, aabb.m_min);
		hkVector4f u; u.setPermutation<hkVectorPermutation::YZXW>(l);
		hkVector4f p; p.setMul(l, u);
		return p.horizontalAdd<3>();
	}
	// src: PDB 1.10.155
	inline hkSimdFloat32 surfaceArea(const hkAabb& aabb)
	{
		hkVector4f l;
		l.setSub(aabb.m_max, aabb.m_min);
		hkVector4f u;
		u.setPermutation<hkVectorPermutation::YZXW>(l);
		return l.dot<3>(u);
	}
}

namespace hkcdDynamicTree
{
	// src: PDB 1.10.155 (class and members)
	// The fourth components of the box hold the links: the parent in the minimum, the two children in the maximum.
	struct Codec32
	{
		typedef hkUint16 Index;

		void getAabb(hkAabb& aabb) const
		{
			aabb.m_max.setXYZ_0(m_aabb.m_max);
			aabb.m_min = m_aabb.m_min;
		}
		void setAabb(const hkAabb& aabb)
		{
			m_aabb.m_min.setXYZ(aabb.m_min);
			m_aabb.m_max.setXYZ(aabb.m_max);
		}
		Index getChild(int index) const { return reinterpret_cast<const Index*>(&m_aabb.m_max(3))[index]; }
		void setChild(int index, Index value) { reinterpret_cast<Index*>(&m_aabb.m_max(3))[index] = value; }
		Index getParent() const { return (Index)m_aabb.m_min.getInt24W(); }
		void setParent(Index parent) { m_aabb.m_min.setInt24W(parent); }
		hkBool32 isInternal() const { return getChild(0); }
		void merge(const hkAabb& x, const hkAabb& y)
		{
			hkAabb aabb;
			aabb.setUnion(x, y);
			setAabb(aabb);
		}

		hkAabb m_aabb;
	};

	// src: PDB 1.10.155 (class and members)
	struct AnisotropicMetric {};

	// src: PDB 1.10.155 (class and members)
	template <int StorageKind, typename MetricT, typename CodecT>
	struct DynamicStorage : public MetricT
	{
		typedef CodecT Node;
		typedef typename CodecT::Index Index;

		Node* getNodesBuffer() { return m_nodes.begin(); }
		const Node* getNodesBuffer() const { return m_nodes.begin(); }

		hkResult reserveNodes(int count);

		// Q14: forced inline; without it 6579 bytes differ (the function is 9230 bytes)
		__forceinline Index tryAllocateNode(hkResult& res)
		{
			if (m_firstFree == 0)
			{
				res = reserveNodes(1);
				if (res != HK_SUCCESS)
					return 0;
			}
			else
			{
				res = HK_SUCCESS;
			}
			Index newNode = m_firstFree;
			m_firstFree = reinterpret_cast<const Index&>(m_nodes[(int)m_firstFree]);
			return newNode;
		}

		void releaseNode(Index node)
		{
			reinterpret_cast<Index&>(m_nodes[(int)node]) = m_firstFree;
			m_firstFree = node;
		}

		hkArray<Node> m_nodes;
		Index m_firstFree;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename CodecT>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CodecT> {};

	// src: PDB 1.10.155 (class and members)
	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32> {};

	// src: PDB 1.10.155 (class and members)
	template <typename StorageT>
	struct Tree : public StorageT
	{
		typedef typename StorageT::Node Node;
		typedef typename StorageT::Index Index;

		// src: PDB 1.10.155 (class and members)
		struct SAHTask
		{
			static void operator delete(void* p, hk_size_t nbytes)
			{
				if (p)
				{
					hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(SAHTask));
				}
			}

			SAHTask(Index parent = 0, int side = -1) : m_parent(parent), m_side(side) {}
			void init(Index parent, int side)
			{
				m_parent = parent;
				m_side = side;
			}

			hkArray<Index> m_nodes;
			Index m_parent;
			int m_side;
		};

		// src: PDB 1.10.155 (class and members)
		struct SAHBin
		{
			static void operator delete(void* p, hk_size_t nbytes)
			{
				if (p)
				{
					hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(SAHBin));
				}
			}

			// src: PDB 1.10.155 (class and members)
			struct Sorter
			{
				Sorter(int axis, const Tree& tree) : m_axis(axis), m_tree(tree) {}

				int m_axis;
				const Tree& m_tree;
			};

			void reset() { m_nodes.clear(); m_aabb.setEmpty(); m_cost = 0; }

			hkArray<Index> m_nodes;
			hkAabb m_aabb;
			hkReal m_cost;
		};

		hkResult rebuildBranchSAH(Index branch, hkBool minimize, int numBins, int bottomUpThreshold);

		const Node* getNode(Index node, bool useCache = true) const { return this->getNodesBuffer() + node; }
		Node* getNode(Index node) { return this->getNodesBuffer() + node; }
		Index getIndex(const Node* node) const { return (Index)(node - this->getNodesBuffer()); }

		int internalIndex(Index node, Index child) const
		{
			return getNode(node, false)->getChild(1) == child ? 1 : 0;
		}

		// Q14: forced inline; without it 6759 bytes differ (the function is 9011 bytes)
		__forceinline Index nextLeftNode(Index node, Index root) const
		{
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					return getNode(node, false)->getChild(0);
				}
				else
				{
					return nextRightNode(node, root);
				}
			}
			return 0;
		}

		Index nextRightNode(Index node, Index root) const
		{
			if (node)
			{
				Index parent = getNode(node, false)->getParent();
				while (parent != root && internalIndex(parent, node))
				{
					node = parent;
					parent = getNode(node, false)->getParent();
				}
				const Index rightNode = parent ? getNode(parent, false)->getChild(1) : node;
				if (parent != root || rightNode != node)
				{
					return rightNode;
				}
			}
			return 0;
		}

	protected:

		// Q14: forced inline; without it 1204 bytes differ (the function is 9159 bytes)
		__forceinline void updateAabbFromChildren(Index node)
		{
			Node* n = getNode(node);
			Index c[2] = { n->getChild(0), n->getChild(1) };
			hkAabb b[2];
			getNode(c[0])->getAabb(b[0]);
			getNode(c[1])->getAabb(b[1]);
			n->merge(b[0], b[1]);
		}

	public:

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x14153f0d0
	template <>
	hkResult Tree<DynamicStorage16>::rebuildBranchSAH(Index branch, hkBool minimize, int numBins, int bottomUpThreshold)
	{
		if (branch && m_numLeaves > 2 && getNode(branch)->isInternal())
		{
			// Each task holds the leaves of one subtree and the parent and side it will hang from.
			hkArray<SAHTask> tasks;

			{
				hkResult taskRes = tasks.reserve(16);
				if (taskRes != HK_SUCCESS) return HK_FAILURE;
			}

			SAHTask rootTask;
			*tasks.expandByUnchecked(1) = rootTask;
			hkAabb emptyAabb; emptyAabb.setEmpty();

			Index oldParent = getNode(branch)->getParent();
			const int branchSide = oldParent ? internalIndex(oldParent, branch) : 0;
			Index newBranchRoot = 0;

			{
				// Collect the leaves of the branch in the first task and release its inner nodes.
				hkInplaceArray<Index, 64> stack;
				for (;;)
				{
					const Node* node = getNode(branch);
					if (node->isInternal())
					{
						hkResult reserveRes = stack.reserve(stack.getSize() + 1);
						if (reserveRes != HK_SUCCESS) return HK_FAILURE;

						stack.pushBack(node->getChild(1));
						branch = node->getChild(0);
						releaseNode(getIndex(node));
						continue;
					}
					else
					{
						hkResult reserveRes = tasks[0].m_nodes.reserve(tasks[0].m_nodes.getSize() + 1);
						if (reserveRes != HK_SUCCESS) return HK_FAILURE;

						tasks[0].m_nodes.pushBack(branch);
						if (stack.getSize())
						{
							branch = stack.back();
							stack.popBack();
						}
						else break;
					}
				}
			}

			hkVector4 numBinsSimd; numBinsSimd.setAll((hkReal)numBins);
			hkVector4 numBinsM1Simd; numBinsM1Simd.setAll((hkReal)(numBins - 1));
			hkArray<SAHBin> bins[3];
			hkResult sizeRes;
			sizeRes = bins[0].trySetSize(numBins);
			if (sizeRes != HK_SUCCESS) return HK_FAILURE;
			sizeRes = bins[1].trySetSize(numBins);
			if (sizeRes != HK_SUCCESS) return HK_FAILURE;
			sizeRes = bins[2].trySetSize(numBins);
			if (sizeRes != HK_SUCCESS) return HK_FAILURE;

			do
			{
				SAHTask task;

				hkArray_unsigned_short_hkContainerHeapAllocator_swap(&task.m_nodes, tasks.back().m_nodes);
				task.m_parent = tasks.back().m_parent;
				task.m_side = tasks.back().m_side;
				tasks.popBack();

				// Large tasks, and always the root one, are split at the cheapest bin border; small ones are paired bottom up.
				if (task.m_nodes.getSize() > bottomUpThreshold || task.m_side == -1)
				{
					hkAabb taskAabb; taskAabb.setEmpty();
					for (int i = 0; i < task.m_nodes.getSize(); ++i)
					{
						hkAabb aabb; getNode(task.m_nodes[i])->getAabb(aabb);
						taskAabb.includeAabb(aabb);
					}
					// Scale that takes a position inside the box to a bin index, zero on a flat axis.
					hkVector4 taskMin = taskAabb.m_min;
					hkVector4 taskExtent; taskExtent.setSub(taskAabb.m_max, taskMin);
					hkVector4 taskInvExtent; taskInvExtent.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(taskExtent);
					taskInvExtent.zeroComponent<3>();
					hkVector4 taskInvExtentScaled; taskInvExtentScaled.setMul(taskInvExtent, numBinsSimd);

					hkResult allocateRes = HK_FAILURE;
					Index internalNode = tryAllocateNode(allocateRes);
					if (allocateRes != HK_SUCCESS) return HK_FAILURE;

					getNode(internalNode)->setAabb(taskAabb);
					getNode(internalNode)->setParent(task.m_parent);
					switch (task.m_side)
					{
						case -1: newBranchRoot = internalNode; break;
						default: getNode(task.m_parent)->setChild(task.m_side, internalNode); break;
					}

					{
						hkResult taskExpandRes = tasks.reserve(tasks.getSize() + 2);
						if (taskExpandRes != HK_SUCCESS) return HK_FAILURE;
					}

					SAHTask* childTasks = tasks.expandByUnchecked(2);
					childTasks[0].init(internalNode, 0);
					childTasks[1].init(internalNode, 1);
					hkResult childReserveRes;
					childReserveRes = childTasks[0].m_nodes.reserve(task.m_nodes.getSize());
					if (childReserveRes != HK_SUCCESS) return HK_FAILURE;
					childReserveRes = childTasks[1].m_nodes.reserve(task.m_nodes.getSize());
					if (childReserveRes != HK_SUCCESS) return HK_FAILURE;

					{
						for (int i = 0; i < numBins; ++i)
						{
							bins[0][i].reset();
							bins[1][i].reset();
							bins[2][i].reset();
						}

						// Put every leaf into one bin per axis, by the centre of its box.
						hkVector4 validBinsMaxs; validBinsMaxs.setZero();
						hkVector4 validBinsMins = numBinsSimd;
						for (int i = 0; i < task.m_nodes.getSize(); ++i)
						{
							hkAabb aabb; getNode(task.m_nodes[i])->getAabb(aabb);
							hkVector4 centroid; aabb.getCenter(centroid);
							centroid.sub(taskMin);
							centroid.mul(taskInvExtentScaled);
							centroid.setAdd(centroid, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
							centroid.setMax(centroid, hkVector4::getZero());
							centroid.setMin(centroid, numBinsM1Simd);

							validBinsMaxs.setMax(centroid, validBinsMaxs);
							validBinsMins.setMin(centroid, validBinsMins);

							hkIntVector binIndices; binIndices.setConvertF32toS32(centroid);
							for (int dim = 0; dim < 3; ++dim)
							{
								SAHBin& bin = bins[dim][binIndices.getU32(dim)];
								bin.m_aabb.includeAabb(aabb);
								hkResult binRes2 = bin.m_nodes.reserve(bin.m_nodes.getSize() + 1);
								if (binRes2 != HK_SUCCESS) return HK_FAILURE;
								bin.m_nodes.pushBackUnchecked(task.m_nodes[i]);
							}
						}

						// Sweep the bins from both ends: a border costs the leaves on each side times the area of their box.
						int minAxis = 0, minBin = -1;
						hkReal minCost = 3.40282e+38f;
						for (int axis = 0; axis < 3; ++axis)
						{
							SAHBin* axeBins = bins[axis].begin();
							const int validBins[2] = { (int)validBinsMins(axis), (int)validBinsMaxs(axis) };
							hkAabb prevAabbs[2] = { emptyAabb, emptyAabb };
							int prevCounts[2] = { 0, 0 };

							for (int i = validBins[0], j = validBins[1]; i <= validBins[1]; ++i, --j)
							{
								prevAabbs[0].includeAabb(axeBins[i].m_aabb);
								prevAabbs[1].includeAabb(axeBins[j].m_aabb);
								prevCounts[0] += axeBins[i].m_nodes.getSize();
								prevCounts[1] += axeBins[j].m_nodes.getSize();
								axeBins[i].m_cost += prevCounts[0] * hkVector4UtilInternal::surfaceArea(prevAabbs[0]).getReal();
								axeBins[j].m_cost += prevCounts[1] * hkVector4UtilInternal::surfaceArea(prevAabbs[1]).getReal();
							}

							for (int i = validBins[0]; i <= validBins[1]; ++i)
							{
								if (axeBins[i].m_nodes.getSize() && axeBins[i].m_cost < minCost)
								{
									minAxis = axis;
									minCost = axeBins[i].m_cost;
									minBin = i;
								}
							}
						}

						{
							// Hand the bins below and above the cheapest one to the two children, and halve that bin between them,
							// unless one child is still empty: then it takes the whole bin.
							hkArray<SAHBin>& axeBins = bins[minAxis];

							for (int i = 0; i < minBin; ++i)
							{
								childTasks[0].m_nodes.append(axeBins[i].m_nodes.begin(), axeBins[i].m_nodes.getSize());
							}

							for (int i = minBin + 1; i < numBins; ++i)
							{
								childTasks[1].m_nodes.append(bins[minAxis][i].m_nodes.begin(), bins[minAxis].begin()[i].m_nodes.getSize());
							}

							const int nc0 = childTasks[0].m_nodes.getSize();
							const int nc1 = childTasks[1].m_nodes.getSize();
							if ((nc0 && nc1) || (nc0 | nc1) == 0)
							{
								const Index* splitNodes = axeBins[minBin].m_nodes.begin();
								const int splitNodesCount = axeBins[minBin].m_nodes.getSize();
								const int splitNodesHalf = splitNodesCount >> 1;
								hkAlgorithm::explicitStackQuickSort(axeBins[minBin].m_nodes.begin(), axeBins[minBin].m_nodes.getSize(), SAHBin::Sorter(minAxis, *this));
								childTasks[0].m_nodes.append(splitNodes, splitNodesHalf);
								childTasks[1].m_nodes.append(splitNodes + splitNodesHalf, splitNodesCount - splitNodesHalf);
							}
							else
							{
								childTasks[nc1 ? 0 : 1].m_nodes.append(axeBins[minBin].m_nodes.begin(), axeBins[minBin].m_nodes.getSize());
							}
						}
					}
				}
				else
				{
					// Join the pair with the smallest common box until one node is left.
					while (task.m_nodes.getSize() > 1)
					{
						hkSimdReal minSA = hkSimdReal::getConstant(HK_QUADREAL_MAX);
						hkAabb pairAabb; pairAabb.setEmpty();
						int pairIndices[2] = { -1, -1 };
						for (int i = 0, n = task.m_nodes.getSize(); i < n; ++i)
						{
							hkAabb aabbI; getNode(task.m_nodes[i])->getAabb(aabbI);
							for (int j = i + 1; j < n; ++j)
							{
								hkAabb otherAabb; getNode(task.m_nodes[j])->getAabb(otherAabb);
								hkAabb aabbC = otherAabb; aabbC.includeAabb(aabbI);
								hkSimdReal sa = hkVector4UtilInternal::surfaceArea(aabbC);
								if (sa < minSA)
								{
									minSA = sa;
									pairAabb = aabbC;
									pairIndices[0] = i;
									pairIndices[1] = j;
								}
							}
						}

						const Index children[2] = { task.m_nodes[pairIndices[0]], task.m_nodes[pairIndices[1]] };
						hkResult allocateRes = HK_FAILURE;
						Index parent = tryAllocateNode(allocateRes);
						if (allocateRes != HK_SUCCESS) return HK_FAILURE;

						getNode(parent)->setAabb(pairAabb);
						getNode(parent)->setChild(0, children[0]);
						getNode(parent)->setChild(1, children[1]);
						getNode(children[0])->setParent(parent);
						getNode(children[1])->setParent(parent);
						task.m_nodes.removeAt(pairIndices[1]);
						task.m_nodes[pairIndices[0]] = parent;
					}

					Index leaf = task.m_nodes[0];
					getNode(leaf)->setParent(task.m_parent);
					getNode(task.m_parent)->setChild(task.m_side, leaf);
				}
			}
			while (tasks.getSize());

			if (minimize)
			{
				// Exchange grandchildren between two sibling inner nodes while that makes their boxes smaller.
				for (bool rescan = true; rescan; )
				{
					rescan = false;
					for (Index node = getNode(newBranchRoot)->getChild(0); node; node = nextLeftNode(node, newBranchRoot))
					{
						Node* current = getNode(node);
						if (current->isInternal())
						{
							Node* l = getNode(current->getChild(0));
							Node* r = getNode(current->getChild(1));
							hkAabb leftAabb; l->getAabb(leftAabb);
							hkAabb rightAabb; r->getAabb(rightAabb);
							hkSimdReal sahBase = hkVector4UtilInternal::surfaceArea(leftAabb) + hkVector4UtilInternal::surfaceArea(rightAabb);
							if (l->isInternal() && r->isInternal())
							{
								Node* nodes[4];
								hkAabb aabbs[4];
								for (int i = 0; i < 2; ++i)
								{
									nodes[i] = getNode(l->getChild(i));
									nodes[i + 2] = getNode(r->getChild(i));
									nodes[i]->getAabb(aabbs[i]);
									nodes[i + 2]->getAabb(aabbs[i + 2]);
								}

								hkAabb compounds[4];
								compounds[0].setUnion(aabbs[0], aabbs[2]);
								compounds[1].setUnion(aabbs[1], aabbs[3]);
								compounds[2].setUnion(aabbs[0], aabbs[3]);
								compounds[3].setUnion(aabbs[1], aabbs[2]);
								hkSimdReal newSahs[2] = {
									hkVector4UtilInternal::surfaceArea2(compounds[0]) + hkVector4UtilInternal::surfaceArea2(compounds[1]),
									hkVector4UtilInternal::surfaceArea2(compounds[2]) + hkVector4UtilInternal::surfaceArea2(compounds[3])
								};
								const int minIndex = newSahs[0] < newSahs[1] ? 0 : 1;
								if (newSahs[minIndex] < sahBase)
								{
									const int* order = hkcdDynamicTree_Tree_B_lut_DynamicStorage16[minIndex];
									l->setChild(1, getIndex(nodes[order[0]]));
									r->setChild(0, getIndex(nodes[order[1]]));
									r->setChild(1, getIndex(nodes[order[2]]));
									nodes[order[0]]->setParent(getIndex(l));
									nodes[order[1]]->setParent(getIndex(r));
									nodes[order[2]]->setParent(getIndex(r));
									l->setAabb(compounds[minIndex * 2]);
									r->setAabb(compounds[minIndex * 2 + 1]);
									rescan = true;
								}
							}
						}
					}
				}

				// Put the child with the larger box first.
				for (Index n = getNode(newBranchRoot)->getChild(0); n; n = nextLeftNode(n, newBranchRoot))
				{
					Node* inner = getNode(n);
					if (inner->isInternal())
					{
						Index c[2] = { inner->getChild(0), inner->getChild(1) };
						Node* childNodes[2] = { getNode(c[0]), getNode(c[1]) };
						hkAabb aabbs[2]; childNodes[0]->getAabb(aabbs[0]); childNodes[1]->getAabb(aabbs[1]);
						hkSimdReal sas[2] = { hkVector4UtilInternal::surfaceArea(aabbs[0]), hkVector4UtilInternal::surfaceArea(aabbs[1]) };
						if (sas[1] > sas[0])
						{
							inner->setChild(0, c[1]);
							inner->setChild(1, c[0]);
						}
					}
				}
			}

			// Hang the new branch where the old one was and refit the boxes above it.
			getNode(newBranchRoot)->setParent(oldParent);
			if (oldParent)
			{
				getNode(oldParent)->setChild(branchSide, newBranchRoot);
				Index parent = oldParent;
				do
				{
					updateAabbFromChildren(parent);
					parent = getNode(parent)->getParent();
				}
				while (parent);
			}
			else
			{
				m_root = newBranchRoot;
			}
		}

		return HK_SUCCESS;
	}
}
