#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

#include <new>
#include <type_traits>
#include "shared/hknpBodyIdDiscriminant.h"

// src: PC_PDB_2019 for the tree, context and filter names.
// src: Reasoned block-stream and body layouts from their use in the traversal.

// The stream of blocks the narrow phase pairs are handed to.
class hkBlockStreamBase
{
public:
	struct Block
	{
		enum { BLOCK_DATA_SIZE = 4064 };

		unsigned int m_numElementsAndBytesUsed;   // 0x00
		int m_blockIndexInStream;                 // 0x04
		Block* m_next;                            // 0x08
		void* m_allocator;                        // 0x10
		void* m_blockStream;                      // 0x18
		unsigned char m_data[BLOCK_DATA_SIZE];    // 0x20
	};

	class Writer
	{
	public:
		// Room for numBytes more elements in the current block, a fresh block when it is full.
		void* reserve(int numBytes)
		{
			if (m_currentByteLocation + numBytes <= (int)sizeof(m_currentBlock->m_data))
				return &m_currentBlock->m_data[m_currentByteLocation];
			return allocateAndAccessNewBlock();
		}

		// Counts the bytes and the elements once they are stored.
		void advance(int numBytes)
		{
			m_currentByteLocation += numBytes;
			m_currentBlockNumElems++;
		}

	protected:
		// Links in a new block and returns the start of its free space.
		void* allocateAndAccessNewBlock();

		void* m_blockStream;          // 0x00
		Block* m_currentBlock;        // 0x08
		int m_currentByteLocation;    // 0x10
		int m_currentBlockNumElems;   // 0x14
	};
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase
{
public:
	class Writer : public hkBlockStreamBase::Writer
	{
	};
};

// A pair of bodies as the broad phase reports it.
// src: PDB 1.10.155
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant>
{
};

struct hknpBodyIdPair
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
};

// Identifies the motion a body belongs to.
// src: PDB 1.10.155
struct hknpMotionId
{
	unsigned int m_value;

	bool operator==(hknpMotionId other) const { return m_value == other.m_value; }
};

// The per body collision settings.
// src: PDB 1.10.155
struct hknpCollisionFlags
{
	enum { DONT_COLLIDE = 0x100 };

	unsigned int m_storage;
};

// A rigid body of the world.
// src: PDB 1.10.155
class hknpShape;
class hknpBody
{
public:
	hkTransformf m_transform;              // 0x00
	hknpCollisionFlags m_flags;            // 0x40
	unsigned int m_collisionFilterInfo;    // 0x44
	const hknpShape* m_shape;                   // 0x48
	hkAabb16 m_aabb;                       // 0x50
	unsigned int m_id;                     // 0x60
	unsigned int m_nextAttachedBodyId;     // 0x64
	hknpMotionId m_motionId;               // 0x68
	unsigned int m_broadPhaseId;           // 0x6c
	hkVector4f m_bodyToMotionTranslation;
	hkQuaternionf m_motionToBodyRotation;          // 0x70
};

// The bodies of a world, in simulation order.
// src: PDB 1.10.155
class hknpMotionManager;
class hknpBodyManager
{
public:
	void* m_world;                                        // 0x00
	hknpMotionManager* m_motionManager;                                // 0x08
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies; // 0x10
};

class hknpWorld : public hkReferencedObject
{
public:
	const hknpBody& getSimulatedBody(hknpBodyId id) const
	{
		return m_bodyManager.m_bodies[id.value()];
	}

	hknpBodyManager m_bodyManager;
};

// Decides which body pairs a collision query reports.
// src: PDB 1.10.155
class hknpCollisionFilter : public hkReferencedObject
{
public:
	// Drops the pairs that may not collide and returns how many are left.
	virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;

protected:
	hkEnum<int, unsigned char> m_type;   // 0x10
};

// What a task of the simulation step sees of the world.
// src: PDB 1.10.155
class hknpSimulationThreadContext
{
public:
	hkPadSpu<hknpWorld*> m_world;   // 0x00
};

// src: PDB 1.10.155
template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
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

	struct PtrPair
	{
		const Node* m_a;
		const Node* m_b;
	};

	struct NodeManager
	{
		hkArray<Node, hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
	};

	// True when the two quantized boxes are apart on some axis: the sign bit of a 16-bit lane is set.
	// Q14: Keep the packed separation reductions in this order.
	static unsigned int disjoint(const hkAabb16& a, const hkAabb16& b)
	{
		const unsigned int* minAxy = (const unsigned int*)&a.m_min[0];
		const unsigned int* maxAxy = (const unsigned int*)&a.m_max[0];
		const unsigned int* minBxy = (const unsigned int*)&b.m_min[0];
		const unsigned int* maxBxy = (const unsigned int*)&b.m_max[0];

		unsigned int diff = (a.m_max[2] - b.m_min[2]) | (b.m_max[2] - a.m_min[2]) |
			(*maxAxy - *minBxy) | (*maxBxy - *minAxy);
		return diff & 0x80008000;
	}

	static int leafLeafCollision(const LeafData& leafA, const LeafData& leafB, const Node* nodeA,
		const Node* nodeB, KeyPair* pairs, int maxPairs);

	static void queryTreeCollision(const hknpHybridAabbTree* treeA, const hknpHybridAabbTree* treeB,
		hkArray<PtrPair, hkContainerHeapAllocator>* __restrict leafPairs);

	static void queryTreeCollision(const hknpSimulationThreadContext& context,
		const hknpCollisionFilter* collisionFilter, const hknpHybridAabbTree* treeA,
		const hknpHybridAabbTree* treeB, hkBlockStream<hknpBodyIdPair>::Writer* pairWriter,
		const hkAabb16* previousAabbs);

	NodeManager m_nodeManager;                                 // 0x00
	unsigned int m_rootNodeIdx;                                // 0x20
	int m_numLeaves;                                           // 0x24
	int m_numObjects;                                          // 0x28
	hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;   // 0x30
	hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;   // 0x40
	int m_numObjPerLeaf;                                       // 0x50
};

