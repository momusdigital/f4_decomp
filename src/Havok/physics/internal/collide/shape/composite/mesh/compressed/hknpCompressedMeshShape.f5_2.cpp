// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141597f70  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1405
// src: PC_PDB_2019 0x141597f70

extern "C" { extern const signed char hkcdSimdTreeUtils_Tables_g_orderingTable[64][4]; }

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
	enum
	{
		UNARY_STACK_SIZE = 256
	};

	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		template <int I>
		__forceinline hkUint32 getChildData() const { return m_data[I]; }

		__forceinline hkUint32 getChildData(int i) const { return m_data[i]; }
	};

	struct TransposedAabb : hkcdFourAabb
	{
		__forceinline TransposedAabb() {}
		__forceinline TransposedAabb(const hkAabb& aabb)
		{
			splat(aabb);
		}

		__forceinline void splat(const hkAabb& aabb)
		{
			m_lx.setBroadcast<0>(aabb.m_min);
			m_ly.setBroadcast<1>(aabb.m_min);
			m_lz.setBroadcast<2>(aabb.m_min);
			m_hx.setBroadcast<0>(aabb.m_max);
			m_hy.setBroadcast<1>(aabb.m_max);
			m_hz.setBroadcast<2>(aabb.m_max);
		}
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;

	template <typename QUERY>
	void closestFromAabb(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, QUERY& query, unsigned int root) const;
};

namespace hkcdSimdTreeUtils
{
	__forceinline int sortVector(const hkVector4f& v)
	{
		hkVector4f yzwx; yzwx.setPermutation<hkVectorPermutation::YZWX>(v);
		hkVector4f zwxy; zwxy.setPermutation<hkVectorPermutation::ZWXY>(v);
		hkVector4f wxyz; wxyz.setPermutation<hkVectorPermutation::WXYZ>(v);
		const int m0 = v.less(yzwx).getMask() & 7;
		const int m1 = v.less(zwxy).getMask() & 3;
		const int m2 = v.less(wxyz).getMask() & 1;
		return m0 | (m1 << 3) | (m2 << 5);
	}

	template <int A, int B>
	__forceinline unsigned int sortPushTwo(const hkVector4f& values, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		if (values(A) < values(B))
		{
			*stack++ = node->getChildData<B>();
			return node->getChildData<A>();
		}
		else
		{
			*stack++ = node->getChildData<A>();
			return node->getChildData<B>();
		}
	}

	template <int MASK>
	__forceinline unsigned int sortPushT(const hkVector4f& values, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		switch (MASK)
		{
		case 1: return node->getChildData<0>();
		case 2: return node->getChildData<1>();
		case 4: return node->getChildData<2>();
		case 8: return node->getChildData<3>();
		case 3: return sortPushTwo<0, 1>(values, stack, node);
		case 5: return sortPushTwo<0, 2>(values, stack, node);
		case 9: return sortPushTwo<0, 3>(values, stack, node);
		case 6: return sortPushTwo<1, 2>(values, stack, node);
		case 10: return sortPushTwo<1, 3>(values, stack, node);
		case 12: return sortPushTwo<2, 3>(values, stack, node);
		default:
			{
				const int order = sortVector(values);
				const signed char* indices = hkcdSimdTreeUtils_Tables_g_orderingTable[order];
				const int count = ((MASK & 1) ? 1 : 0) + ((MASK & 2) ? 1 : 0) + ((MASK & 4) ? 1 : 0) + ((MASK & 8) ? 1 : 0);
				if (count > 3) { *stack++ = node->getChildData(indices[3]); }
				if (count > 2) { *stack++ = node->getChildData(indices[2]); }
				if (count > 1) { *stack++ = node->getChildData(indices[1]); }
				return node->getChildData(indices[0]);
			}
		}
	}

