// Q14: the game's Havok library was built with these switches, kept for the bytes; 8995 B with them (exact). Without the first 8947 B with 7307 bytes differing, without the second 8995 B with 479,
// without the third 8995 B with 11, without the fourth 8995 B with 47.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_AABB_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#include "hkPlanarPrelude.h"
#include "shared/hkFixedInplaceArray.h"

// The function's own table: the corner a quad starts from, by the side its first triangle shares.
extern const hkUint8 hkcdStaticMeshTree_rotationsMap[];

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
template <typename StorageT>
struct hkBitFieldStorage
{
	hkBitFieldStorage() : m_words(0), m_numBits(0) {}
	// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8838 B with plain inline with 7741 bytes differing
	__forceinline hkBitFieldStorage(int startBit, int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits)
	{
		m_words.setSize((numBits + 31) >> 5);
	}

	int getOffset() const { return 0; }

	StorageT m_words;
	int m_numBits;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
struct hkBitFieldValue
{
	enum Initialized { ZERO = 0, ONE = 1 };
	enum Uninitialized { UNINITIALIZED };
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h and hkBitField.inl
template <class StorageT>
class hkBitFieldBase
{
public:
	hkBitFieldBase() : m_storage() {}
	// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8806 B with plain inline with 7736 bytes differing
	__forceinline hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue) : m_storage(0, numBits)
	{
		assignAll(initialValue);
	}
	inline ~hkBitFieldBase() {}

	void assignAll(int bitVal)
	{
		hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
	}

	int get(int index) const
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
	}

	void set(int index)
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		m_storage.m_words[wordIdx] |= (1 << (index & 31));
	}

	void clear(int index)
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		m_storage.m_words[wordIdx] &= ~(1 << (index & 31));
	}

protected:
	StorageT m_storage;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
class hkBitField : public hkBitFieldBase< hkBitFieldStorage< hkArray<hkUint32> > >
{
public:
	typedef hkBitFieldBase< hkBitFieldStorage< hkArray<hkUint32> > > Base;

	hkBitField() : Base() {}
	// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8806 B with plain inline with 7732 bytes differing
	__forceinline hkBitField(int numBits, hkBitFieldValue::Initialized initialValue) : Base(numBits, initialValue) {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	hkLocalArray(int capacity) : m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	hkBool wasReallocated() const { return m_localMemory != this->m_data; }

	// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8858 B with plain inline with 6241 bytes differing
	__forceinline ~hkLocalArray()
	{
		if (wasReallocated() != true)
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};


// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl
namespace hkAlgorithm
{
	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
	template <typename T>
	class less
	{
	public:
		hkBool32 operator()(const T& a, const T& b) { return (a < b); }
	};

	template <typename T, typename L>
	void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl
	template <typename T, typename L>
	inline void quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr, low, high, cmpLess);
		}
	}

	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl
	template <typename T>
	inline void quickSort(T* pArr, int iSize)
	{
		quickSort(pArr, iSize, less<T>());
	}
}

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Misc/hkGeometryUtils.h
class hkGeometryUtils
{
public:
	struct IVertices
	{
		virtual ~IVertices() {}
		virtual int getNumVertices() const = 0;
		virtual void getVertex(int index, hkVector4& vertexOut) const = 0;
		virtual bool isWeldingAllowed(int vertexA, int vertexB) const { return true; }
	};

	static int weldVerticesVirtual(const IVertices* vertices, hkArray<int>& remap, hkReal threshold);
};

// src: Havok 2014.1.0 SDK, Common/Internal/Math/hkVector4UtilInternal.h and hkVector4UtilInternal.inl
namespace hkVector4UtilInternal
{
	// src: Havok 2014.1.0 SDK, Common/Internal/Math/hkVector4UtilInternal.h and hkVector4UtilInternal.inl
	static inline hkSimdReal surfaceArea(const hkAabb& aabb)
	{
		hkVector4 l, u;
		l.setSub(aabb.m_max, aabb.m_min);
		u.setPermutation<hkVectorPermutation::YZXW>(l);
		return l.dot<3>(u);
	}
}

namespace hkcdTriangleUtil
{
	// src: Havok 2014.1.0 SDK, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.h
	hkBool32 isDegenerate(const hkVector4& a, const hkVector4& b, const hkVector4& c, const hkSimdReal& tolerance);
}

namespace hkcdDynamicTree
{
	// src: PDB 1.10.155 (class and members)
	template <typename IndexT>
	struct CodecRaw
	{
		typedef IndexT Index;
		CodecRaw() {}

		void getAabb(hkAabb& aabb) const { aabb = m_aabb; }
		void setAabb(const hkAabb& aabb) { m_aabb = aabb; }
		Index getChild(int index) const { return m_children[index]; }
		void setChild(int index, Index value) { m_children[index] = value; }
		Index getData() const { return getChild(1); }
		Index getParent() const { return m_parent; }
		void setParent(Index value) { m_parent = value; }
		hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		void merge(const hkAabb& x, const hkAabb& y) { m_aabb.setUnion(x, y); }
		void include(const hkAabb& x) { m_aabb.includeAabb(x); }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
	};

