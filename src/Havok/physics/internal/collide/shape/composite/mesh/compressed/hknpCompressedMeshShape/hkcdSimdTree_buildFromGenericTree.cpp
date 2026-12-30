// src: PC_PDB_2019 0x14158c070
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpCompressedMeshShape[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCompressedMeshShape
#include "hkPlanarPrelude.h"

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

	__forceinline void setEmpty()
	{
		m_lx = hkVector4f::getConstant<HK_QUADREAL_MAX>();
		m_ly = hkVector4f::getConstant<HK_QUADREAL_MAX>();
		m_lz = hkVector4f::getConstant<HK_QUADREAL_MAX>();
		m_hx = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
		m_hy = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
		m_hz = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
	}

	__forceinline void setAabb(int i, const hkAabb& aabb)
	{
		m_lx.setComponent(i, aabb.m_min.getComponent<0>());
		m_hx.setComponent(i, aabb.m_max.getComponent<0>());
		m_ly.setComponent(i, aabb.m_min.getComponent<1>());
		m_hy.setComponent(i, aabb.m_max.getComponent<1>());
		m_lz.setComponent(i, aabb.m_min.getComponent<2>());
		m_hz.setComponent(i, aabb.m_max.getComponent<2>());
	}
};

struct hkcdSimdTree : hkBaseObject
{
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		__forceinline void clear()
		{
			setEmpty();
			m_data[3] = 0;
			m_data[2] = 0;
			m_data[1] = 0;
			m_data[0] = 0;
		}

		__forceinline void setChild(int i, const hkAabb& aabb, hkUint32 data)
		{
			setAabb(i, aabb);
			m_data[i] = data;
		}

		__forceinline void setChildData(int i, hkUint32 data)
		{
			m_data[i] = data;
		}
	};

	void clear();

	template <typename TREE>
	void buildFromGenericTree(const TREE& tree);

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		hkAabb m_aabb;
		T m_parent;
		T m_children[2];

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getData() const { return m_children[1]; }
	};

	typedef CodecRaw<hkUlong> CodecRawUlong;

	struct DynamicStoragePtr
	{
		hkArray<CodecRawUlong, hkContainerHeapAllocator> m_nodes;
		hkUlong m_firstFree;
	};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		struct NodeContext
		{
			hkAabb m_aabb;
			const CodecRawUlong* m_node;
			hkUlong m_index;

			__forceinline const CodecRawUlong* operator->() const { return m_node; }
		};

		int m_numLeaves;
		hkUlong m_root;

		__forceinline bool isEmpty() const { return m_root == 0; }

		__forceinline void initializeRootContext(NodeContext& ctx, bool) const
		{
			ctx.m_index = m_root;
			ctx.m_node = this->m_nodes.begin() + m_root;
			ctx.m_aabb = ctx.m_node->m_aabb;
		}

		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool) const
		{
			children[0].m_index = parent->m_children[0];
			children[0].m_node = this->m_nodes.begin() + children[0].m_index;
			children[0].m_aabb = children[0].m_node->m_aabb;
			children[1].m_index = parent->m_children[1];
			children[1].m_node = this->m_nodes.begin() + children[1].m_index;
			children[1].m_aabb = children[1].m_node->m_aabb;
		}
	};
}

namespace hkTrait
{
	template<> struct IsPodType<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext> : public TypeIsPod {};
}

template <>
void hkcdSimdTree::buildFromGenericTree<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> >(
	const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>& tree)
{
	typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> TREE;
	clear();
	if (!tree.isEmpty())
	{
		hkAabb emptyAabb;
		emptyAabb.setEmpty();
		hkInplaceArray<TREE::NodeContext, 32> contexts;
		hkInplaceArray<int, 32> parents;
		tree.initializeRootContext(contexts.expandOne(), false);
		parents.pushBack(-1);
		if (!contexts.back()->isInternal())
		{
			m_nodes[1].setChild(0, contexts.back().m_aabb, ((hkUint32)contexts.back()->getData() << 1) | 1);
		}
		else
		{
			m_nodes.popBack();
			do
			{
				const int parentCode = parents.back();
				parents.popBack();
				TREE::NodeContext nodeCtx = contexts.back();
				contexts.popBack();
				const int nodeIdx = m_nodes.getSize();
				Node* node = &m_nodes.expandOne();
				node->clear();
				if (parentCode != -1)
				{
					m_nodes[parentCode >> 8].setChildData(parentCode & 0xff, nodeIdx << 1);
				}
				TREE::NodeContext children[4];
				tree.fetchChildren(nodeCtx, children, false);
				int numChildren = 2;
				bool expanded = true;
				while (expanded && (numChildren << 1) <= 4)
				{
					int nextCount = 0;
					expanded = false;
					TREE::NodeContext nextChildren[4];
					for (int i = 0; i < numChildren; ++i)
					{
						if (children[i]->isInternal())
						{
							tree.fetchChildren(children[i], &nextChildren[nextCount], false);
							nextCount += 2;
							expanded = true;
						}
						else
						{
							nextChildren[nextCount++] = children[i];
						}
					}
					for (int i = 0; i < nextCount; ++i)
					{
						children[i] = nextChildren[i];
					}
					numChildren = nextCount;
				}
				bool swapped = true;
				while (swapped)
				{
					swapped = false;
					for (int i = 1; i < numChildren; ++i)
					{
						if (children[i - 1]->isInternal() && !children[i]->isInternal())
						{
							hkMath::swap(children[i - 1], children[i]);
							swapped = true;
						}
					}
				}
				for (int i = 0; i < numChildren; ++i)
				{
					if (children[i]->isInternal())
					{
						node->setChild(i, children[i].m_aabb, 0);
						contexts.pushBack(children[i]);
						parents.pushBack((nodeIdx << 8) | i);
					}
					else
					{
						node->setChild(i, children[i].m_aabb, (hkUint32)((children[i]->getData() << 1) | 1));
					}
				}
			} while (contexts.getSize() != 0);
		}
	}
}
