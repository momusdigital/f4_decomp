#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "shared/hknpCompressedMeshShapeTreeDataRunData.h"

// src: PDB 1.10.155 (classes, members and layouts)
namespace hkcdStaticTree
{
    // src: PDB 1.10.155 (class and layout)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];
    };

    // src: PDB 1.10.155 (class and layout)
    struct Codec3Axis4 : public Codec3Axis
    {
        unsigned char m_data;
    };

    // src: PDB 1.10.155 (class and layout)
    struct Codec3Axis5 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned char m_loData;
    };

    // src: PDB 1.10.155 (class and layout)
    template <typename CODEC>
    class DynamicStorage
    {
    public:
        typedef CODEC Node;

        hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
    };

    // src: PDB 1.10.155 (class and layout)
    class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
    {
    };

    // src: PDB 1.10.155 (class and layout)
    class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
    {
    };

    // src: PDB 1.10.155 (class and layout)
    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : public Slot
        {
            const Codec3Axis5* m_node;
        };

        hkAabb m_domain;
    };
}

// src: PDB 1.10.155 (class, members, bases and layouts)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        unsigned char m_indices[4];
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct SharedVertices
        {
            unsigned int getFirstShared() const { return m_data >> 8; }
            unsigned int getFirstLocal() const { return (unsigned char)m_data; }

            unsigned int m_data;
        };

        struct Primitives
        {
            unsigned int getFirst() const { return m_data >> 8; }

            unsigned int m_data;
        };

        struct DataRuns
        {
            unsigned int getFirst() const { return m_data >> 8; }

            unsigned int m_data;
        };

        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        SharedVertices m_sharedVertices;
        Primitives m_primitives;
        DataRuns m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };

    template <typename VALUETYPE>
    struct PrimitiveDataRunBase
    {
        VALUETYPE m_value;
        unsigned char m_index;
        unsigned char m_count;
    };

    struct CodecParameters
    {
        void load(const float* const data)
        {
            m_origin.load<4, HK_IO_BYTE_ALIGNED>(data);
            m_scale.load<3, HK_IO_BYTE_ALIGNED>(data + 3);
            m_scale.zeroComponent<3>();
        }

        hkVector4f m_origin;
        hkVector4f m_scale;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    unsigned char unknown03c[4];
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
    hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;
};


// src: PDB 1.10.155 (class, base and layout)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};

// src: PDB 1.10.155 (class and layout)
template <typename KEYTYPE, typename PLAYER, int NUMBITS0, int NUMBITS1>
struct hkcdStaticMeshTreeCommonConfig
{
};

// src: PDB 1.10.155 (classes, bases, members and layouts)
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct Decoder
    {
        // force-inlined: plain inline DIFFERS (measured); the SDK header declaring it is not shipped
        __forceinline void setSection(int section, bool requireSectionTree)
        {
            if (section != m_sectionIndex || (requireSectionTree && m_nodeSectionIndex != section))
            {
                m_section = &m_mesh->m_sections[section];
                m_nodeSectionIndex = section;
                m_sectionIndex = section;
                m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
                m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
                m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
                m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
                m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
                m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
                m_packedParms.load(m_section->m_codecParms);
                m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
            }
        }

        // force-inlined: plain inline DIFFERS (measured); the SDK header declaring it is not shipped
        __forceinline void setSection(const hkcdStaticMeshTreeBase::Section*& section)
        {
            setSection((int)(section - m_mesh->m_sections.begin()), true);
        }

        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
        hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
        const hkcdStaticMeshTree<CONFIG, DATARUN>* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const unsigned int* m_packedVertices;
        const unsigned __int64* m_sharedVertices;
        const unsigned short* m_sharedVerticesIndex;
        const DATARUN* m_primitiveDataRuns;
        int m_firstSharedIndex;
        int m_sectionIndex;
        int m_nodeSectionIndex;
        unsigned char unknown084[12];
    };

    struct BaseBinaryQuery
    {
        unsigned int enterSubTrees(const hkcdStaticMeshTree<CONFIG, DATARUN>& meshA, const hkcdStaticMeshTreeBase::Section*& sectionA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&, const hkcdStaticMeshTree<CONFIG, DATARUN>& meshB, const hkcdStaticMeshTreeBase::Section*& sectionB, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&);

        Decoder m_decoders[2];
    };

    hkArray<unsigned int, hkContainerHeapAllocator> m_packedVertices;
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_sharedVertices;
    hkArray<DATARUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PC_PDB_2019 0x1415e4290
template <>
unsigned int hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery::enterSubTrees(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>& meshA, const hkcdStaticMeshTreeBase::Section*& sectionA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&, const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>& meshB, const hkcdStaticMeshTreeBase::Section*& sectionB, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&)
{
    (void)meshA;
    (void)meshB;
    m_decoders[0].setSection(sectionA);
    m_decoders[1].setSection(sectionB);
    return 1;
}
