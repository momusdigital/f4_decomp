// Functions of Havok/animation/physicsbridge/ragdollutils/hknpRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"
#include "types/hkpConstraintData.h"

// @f4 0x1419c2eb0  Havok/animation/physicsbridge/ragdollutils/hknpRagdollUtils.cpp:180
namespace ns_hknpRagdollUtils_createSkeletonFromPhysicsSystem {
class hkLocalFrame;
class hknpShape;
struct hknpBodyCinfo {
    const hknpShape* m_shape;
    unsigned m_reservedBodyId, m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo, m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_spuFlags;
    hkLocalFrame* m_localFrame;
};

class hkpConstraintData;
struct hknpConstraintCinfo {
    const hkpConstraintData* m_constraintData;
    unsigned m_bodyA, m_bodyB;
    unsigned char m_flags;
};
struct hknpMaterial;
struct hknpMotionProperties;
struct hknpMotionCinfo;

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hkArray<hknpMaterial> m_materials;
    hkArray<hknpMotionProperties> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
};

struct hkaBone {
    hkStringPtr m_name;
    hkBool m_lockTranslation;
    hkaBone() : m_lockTranslation(false) {}
};

class hkaSkeleton : public hkReferencedObject {
public:
    __forceinline hkaSkeleton() {}
    virtual ~hkaSkeleton();
    virtual const hkClass* getClassType() const;
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    struct LocalFrameOnBone { hkLocalFrame* m_localFrame; short m_boneIndex; };
    struct Partition { hkStringPtr m_name; short m_startBoneIndex, m_numBones; };
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

namespace hknpRagdollUtils {
// src: symbol map
hkaSkeleton* createSkeletonFromPhysicsSystem(const hknpPhysicsSystemData* system) {
    hkaSkeleton* skeleton = new hkaSkeleton;
    for (int i = 0; i < system->m_constraintCinfos.getSize() + 1; ++i) {
        hkUint16 parent = i == 0 ? hkUint16(-1) : hkUint16(system->m_constraintCinfos[i-1].m_bodyB);
        skeleton->m_parentIndices.expandOne() = parent;
        const hknpBodyCinfo& body = system->m_bodyCinfos[i];
        hkQsTransformf worldToBone(hkQsTransformf::IDENTITY);
        worldToBone.m_rotation = body.m_orientation;
        worldToBone.m_translation = body.m_position;
        if (i == 0) {
            skeleton->m_referencePose.expandOne() = worldToBone;
        } else {
            const hknpBodyCinfo& parentBody = system->m_bodyCinfos[parent];
            hkQsTransformf worldToParent(hkQsTransformf::IDENTITY);
            worldToParent.m_rotation = parentBody.m_orientation;
            worldToParent.m_translation = parentBody.m_position;
            skeleton->m_referencePose.expandOne().setMulInverseMul(worldToParent, worldToBone);
        }
        hkaBone& bone = skeleton->m_bones.expandOne();
        bone.m_lockTranslation = (i != 0);
        bone.m_name = body.m_name;
    }
    skeleton->m_name = system->m_bodyCinfos[0].m_name;
    if (!skeleton->m_bones.getSize()) {
        skeleton->removeReference();
        skeleton = 0;
    }
    return skeleton;
}
}
}   // namespace ns_hknpRagdollUtils_createSkeletonFromPhysicsSystem

// @f4 0x1419c3930  Havok/animation/physicsbridge/ragdollutils/hknpRagdollUtils.cpp:333
namespace ns_hknpRagdollUtils_ConstraintTree_createConstraintTree {
struct hknpConstraintCinfo
{
    hkpConstraintData* m_constraintData;
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned char m_pad10[8];
};

struct hknpBodyCinfo;

// hkError::messageAssert
int hkError_messageWarning(int id, const char* description, const char* file, int line);

class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    hkArray<char> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<char> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
};

