// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpQueryFilterData.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpCollisionQuery.h"

// @f4 0x141602d80  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeUtil.cpp:171
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpExternMeshShapeUtil_getClosestPointsToConvex {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpShapeTagCodec;
struct hknpCollisionQueryDispatcherBase;
class hknpCollisionQueryCollector;
struct hknpShapeKeyMask;

// src: Havok 2014.1.0 SDK, hkLocalArray.h
// An array whose initial buffer comes from the thread's stack allocator.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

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

// src: PDB 1.10.155 (class, members m_flags to m_properties, and the virtual slots to calcAabb)
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 1 << 0
    };

    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    inline const hknpConvexShape* asConvexShape() const
    {
        return (m_flags & IS_CONVEX_SHAPE) ? reinterpret_cast<const hknpConvexShape*>(this) : 0;
    }

    hkUint16 m_flags;                   // 10
    hkUint8 m_numShapeKeyBits;          // 12
    hkUint8 m_dispatchType;             // 13
    hkReal m_convexRadius;              // 14
    hkUint64 m_userData;                // 18
    hkRefCountedProperties* m_properties;                 // 20
};


class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;       // 28
    void* m_mutationSignals[6];         // 30
};

namespace hkcdStaticTree
{
    struct Codec6
    {
        hkUint8 m_xyz[6];
    };

    class DynamicStorage6
    {
    public:
        typedef Codec6 Node;
        hkArray<Node> m_nodes;          // 00
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;              // 00
            int m_index;                // 20
        };

        hkAabb m_domain;                // 10
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
}

namespace hkcdTreeQueriesStacks
{
    template <int STACK_CAPACITY, typename TSlot>
    struct Dynamic
    {
        Dynamic() : m_stack(STACK_CAPACITY) {}
        // __forceinline: not in the shipped headers; the function differs on both unit flag sets without it (measured)
        __forceinline ~Dynamic() {}

        hkLocalArray<TSlot> m_stack;
    };
}

template <template <int, typename> class STACK, int STACK_CAPACITY, int STACK_FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename QUERY>
    static hkSimdFloat32 closest(const TREE& tree, const hkAabb& aabb, QUERY& query, const hkSimdFloat32& maxDistance);

    template <typename TREE, typename STACK_TYPE, typename QUERY>
    static void unary(const TREE& tree, STACK_TYPE& stack, QUERY& query);
};

struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;                 // 00
        hkVector4f m_hx;                 // 10
        hkVector4f m_ly;                 // 20
        hkVector4f m_hy;                 // 30
        hkVector4f m_lz;                 // 40
        hkVector4f m_hz;                 // 50
        hkUint32 m_data[4];             // 60
    };

    virtual void checkIntegrity() const;

    template <typename QUERY>
    void closestFromAabb(const hkAabb& aabb, const hkSimdFloat32& maxDistance, QUERY& query, unsigned int root) const;

    hkArray<Node, hkContainerHeapAllocator> m_nodes;   // 08
};

struct hknpExternMeshShapeData : public hkReferencedObject
{
    inline bool hasSimdTree() const
    {
        return m_simdTree.m_nodes[1].m_lx.lessEqual(m_simdTree.m_nodes[1].m_hx).anyIsSet() != 0;
    }

    hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;    // 10
    hkcdSimdTree m_simdTree;                            // 40
};

class hknpExternMeshShapeGeometry;

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    inline const hknpExternMeshShapeData* getBoundingVolumeData() const { return m_boundingVolumeData; }

    const hknpExternMeshShapeGeometry* m_geometry;      // 60
    const hknpExternMeshShapeData* m_boundingVolumeData; // 68
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 00
    const hknpShapeTagCodec* m_shapeTagCodec;               // 08
    hknpTriangleShape* m_queryTriangle;                     // 10
    hknpTriangleShape* m_targetTriangle;                    // 18
    unsigned int m_externallyAllocatedTriangles;            // 20
};


struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;           // 20
    hkReal m_maxDistance;               // 28
    const hknpBody* m_body;             // 30
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;             // 00
    const hknpShape* m_rootShape;       // 08
    const hknpShape* m_parentShape;     // 10
    hkUint64 m_shapeKeyPath;            // 18
    const hkTransformf* m_shapeToWorld;  // 20
    const hknpShapeKeyMask* m_shapeKeyMask; // 28
    hkReal m_shapeConvexRadius;         // 30
    hkUint32 m_shapeIsScaled;           // 34
    hkUint32 m_shapeScaleMode;          // 38
    hkVector4f m_shapeScale;             // 40
    hkVector4f m_shapeScaleOffset;       // 50
};


