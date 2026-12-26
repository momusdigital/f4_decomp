// src/f4staging/f4blk_141790000_e_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14179e280
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14179e280 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 via hklayout); hkAabb::overlapsUpdateSmallestNonExtraHitAabb is the prelude/SDK one

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBroadPhase;
class hknpCollisionFilter;
struct hknpBodyIdPair;
class hknpWorld;
struct hknpCollisionQueryType { enum Enum { X }; };
struct hknpCollisionFlags;
class hknpHybridBroadPhaseUtils;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
    unsigned int disjoint(const hkAabb16& o) const
    {
        int z0 = m_max[2] - o.m_min[2];
        int z1 = o.m_max[2] - m_min[2];
        unsigned int maxAxy = *(const unsigned int*)&m_max[0] - *(const unsigned int*)&o.m_min[0];
        unsigned int maxBxy = *(const unsigned int*)&o.m_max[0] - *(const unsigned int*)&m_min[0];
        return (z0 | z1 | maxAxy | maxBxy) & 0x80008000;
    }
    void getKey(unsigned int& k) const { k = ((unsigned int)m_key1 << 16) | m_key; }
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;   // 0x0
    hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x4
    hkPadSpu<unsigned __int64> m_userData;   // 0x8
};
class hknpBroadPhase
{
public:
    struct AabbQuery;
    // havok/source/physics/physics/collide/broadphase/hknpbroadphase.h:44  (size 0x30)
    struct AabbQuery
    {
        hkAabb16 m_aabb16;   // 0x0
        const hknpCollisionFilter* m_collisionFilter;   // 0x10
        hknpQueryFilterData m_filterData;   // 0x18
        const hknpBody* m_bodies;   // 0x28
    };
    // virtual list not emitted: slot 1 (+0x8) holds _purecall, not a hknpBroadPhase member (folded code or pure virtual)
    virtual ~hknpBroadPhase();   // the vptr at 0 (declared only)
};
class hknpHybridBroadPhaseUtils
{
public:
    static void queryAabbWithNmp(hknpBroadPhase::AabbQuery const & query, hkAabb16 const & expandedAabb, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> const * tree, unsigned int rootIdx, hkAabb & nmpAabb, hkArray<hknpBodyId,hkContainerHeapAllocator> & hits) throw();   // the target
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;   // 0x10
    virtual int filterBodyPairs(hknpWorld const & world, hknpBodyIdPair* pairs, int numPairs) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layer) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpQueryFilterData const & filterData, hknpBody const & body) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId idA, hknpBodyId idB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool swapped, const void* a, const void* b) const = 0;
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
    hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
    enum SpuFlagsEnum {};   // enumerators are not in the PDB facts
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
};
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
    struct LeafData;
    struct Node;
    class NodeManager;
    // Havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.h:260  (size 0x20)
    class NodeManager
    {
    public:
        hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;   // 0x0
        hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;   // 0x10
    };
    hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;   // 0x0
    unsigned int m_rootNodeIdx;   // 0x20
    int m_numLeaves;   // 0x24
    int m_numObjects;   // 0x28
    hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;   // 0x30
    hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;   // 0x40
    int m_numObjPerLeaf;   // 0x50
};


struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node
{
    hkAabb16 m_volume;
    unsigned int m_children[2];   // 0x10
    int m_totalNumberOfLeafs;   // 0x18
    unsigned int pad;
    bool isLeaf() const { return m_children[1] == 0x7fffffff; }
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData
{
    int m_numAabbs;
    unsigned int m_age;
    unsigned char pad[8];
    hkAabb16 m_aabbs[31];
};


void hknpHybridBroadPhaseUtils::queryAabbWithNmp(hknpBroadPhase::AabbQuery const & query, hkAabb16 const & expandedAabb, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> const * tree, unsigned int rootIdx, hkAabb & nmpAabb, hkArray<hknpBodyId,hkContainerHeapAllocator> & hits) throw()
{
    typedef hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> Tree;
    hkAabb queryF;
    {
        hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&query.m_aabb16);
        hkIntVector zero; zero.setZero();
        hkIntVector iMi; iMi.setCombineHead16To32(zero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(zero, intAabb);
        iMi.convertS32ToF32(queryF.m_min);
        iMa.convertS32ToF32(queryF.m_max);
    }
    hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> leaves;
    if (tree->m_rootNodeIdx != 0x7fffffff)
    {
        hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> stack;
        unsigned int iIdx = rootIdx;
        for (;;)
        {
            const Tree::Node* node = &tree->m_nodeManager.m_nodes[(int)iIdx];
            if (!node->m_volume.disjoint(expandedAabb))
            {
                iIdx = node->m_children[1];
                if (iIdx != 0x7fffffff)
                {
                    unsigned int c0 = node->m_children[0];
                    stack.pushBack(c0);
                    continue;
                }
                leaves.pushBack(node->m_children[0]);
            }
            if (stack.isEmpty()) break;
            iIdx = stack.back();
            stack.popBack();
        }
    }
    for (int i = 0; i < leaves.getSize(); i++)
    {
        const Tree::LeafData& leafData = tree->m_leafDatas[(int)leaves[i]];
        const __int64 n = leafData.m_numAabbs;
        for (__int64 j = 0; j < n; j++)
        {
            const hkAabb16& aabb = leafData.m_aabbs[j];
            if (aabb.disjoint(expandedAabb)) continue;
            unsigned int bodyId;
            aabb.getKey(bodyId);
            if (query.m_collisionFilter)
            {
                if (!query.m_collisionFilter->isCollisionEnabled((hknpCollisionQueryType::Enum)5, query.m_filterData, query.m_bodies[bodyId])) continue;
            }
            if (!aabb.disjoint(query.m_aabb16))
            {
                hits.pushBack(hknpBodyId(bodyId));
            }
            else
            {
                hkAabb e;
                hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabb);
                hkIntVector zero; zero.setZero();
                hkIntVector iMi; iMi.setCombineHead16To32(zero, intAabb);
                hkIntVector iMa; iMa.setCombineTail16To32(zero, intAabb);
                iMi.convertS32ToF32(e.m_min);
                iMa.convertS32ToF32(e.m_max);
                queryF.overlapsUpdateSmallestNonExtraHitAabb(e, nmpAabb);
            }
        }
    }
}
}   // namespace f4m_14179e280
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