namespace hknpRagdollUtils
{
namespace
{
    struct ConstraintTreeNode
    {
        void* operator new(hk_size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(n)); }
        void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(ConstraintTreeNode)); }

        int m_bodyId;
        hkArray<int> m_constraintIds;
        ConstraintTreeNode* m_parent;
        hkArray<ConstraintTreeNode*> m_children;
    };

    struct ConstraintTree
    {
        static ConstraintTreeNode* createConstraintTree(const hknpPhysicsSystemData* system, hkArray<ConstraintTreeNode*>& treeStorage);
    };

    // src: PC_PDB_2019 0x1419c3930
    ConstraintTreeNode* ConstraintTree::createConstraintTree(const hknpPhysicsSystemData* system, hkArray<ConstraintTreeNode*>& treeStorage)
    {
        hkArray<int> bodyToNodes;
        bodyToNodes.setSize(system->m_bodyCinfos.getSize(), -1);

        for (int i = 0; i < system->m_constraintCinfos.getSize(); ++i)
        {
            const hknpConstraintCinfo& cinfo = system->m_constraintCinfos[i];

            const int parentId = cinfo.m_bodyB;
            if (parentId == 0x7fffffff)
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Invalid parent body id in constraint. Cannot use world-attached body in a ragdoll.";
                hkError_messageWarning(0xabbae849, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x15c);
                return 0;
            }
            ConstraintTreeNode* parentNode;
            if (bodyToNodes[parentId] == -1)
            {
                parentNode = new ConstraintTreeNode;
                parentNode->m_bodyId = parentId;
                parentNode->m_parent = 0;
                treeStorage.pushBack(parentNode);
                bodyToNodes[parentId] = treeStorage.getSize() - 1;
            }
            else
            {
                parentNode = treeStorage[bodyToNodes[parentId]];
            }

            const int childId = cinfo.m_bodyA;
            if (childId == 0x7fffffff)
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Invalid child body id in constraint.";
                hkError_messageWarning(0xabbae850, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x172);
                return 0;
            }
            ConstraintTreeNode* childNode;
            if (bodyToNodes[childId] == -1)
            {
                childNode = new ConstraintTreeNode;
                childNode->m_bodyId = childId;
                treeStorage.pushBack(childNode);
                bodyToNodes[childId] = treeStorage.getSize() - 1;
            }
            else
            {
                childNode = treeStorage[bodyToNodes[childId]];
            }

            childNode->m_parent = parentNode;
            parentNode->m_children.pushBack(childNode);
            parentNode->m_constraintIds.pushBack(i);
        }

        int first = 0; // Q14: initialised ahead of the empty check
        if (bodyToNodes.getSize() == 0)
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Empty constraint hierarchy in physics system.";
            hkError_messageWarning(0xabba5424, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x190);
            return 0;
        }

        for (; first < bodyToNodes.getSize(); ++first)
        {
            if (bodyToNodes[first] >= 0)
            {
                break;
            }
        }
        if (first >= bodyToNodes.getSize() || bodyToNodes[first] >= treeStorage.getSize())
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Invalid constraint hierarchy in physics system.";
            hkError_messageWarning(0xabba5425, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x19d);
            return 0;
        }

        ConstraintTreeNode* node = treeStorage[bodyToNodes[first]];
        hkArray<ConstraintTreeNode*> visitedNodes;
        while (node->m_parent)
        {
            node = node->m_parent;
            if (visitedNodes.indexOf(node) != -1)
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Cyclic constraint graph detected while searching for root node.";
                hkError_messageWarning(0xabba6582, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x1a8);
                return 0;
            }
            visitedNodes.pushBack(node);
        }
        return node;
    }
}

// keeps the internal-linkage target emitted
void* g_createConstraintTree = (void*)&ConstraintTree::createConstraintTree;
}
}   // namespace ns_hknpRagdollUtils_ConstraintTree_createConstraintTree

// @f4 0x1419c42b0  Havok/animation/animation/rig/hkaSkeleton.inl:19
namespace ns_hkaSkeleton_ctor_hknpRagdollUtils {
// src: PC_PDB_2019 0x1419c42b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)



struct hkArray_short_hkContainerHeapAllocator
{
    hkArray_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkaBone_hkContainerHeapAllocator
{
    hkArray_hkaBone_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkQsTransformf_hkContainerHeapAllocator
{
    hkArray_hkQsTransformf_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_float_hkContainerHeapAllocator
{
    hkArray_float_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkStringPtr_hkContainerHeapAllocator
{
    hkArray_hkStringPtr_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkaSkeleton_LocalFrameOnBone_hkContainer_7a27
{
    hkArray_hkaSkeleton_LocalFrameOnBone_hkContainer_7a27() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkaSkeleton_Partition_hkContainerHeapAll_6810
{
    hkArray_hkaSkeleton_Partition_hkContainerHeapAll_6810() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkaSkeleton();

    hkStringPtr m_name;   // 10
    hkArray_short_hkContainerHeapAllocator m_parentIndices;   // 18 hkArray<short,hkContainerHeapAllocator>
    hkArray_hkaBone_hkContainerHeapAllocator m_bones;   // 28 hkArray<hkaBone,hkContainerHeapAllocator>
    hkArray_hkQsTransformf_hkContainerHeapAllocator m_referencePose;   // 38 hkArray<hkQsTransformf,hkContainerHeapAllocator>
    hkArray_float_hkContainerHeapAllocator m_referenceFloats;   // 48 hkArray<float,hkContainerHeapAllocator>
    hkArray_hkStringPtr_hkContainerHeapAllocator m_floatSlots;   // 58 hkArray<hkStringPtr,hkContainerHeapAllocator>
    hkArray_hkaSkeleton_LocalFrameOnBone_hkContainer_7a27 m_localFrames;   // 68 hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator>
    hkArray_hkaSkeleton_Partition_hkContainerHeapAll_6810 m_partitions;   // 78 hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>
};

hkaSkeleton::hkaSkeleton()
    : m_name(), m_parentIndices(), m_bones(), m_referencePose(), m_referenceFloats(), m_floatSlots(), m_localFrames(), m_partitions()
{
}
}   // namespace ns_hkaSkeleton_ctor_hknpRagdollUtils

// @f4 0x1419c49d0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkaBone_hkContainerHeapAllocator_expandOne {
class hkBool
{
public:
    hkBool() : m_bool(0) {}

private:
    char m_bool;
};


class hkaBone
{
public:
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1419c49d0
template <>
hkaBone& hkArray<hkaBone, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkaBone));
    new (m_data + m_size) hkaBone;
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkaBone_hkContainerHeapAllocator_expandOne