	// src: PDB 1.10.155 (class and members)
	struct CodecRawUlong : public CodecRaw<hkUlong> {};

	// src: PDB 1.10.155 (class and members)
	struct AnisotropicMetric
	{
		// src: PDB 1.10.155 (class and members)
		struct MetricData
		{
			hkVector4 m_center;
			hkVector4 m_extent;
		};

		template <typename BoxT>
		void metricInitialize(const BoxT& aabb, MetricData& metricOut) const
		{
			aabb.getCenter2(metricOut.m_center);
			aabb.getExtents(metricOut.m_extent);
		}

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8515 B with plain inline with 8033 bytes differing
		template <typename NodeT>
		__forceinline int metricSelect(const MetricData& metricData, const NodeT* x, const NodeT* y) const
		{
			hkAabb b[2]; x->getAabb(b[0]); y->getAabb(b[1]);
			hkVector4 cx; b[0].getCenter2(cx); hkVector4 cy; b[1].getCenter2(cy);
			hkVector4 ex; b[0].getExtents(ex); hkVector4 ey; b[1].getExtents(ey);

			cx.sub(metricData.m_center); cy.sub(metricData.m_center);
			ex.add(metricData.m_extent); ey.add(metricData.m_extent);

			return cx.lengthSquared<3>() * ex.horizontalAdd<3>() > cy.lengthSquared<3>() * ey.horizontalAdd<3>() ? 1 : 0;
		}
	};

	// src: PDB 1.10.155 (class and members)
	template <int StorageKind, typename MetricT, typename CodecT>
	struct DynamicStorage : public MetricT
	{
		typedef CodecT Node;
		typedef typename CodecT::Index Index;

		Node* getNodesBuffer() { return m_nodes.begin(); }
		const Node* getNodesBuffer() const { return m_nodes.begin(); }

		hkResult reserveLeaves(int count) { return reserveNodes(count * 2); }
		hkResult reserveNodes(int count);

		Index allocateNode()
		{
			if (m_firstFree == 0) reserveNodes(1);

			Index newNode = m_firstFree;
			m_firstFree = reinterpret_cast<const Index&>(m_nodes[(int)m_firstFree]);

			return newNode;
		}

		hkArray<Node> m_nodes;
		Index m_firstFree;
	};

	template <int StorageKind, typename MetricT, typename CodecT>
	hkResult DynamicStorage<StorageKind, MetricT, CodecT>::reserveNodes(int numNodes)
	{
		if (numNodes)
		{
			hkResult reserved;
			const int firstNew = hkMath::max2(1, m_nodes.getSize());
			if (StorageKind) reserved = m_nodes.reserveExactly(m_nodes.getSize() + numNodes);
			else reserved = m_nodes.reserve(m_nodes.getSize() + numNodes + 1);
			if (reserved != HK_SUCCESS) return HK_FAILURE;

			const int prevSize = m_nodes.getSize();
			m_nodes.expandBy(m_nodes.getCapacity() - m_nodes.getSize());
			hkString::memSet(m_nodes.begin() + prevSize, 0, (m_nodes.getSize() - prevSize) * sizeof(Node));
			for (int i = firstNew, last = m_nodes.getSize() - 1; i <= last; ++i)
			{
				reinterpret_cast<Index&>(m_nodes[i]) = i < last ? Index(i + 1) : m_firstFree;
			}
			m_firstFree = firstNew;
		}
		return HK_SUCCESS;
	}

	// src: PDB 1.10.155 (class and members)
	template <typename CodecT>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CodecT> {};

	// src: PDB 1.10.155 (class and members)
	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong> {};

	// src: PDB 1.10.155 (class and members)
	template <typename StorageT>
	struct Tree : public StorageT
	{
		typedef typename StorageT::Node Node;
		typedef typename StorageT::Index Index;