namespace hknpExternMeshShapeInternals
{
    struct GetClosestPointsToConvexQueryUnscaled
    {
        const hknpExternMeshShape* m_targetShape;           // 00
        hknpCollisionQueryContext* m_queryContext;          // 08
        const hknpClosestPointsQuery* m_query;              // 10
        const hknpConvexShape* m_queryShape;                // 18
        const hknpShapeQueryInfo* m_queryShapeInfo;         // 20
        const hknpShapeQueryInfo* m_targetShapeInfo;        // 28
        const hknpShapeTagCodec* m_shapeTagCodec;           // 30
        const hknpQueryFilterData* m_targetShapeFilterData; // 38
        hkTransformf m_queryToTarget;                        // 40
        bool m_queryAndTargetSwapped;                       // 80
        hknpCollisionQueryCollector* m_collector;           // 88
        bool m_queryIsPoint;                                // 90
    };

    struct GetClosestPointsToConvexQueryScaled : public GetClosestPointsToConvexQueryUnscaled
    {
        hkTransformf m_targetToWorldWithScale;               // a0
        hkAabb m_queryAabb;                                 // e0
        int m_selectResult;
    };
}

class hknpExternMeshShapeUtil
{
public:
    static void getClosestPointsToConvex(hknpCollisionQueryContext* queryContext, hknpClosestPointsQuery const& query,
        hknpShapeQueryInfo const& queryShapeInfo, hknpExternMeshShape const* targetShape,
        hknpQueryFilterData const& targetShapeFilterData, hknpShapeQueryInfo const& targetShapeInfo,
        hkTransformf const& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x141602d80
void hknpExternMeshShapeUtil::getClosestPointsToConvex(hknpCollisionQueryContext* queryContext, hknpClosestPointsQuery const& query,
    hknpShapeQueryInfo const& queryShapeInfo, hknpExternMeshShape const* targetShape,
    hknpQueryFilterData const& targetShapeFilterData, hknpShapeQueryInfo const& targetShapeInfo,
    hkTransformf const& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexQueryShape = query.m_shape->asConvexShape();
    const hknpExternMeshShapeData* bvData = targetShape->getBoundingVolumeData();

    if (!targetShapeInfo.m_shapeIsScaled)
    {
        // Compute the query AABB in target space.
        hkAabb localQueryAabb;
        {
            hkTransformf queryToTargetWithScale;
            const hkVector4f& scale = queryShapeInfo.m_shapeScale;
            queryToTargetWithScale.getColumn(0).setMul(scale.getComponent<0>(), queryToTarget.getColumn(0));
            queryToTargetWithScale.getColumn(1).setMul(scale.getComponent<1>(), queryToTarget.getColumn(1));
            queryToTargetWithScale.getColumn(2).setMul(scale.getComponent<2>(), queryToTarget.getColumn(2));
            queryToTargetWithScale.getColumn(3).setAdd(queryShapeInfo.m_shapeScaleOffset, queryToTarget.getColumn(3));
            query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
        }

        hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled emsQuery;
        emsQuery.m_queryContext = queryContext;
        emsQuery.m_query = &query;
        emsQuery.m_queryShape = convexQueryShape;
        emsQuery.m_queryShapeInfo = &queryShapeInfo;
        emsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
        emsQuery.m_targetShapeFilterData = &targetShapeFilterData;
        emsQuery.m_queryToTarget = queryToTarget;
        emsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
        emsQuery.m_collector = collector;
        emsQuery.m_targetShape = targetShape;
        emsQuery.m_targetShapeInfo = &targetShapeInfo;
        emsQuery.m_queryIsPoint = localQueryAabb.m_min.equal(localQueryAabb.m_max).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()
            && targetShape->m_convexRadius == 0.0f && query.m_shape->m_convexRadius == 0.0f;

        if (bvData->hasSimdTree())
        {
            bvData->m_simdTree.closestFromAabb(localQueryAabb, hkSimdFloat32::getConstant<HK_QUADREAL_MAX>(), emsQuery, 1);
        }
        else
        {
            hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(bvData->m_aabbTree, localQueryAabb, emsQuery,
                hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
        }
    }
    else
    {
        hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryScaled emsQuery;
        emsQuery.m_queryContext = queryContext;
        emsQuery.m_query = &query;
        emsQuery.m_queryShape = convexQueryShape;
        emsQuery.m_queryShapeInfo = &queryShapeInfo;
        emsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
        emsQuery.m_targetShapeFilterData = &targetShapeFilterData;
        emsQuery.m_queryToTarget = queryToTarget;
        emsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
        emsQuery.m_collector = collector;
        emsQuery.m_targetShape = targetShape;
        emsQuery.m_targetShapeInfo = &targetShapeInfo;
        emsQuery.m_queryIsPoint = false;

        // Compute the query AABB in world space.
        hkTransformf queryToWorldWithScale;
        {
            const hkTransformf& queryToWorld = *queryShapeInfo.m_shapeToWorld;
            const hkVector4f& scale = queryShapeInfo.m_shapeScale;
            queryToWorldWithScale.getColumn(0).setMul(scale.getComponent<0>(), queryToWorld.getColumn(0));
            queryToWorldWithScale.getColumn(1).setMul(scale.getComponent<1>(), queryToWorld.getColumn(1));
            queryToWorldWithScale.getColumn(2).setMul(scale.getComponent<2>(), queryToWorld.getColumn(2));
            queryToWorldWithScale.getColumn(3).setAdd(queryToWorld.getColumn(3), queryShapeInfo.m_shapeScaleOffset);
        }
        query.m_shape->calcAabb(queryToWorldWithScale, emsQuery.m_queryAabb);

        emsQuery.m_targetToWorldWithScale.getColumn(0).setMul(targetShapeInfo.m_shapeScale.getComponent<0>(), targetShapeInfo.m_shapeToWorld->getColumn(0));
        emsQuery.m_targetToWorldWithScale.getColumn(1).setMul(targetShapeInfo.m_shapeScale.getComponent<1>(), targetShapeInfo.m_shapeToWorld->getColumn(1));
        emsQuery.m_targetToWorldWithScale.getColumn(2).setMul(targetShapeInfo.m_shapeScale.getComponent<2>(), targetShapeInfo.m_shapeToWorld->getColumn(2));
        emsQuery.m_targetToWorldWithScale.getColumn(3).setAdd(targetShapeInfo.m_shapeToWorld->getColumn(3), targetShapeInfo.m_shapeScaleOffset);

        {
            hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> stack;
            hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(bvData->m_aabbTree, stack, emsQuery);
        }
    }
}
}   // namespace ns_hknpExternMeshShapeUtil_getClosestPointsToConvex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141606610  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1405
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdSimdTree_closestFromAabb_hknpExternMeshShapeInternals {
// src: PC_PDB_2019 0x141606610
#define HK_DISABLE_MATH_CONSTRUCTORS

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

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		unsigned int processLeaf(int leafKey, hkSimdFloat32& maxDistanceSquared);
	};
}

template <>
void hkcdSimdTree::closestFromAabb<hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled>(
	const hkAabb& aabb,
	const hkSimdFloat32& maxDistanceSquared,
	hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled& query,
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
				hkVector4f dx; dx.setSub(aabbT.m_lx, node.m_hx); dx.setMax(zero, dx);
				hkVector4f dx1; dx1.setSub(aabbT.m_hx, node.m_lx); dx.setMin(dx, dx1);
				dx.mul(dx);

				hkVector4f dy; dy.setSub(aabbT.m_ly, node.m_hy); dy.setMax(zero, dy);
				hkVector4f dy1; dy1.setSub(aabbT.m_hy, node.m_ly); dy.setMin(dy, dy1);
				dy.mul(dy);

				hkVector4f dz; dz.setSub(aabbT.m_lz, node.m_hz); dz.setMax(zero, dz);
				hkVector4f dz1; dz1.setSub(aabbT.m_hz, node.m_lz); dz.setMin(dz, dz1);
				dz.mul(dz);

				hkVector4f dist2; dist2.setAdd(dy, dx); dist2.add(dz);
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
}   // namespace ns_hkcdSimdTree_closestFromAabb_hknpExternMeshShapeInternals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