	__forceinline unsigned int sortPush(const hkVector4f& values, int mask, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		switch (mask)
		{
		case 1: return sortPushT<1>(values, stack, node);
		case 2: return sortPushT<2>(values, stack, node);
		case 3: return sortPushT<3>(values, stack, node);
		case 4: return sortPushT<4>(values, stack, node);
		case 5: return sortPushT<5>(values, stack, node);
		case 6: return sortPushT<6>(values, stack, node);
		case 7: return sortPushT<7>(values, stack, node);
		case 8: return sortPushT<8>(values, stack, node);
		case 9: return sortPushT<9>(values, stack, node);
		case 10: return sortPushT<10>(values, stack, node);
		case 11: return sortPushT<11>(values, stack, node);
		case 12: return sortPushT<12>(values, stack, node);
		case 13: return sortPushT<13>(values, stack, node);
		case 14: return sortPushT<14>(values, stack, node);
		default: return sortPushT<15>(values, stack, node);
		}
	}
}

struct hkcdStaticMeshTreeBase_Section
{
	unsigned char _pad0[0x30];
	hkReal m_codecParms[6];           // +0x30 (offset[3], scale[3])
	hkUint32 m_firstPackedVertex;     // +0x48
	hkUint32 m_sharedVerticesData;    // +0x4c: low 8 = numPackedVertices, high 24 = sharedVerticesIndex offset
	hkUint32 m_primitivesData;        // +0x50: high 24 = primitives offset
	hkUint32 m_dataRunsData;          // +0x54: high 24 = dataRuns offset
	hkUint32 m_unused58;              // +0x58
	hkUint8 m_page;                   // +0x5c
	hkUint8 _pad5d[3];                // +0x5d..0x5f (sizeof == 0x60)
};

struct hkcdStaticMeshTreeBase_Tree
{
	unsigned char _pad0[0x40];
	hkArray<hkcdStaticMeshTreeBase_Section, hkContainerHeapAllocator> m_sections;      // +0x40
	hkArray<hkUint32, hkContainerHeapAllocator> m_primitives;                          // +0x50
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;                 // +0x60
	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;                      // +0x70
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;                      // +0x80
	hkArray<hkUint32, hkContainerHeapAllocator> m_dataRuns;                            // +0x90
};

struct hknpCollisionQueryCollector_Min
{
	unsigned char _pad0[0x10];
	hkSimdFloat32 m_earlyOutThreshold; // +0x10
};

namespace hknpCompressedMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryBase
	{
		unsigned char _pad0[0x20];
		hkVector4f m_offset;                                  // +0x20
		hkVector4f m_scale;                                   // +0x30
		const hkcdStaticMeshTreeBase_Tree* m_tree;            // +0x40
		const hkcdStaticMeshTreeBase_Section* m_section;      // +0x48
		const hkUint32* m_primitives;                         // +0x50
		const hkUint32* m_packedVertices;                     // +0x58
		const hkUint64* m_sharedVertices;                     // +0x60
		const hkUint16* m_sharedVerticesIndex;                // +0x68
		const hkUint32* m_dataRuns;                           // +0x70
		hkUint32 m_numPackedVertices;                         // +0x78
		int m_sectionIdx;                                     // +0x7c
		int m_cachedSectionIdx;                               // +0x80
		unsigned char _pad84[0x128 - 0x84];
		hknpCollisionQueryCollector_Min* m_collector;         // +0x128

		unsigned int processLeaf(int primIdx);

		__forceinline void setSection(int sectionIdx)
		{
			if (sectionIdx != m_sectionIdx || m_cachedSectionIdx != sectionIdx)
			{
				const hkcdStaticMeshTreeBase_Tree* tree = m_tree;
				m_section = &tree->m_sections[sectionIdx];
				m_cachedSectionIdx = sectionIdx;
				m_sectionIdx = sectionIdx;
				const hkcdStaticMeshTreeBase_Section* section = m_section;
				m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
				m_sharedVertices = &tree->m_sharedVertices[(int)((unsigned int)section->m_page << 16)];
				m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + ((hk_size_t)section->m_sharedVerticesData >> 8);
				m_dataRuns = tree->m_dataRuns.begin() + ((hk_size_t)section->m_dataRunsData >> 8);
				m_numPackedVertices = section->m_sharedVerticesData & 0xff;
				m_primitives = tree->m_primitives.begin() + ((hk_size_t)section->m_primitivesData >> 8);
				m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
				m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
				m_scale.zeroComponent<3>();
				m_sharedVerticesIndex = m_sharedVerticesIndex - (hk_size_t)(m_section->m_sharedVerticesData & 0xff);
			}
		}
	};

	struct GetClosestPointsToConvexQueryUnscaled : GetClosestPointsToConvexQueryBase
	{
		__forceinline unsigned int processLeaf(int leafKey, hkSimdFloat32& maxDistanceSquared)
		{
			int sectionIdx = (int)((unsigned int)leafKey >> 8);
			int primIdx = ((unsigned int)leafKey >> 1) & 0x7f;
			setSection(sectionIdx);
			unsigned int ret = GetClosestPointsToConvexQueryBase::processLeaf(primIdx);
			hkSimdFloat32 d;
			d.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistanceSquared = d * d;
			return ret;
		}
	};
}