		static void operator delete(void* p, hk_size_t nbytes)
		{
			if (p)
			{
				hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Tree));
			}
		}

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 7215 B with plain inline with 6432 bytes differing
		template <typename T>
		__forceinline Index insert(const hkAabb& aabb, T data)
		{
			Index newLeafIndex = this->allocateNode();
			Node* newLeaf = getNode(newLeafIndex);

			newLeaf->setChild(0, 0);
			newLeaf->setChild(1, (Index)data);
			newLeaf->setAabb(aabb);
			internalInsert(newLeafIndex, m_root);
			++m_numLeaves;

			return newLeafIndex;
		}

		void getDomain(hkAabb& aabbOut) const
		{
			if (m_root) getNode(m_root, false)->getAabb(aabbOut);
			else aabbOut.setEmpty();
		}

		hkResult rebuildSAH(int flags, int numBins, int bottomUpThreshold)
		{
			hkResult rebuildRes = rebuildBranchSAH(m_root, (flags & 1) ? true : false, numBins, bottomUpThreshold);
			if (rebuildRes != HK_SUCCESS) return HK_FAILURE;
			if (flags & 2) compactIndices();
			return HK_SUCCESS;
		}
		hkResult rebuildBranchSAH(Index branch, hkBool minimize, int numBins, int bottomUpThreshold);
		void rebuildGlobalSAH(int minBins, int maxBins, int step);
		void compactIndices();
		void attachBranch(const Tree& branch, Index node);
		void balance(int count, Index root);
		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8995 B with plain inline with 221 bytes differing
		__forceinline void collectLeaves(Index node, hkArray<Index>& indices) const
		{
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					const Index parent = node;
					for (node = getNode(node, false)->getChild(0); node; node = nextLeftNode(node, parent))
					{
						if (!getNode(node, false)->isInternal()) indices.pushBack(node);
					}
				}
				else
				{
					indices.pushBack(node);
				}
			}
		}

		const Node* getNode(Index node, bool useCache) const { return this->getNodesBuffer() + node; }
		Node* getNode(Index node) { return this->getNodesBuffer() + node; }
		Index getIndex(const Node* node) const { return (Index)(node - this->getNodesBuffer()); }

		int getLevel(Index node) const
		{
			int level = 0;
			while (getNode(node, false)->getParent())
			{
				++level;
				node = getNode(node, false)->getParent();
			}
			return level;
		}

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8466 B with plain inline with 7097 bytes differing
		__forceinline int getHeight(Index node) const
		{
			int maxHeight = 0;
			if (node)
			{
				const int baseLevel = getLevel(node);
				if (getNode(node, false)->isInternal())
				{
					const Index parent = node;
					for (node = getNode(node, false)->getChild(0); node; node = nextLeftNode(node, parent))
					{
						if (!getNode(node, false)->isInternal())
						{
							maxHeight = hkMath::max2(maxHeight, getLevel(node) - baseLevel);
						}
					}
				}
				else
				{
					maxHeight = hkMath::max2(maxHeight, getLevel(node) - baseLevel);
				}
			}
			return maxHeight;
		}

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8831 B with plain inline with 819 bytes differing
		__forceinline int countLeaves(Index node) const
		{
			int count = 0;
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					const Index parent = node;
					for (node = getNode(node, false)->getChild(0); node; node = nextLeftNode(node, parent))
					{
						count += getNode(node, false)->isInternal() ? 0 : 1;
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		Index getRoot() const { return m_root; }

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8726 B with plain inline with 7223 bytes differing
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

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8906 B with plain inline with 1692 bytes differing
		__forceinline Index nextRightNode(Index node, Index root) const
		{
			if (node)
			{
				Index parent = getNode(node, false)->getParent();
				while (parent != root && internalIndex(parent, node))
				{
					node = parent;
					parent = getNode(node, false)->getParent();
				}
				Index rightNode = parent ? getNode(parent, false)->getChild(1) : node;
				if (parent != root || rightNode != node)
				{
					return rightNode;
				}
			}
			return 0;
		}

		int internalIndex(Index node, Index child) const
		{
			return getNode(node, false)->getChild(1) == child ? 1 : 0;
		}

	protected:

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 7555 B with plain inline with 5912 bytes differing
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb)
		{
			if (insertionPoint)
			{
				Node* newParent = getNode(this->allocateNode());
				Node* sibling = getNode(insertionPoint);
				if (sibling->isInternal())
				{
					typename StorageT::MetricData metric; this->metricInitialize(leafAabb, metric);
					do
					{
						Node* children[2] = { getNode(sibling->getChild(0)), getNode(sibling->getChild(1)) };
						sibling->include(leafAabb);
						sibling = children[this->metricSelect(metric, children[0], children[1])];
					}
					while (sibling->isInternal());
				}

				Index newParentIndex = getIndex(newParent);
				if (sibling->getParent())
				{
					replaceChild(sibling->getParent(), getIndex(sibling), newParentIndex);
				}
				else
				{
					m_root = newParentIndex;
				}
				newParent->setParent(sibling->getParent());
				newParent->setChild(0, getIndex(sibling));
				newParent->setChild(1, leafIndex);
				sibling->setParent(newParentIndex);
				getNode(leafIndex)->setParent(newParentIndex);
				hkAabb aabb; sibling->getAabb(aabb);
				newParent->merge(aabb, leafAabb);
			}
			else
			{
				m_root = leafIndex;
				getNode(leafIndex)->setParent(0);
			}
		}

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 7427 B with plain inline with 5788 bytes differing
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint)
		{
			hkAabb leafAabb; getNode(leafIndex)->getAabb(leafAabb);
			internalInsert(leafIndex, insertionPoint, leafAabb);
		}

		void replaceChild(Index node, Index child, Index newChild)
		{
			getNode(node)->setChild(internalIndex(node, child), newChild);
		}

	public:

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};
}

namespace hkcdStaticTree
{
	// src: PDB 1.10.155 (class and members)
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	// src: PDB 1.10.155 (class and members)
	struct Codec3Axis4 : public Codec3Axis
	{
		hkUint8 m_data;
	};

