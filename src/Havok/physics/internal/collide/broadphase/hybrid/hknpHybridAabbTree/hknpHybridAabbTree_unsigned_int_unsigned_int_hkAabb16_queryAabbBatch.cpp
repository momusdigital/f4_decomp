#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// src: PDB 1.10.155
template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
	enum { INVALID_IDX = 0x7fffffff };

	struct __declspec(align(8)) Node
	{
		struct NodeDataType
		{
			unsigned int m_childIdx[2];
		};
		struct NodeLeafType
		{
			unsigned int m_leafArrayIdx;
			unsigned int m_leafFlg;
		};

		AabbType m_volume;
		union
		{
			NodeDataType m_nodeData;
			NodeLeafType m_leafData;
		};
		int m_totalNumberOfLeafs;

		bool isLeaf() const { return m_nodeData.m_childIdx[1] == INVALID_IDX; }
		unsigned int getChildIdx(int i) const { return m_nodeData.m_childIdx[i]; }
	};

	struct LeafData
	{
		int m_numAabbs;
		unsigned int m_age;
		__declspec(align(16)) AabbType m_aabbs[31];
	};

	struct KeyPair
	{
		KeyType m_a;
		ValueType m_b;
	};

	struct NodeManager
	{
		hkArray<Node, hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
	};

	const Node* getNode(int idx) const { return &m_nodeManager.m_nodes[idx]; }
	const Node* getChild(const Node* node, int i) const { return getNode(node->getChildIdx(i)); }

	// True when the two quantized boxes do not overlap (any sign bit of the 16-bit differences set).
	static bool disjoint(const hkAabb16& a, const hkAabb16& b)
	{
		unsigned int diff = (a.m_max[2] - b.m_min[2]) | (*(const unsigned int*)b.m_max - *(const unsigned int*)a.m_min) |
			(b.m_max[2] - a.m_min[2]) | (*(const unsigned int*)a.m_max - *(const unsigned int*)b.m_min);
		return (diff & 0x80008000) != 0;
	}

	static int queryLeafWithVolumeBatch(const hknpHybridAabbTree* tree, const LeafData* leaf, const AabbType* aabbs,
		const unsigned int* userDatas, const int* idx, int numIdx, KeyPair* hitArray, int hitCapacity);

	static int queryAabbBatch(const hknpHybridAabbTree* tree, const Node* root, const AabbType* aabbs,
		const unsigned int* userDatas, int numAabbs, KeyPair* hitArray, int hitCapacity);

	NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};

// Collects, for every leaf, the indices of the query boxes that overlap it, then tests each leaf's boxes against
// those queries and returns the number of hit pairs written.
// src: PC_PDB_2019 0x141919480
template <typename KeyType, typename ValueType, typename AabbType>
int hknpHybridAabbTree<KeyType, ValueType, AabbType>::queryAabbBatch(const hknpHybridAabbTree* tree, const Node* root,
	const AabbType* aabbs, const unsigned int* userDatas, int numAabbs, KeyPair* hitArray, int hitCapacity)
{
	if (tree->m_rootNodeIdx == INVALID_IDX)
	{
		return 0;
	}

	hkArray<hkArray<int> > queryBuffer;
	queryBuffer.setSize(tree->m_numLeaves);
	for (int i = 0; i < tree->m_numLeaves; i++)
	{
		queryBuffer[i].reserve(numAabbs);
	}

	hkInplaceArray<const Node*, 128> stack;
	for (int i = 0; i < numAabbs; i++)
	{
		const AabbType& aabb = aabbs[i];
		stack.clear();
		stack.pushBack(root);
		while (stack.getSize())
		{
			const Node* node = stack.back();
			stack.popBack();
			if (!disjoint(aabb, node->m_volume))
			{
				if (!node->isLeaf())
				{
					stack.pushBack(tree->getChild(node, 1));
					stack.pushBack(tree->getChild(node, 0));
				}
				else
				{
					queryBuffer[node->m_leafData.m_leafArrayIdx].pushBackUnchecked(i);
				}
			}
		}
	}

	int capacity = hitCapacity;
	KeyPair* currentPair = hitArray;
	int numHits = 0;
	for (int ileaf = 0; ileaf < tree->m_numLeaves; ileaf++)
	{
		const hkArray<int>& idx = queryBuffer[ileaf];
		if (idx.getSize())
		{
			int thisHits = queryLeafWithVolumeBatch(tree, &tree->m_leafDatas[ileaf], aabbs, userDatas, idx.begin(),
				idx.getSize(), currentPair, capacity);
			currentPair += thisHits;
			numHits += thisHits;
			capacity -= thisHits;
		}
	}
	return numHits;
}

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> hknpHybridAabbTreeU32;
template int hknpHybridAabbTreeU32::queryAabbBatch(const hknpHybridAabbTreeU32* tree, const hknpHybridAabbTreeU32::Node* root,
	const hkAabb16* aabbs, const unsigned int* userDatas, int numAabbs, hknpHybridAabbTreeU32::KeyPair* hitArray,
	int hitCapacity);
