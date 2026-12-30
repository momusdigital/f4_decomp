// src: PC_PDB_2019 0x1415e6660
// hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32,hkUint64,11,21>,hknpCompressedMeshShapeTreeDataRun>
// ::Decoder::getPrimitiveAabb: AABB of a section primitive, read from the section tree node that holds it.
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

class hkcdStaticTree
{
public:
    // Private stand-in for the 4-byte node codec: 3 AABB bytes, then the data byte (bit 0 set: internal node;
    // clear: leaf whose primitive index is data >> 1).
    class Codec3Axis4
    {
    public:
        __forceinline hkBool32 isInternal() const { return m_data & 1; }
        __forceinline int getData() const { return m_data >> 1; }

        hkUint8 m_xyz[3];
        hkUint8 m_data;
    };

    class DynamicStorage4
    {
    public:
        hkArray<Codec3Axis4> m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        // Private stand-in: index of the leaf node that holds the given primitive, or -1.
        __forceinline int findLeafByValue(int primitiveIndex) const
        {
            for (int i = 0; i < this->m_nodes.getSize(); i++)
            {
                if (!this->m_nodes[i].isInternal() && primitiveIndex == this->m_nodes[i].getData())
                {
                    return i;
                }
            }
            return -1;
        }

        void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
    };
};

template <typename INDEX, typename KEY, int NUM_BITS_SECTION, int NUM_BITS_PRIMITIVE>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun;

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree
{
    // Private stand-in: four vertex indices; a primitive whose last three indices are equal is stored as a
    // single node whose index is the second one.
    struct Primitive
    {
        __forceinline void getIndices(int* v) const { v[0] = m_indices[0]; v[1] = m_indices[1]; v[2] = m_indices[2]; v[3] = m_indices[3]; }

        hkUint8 m_indices[4];
    };

    // Private stand-in: only the section tree (+0x48) and the primitives (+0x50) are read here.
    struct Decoder
    {
        void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const;

        hkUint8 m_pad0[0x48];
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>* m_tree;
        const Primitive* m_primitives;
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> hkcdStaticMeshTreeCms;

template <>
void hkcdStaticMeshTreeCms::Decoder::getPrimitiveAabb(int localIndex, hkAabb& aabbOut) const
{
    int v[4];
    m_primitives[localIndex].getIndices(v);
    if (v[3] == v[2] && v[2] == v[1])
    {
        m_tree->getNodeAabb(m_primitives[localIndex].m_indices[1], aabbOut);
        return;
    }
    m_tree->getNodeAabb(m_tree->findLeafByValue(localIndex), aabbOut);
}