	// src: PDB 1.10.155 (class and members)
	struct Codec3Axis5 : public Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename CodecT>
	struct DynamicStorage
	{
		hkArray<CodecT> m_nodes;
	};

	// src: PDB 1.10.155 (class and members)
	struct DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};

	// src: PDB 1.10.155 (class and members)
	struct DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	// src: PDB 1.10.155 (class and members)
	template <typename StorageT>
	struct Tree : public StorageT
	{
		hkAabb m_domain;
	};
}

// src: PDB 1.10.155 (class and members)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// src: PDB 1.10.155 (class and members)
	enum CompressionMode { CM_GLOBAL = 0, CM_LOCAL_4 = 1, CM_LOCAL_2 = 2, CM_AUTO = 3 };

	// src: PDB 1.10.155 (class and members)
	struct Primitive
	{
		enum Type { INVALID = 0, TRIANGLE = 1, QUAD = 2, CUSTOM = 3 };

		static Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b) return CUSTOM;
				else return TRIANGLE;
			}
			else if (a == 0xDE && b == 0xAD && c == 0xDE && d == 0xAD)
			{
				return INVALID;
			}
			else
			{
				return QUAD;
			}
		}

		hkUint8 m_indices[4];
	};

	// src: PDB 1.10.155 (class and members)
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices { hkUint32 m_data; };
		struct Primitives { hkUint32 m_data; };
		struct DataRuns { hkUint32 m_data; };

		hkReal m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	// src: PDB 1.10.155 (class and members)
	struct BuildConfig
	{
		enum Vrp { VRP_EMBED_ADAPTIVE = 0, VRP_EMBED_GLOBAL = 1, VRP_EXTERN = 2 };
		enum Pbd { PBD_IGNORE = 0, PBD_MARK = 1, PBD_REMOVE = 2 };

		hkBool m_globalOptimizations;
		hkBool m_compactData;
		hkBool m_forceConvexQuads;
		hkBool m_preserveVertexOrder;
		hkBool m_vertexHasFlags;
		int m_balanceThreshold;
		Vrp m_vrp;
		Pbd m_pbd;
		int m_verbosity;
		hkBool m_weldVertices;
		hkReal m_weldTolerance;
		hkReal m_convexRadius;
		hkReal m_degenerateTolerance;
		hkReal m_maxCompressionError;
	};

	// src: PDB 1.10.155 (class and members)
	struct BuildMapping
	{
		hkArray<hkUint32> m_triangleIndexToKey;
		hkArray<hkUint32> m_customIndexToKey;
		hkArray<hkUint8> m_triangleVertexRotations;
	};

	// src: PDB 1.10.155 (class and members)
	struct BuildCustomInfos
	{
		BuildCustomInfos() : m_numVertices(0), m_customType(0), m_layerData(0), m_maxError(3.40282e+38f), m_compression(CM_LOCAL_4)
		{
			m_aabb.setEmpty();
		}

		hkAabb m_aabb;
		int m_numVertices;
		int m_customType;
		hkUint8 m_layerData;
		hkFixedInplaceArray<hkUint16, 3> m_tags;
		hkReal m_maxError;
		CompressionMode m_compression;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

// src: PDB 1.10.155 (class and members)
template <typename KeyT, typename SharedVertexT, int PrimitiveBits, int SectionBits>
struct hkcdStaticMeshTreeCommonConfig {};

// src: PDB 1.10.155 (class and members)
template <typename ConfigT, typename DataRunT>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	// src: PDB 1.10.155 (class and members)
	struct EdgeBase
	{
		EdgeBase() {}
		EdgeBase(int t, int s) : m_t(t), m_s(s) {}

		int t() const { return m_t; }
		int s(int i) const { return (int(m_s) + i) % 3; }
		int s() const { return m_s; }

		hkUint32 m_t : 30;
		hkUint32 m_s : 2;
	};

	// src: PDB 1.10.155 (class and members)
	struct HalfEdge
	{
		HalfEdge() {}
		HalfEdge(int a, int b, int t, int s) : m_va(hkMath::min2(a, b)), m_vb(hkMath::max2(a, b)), m_e(t, s) {}

		bool operator<(const HalfEdge& other) const { return compare(other) < 0; }
		bool operator==(const HalfEdge& other) const { return compare(other) == 0; }
		int compare(const HalfEdge& other) const
		{
			if (m_va < other.m_va) return -1;
			if (m_va > other.m_va) return 1;
			if (m_vb < other.m_vb) return -1;
			if (m_vb > other.m_vb) return 1;
			return 0;
		}

		int m_va;
		int m_vb;
		EdgeBase m_e;
	};

	// src: PDB 1.10.155 (class and members)
	struct Quad
	{
		Quad() {}

		hkBool32 operator<(const Quad& other) const { return m_value < other.m_value; }

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8563 B with plain inline with 6529 bytes differing
		template <typename ProviderT>
		__forceinline int index(const ProviderT& provider, int i) const
		{
			switch (i)
			{
				case 0: return provider.getIndex(m_edges[0].t(), m_edges[0].s(1));
				case 1: return provider.getIndex(m_edges[0].t(), m_edges[0].s(2));
				case 2: return provider.getIndex(m_edges[1].t(), m_edges[1].s(1));
				case 3: return provider.getIndex(m_edges[1].t(), m_edges[1].s(2));
			}
			return -1;
		}

		EdgeBase m_edges[2];
		hkReal m_value;
	};

	// src: PDB 1.10.155 (class and members)
	struct DynamicTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> {};

	// src: PDB 1.10.155 (class and members)
	struct SubTree
	{
		SubTree() {}
		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8824 B with plain inline with 817 bytes differing
		__forceinline SubTree(const DynamicTree& tree, hkUlong node, int layer)
			: m_node(node), m_layer(layer), m_numLeaves(tree.countLeaves(node)), m_numVertices(-1)
		{
		}

		hkUlong m_node;
		int m_layer;
		int m_numLeaves;
		int m_numVertices;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename ProviderT>
	struct BuildGeometryProvider : public hkGeometryUtils::IVertices
	{
		void overrideDomain(hkAabb& domain) const { m_provider.overrideDomain(domain); }
		virtual int getNumVertices() const { return m_provider.getNumVertices(); }
		int getNumTriangles() const { return m_provider.getNumTriangles(); }
		virtual void getVertex(int vi, hkVector4& vertexOut) const { m_provider.getVertex(vi, vertexOut); }
		void getIndices(int ti, int* indices) const
		{
			m_provider.getIndices(ti, indices);
			indices[0] = m_vMap[indices[0]];
			indices[1] = m_vMap[indices[1]];
			indices[2] = m_vMap[indices[2]];
		}
		hkUint8 getTriangleLayerData(int ti) const { return m_provider.getTriangleLayerData(ti); }
		template <typename T>
		void getTriangleData(int ti, T& data) const { m_provider.getTriangleData(ti, data); }
		int getNumCustomPrimitives() const { return m_provider.getNumCustomPrimitives(); }
		void getCustomPrimitiveInfos(int cpi, BuildCustomInfos& infos) const { m_provider.getCustomPrimitiveInfos(cpi, infos); }
		void getCustomPrimitiveVertex(int cpi, int vi, hkVector4& vertexOut) const { m_provider.getCustomPrimitiveVertex(cpi, vi, vertexOut); }
		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8909 B with plain inline with 6330 bytes differing
		__forceinline void getVertices(int ti, hkVector4* verticesOut) const
		{
			int i[3]; getIndices(ti, i);
			getVertex(i[0], verticesOut[0]);
			getVertex(i[1], verticesOut[1]);
			getVertex(i[2], verticesOut[2]);
		}
		// Q14: forced inline, kept for the carried copy of Quad::index and not for the target (8995 B, exact, either way); without it that copy is 112 B, the game's is 532 B
		__forceinline int getIndex(int ti, int vi) const { int i[3]; getIndices(ti, i); return i[vi]; }
		int isValid(int ti) const { return m_validTriangles.get(ti); }
		void clrValid(int ti) { m_validTriangles.clear(ti); }

		const ProviderT& m_provider;
		hkArray<int> m_vMap;
		hkBitField m_validTriangles;
	};

	struct Utilities
	{
		template <typename ProviderT>
		static bool buildStep12(const BuildConfig& config, ProviderT& provider, BuildMapping& mapping, hkArray<Quad>& quads, hkArray<SubTree>& roots, DynamicTree& masterTree);
	};

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<DataRunT> m_primitiveDataRuns;
};

struct hknpShapeInstance;

// src: PDB 1.10.155 (class and members)
class hknpCompressedMeshShapeCinfo
{
public:
	virtual ~hknpCompressedMeshShapeCinfo();
	virtual int getNumVertices() const = 0;
	virtual int getNumTriangles() const = 0;
	virtual void getVertex(int index, hkVector4& vertexOut) const = 0;
	virtual void getIndices(int index, int* indices) const = 0;
	virtual hkUint16 getTriangleShapeTag(int index) const;
	virtual int getNumConvexShapes() const = 0;
	virtual const hknpShapeInstance& getConvexShape(int index) const = 0;
	virtual hkUint16 getConvexShapeTag(int index) const;

	hkReal m_convexRadius;
	hkBool m_mergeCoplanarTriangles;
	hkReal m_mergeCoplanarTrianglesTolerance;
	hkBool m_flagInteriorTriangles;
	hkReal m_triangleDegeneracyTolerance;
	hkReal m_maxConvexShapeError;
	hkBool m_preserveVertexOrder;
	hkBool m_optimizeForSpeed;
	hkArray<hkUint32>* m_triangleIndexToShapeKeyMap;
	hkArray<hkUint8>* m_triangleIndexToVertexOrderMap;
};

// src: PDB 1.10.155 (class and members)
struct hknpCompressedMeshShapeTreeDataRunData
{
	hknpCompressedMeshShapeTreeDataRunData() {}
	hknpCompressedMeshShapeTreeDataRunData(hkUint16 data) : m_data(data) {}
	operator hkUint16() const { return m_data; }

	hkUint16 m_data;
};

// src: PDB 1.10.155 (class and members)
struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

namespace hknpCompressedMeshShapeInternals
{
	// src: PDB 1.10.155 (class and members)
	struct GeometryProvider
	{
		// src: PDB 1.10.155 (class and members)
		struct PrimitiveCache
		{
			hkAabb m_aabb;
			hkArray<hkVector4> m_vertices;
		};

		void overrideDomain(hkAabb& domain) const {}
		int getNumVertices() const { return m_cInfo.getNumVertices(); }
		int getNumTriangles() const { return m_cInfo.getNumTriangles(); }
		void getVertex(int vi, hkVector4& vertexOut) const { m_cInfo.getVertex(vi, vertexOut); }
		void getIndices(int ti, int* indices) const { m_cInfo.getIndices(ti, indices); }
		hkUint8 getTriangleLayerData(int ti) const { return 0; }
		void getTriangleData(int ti, hknpCompressedMeshShapeTreeDataRunData& data) const { data = m_cInfo.getTriangleShapeTag(ti); }
		int getNumCustomPrimitives() const { return m_cInfo.getNumConvexShapes(); }
		void getCustomPrimitiveInfos(int cpi, hkcdStaticMeshTreeBase::BuildCustomInfos& infos) const;
		void getCustomPrimitiveVertex(int cpi, int vi, hkVector4& vertexOut) const { vertexOut = m_primitiveCaches[cpi]->m_vertices[vi]; }

		const hknpCompressedMeshShapeCinfo& m_cInfo;
		hkArray<PrimitiveCache*> m_primitiveCaches;
	};
}

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> MeshTree;
typedef MeshTree::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> MeshProvider;

// src: PC_PDB_2019 0x14158c8a0
template <>
template <>
bool MeshTree::Utilities::buildStep12<MeshProvider>(const BuildConfig& config, MeshProvider& provider, BuildMapping& mapping, hkArray<Quad>& quads, hkArray<SubTree>& roots, DynamicTree& masterTree)
{
	const int numTriangles = provider.getNumTriangles();

	mapping.m_triangleIndexToKey.clearAndDeallocate();
	mapping.m_triangleVertexRotations.clearAndDeallocate();
	mapping.m_customIndexToKey.clearAndDeallocate();
	mapping.m_triangleIndexToKey.setSize(numTriangles, hkUint32(-1));
	mapping.m_customIndexToKey.setSize(provider.getNumCustomPrimitives(), hkUint32(-1));
	mapping.m_triangleVertexRotations.setSize(numTriangles, 0);

	// Weld the vertices.
	if (config.m_weldVertices)
	{
		hkGeometryUtils::weldVerticesVirtual(&provider, provider.m_vMap, config.m_weldTolerance);
	}

	// Drop the degenerated triangles.
	int numDegeneratedTriangles = 0;
	if (config.m_degenerateTolerance >= 0)
	{
		hkSimdReal tolerance; tolerance.setFromFloat(config.m_degenerateTolerance);

		for (int i = 0; i < numTriangles; ++i)
		{
			if (provider.isValid(i))
			{
				int indices[3]; provider.getIndices(i, indices);
				const bool hasArea = Primitive::getType(indices[0], indices[1], indices[2], indices[2]) == Primitive::TRIANGLE;
				hkVector4 vertices[3]; provider.getVertices(i, vertices);
				if (!hasArea || hkcdTriangleUtil::isDegenerate(vertices[0], vertices[1], vertices[2], tolerance))
				{
					numDegeneratedTriangles++;
					provider.clrValid(i);
				}
			}
		}
	}

	if ((config.m_verbosity & 1) && numDegeneratedTriangles)
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, sizeof(reportBuf));
		ostr << "Found " << numDegeneratedTriangles << " degenerated triangles in the input geometry, removing them.";
		hkError::messageReport(0, reportBuf, 0, 0);
	}

	// Pair the triangles that share an edge into quads.
	hkBitField quadTriangles(numTriangles, hkBitFieldValue::ZERO);
	{
		hkArray<HalfEdge> edges; edges.reserve(numTriangles * 3);
		for (int i = 0; i < numTriangles; ++i)
		{
			if (provider.isValid(i))
			{
				int indices[3];
				provider.getIndices(i, indices);
				edges.pushBackUnchecked(HalfEdge(indices[0], indices[1], i, 0));
				edges.pushBackUnchecked(HalfEdge(indices[1], indices[2], i, 1));
				edges.pushBackUnchecked(HalfEdge(indices[2], indices[0], i, 2));
			}
		}
		hkAlgorithm::quickSort(edges.begin(), edges.getSize());

		// Every pair of equal edges whose triangles carry the same data is a candidate.
		quads.reserve(numTriangles + 1);
		for (int ei = 0, ne = edges.getSize() - 1; ei < ne; ++ei)
		{
			const HalfEdge& edge = edges[ei];
			const int index0 = edge.m_e.t();
			hknpCompressedMeshShapeTreeDataRunData data0; provider.getTriangleData(index0, data0);
			const hkUint8 edgeLayer = provider.getTriangleLayerData(index0);
			int indices0[3]; provider.getIndices(index0, indices0);

			for (int nei = ei + 1; nei < ne && edge == edges[nei]; ++nei)
			{
				const HalfEdge& twin = edges[nei];
				const int index1 = twin.m_e.t();
				hknpCompressedMeshShapeTreeDataRunData twinData; provider.getTriangleData(index1, twinData);
				const hkUint8 twinLayer = provider.getTriangleLayerData(index1);
				if (data0 == twinData && edgeLayer == twinLayer)
				{
					int indices1[3]; provider.getIndices(index1, indices1);
					const int qv[4] = { indices0[edge.m_e.s(2)], indices0[edge.m_e.s()], indices1[twin.m_e.s(2)], indices1[twin.m_e.s()] };
					if (qv[1] == indices1[twin.m_e.s(1)] && qv[3] == indices0[edge.m_e.s(1)] && qv[0] != qv[2])
					{
						int quadEdges[2] = { ei, nei };
						bool makeQuad = true;
						if (config.m_forceConvexQuads)
						{
							hkVector4 vertices[4];
							provider.getVertex(qv[1], vertices[0]);
							provider.getVertex(qv[3], vertices[1]);
							provider.getVertex(qv[0], vertices[2]);
							provider.getVertex(qv[2], vertices[3]);

							hkVector4 a; a.setSub(vertices[1], vertices[0]);
							hkVector4 b; b.setSub(vertices[2], vertices[0]);
							hkVector4 c; c.setSub(vertices[3], vertices[0]);
							vertices[0].setCross(a, b);
							makeQuad = vertices[0].dot<3>(c) > -hkSimdReal::getConstant<HK_QUADREAL_EPS>();
						}

						if (makeQuad && config.m_preserveVertexOrder)
						{
							if (edge.m_e.s() != 2 || twin.m_e.s() != 0)
							{
								if (twin.m_e.s() != 2 || edge.m_e.s() != 0)
								{
									makeQuad = false;
								}
								else
								{
									hkMath::swap(quadEdges[0], quadEdges[1]);
								}
							}
						}

						if (makeQuad)
						{
							hkVector4 verts0[3]; provider.getVertices(index0, verts0);
							hkVector4 verts1[3]; provider.getVertices(index1, verts1);
							hkAabb box0; box0.setFromTriangle(verts0[0], verts0[1], verts0[2]);
							hkAabb box1; box1.setFromTriangle(verts1[0], verts1[1], verts1[2]);
							const hkSimdReal sa0 = hkVector4UtilInternal::surfaceArea(box0);
							const hkSimdReal sa1 = hkVector4UtilInternal::surfaceArea(box1);
							hkAabb compoundAabb = box0; compoundAabb.includeAabb(box1);
							const hkSimdReal csa = hkVector4UtilInternal::surfaceArea(compoundAabb);
							Quad& q = quads.expandOne();
							q.m_edges[0] = edges[quadEdges[0]].m_e;
							q.m_edges[1] = edges[quadEdges[1]].m_e;
							q.m_value = ((csa - sa0) + (csa - sa1)).getReal();

							// The indices of a quad must not read as those of another primitive type.
							if (Primitive::getType(q.index(provider, 0), q.index(provider, 1), q.index(provider, 2), q.index(provider, 3)) != Primitive::QUAD)
							{
								quads.popBack();
							}
							else
							{
								break;
							}
						}
					}
				}
			}
		}

		// Keep the quads with the least empty space first, each triangle in one quad only.
		if (quads.getSize())
		{
			int numQuads = 0;
			hkAlgorithm::quickSort(quads.begin(), quads.getSize());
			for (int i = 0; i < quads.getSize(); ++i)
			{
				const Quad q = quads[i];
				const EdgeBase first = q.m_edges[0];
				const EdgeBase second = q.m_edges[1];
				if ((quadTriangles.get(first.t()) | quadTriangles.get(second.t())) == 0)
				{
					quads[numQuads++] = q;
					quadTriangles.set(first.t());
					quadTriangles.set(second.t());

					mapping.m_triangleVertexRotations[q.m_edges[0].t()] = hkcdStaticMeshTree_rotationsMap[q.m_edges[0].s()];
					mapping.m_triangleVertexRotations[q.m_edges[1].t()] = hkcdStaticMeshTree_rotationsMap[(q.m_edges[1].s() + 2) % 3];
				}
			}
			quads.setSize(numQuads);
		}
	}

	// One tree per layer; this mesh has one layer, whose tree is the master tree.
	hkPointerMap<int, int> layersMap;
	hkPointerMap<int, int> layersRevMap;
	hkLocalArray<DynamicTree*> layersTree(256);
	int numTrees = 1;
	layersTree.setSize(numTrees, 0);
	layersTree[0] = &masterTree;

	hkSimdReal convexRadius; convexRadius.load<1>(&config.m_convexRadius);
	int base = 0;
	masterTree.reserveLeaves(quads.getSize() + numTriangles);

	// Insert the quads.
	for (int i = 0; i < quads.getSize(); ++i)
	{
		hkAabb aabb; aabb.setEmpty();
		const int slot = layersMap.getWithDefault(provider.getTriangleLayerData(quads[i].m_edges[0].t()), 0);
		for (int j = 0; j < 4; ++j)
		{
			hkVector4 x; provider.getVertex(quads[i].index(provider, j), x);
			aabb.includePoint(x);
		}
		aabb.m_min.setSub(aabb.m_min, convexRadius);
		aabb.m_max.setAdd(aabb.m_max, convexRadius);

		layersTree[slot]->insert(aabb, hkUlong(base + i));
	}

	// Insert the triangles that are left.
	base += quads.getSize();
	for (int i = 0; i < numTriangles; ++i)
	{
		if (provider.isValid(i) && !quadTriangles.get(i))
		{
			hkVector4 vertices[3]; provider.getVertices(i, vertices);
			hkAabb aabb; aabb.setFromTriangle(vertices[0], vertices[1], vertices[2]);
			const int slot = layersMap.getWithDefault(provider.getTriangleLayerData(i), 0);
			aabb.m_min.setSub(aabb.m_min, convexRadius);
			aabb.m_max.setAdd(aabb.m_max, convexRadius);
			layersTree[slot]->insert(aabb, hkUlong(base + i));
		}
	}

	// Insert the custom primitives.
	base += numTriangles;
	for (int i = 0, ni = provider.getNumCustomPrimitives(); i < ni; ++i)
	{
		BuildCustomInfos bci; provider.getCustomPrimitiveInfos(i, bci);
		hkAabb aabb = bci.m_aabb;
		const int slot = layersMap.getWithDefault(bci.m_layerData, 0);
		if (aabb.isEmpty())
		{
			for (int j = 0; j < bci.m_numVertices; ++j)
			{
				hkVector4 x; provider.getCustomPrimitiveVertex(i, j, x);
				aabb.includePoint(x);
			}
			aabb.m_min.setSub(aabb.m_min, convexRadius);
			aabb.m_max.setAdd(aabb.m_max, convexRadius);
		}
		layersTree[slot]->insert(aabb, hkUlong(base + i));
	}

	// Optimize the tree of each layer.
	for (int treeIndex = 0; treeIndex < numTrees; ++treeIndex)
	{
		DynamicTree* tree = layersTree[treeIndex];

		if (config.m_globalOptimizations)
			tree->rebuildGlobalSAH(32, 128, 1);
		else
			tree->rebuildBranchSAH(tree->m_root, true, 32, 16);

		if (config.m_balanceThreshold > 0)
		{
			int currentHeight = tree->getHeight(tree->m_root);
			for (;;)
			{
				tree->balance(config.m_balanceThreshold, 0);
				const int balancedHeight = tree->getHeight(tree->m_root);
				if (balancedHeight < currentHeight)
				{
					currentHeight = balancedHeight;
				}
				else break;
			}
			tree->compactIndices();
		}

		if (numTrees > 1)
		{
			hkAabb layerBox; tree->getDomain(layerBox);
			masterTree.insert(layerBox, treeIndex);
		}
	}

	// Join the layers under the master tree. With one layer the compiler removes this part, but only after it has expanded
	// collectLeaves here, and that moves the registers of the code above.
	// Q14: kept for the bytes; 8995 B with it (exact), 8995 B with collectLeaves as plain inline, which is not expanded here, with 221 bytes differing.
	if (numTrees > 1)
	{
		hkArray<hkUlong> layerNodes; layerNodes.reserve(numTrees);
		masterTree.rebuildSAH(3, 32, 16);
		masterTree.collectLeaves(masterTree.getRoot(), layerNodes);
		for (int i = 0; i < layerNodes.getSize(); ++i)
		{
			const int treeIndex = (int)masterTree.getNode(layerNodes[i])->getData();
			masterTree.attachBranch(*layersTree[treeIndex], layerNodes[i]);
			delete layersTree[treeIndex];
			layersTree[treeIndex] = 0;
			roots.pushBack(SubTree(masterTree, layerNodes[i], layersRevMap.getWithDefault(treeIndex, -1)));
		}
	}
	else
	{
		roots.pushBack(SubTree(masterTree, masterTree.m_root, 0));
	}

	if (masterTree.m_numLeaves > 0)
	{
		hkAabb baseDomain; masterTree.getDomain(baseDomain);
		hkAabb widened = baseDomain; provider.overrideDomain(widened);
		masterTree.getNode(masterTree.getRoot())->setAabb(widened);
	}
	else
	{
		return false;
	}

	return true;
}
