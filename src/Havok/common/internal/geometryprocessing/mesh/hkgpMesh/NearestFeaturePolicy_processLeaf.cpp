// NearestFeaturePolicy::processLeaf (hkgpMesh.cpp): nearest-triangle query policy for the mesh's dynamic tree.
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "types/hkGeometryProcessing.h"


struct hkgpMeshBase
{
    struct Vertex
    {
        void* m_links[4];
        hkVector4f m_position;
    };

    struct Triangle
    {
        void* m_links[2];
        Vertex* m_vertices[3];

        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkVector4f position(int i) const { return m_vertices[i]->m_position; }
    };
};

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        hkAabb m_aabb;
        hkUint64 m_parent;
        hkUint64 m_children[2];

        __forceinline hkUint64 getData() const { return m_children[1]; }
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef CodecRawUlong Node;
        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUlong* m_node;
            hkUint64 m_index;
        };
    };
};

struct NearestFeaturePolicy
{
    hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf,
                         const hkVector4f& point, hkSimdFloat32& distanceSquared);

    __forceinline hkUint32 processLeaf(hkgpMeshBase::Triangle* t, const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        hkVector4f v[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
        hkVector4f projection, coordinates;
        const hkSimdFloat32 d2 = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], projection, &coordinates);
        if (d2 < distanceSquared)
        {
            distanceSquared = d2;
            m_normal = projection;
            m_coordinates = coordinates;
            m_nearestTriangle = t;
        }
        return 1;
    }

    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
};

// src: PC_PDB_2019 0x141974580
hkUint32 NearestFeaturePolicy::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf,
                                           const hkVector4f& point, hkSimdFloat32& distanceSquared)
{
    return processLeaf((hkgpMeshBase::Triangle*)leaf.m_node->getData(), point, distanceSquared);
}
