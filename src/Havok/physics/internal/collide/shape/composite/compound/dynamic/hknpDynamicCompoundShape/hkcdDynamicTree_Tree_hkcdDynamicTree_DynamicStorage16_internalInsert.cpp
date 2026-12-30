#include "f4_common.h"
#include "hkPlanarPrelude.h"

namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.m_min.setMin(a.m_min, b.m_min); m_aabb.m_max.setMax(a.m_max, b.m_max); }
		__forceinline hkBool32 isInternal() const { return hkBool32(m_children[0]); }
		__forceinline T getParent() const { return m_parent; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<hkUint32>
	{
	};

	struct CodecRawUlong : public CodecRaw<hkUlong>
	{
	};


	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_max.setXYZ_0(m_aabb.m_max); aabb.m_min = m_aabb.m_min; }
		__forceinline void include(const hkAabb& aabb)
		{
			hkVector4 mi; mi.setMin(aabb.m_min, m_aabb.m_min);
			hkVector4 ma; ma.setXYZ_0(m_aabb.m_max);
			ma.setMax(aabb.m_max, ma);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkVector4 mi; mi.setMin(a.m_min, b.m_min);
			hkVector4 ma; ma.setMax(a.m_max, b.m_max);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline hkBool32 isInternal() const { return getChild(0); }
		__forceinline Index getParent() const { return Index(m_aabb.m_min.getInt16W()); }
		__forceinline Index getChild(int i) const { return reinterpret_cast<const Index*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setParent(const Index& i) { m_aabb.m_min.setInt24W(i); }
		__forceinline void setChild(int i, const Index& c) { reinterpret_cast<Index*>(&m_aabb.m_max)[6 + i] = c; }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(MetricData& metricData, const hkAabb& aabb) const
		{
			aabb.getCenter2(metricData.m_center);
			aabb.getExtents(metricData.m_extent);
		}

		template <typename NODE>
		inline int metricSelect(const MetricData& metricData, const NODE* __restrict x, const NODE* __restrict y) const
		{
			hkAabb ax; x->getAabb(ax);
			hkAabb ay; y->getAabb(ay);
			hkVector4 cx; ax.getCenter2(cx); cx.sub(metricData.m_center);
			hkVector4 cy; ay.getCenter2(cy); cy.sub(metricData.m_center);
			hkVector4 ex; ax.getExtents(ex); ex.add(metricData.m_extent);
			hkVector4 ey; ay.getExtents(ey); ey.add(metricData.m_extent);
			return (cx.lengthSquared<3>() * ex.horizontalAdd<3>()).isGreater(cy.lengthSquared<3>() * ey.horizontalAdd<3>()) ? 1 : 0;
		}
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(const Index& i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node* n) const { return Index(n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const Index newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const Index*>(&m_nodes[m_firstFree]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

		__forceinline void replaceChild(Index parent, Index child, Index newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).getChild(1) == child, newChild);
		}
	protected:
		void internalInsert(Index leafIndex, Index insertionPoint);
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb)
		{
			if (insertionPoint)
			{
				Node* newParent = &this->getNode(this->allocateNode());
				Node* sibling = &this->getNode(insertionPoint);
				if (sibling->isInternal())
				{
					AnisotropicMetric::MetricData metric; this->metricInitialize(metric, leafAabb);
					do
					{
						Node* children[2] = { &this->getNode(sibling->getChild(0)), &this->getNode(sibling->getChild(1)) };
						sibling->include(leafAabb);
						sibling = children[this->metricSelect(metric, children[0], children[1])];
					} while (sibling->isInternal());
				}
				const Index newParentIndex = this->getIndex(newParent);
				if (sibling->getParent())
				{
					replaceChild(sibling->getParent(), this->getIndex(sibling), newParentIndex);
				}
				else
				{
					m_root = newParentIndex;
				}
				newParent->setParent(sibling->getParent());
				newParent->setChild(0, this->getIndex(sibling));
				newParent->setChild(1, leafIndex);
				sibling->setParent(newParentIndex);
				this->getNode(leafIndex).setParent(newParentIndex);
				hkAabb aabb; sibling->getAabb(aabb);
				newParent->merge(aabb, leafAabb);
			}
			else
			{
				m_root = leafIndex;
				this->getNode(leafIndex).setParent(0);
			}
		}

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x14153d410
	template <>
	void Tree<DynamicStorage16>::internalInsert(Index leafIndex, Index insertionPoint)
	{
		hkAabb leafAabb; this->getNode(leafIndex).getAabb(leafAabb);
		internalInsert(leafIndex, insertionPoint, leafAabb);
	}
}
