// Functions of Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1415737e0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1075
// Source: disassembly of 0x1415737e0 + library pdb_class (Tree<DynamicStoragePtr>, DynamicStoragePtr, DefaultDynamicStorage, DynamicStorage<0,AnisotropicMetric,CodecRawUlong>, CodecRaw<unsigned __int64>, CodecRawUlong, AnisotropicMetric) + shared hkPlanarPrelude.h (hkAabb, hkVector4, hkArray)

namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline Index getNext() const { return *reinterpret_cast<const Index*>(this); }

		__forceinline const hkAabb& getAabb() const { return m_aabb; }
		__forceinline void include(const hkAabb& a) { m_aabb.includeAabb(a); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUlong : public CodecRaw<unsigned __int64>
	{
	};

	struct AnisotropicMetric
	{
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int count);

		__forceinline Node& getNode(Index i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node& n) const { return (Index)(&n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			Index i = m_firstFree;
			m_firstFree = m_nodes[(int)i].getNext();
			return i;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

	protected:
		void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb);

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x1415737e0
	template <>
	void Tree<DynamicStoragePtr>::internalInsert(unsigned __int64 leafIndex, unsigned __int64 insertionPoint, const hkAabb& leafAabb)
	{
		if (insertionPoint)
		{
			Index newIndex = allocateNode();
			Node* sibling = &getNode(insertionPoint);
			Node& newParent = getNode(newIndex);
			if (sibling->isInternal())
			{
				hkVector4 leafCenter; leafAabb.getCenter2(leafCenter);
				hkVector4 leafExtents; leafAabb.getExtents(leafExtents);
				do
				{
					Node* children[2] = { &getNode(sibling->m_children[0]), &getNode(sibling->m_children[1]) };
					sibling->include(leafAabb);
					hkAabb a0 = children[0]->m_aabb;
					hkAabb a1 = children[1]->m_aabb;
					hkVector4 c0; a0.getCenter2(c0);
					hkVector4 e0; a0.getExtents(e0);
					hkVector4 c1; a1.getCenter2(c1);
					hkVector4 e1; a1.getExtents(e1);
					c0.setSub(c0, leafCenter);
					e0.setAdd(e0, leafExtents);
					c1.setSub(c1, leafCenter);
					e1.setAdd(e1, leafExtents);
					hkSimdReal metric[2];
					metric[0] = c0.dot<3>(c0) * e0.horizontalAdd<3>();
					metric[1] = c1.dot<3>(c1) * e1.horizontalAdd<3>();
					sibling = children[metric[0] > metric[1] ? 1 : 0];
				} while (sibling->isInternal());
			}
			Index newParentIndex = getIndex(newParent);
			Index parent = sibling->m_parent;
			if (parent)
			{
				getNode(parent).m_children[getNode(parent).m_children[1] == getIndex(*sibling)] = newParentIndex;
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent.m_parent = sibling->m_parent;
			newParent.m_children[0] = getIndex(*sibling);
			newParent.m_children[1] = leafIndex;
			sibling->m_parent = newParentIndex;
			getNode(leafIndex).m_parent = newParentIndex;
			const hkAabb aabb = sibling->m_aabb;
			newParent.m_aabb.setUnion(aabb, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			getNode(leafIndex).m_parent = 0;
		}
	}
}
