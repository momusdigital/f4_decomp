// src: layouts from the PDB facts (PC_PDB_2019 via Geiger-1 hklayout 0x1415e9160); the member bodies are written from the game listing and the PDB inline/line records (hkcdstaticmeshtree.inl:627-643, .h:146-188). No SDK source exists for hkcdStaticMeshTree.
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
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:178  (size 0x4)
    struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_data;   // 0x3
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis4>
    {
        hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:81  (size 0x10)
    class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:212  (size 0x5)
    struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned char m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis5>
    {
        hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:91  (size 0x10)
    class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4
    {
    public:
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
    {
    public:
        hkAabb m_domain;   // 0x10
    };
}
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:40  (size 0x70)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct CodecParameters;
    struct Primitive;
    struct Section;
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:122  (size 0x60)
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct DataRuns;
        struct Primitives;
        struct SharedVertices;
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:146  (size 0x4)
        struct SharedVertices
        {
            unsigned int m_data;   // 0x0
            __forceinline unsigned int getFirstShared() const { return m_data >> 8; }
            __forceinline unsigned int getFirstLocal() const { return m_data & 0xff; }
        };
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:149  (size 0x4)
        struct Primitives
        {
            unsigned int m_data;   // 0x0
            __forceinline unsigned int getFirst() const { return m_data >> 8; }
            __forceinline unsigned int getCount() const { return m_data & 0xff; }
        };
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:152  (size 0x4)
        struct DataRuns
        {
            unsigned int m_data;   // 0x0
            __forceinline unsigned int getFirst() const { return m_data >> 8; }
        };
        float m_codecParms[6];   // 0x30
        unsigned int m_firstPackedVertex;   // 0x48
        hkcdStaticMeshTreeBase::Section::SharedVertices m_sharedVertices;   // 0x4c
        hkcdStaticMeshTreeBase::Section::Primitives m_primitives;   // 0x50
        hkcdStaticMeshTreeBase::Section::DataRuns m_dataRuns;   // 0x54
        unsigned char m_numPackedVertices;   // 0x58
        unsigned char m_numSharedIndices;   // 0x59
        unsigned short m_leafIndex;   // 0x5a
        unsigned char m_page;   // 0x5c
        unsigned char m_flags;   // 0x5d
        unsigned char m_layerData;   // 0x5e
        unsigned char m_unusedData;   // 0x5f
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:181  (size 0x4)
    struct Primitive
    {
        enum Type { TYPE_NONE = 0, TYPE_A = 1, TYPE_B = 2, TYPE_C = 3 };   // enumerators are not in the PDB facts
        unsigned char m_indices[4];   // 0x0
        __forceinline static Type getType(int i0, int i1, int i2, int i3)
        {
            if (i3 == i2) { return (i2 == i1) ? TYPE_C : TYPE_A; }
            if (i0 == 0xde && i1 == 0xad && i2 == 0xde && i3 == i1) { return TYPE_NONE; }
            return TYPE_B;
        }
        __forceinline Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }
        __forceinline int getNumTriangles() const { return hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[getType()]; }
    };
    // generic: one definition for 1 instance(s) here (hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>)
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:99  (size 0x4)
    template<class T0> struct PrimitiveDataRunBase
    {
        T0 m_value;   // 0x0
        unsigned char m_index;   // 0x2
        unsigned char m_count;   // 0x3
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:86  (size 0x20)
    struct CodecParameters
    {
        hkVector4f m_origin;   // 0x0
        hkVector4f m_scale;   // 0x10
        __forceinline void load(const float* p)
        {
            m_origin.load<4, HK_IO_NATIVE_ALIGNED>(p);
            m_scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
            m_scale.zeroComponent<3>();
        }
    };
    int m_numPrimitiveKeys;   // 0x30
    int m_bitsPerKey;   // 0x34
    unsigned int m_maxKeyValue;   // 0x38
    hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;   // 0x40
    hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;   // 0x50
    hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;   // 0x60
};
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:985  (size 0x1)
template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>
{
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:45  (size 0x4)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:551  (size 0xa0)
template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> : public hkcdStaticMeshTreeBase
{
    struct Decoder;
    struct Iterator;
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:589  (size 0x90)
    struct Decoder
    {
        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;   // 0x0
        hkcdStaticMeshTreeBase::CodecParameters m_packedParms;   // 0x20
        const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* m_mesh;   // 0x40
        const hkcdStaticMeshTreeBase::Section* m_section;   // 0x48
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;   // 0x50
        const unsigned int* m_packedVertices;   // 0x58
        const unsigned __int64* m_sharedVertices;   // 0x60
        const unsigned short* m_sharedVerticesIndex;   // 0x68
        const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;   // 0x70
        int m_firstSharedIndex;   // 0x78
        int m_sectionIndex;   // 0x7c
        int m_nodeSectionIndex;   // 0x80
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
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:734  (size 0xa0)
    struct Iterator : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder
    {
        enum Action { ACTION_END = 0, ACTION_TRIANGLE = 1, ACTION_PRIMITIVE = 2, ACTION_SECTION = 3 };   // enumerators are not in the PDB facts
        Action nextTriangle();
        int m_currentSection;   // 0x90
        int m_currentPrimitive;   // 0x94
        int m_currentTriangle;   // 0x98
        hkBool m_valid;   // 0x9c
    };
    hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;   // 0x70
    hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;   // 0x80
    hkArray<hknpCompressedMeshShapeTreeDataRun,hkContainerHeapAllocator> m_primitiveDataRuns;   // 0x90
};


hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Iterator::Action hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Iterator::nextTriangle()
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