template <>
void hkcdSimdTree::closestFromAabb<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled>(
	const hkAabb& aabb,
	const hkSimdFloat32& maxDistanceSquared,
	hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled& query,
	unsigned int root) const
{
	TransposedAabb aabbT(aabb);
	hkVector4f maxDist2;
	maxDist2.setAll(maxDistanceSquared);
	hkUint32 stack[UNARY_STACK_SIZE];
	stack[UNARY_STACK_SIZE - 1] = 0xcf213844u;
	hkUint32* top = stack;
	*top++ = root << 1;
	const hkVector4f zero = hkVector4f::getZero();
	do
	{
		hkUint32 cur = *--top;
		for (;;)
		{
			if (false == (cur & 1))
			{
				const Node& node = m_nodes[cur >> 1];
				hkVector4f dx, dy, dz;
				dx.setSub(aabbT.m_lx, node.m_hx); dx.setMax(zero, dx);
				hkVector4f dx1; dx1.setSub(aabbT.m_hx, node.m_lx); dx.setMin(dx, dx1);
				dy.setSub(aabbT.m_ly, node.m_hy); dy.setMax(zero, dy);
				hkVector4f dy1; dy1.setSub(aabbT.m_hy, node.m_ly); dy.setMin(dy, dy1);
				dz.setSub(aabbT.m_lz, node.m_hz); dz.setMax(zero, dz);
				hkVector4f dz1; dz1.setSub(aabbT.m_hz, node.m_lz); dz.setMin(dz, dz1);
				hkVector4f dist2; dist2.setMul(dx, dx); dist2.addMul(dy, dy); dist2.addMul(dz, dz);
				hkVector4fComparison valid = node.m_lx.lessEqual(node.m_hx);
				hkVector4fComparison hit; hit.setAnd(valid, dist2.lessEqual(maxDist2));
				const int mask = hit.getMask();
				if (mask)
				{
					cur = hkcdSimdTreeUtils::sortPush(dist2, mask, top, &node);
					continue;
				}
				break;
			}
			else
			{
				hkSimdFloat32 d = maxDist2.getComponent<0>();
				query.processLeaf((int)(cur >> 1), d);
				maxDist2.setAll(d);
				break;
			}
		}
	}
	while (top != stack);

	if (stack[UNARY_STACK_SIZE - 1] != 0xcf213844u)
	{
		do
		{
			char assertBuf[0x200];
			hkErrStream ostr(assertBuf, 0x200);
			ostr << "Stack overflow";
			if (hkError::messageError((int)0xca3f6c0f, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x5a9))
			{
				__debugbreak();
			}
		} while (0);
	}
}
