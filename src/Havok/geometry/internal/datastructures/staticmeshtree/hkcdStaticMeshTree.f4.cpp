// Functions of Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpCompressedMeshShapeTreeDataRunData.h"

// @f4 0x14186f9c0  Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree.cpp:142
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: layouts from the PDB facts (PC_PDB_2019 via Geiger-1 hklayout 0x1415e9160); the member bodies are written from the game listing and the PDB inline/line records (hkcdstaticmeshtree.inl:627-643, .h:146-188). No SDK source exists for hkcdStaticMeshTree.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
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
    bool getSectionFilter(const hkArray<unsigned int,hkContainerHeapAllocator>& filter, int section) const;
    bool commitFilterChanges(hkArray<unsigned int,hkContainerHeapAllocator>& filter) const;
    int m_numPrimitiveKeys;   // 0x30
    int m_bitsPerKey;   // 0x34
    unsigned int m_maxKeyValue;   // 0x38
    hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;   // 0x40
    hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;   // 0x50
    hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;   // 0x60
};

namespace hkcdStaticTree {
    template<int N> struct Filtering
    {
        static void set(unsigned int* master, int index, int value);
        template<typename T> static bool computeFilter(const T& tree, unsigned int* master);
    };
    template<> inline void Filtering<1>::set(unsigned int* master, int index, int value)
    {
        const int c_index = index / 32;
        const int b_index = index % 32;
        master[c_index] = (master[c_index] & ~(1 << b_index)) | (value << b_index);
    }
}

bool hkcdStaticMeshTreeBase::commitFilterChanges(hkArray<unsigned int,hkContainerHeapAllocator>& filter) const
{
    hkArray<char> sibpad0;
    unsigned int* master = filter.begin() + m_sections.getSize() * 8;
    for (int i = 0; i < m_sections.getSize(); ++i)
    {
        const int value = getSectionFilter(filter, i) ? 1 : 0;
        hkcdStaticTree::Filtering<1>::set(master, m_sections[i].m_leafIndex, value);
    }
    return hkcdStaticTree::Filtering<1>::computeFilter<hkcdStaticMeshTreeBase>(*this, master);
}

#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
