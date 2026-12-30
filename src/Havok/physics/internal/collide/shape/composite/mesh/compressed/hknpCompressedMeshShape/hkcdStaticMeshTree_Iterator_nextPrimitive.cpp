#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"
#include "shared/hknpCompressedMeshShapeTreeDataRunData.h"
extern int hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[4];   // per-type triangle counts (game data)

template<class T0, class T1> struct hkcdStaticMeshTree;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
struct hkcdStaticMeshTreeBase;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis4;
}
namespace hkcdStaticTree {
    struct Codec3Axis5;
}
namespace hkcdStaticTree {
    class DynamicStorage4;
}
namespace hkcdStaticTree {
    class DynamicStorage5;
}
struct hknpCompressedMeshShapeTreeDataRun;
namespace hkcdStaticTree {
    struct Codec3Axis
    {
        unsigned char m_xyz[3];
    };
}
namespace hkcdStaticTree {
    struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_data;
    };
}
namespace hkcdStaticTree {
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis4>
    {
        hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator> m_nodes;
    };
}
namespace hkcdStaticTree {
    class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>
    {
    public:
    };
}
namespace hkcdStaticTree {
    struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;
        unsigned char m_loData;
    };
}
namespace hkcdStaticTree {
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis5>
    {
        hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator> m_nodes;
    };
}
namespace hkcdStaticTree {
    class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>
    {
    public:
    };
}
namespace hkcdStaticTree {
    template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4
    {
    public:
        hkAabb m_domain;
    };
}
namespace hkcdStaticTree {
    template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
    {
    public:
        hkAabb m_domain;
    };
}
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct CodecParameters;
    struct Primitive;
    struct Section;
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct DataRuns;
        struct Primitives;
        struct SharedVertices;
        struct SharedVertices
        {
            unsigned int m_data;
            __forceinline unsigned int getFirstShared() const { return m_data >> 8; }
            __forceinline unsigned int getFirstLocal() const { return m_data & 0xff; }
        };
        struct Primitives
        {
            unsigned int m_data;
            __forceinline unsigned int getFirst() const { return m_data >> 8; }
            __forceinline unsigned int getCount() const { return m_data & 0xff; }
        };
        struct DataRuns
        {
            unsigned int m_data;
            __forceinline unsigned int getFirst() const { return m_data >> 8; }
        };
        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        hkcdStaticMeshTreeBase::Section::SharedVertices m_sharedVertices;
        hkcdStaticMeshTreeBase::Section::Primitives m_primitives;
        hkcdStaticMeshTreeBase::Section::DataRuns m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };
    struct Primitive
    {
        enum Type : __int64 { TYPE_NONE = 0, TYPE_A = 1, TYPE_B = 2, TYPE_C = 3 };
        unsigned char m_indices[4];
        __forceinline static Type getType(int i0, int i1, int i2, int i3)
        {
            if (i3 == i2) { return (i2 == i1) ? TYPE_C : TYPE_A; }
            if (i0 == 0xde && i1 == 0xad && i2 == 0xde && i3 == i1) { return TYPE_NONE; }
            return TYPE_B;
        }
        __forceinline Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }
        __forceinline int getNumTriangles() const { return hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[getType()]; }
    };
    template<class T0> struct PrimitiveDataRunBase
    {
        T0 m_value;
        unsigned char m_index;
        unsigned char m_count;
    };
    struct CodecParameters
    {
        hkVector4f m_origin;
        hkVector4f m_scale;
        __forceinline void load(const float* p)
        {
            m_origin.load<4, HK_IO_NATIVE_ALIGNED>(p);
            m_scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
            m_scale.zeroComponent<3>();
        }
    };
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;
    hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;
    hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;
};
template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>
{
};
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};
template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> : public hkcdStaticMeshTreeBase
{
    struct Decoder;
    struct Iterator;
    struct Decoder
    {
        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
        hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
        const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const unsigned int* m_packedVertices;
        const unsigned __int64* m_sharedVertices;
        const unsigned short* m_sharedVerticesIndex;
        const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
        int m_firstSharedIndex;
        int m_sectionIndex;
        int m_nodeSectionIndex;
        __forceinline int getPrimitiveTriangleCount(int primitiveIndex) const { return m_primitives[primitiveIndex].getNumTriangles(); }
        __forceinline void setSection(int sectionIndex)
        {
            if (sectionIndex == m_sectionIndex && m_nodeSectionIndex == sectionIndex) { return; }
            m_section = &m_mesh->m_sections[sectionIndex];
            m_sectionIndex = m_nodeSectionIndex = sectionIndex;
            const hkcdStaticMeshTreeBase::Section& section = *m_section;
            m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
            m_sharedVertices = m_mesh->m_sharedVertices.begin() + (section.m_page << 16);
            m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getFirstShared();
            m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getFirst();
            m_firstSharedIndex = section.m_sharedVertices.getFirstLocal();
            m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getFirst();
            m_packedParms.load(section.m_codecParms);
            m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
        }
    };
    struct Iterator : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder
    {
        enum Action { ACTION_END = 0, ACTION_TRIANGLE = 1, ACTION_PRIMITIVE = 2, ACTION_SECTION = 3 };
        Action nextTriangle()
        {
        if (++m_currentTriangle >= getPrimitiveTriangleCount(m_currentPrimitive))
        {
            m_currentTriangle = 0;
            if (++m_currentPrimitive >= (int)m_section->m_primitives.getCount())
            {
                ++m_currentSection;
                m_currentPrimitive = 0;
                if (m_currentSection >= m_mesh->m_sections.getSize())
                {
                    m_currentSection = -1;
                    m_valid = false;
                    return ACTION_END;
                }
                setSection(m_currentSection);
                return ACTION_SECTION;
            }
            return ACTION_PRIMITIVE;
        }
        return ACTION_TRIANGLE;
        }
        hkBool nextPrimitive();
        int m_currentSection;
        int m_currentPrimitive;
        int m_currentTriangle;
        hkBool m_valid;
    };
    hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;
    hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;
    hkArray<hknpCompressedMeshShapeTreeDataRun,hkContainerHeapAllocator> m_primitiveDataRuns;
};

hkBool hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Iterator::nextPrimitive()
{
    while (nextTriangle() == ACTION_TRIANGLE)
    {
        if (!m_valid) { return false; }
    }
    return true;
}