// Collects the leaf pairs of both trees, keeps the body pairs whose boxes were apart in the previous frame and
// hands the surviving pairs to the collision filter and the pair stream, a buffer full at a time.
// src: PC_PDB_2019 0x141919fa0
template <typename KeyType, typename ValueType, typename AabbType>
void hknpHybridAabbTree<KeyType, ValueType, AabbType>::queryTreeCollision(
	const hknpSimulationThreadContext& context, const hknpCollisionFilter* collisionFilter,
	const hknpHybridAabbTree* treeA, const hknpHybridAabbTree* treeB,
	hkBlockStream<hknpBodyIdPair>::Writer* pairWriter, const hkAabb16* previousAabbs)
{
	typedef hkInplaceArray<PtrPair, 128> LeafPairArray;
	// Q14: Construct the scratch list in preallocated storage and release it after streaming the pairs.
	typename std::aligned_storage<sizeof(LeafPairArray), __alignof(LeafPairArray)>::type leafPairStorage;
	LeafPairArray& leafPairs = *new (&leafPairStorage) LeafPairArray;
	queryTreeCollision(treeA, treeB, &leafPairs);

	const hknpWorld* world = context.m_world;
	const int currentSize = leafPairs.getSize();
	int i = 0;
	hknpBodyIdPair pairs[3364];

	for (int ei = 0; ei < currentSize; ei++)
	{
		const Node* leafB = leafPairs[ei].m_b;
		const Node* leafA = leafPairs[ei].m_a;
		// Q14: Evaluate the leaf-data references before computing the output address.
		const LeafData& dataB = treeB->m_leafDatas[leafB->m_leafData.m_leafArrayIdx];
		const LeafData& dataA = treeA->m_leafDatas[leafA->m_leafData.m_leafArrayIdx];
		hknpBodyIdPair* newBodyIdPair = &pairs[i];
		int numHits = leafLeafCollision(dataA, dataB, leafA, leafB,
			reinterpret_cast<KeyPair*>(newBodyIdPair), int(sizeof(pairs) / sizeof(pairs[0])));

		// Only the pairs whose bodies were apart in the previous frame become new pairs.
		if (previousAabbs)
		{
			hknpBodyIdPair* dst = newBodyIdPair;
			const hknpBodyIdPair* src = newBodyIdPair;
			for (int hit = 0; hit < numHits; hit++)
			{
				const hkAabb16& aabb_A = previousAabbs[src->m_bodyA.value()];
				const hkAabb16& aabb_B = previousAabbs[src->m_bodyB.value()];
				if (disjoint(aabb_A, aabb_B))
				{
					*dst = *src;
					++dst;
				}
				++src;
			}
			numHits = int(dst - newBodyIdPair);
		}
		i += numHits;

		if (i >= 2523 || ei == currentSize - 1)
		{
			// Drop the pairs that share a motion or involve a body that may not collide, then hand the rest on.
			hknpBodyIdPair* dst = pairs;
			for (int iPair = 0; iPair < i; iPair++)
			{
				const hknpBodyIdPair pair = pairs[iPair];
				const hknpBody& bodyA = world->getSimulatedBody(pair.m_bodyA);
				const hknpBody& bodyB = world->getSimulatedBody(pair.m_bodyB);
				if (!(bodyA.m_motionId == bodyB.m_motionId) &&
					((bodyA.m_flags.m_storage | bodyB.m_flags.m_storage) & hknpCollisionFlags::DONT_COLLIDE) == 0)
				{
					*dst = pair;
					++dst;
				}
			}

			int numPairs = int(dst - pairs);
			if (numPairs != 0 && collisionFilter)
				numPairs = collisionFilter->filterBodyPairs(*context.m_world, pairs, numPairs);

			for (int iPair = 0; iPair < numPairs; iPair++)
			{
				hknpBodyIdPair* streamPair = (hknpBodyIdPair*)pairWriter->reserve(int(sizeof(hknpBodyIdPair)));
				*streamPair = pairs[iPair];
				pairWriter->advance(int(sizeof(hknpBodyIdPair)));
			}
			i = 0;
		}
	}
	leafPairs.~LeafPairArray();
}

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> hknpHybridAabbTreeU32;
template void hknpHybridAabbTreeU32::queryTreeCollision(const hknpSimulationThreadContext& context,
	const hknpCollisionFilter* collisionFilter, const hknpHybridAabbTreeU32* treeA,
	const hknpHybridAabbTreeU32* treeB, hkBlockStream<hknpBodyIdPair>::Writer* pairWriter,
	const hkAabb16* previousAabbs);

