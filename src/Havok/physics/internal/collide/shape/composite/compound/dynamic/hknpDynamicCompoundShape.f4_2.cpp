// Functions of Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpSparseCompactMap.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpCompositeShape.h"
#include "types/hknpShapeInstanceIdDiscriminant.h"
#include "types/hknpShapeSignals.h"

// @f4 0x1415223a0  Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:158



struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[30];
};

typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

template<class T, class Id, int BlockSize, class Operations>
class hkFreeListArray
{
public:
    hkArray<T> m_elements;
    hkInt32 uiUnknown10;  // meaning unknown
};


class hknpCompoundShape : public hknpCompositeShape
{
protected:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};

namespace hkcdDynamicTree
{
    struct Codec32
    {
        hkVector4f minimum;
        union
        {
            hkQuadFloat32 maximum;
            struct
            {
                hkReal fUnknown10;  // meaning unknown
                hkReal fUnknown14;  // meaning unknown
                hkReal fUnknown18;  // meaning unknown
                hkUint16 uiUnknown1C;  // meaning unknown
                hkUint16 uiUnknown1E;  // meaning unknown
            };
        };
    };

    struct DynamicStorage16
    {
        hkArray<Codec32> uiUnknown0;  // meaning unknown
        hkUint16 uiUnknown10;  // meaning unknown
    };

    template<class Storage>
    struct Tree : public Storage
    {
        hkUint32 m_numLeaves;
        hkUint32 m_path;
        hkUint16 m_root;

    struct NodeContext
    {
        hkAabb bounds;
        union
        {
            struct
            {
                const Codec32* node;
                hkUint16 index;
            };
            __m128 metadata;  // Q14: keep the node reference and index in one aligned load
        };
    };
    };
}

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>
{
};

struct hknpDynamicCompoundShapeData : public hkReferencedObject
{
    hknpDynamicCompoundShapeTree uiUnknown10;  // meaning unknown
};

class hknpDynamicCompoundShape : public hknpCompoundShape
{
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
public:
    virtual bool updateAabb();
};

// src: PC_PDB_2019 0x1415223a0
bool hknpDynamicCompoundShape::updateAabb()
{
    hknpDynamicCompoundShapeTree& tree = m_boundingVolumeData->uiUnknown10;
    hkAabb aabb;
    aabb.setEmpty();

    const hkUint16 root = tree.m_root;
    if (root)
    {
        hkInplaceArray<hknpDynamicCompoundShapeTree::NodeContext, 32> stack(1);
        hknpDynamicCompoundShapeTree::NodeContext& first = stack[0];
        first.index = root;
        first.node = &tree.uiUnknown0[root];
        hkVector4f maximum;
        maximum.m_quad = first.node->maximum;
        first.bounds.m_max.setXYZ_0(maximum);
        first.bounds.m_min = first.node->minimum;

        do
        {
            const hknpDynamicCompoundShapeTree::NodeContext current = *(stack.end() - 1);  // Q14: address the top entry before decrementing the size
            stack.popBack();
            const hkcdDynamicTree::Codec32* node =
                reinterpret_cast<const hkcdDynamicTree::Codec32*>(_mm_cvtsi128_si64(_mm_castps_si128(current.metadata)));  // Q14: preserve the packed entry load
            if (node->uiUnknown1C)
            {
                hknpDynamicCompoundShapeTree::NodeContext* next = stack.expandBy(2);

                next[0].index = node->uiUnknown1C;
                next[0].node = &tree.uiUnknown0[next[0].index];
                hkVector4f leftMaximum;
                leftMaximum.m_quad = next[0].node->maximum;
                next[0].bounds.m_max.setXYZ_0(leftMaximum);
                next[0].bounds.m_min = next[0].node->minimum;

                next[1].index = node->uiUnknown1E;
                next[1].node = &tree.uiUnknown0[next[1].index];
                hkVector4f rightMaximum;
                rightMaximum.m_quad = next[1].node->maximum;
                next[1].bounds.m_max.setXYZ_0(rightMaximum);
                next[1].bounds.m_min = next[1].node->minimum;
            }
            else
            {
                const hkInt16 instanceIndex = static_cast<hkInt16>(node->uiUnknown1E);
                const hkTransformf& transform = m_instances.m_elements[instanceIndex].m_transform;
                const hkUint32 flags = static_cast<hkUint32>(transform.getColumn<0>().getInt24W());
                const hkUint8 enabled = static_cast<hkUint8>(flags >> 6);  // Q14: preserve the flag test width
                if (enabled & 1)
                    aabb.includeAabb(current.bounds);
            }
        }
        while (!stack.isEmpty());

        if (aabb.isEmpty())
        {
            hkStringBuf warning;
            warning.printf("The compound shape at 0x%p has no enabled instances. Setting a dummy AABB.", this);
            hkAabb rootBounds;
            const hkUint16 currentRoot = tree.m_root;
            if (currentRoot)
            {
                const hkcdDynamicTree::Codec32& bounds = tree.uiUnknown0[currentRoot];
                hkVector4f maximum;  // Q14: load the packed maximum before unpacking its coordinates
                maximum.m_quad = bounds.maximum;
                rootBounds.m_max.setXYZ_0(maximum);
                rootBounds.m_min = bounds.minimum;
            }
            else
            {
                rootBounds.setEmpty();
            }
            hkVector4f center;
            rootBounds.getCenter(center);
            aabb.includePoint(center);
        }
    }
    else
    {
        hkStringBuf warning;
        warning.printf("The compound shape at 0x%p has no instances. Setting a dummy AABB.", this);
        aabb.includePoint(hkVector4f::getConstant<HK_QUADREAL_0>());
    }

    // Q14: compare the cached maximum before the minimum and store only on change.
    const hkVector4Comparison maxEqual = m_aabb.m_max.equal(aabb.m_max);
    const hkVector4Comparison minEqual = m_aabb.m_min.equal(aabb.m_min);
    hkVector4Comparison equal;
    equal.setAnd(maxEqual, minEqual);
    if (!equal.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
    {
        m_aabb = aabb;
        return true;
    }
    return false;
}
