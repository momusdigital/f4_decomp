// hknpCompressedMeshShape::getLeafShapes
// Havok 2014.1 unit (hknpCompressedMeshShape.obj).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new.h>
#include "hkPlanarPrelude.h"
#include "shared/hknpShapeKeyPath.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpShapeTagPathEntry.h"

extern "C" const __m128i hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64;
extern "C" const __m128i hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern "C" const __m128i hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern "C" const char str_P_P4_Other_DevRel_Clients_Bethesda_Insti[];
extern "C" const char str_Collide_Shape_Composite_Mesh_Compressed[];

// src: PDB 1.10.155 (hkcdVertex, assign and the vector base)
class hkcdVertex : public hkVector4f
{
public:
    void assign(const hkVector4f& p) { m_quad = p.m_quad; }
    int getId() const { return getInt24W(); }
};

// src: PDB 1.10.155 (hkRelArray)
template <typename T>
struct hkRelArray
{
    T* begin() { return (T*)(hkUlong(this) + m_offset); }
    const T* begin() const { return (const T*)(hkUlong(this) + m_offset); }

    void _setSize(int size) { m_size = static_cast<hkUint16>(size); }
    void _setOffset(int offset) { m_offset = static_cast<hkUint16>(offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: PDB 1.10.155 (hkBitField: word array, its size and capacity, then the bit count)
class hkBitField
{
public:
    inline int getSize() const { return m_numBits; }
    inline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacityAndFlags;
    int m_numBits;
};

struct hknpCollisionDispatchType
{
    enum Enum
    {
        NONE = 0,
        CONVEX = 1,
        COMPOSITE = 2,
        DISTANCE_FIELD = 3,
        USER = 4,
        NUM_TYPES = 5
    };
};


// src: PDB 1.10.155 (hknpShape, its flags enumeration, init and the convex flag)
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 1,
        IS_CONVEX_POLYTOPE_SHAPE = 2,
        IS_COMPOSITE_SHAPE = 4,
        IS_HEIGHT_FIELD_SHAPE = 8,
        USE_SINGLE_POINT_MANIFOLD = 0x10,
        IS_INTERIOR_TRIANGLE = 0x20,
        SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
        USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
        USE_SMALL_FACE_INDICES = 0x100,
        NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
        SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
        IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
        IS_QUAD_SHAPE = 0x1000
    };

    enum ScaleMode
    {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1
    };

    hknpShape(hknpCollisionDispatchType::Enum dispatchType);
    virtual ~hknpShape();

    void init(hknpCollisionDispatchType::Enum dispatchType);

    hkFlags<FlagsEnum, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint64 unk28;
};

// src: PDB 1.10.155 0x1401a0340
inline hknpShape::hknpShape(hknpCollisionDispatchType::Enum dispatchType)
{
    init(dispatchType);
}

// src: PC_PDB_2019 0x1401a3130
inline void hknpShape::init(hknpCollisionDispatchType::Enum dispatchType)
{
    m_properties = 0;
    m_dispatchType = static_cast<hkUint8>(dispatchType);
    m_numShapeKeyBits = 0;
    m_userData = 0;
    m_convexRadius = 0.0f;
    m_flags.clear();
}

// src: PDB 1.10.155 (hknpConvexShape and its init)
class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(int numVertices, float radius, int sizeOfBaseClass);
    virtual ~hknpConvexShape();

    void init(int numVertices, float radius, int sizeOfBaseClass);

    inline const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }
    inline hkRelArray<hkcdVertex>& accessVertices() { return m_vertices; }

    static inline hknpConvexShape* createInPlace(int numVertices, float convexRadius, unsigned char* buffer, int bufferSize, int sizeOfBaseClass)
    {
        (void)bufferSize;
        hknpConvexShape* shape = ::new (buffer) hknpConvexShape(numVertices, convexRadius, sizeOfBaseClass);
        shape->setMemorySizeAndFlags(0);
        return shape;
    }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 unk34;
    hkUint64 unk38;
};

// src: PDB 1.10.155 0x1401a02f0
inline hknpConvexShape::hknpConvexShape(int numVertices, float radius, int sizeOfBaseClass)
    : hknpShape(hknpCollisionDispatchType::CONVEX)
{
    init(numVertices, radius, sizeOfBaseClass);
}

// src: PDB 1.10.155 0x1401a3100
inline void hknpConvexShape::init(int numVertices, float radius, int sizeOfBaseClass)
{
    m_flags.orWith(IS_CONVEX_SHAPE);
    m_convexRadius = radius;
    m_vertices._setOffset(((sizeOfBaseClass + 15) & ~15) - sizeof(hknpShape));
    m_vertices._setSize(numVertices);
}

// src: PDB 1.10.155 (hknpConvexPolytopeShape, its Face and init)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    virtual ~hknpConvexPolytopeShape();

    hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, float radius, int sizeOfBaseClass);

    void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

inline hknpConvexPolytopeShape::hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, float radius, int sizeOfBaseClass)
    : hknpConvexShape(numVertices, radius, sizeOfBaseClass)
{
    init(numVertices, numFaces, numIndices, sizeOfBaseClass);
}

inline void hknpConvexPolytopeShape::init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
{
    m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | USE_SMALL_FACE_INDICES);
    int offset = (sizeOfBaseClass + 15) & ~15;
    offset += numVertices * (int)sizeof(hkcdVertex);
    m_planes._setSize(numFaces);
    m_planes._setOffset(offset - (int)hkGetByteOffset(this, &m_planes));
    offset += numFaces * (int)sizeof(hkVector4f);
    m_faces._setSize(numIndices / 4);
    m_faces._setOffset(offset - (int)hkGetByteOffset(this, &m_faces));
    offset += (numIndices / 4) * (int)sizeof(Face);
    offset = (offset + 15) & ~15;
    m_indices._setSize(numIndices);
    m_indices._setOffset(offset - (int)hkGetByteOffset(this, &m_indices));
}

// src: PDB 1.10.155 (hknpTriangleShape)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
};

// src: PDB 1.10.155 (hknpSphereShape and its init)
class hknpSphereShape : public hknpConvexShape
{
public:
    hknpSphereShape(const hkVector4f& center, float radius);
    virtual ~hknpSphereShape();

protected:
    void init(const hkVector4f& center);

public:

    static inline hknpSphereShape* createInPlace(const hkVector4f& center, float radius, unsigned char* buffer, int bufferSize)
    {
        (void)bufferSize;
        hknpSphereShape* shape = ::new (buffer) hknpSphereShape(center, radius);
        shape->setMemorySizeAndFlags(0);
        return shape;
    }
};

// src: PDB 1.10.155 0x1401a0370
inline hknpSphereShape::hknpSphereShape(const hkVector4f& center, float radius)
    : hknpConvexShape(4, radius, sizeof(hknpSphereShape))
{
    init(center);
}

// src: PC_PDB_2019 0x1401a3150
inline void hknpSphereShape::init(const hkVector4f& center)
{
    m_flags.setAll(static_cast<hkUint16>(IS_CONVEX_SHAPE | USE_SINGLE_POINT_MANIFOLD | USE_SMALL_FACE_INDICES));
    hkcdVertex* vertices = m_vertices.begin();
    vertices[0].assign(center);
    vertices[1].assign(center);
    vertices[2].assign(center);
    vertices[3].assign(center);
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(0);
    vertices[2].setInt24W(0);
    vertices[3].setInt24W(0);
}

// src: PDB 1.10.155 (hknpCapsuleShape: endpoints at the given offsets; init is out of line)
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
    hknpCapsuleShape(const hkVector4f& posA, const hkVector4f& posB, float radius);

    virtual ~hknpCapsuleShape();

protected:
    void init(const hkVector4f& posA, const hkVector4f& posB);

public:

    static inline hknpCapsuleShape* createInPlace(const hkVector4f& posA, const hkVector4f& posB, float radius, unsigned char* buffer, int bufferSize)
    {
        (void)bufferSize;
        hknpCapsuleShape* shape = ::new (buffer) hknpCapsuleShape(posA, posB, radius);
        shape->setMemorySizeAndFlags(0);
        return shape;
    }

    hkVector4f m_a;
    hkVector4f m_b;
};

inline hknpCapsuleShape::hknpCapsuleShape(const hkVector4f& posA, const hkVector4f& posB, float radius)
    : hknpConvexPolytopeShape(8, 8, 24, radius, (int)sizeof(hknpCapsuleShape))
{
    init(posA, posB);
}

// src: PDB 1.10.155 (hknpCompositeShape)
class hknpCompositeShape : public hknpShape
{
public:
    hkUint64 unk30;
    hkUint64 unk38;
    hkUint64 unk40;
    hkUint64 unk48;
    hkUint64 unk50;
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 unk5c;
};

// src: PDB 1.10.155 (hknpCompressedMeshShape: data, quad and interior bit fields, counts)
class hknpCompressedMeshShapeData;
class hknpShapeCollector;
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    inline unsigned int getPrimitiveKey(unsigned int key) const { return key >> (sizeof(unsigned int) * 8 - m_numShapeKeyBits); }

    inline unsigned int isTrianglePartOfQuad(unsigned int primitiveKey) const { return m_quadIsFlat.getSize() && m_quadIsFlat.get((int)(primitiveKey >> 1)); }

    inline unsigned int isTriangleInterior(unsigned int primitiveKey) const { return m_triangleIsInterior.getSize() && m_triangleIsInterior.get((int)primitiveKey); }

    int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;

    hknpCompressedMeshShapeData* m_data;
    hkBitField m_quadIsFlat;
    hkBitField m_triangleIsInterior;
    int m_numTriangles;
    int m_numConvexShapes;
};


namespace hkcdStaticTree
{
    // src: PDB 1.10.155 (Codec3Axis: the three AABB bytes)
    struct Codec3Axis
    {
        hkUint8 m_xyz[3];
    };

    // src: PDB 1.10.155 (Codec3Axis4: leaf data in the high bit pattern, getData shifts the flag out)
    class Codec3Axis4 : public Codec3Axis
    {
    public:
        inline hkBool32 isInternal() const { return m_data & 1; }
        inline int getData() const { return m_data >> 1; }

        hkUint8 m_data;
    };

    // src: PDB 1.10.155 (Codec3Axis5)
    class Codec3Axis5 : public Codec3Axis
    {
    public:
        inline int getData() const { return (m_hiData << 8) | m_loData; }

        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

    template <typename NODE>
    struct DynamicStorage
    {
        typedef NODE Node;

        hkArray<NODE, hkContainerHeapAllocator> m_nodes;
    };

    // src: PDB 1.10.155 (DynamicStorage4 and DynamicStorage5)
    class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
    {
    };
    class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
    {
    };

    // src: PDB 1.10.155 (Tree: domain, leaf lookup and node box)
    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        int findLeafByValue(int value) const;
        void getNodeAabb(int index, hkAabb& aabbOut) const;

        hkAabb m_domain;
    };
}

struct hknpCompressedMeshShapeTreeDataRunData
{
    inline operator hkUint16() const { return m_data; }

    hkUint16 m_data;
};

// src: PDB 1.10.155 (PrimitiveDataRunBase: value, then index and count bytes)
template <typename DATATYPE>
struct hkcdStaticMeshTreeBasePrimitiveDataRunBase
{
    typedef DATATYPE DataType;

    inline const DATATYPE& getValue() const { return m_value; }
    inline int getIndex() const { return m_index; }
    inline int getCount() const { return m_count; }

    DATATYPE m_value;
    hkUint8 m_index;
    hkUint8 m_count;
};

struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBasePrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};

// src: PDB 1.10.155 (hkcdStaticMeshTreeBase: primitive type test, section and tree arrays)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type
        {
            INVALID = 0,
            TRIANGLE = 1,
            QUAD = 2,
            CUSTOM = 3,
            NUM_TYPES = 4
        };

        inline Type getType() const
        {
            const int d = m_indices[3];
            const int c = m_indices[2];
            const int b = m_indices[1];
            const int a = m_indices[0];
            if (d == c)
            {
                if (c == b)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
            {
                return INVALID;
            }
            return QUAD;
        }

        hkUint8 m_indices[4];
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct SharedVertices
        {
            inline unsigned int getFirstShared() const { return m_data >> 8; }
            inline unsigned int getFirstLocal() const { return m_data & 0xff; }

            unsigned int m_data;
        };

        struct Primitives
        {
            inline unsigned int getFirst() const { return m_data >> 8; }
            inline unsigned int getCount() const { return m_data & 0xff; }

            unsigned int m_data;
        };

        struct DataRuns
        {
            inline unsigned int getFirst() const { return m_data >> 8; }
            inline unsigned int getCount() const { return m_data & 0xff; }

            unsigned int m_data;
        };

        typedef hkcdStaticMeshTreeBasePrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData> DataRun;

        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        SharedVertices m_sharedVertices;
        Primitives m_primitives;
        DataRuns m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    struct CodecParameters
    {
        inline void load(const float* parms)
        {
            m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
            m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
            m_scale.zeroComponent<3>();
        }

        hkVector4f m_origin;
        hkVector4f m_scale;
    };

    struct ExpandedPrimitiveKey
    {
        ExpandedPrimitiveKey() { }
        ExpandedPrimitiveKey(unsigned int primitiveKey) { setPrimitiveKey(primitiveKey); }

        void setPrimitiveKey(unsigned int primitiveKey)
        {
            m_sectionIndex = (int)(primitiveKey >> 8);
            m_primitiveIndex = (int)((primitiveKey >> 1) & 0x7f);
            m_triangleIndex = (int)(primitiveKey & 1);
        }

        int m_sectionIndex;
        int m_primitiveIndex;
        int m_triangleIndex;
    };

    enum CompressionMode
    {
        CM_GLOBAL = 0,
        CM_LOCAL_4 = 1,
        CM_LOCAL_2 = 2,
        CM_AUTO = 3
    };

    template <typename T, int BX, int BY>
    struct VertexCODEC
    {
    };

    template <typename T>
    static inline const T& getPackedData(const T* data, int index)
    {
        const int numPerQword = (int)sizeof(hkUint64) / (int)sizeof(T);
        const hkUint32 u = hkUint32(index);
        index = int((u & ~hkUint32(numPerQword - 1)) + hkUint32(numPerQword - 1) - (u & hkUint32(numPerQword - 1)));
        return data[index];
    }
    static inline const hkUint64& getPackedData(const hkUint64* data, int index) { return data[index]; }

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkUint32 unknown03c;
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
    hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
    static inline void decode(const hkVector4f& origin, const hkVector4f& scale, const hkUint32& vertex, hkVector4f& output)
    {
        hkIntVector iv;
        iv.load<1>(&vertex);
        static const hkIntVectorConstantU32 maskZ = { { { 0, 0, 0x3ff, 0 } } };
        static const hkIntVectorConstantU32 maskY = { { { 0, 0x7ff, 0, 0 } } };
        static const hkIntVectorConstantU32 maskX = { { { 0x7ff, 0, 0, 0 } } };
        hkIntVector z;
        z.setShiftRight32<22>(iv);
        z.setBroadcast<0>(z);
        z.setAnd(z, maskZ.v);
        hkIntVector y;
        y.setShiftRight32<11>(iv);
        y.setBroadcast<0>(y);
        y.setAnd(y, maskY.v);
        hkIntVector x;
        x.setAnd(iv, maskX.v);
        hkIntVector xyz;
        xyz.setOr(z, x);
        xyz.setOr(xyz, y);
        hkVector4f rv;
        xyz.convertS32ToF32(rv);
        rv.setAddMul(origin, rv, scale);
        output = rv;
    }

    static inline void setupParameters(const hkAabb& aabb, CodecParameters& config)
    {
        config.m_origin = aabb.m_min;
        config.m_scale.setSub(aabb.m_max, aabb.m_min);
        config.m_scale.mul((const hkVector4f&)hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
    }
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
    static inline void decode(const hkVector4f& origin, const hkVector4f& scale, const hkUint64& vertex, hkVector4f& output)
    {
        hkIntVector iv;
        iv.load<2>((const hkUint32*)&vertex);
        static const hkIntVectorConstantU32 maskZ = { { { 0, 0, 0x3fffff, 0 } } };
        static const hkIntVectorConstantU32 maskY = { { { 0, 0x1fffff, 0, 0 } } };
        static const hkIntVectorConstantU32 maskX = { { { 0x1fffff, 0, 0, 0 } } };
        hkIntVector z;
        z.setShiftRight32<10>(iv);
        z.setBroadcast<1>(z);
        z.setAnd(z, maskZ.v);
        hkIntVector y;
        y.setShiftRight128<2>(iv);
        y.setShiftRight32<5>(y);
        y.setAnd(y, maskY.v);
        hkIntVector x;
        x.setAnd(iv, maskX.v);
        hkIntVector xyz;
        xyz.setOr(z, x);
        xyz.setOr(xyz, y);
        hkVector4f rv;
        xyz.convertS32ToF32(rv);
        rv.setAddMul(origin, rv, scale);
        output = rv;
    }

    static inline void setupParameters(const hkAabb& aabb, CodecParameters& config)
    {
        config.m_origin = aabb.m_min;
        config.m_scale.setSub(aabb.m_max, aabb.m_min);
        config.m_scale.mul((const hkVector4f&)hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64);
    }
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>
{
    static inline void decode(const hkVector4f& origin, const hkVector4f& scale, const hkUint16& vertex, hkVector4f& output)
    {
        const hkUint32 value = vertex;
        hkIntVector xyz;
        xyz.set((int)(value & 0x1f), (int)((value >> 5) & 0x1f), (int)(value >> 10), 0);
        hkVector4f rv;
        xyz.convertS32ToF32(rv);
        rv.setAddMul(origin, rv, scale);
        output = rv;
    }

    static inline void setupParameters(const hkAabb& aabb, CodecParameters& config)
    {
        config.m_origin = aabb.m_min;
        config.m_scale.setSub(aabb.m_max, aabb.m_min);
        config.m_scale.mul((const hkVector4f&)hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
    }
};

template <typename INDEX, typename KEY, int NUM_BITS_SECTION, int NUM_BITS_PRIMITIVE>
struct hkcdStaticMeshTreeCommonConfig
{
};

// src: PDB 1.10.155 (hkcdStaticMeshTree: packed and shared vertex arrays, data runs)
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct Decoder
    {
        typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
        typedef hkcdStaticMeshTreeBase::Primitive Primitive;

        inline void initialize(const hkcdStaticMeshTree<CONFIG, DATARUN>* mesh)
        {
            m_packedParms.m_origin.setZero();
            m_packedParms.m_scale.setZero();
            m_mesh = mesh;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_primitiveDataRuns = 0;
            m_firstSharedIndex = 0;
            VertexCODEC<hkUint64, 21, 21>::setupParameters(m_mesh->m_domain, m_sharedParms);
            m_section = 0;
            m_sectionIndex = -1;
        }

        inline void setSection(int sectionIndex)
        {
            if (sectionIndex != m_sectionIndex)
            {
                m_section = &m_mesh->m_sections[sectionIndex];
                m_sectionIndex = sectionIndex;
                m_packedParms.load(m_section->m_codecParms);
                m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
                m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
                m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
                m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
                m_firstSharedIndex = (int)m_section->m_sharedVertices.getFirstLocal();
                m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
                m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
            }
        }

        inline void decodeVertex(int index, hkVector4f& vertex) const
        {
            if (index >= m_firstSharedIndex)
            {
                const hkUint16 sharedIndex = m_sharedVerticesIndex[index];
                VertexCODEC<hkUint64, 21, 21>::decode(m_sharedParms.m_origin, m_sharedParms.m_scale, m_sharedVertices[sharedIndex], vertex);
            }
            else
            {
                VertexCODEC<hkUint32, 11, 11>::decode(m_packedParms.m_origin, m_packedParms.m_scale, m_packedVertices[index], vertex);
            }
        }

        // __restrict as the decorated name of the game's standalone copy carries it (PEIAVhkVector4f)
        inline int decodePrimitive(int primitiveIndex, hkVector4f* __restrict vertices) const
        {
            const Primitive& primitive = m_primitives[primitiveIndex];
            decodeVertex(primitive.m_indices[0], vertices[0]);
            decodeVertex(primitive.m_indices[1], vertices[1]);
            decodeVertex(primitive.m_indices[2], vertices[2]);
            decodeVertex(primitive.m_indices[3], vertices[3]);
            return primitive.m_indices[2] != primitive.m_indices[3] ? 2 : 1;
        }

        inline const Primitive* getPrimitive(int primitiveIndex) const { return &m_primitives[primitiveIndex]; }
        inline Primitive::Type getPrimitiveType(int primitiveIndex) const { return m_primitives[primitiveIndex].getType(); }

        inline unsigned int getPrimitiveKey(int localIndex, int triangle) const
        {
            return (unsigned int)((m_sectionIndex << 8) | (localIndex << 1) | triangle);
        }

        inline const DATARUN* findPrimitiveDataRun(int localIndex) const
        {
            const DATARUN* runs = m_primitiveDataRuns;
            const DATARUN* found = 0;
            int searchBounds[2] = { 0, (int)m_section->m_dataRuns.getCount() - 1 };
            int count = searchBounds[1] - searchBounds[0] + 1;
            while (count > 4)
            {
                const int midPoint = (searchBounds[1] + searchBounds[0]) >> 1;
                const int delta = localIndex - runs[midPoint].getIndex();
                if (delta >= 0)
                {
                    if (delta < runs[midPoint].getCount())
                    {
                        return &runs[midPoint];
                    }
                    searchBounds[0] = midPoint + 1;
                }
                else
                {
                    searchBounds[1] = midPoint;
                }
                count = searchBounds[1] - searchBounds[0] + 1;
            }
            {
                const DATARUN* run = &runs[searchBounds[0]];
                for (int i = 0; i < count; i++, run++)
                {
                    const int delta = localIndex - run->getIndex();
                    if (delta >= 0 && delta < run->getCount())
                    {
                        found = run;
                        break;
                    }
                }
            }
            return found;
        }

        inline typename DATARUN::DataType getPrimitiveData(int localIndex) const
        {
            return findPrimitiveDataRun(localIndex)->getValue();
        }

        inline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
        {
            if (getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
            {
                m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
            }
            else
            {
                m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
            }
        }

        inline int getCustomPrimitiveNumTags(int primitiveIndex) const { return m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]] >> 8; }
        inline int getCustomPrimitiveNumVertices(int primitiveIndex) const { return m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]] >> 8; }
        inline int getCustomPrimitiveType(int primitiveIndex) const { return m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]] & 0xf; }
        inline CompressionMode getCustomPrimitiveCompressionMode(int primitiveIndex) const { return (CompressionMode)((m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]] >> 4) & 3); }

        // Q14: origin and scale passed separately (the standalone copy takes the parameter pair); __restrict as its
        // decorated name carries it (PEIAVhkVector4f)
        template <typename CODEC, typename T>
        inline void decompressCustomPrimitiveVertices(const hkVector4f& origin, const hkVector4f& scale, int numVertices, const T* data, hkVector4f* __restrict verticesOut) const
        {
            int i = 0;
            for (; i < numVertices - 1; i += 2)
            {
                CODEC::decode(origin, scale, getPackedData(data, i), verticesOut[i]);
                CODEC::decode(origin, scale, getPackedData(data, i + 1), verticesOut[i + 1]);
            }
            for (; i < numVertices; i++)
            {
                CODEC::decode(origin, scale, getPackedData(data, i), verticesOut[i]);
            }
        }

        // __restrict as the decorated name of the game's standalone copy carries it (PEIAVhkVector4f)
        inline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
        {
            const int numVertices = hkMath::min2(getCustomPrimitiveNumVertices(primitiveIndex), maxVertices);
            const hkUint16 firstShared = m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0] + 1];
            switch (getCustomPrimitiveCompressionMode(primitiveIndex))
            {
            case CM_GLOBAL:
                decompressCustomPrimitiveVertices<VertexCODEC<hkUint64, 21, 21>, hkUint64>(m_sharedParms.m_origin, m_sharedParms.m_scale, numVertices, m_sharedVertices + firstShared, verticesOut);
                break;
            case CM_LOCAL_4:
            {
                const hkVector4f offset = aabb.m_min; // Q14: box minimum kept in its own local
                CodecParameters codecParameters;
                VertexCODEC<hkUint32, 11, 11>::setupParameters(aabb, codecParameters);
                decompressCustomPrimitiveVertices<VertexCODEC<hkUint32, 11, 11>, hkUint32>(offset, codecParameters.m_scale, numVertices, (const hkUint32*)(m_sharedVertices + firstShared), verticesOut);
                break;
            }
            case CM_LOCAL_2:
            {
                const hkVector4f offset = aabb.m_min; // Q14: box minimum kept in its own local
                CodecParameters codecParameters;
                VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, codecParameters);
                decompressCustomPrimitiveVertices<VertexCODEC<hkUint16, 5, 5>, hkUint16>(offset, codecParameters.m_scale, numVertices, (const hkUint16*)(m_sharedVertices + firstShared), verticesOut);
                break;
            }
            default:
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Compression method #" << getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
                if (hkError::messageError(0x902f09ed, assertBuf, str_P_P4_Other_DevRel_Clients_Bethesda_Insti, 0x1f3))
                {
                    __debugbreak();
                }
                break;
            }
            }
            return numVertices;
        }

        CodecParameters m_sharedParms;
        CodecParameters m_packedParms;
        const hkcdStaticMeshTree<CONFIG, DATARUN>* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const DATARUN* m_primitiveDataRuns;
        int m_firstSharedIndex;
        int m_sectionIndex;
        int m_nodeSectionIndex;
    };

    hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
    hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
    hkArray<DATARUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> CompressedMeshTree;
typedef CompressedMeshTree::Decoder CompressedMeshDecoder;

// src: PDB 1.10.155 (hknpCompressedMeshShapeData: the mesh tree)
class hknpCompressedMeshShapeData : public hkReferencedObject
{
public:
    CompressedMeshTree m_meshTree;
};


// src: PDB 1.10.155 (hkFixedInplaceArray<hknpShapeTagPathEntry,8>: array header, then eight in-place entries)
struct hknpShapeTagPath
{
    hknpShapeTagPathEntry* m_data;
    int m_size;
    int m_capacityAndFlags;
    hknpShapeTagPathEntry m_storage[8];
};

// src: PC_PDB_2019 (hknpShapeCollector: transform and scale out, flags, shape and tag outputs, vertices, tags, buffer)
class hknpShapeCollector
{
public:
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hknpShapeTagPath m_shapeTagPath;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    float m_convexRadius;
    hkUint32 unk43c;
    unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

class hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
public:
    // src: PDB 1.10.155 (F32I32 and decode16: the high halfword reinterpreted as a float)
    union F32I32
    {
        float m_f32;
        int m_i32;
    };

    static inline float decode16(const short& valueI16)
    {
        F32I32 value;
        value.m_i32 = (int)valueI16 << 16;
        return value.m_f32;
    }

    static inline const CompressedMeshTree* getMesh(const hknpCompressedMeshShape* shape)
    {
        return &shape->m_data->m_meshTree;
    }

    static inline unsigned int isTrianglePartOfQuad(const hknpCompressedMeshShape* cmpShape, unsigned int primitiveKey)
    {
        return cmpShape->isTrianglePartOfQuad(primitiveKey);
    }

    static inline unsigned int isTriangleInterior(const hknpCompressedMeshShape* cmpShape, unsigned int primitiveKey)
    {
        return cmpShape->isTriangleInterior(primitiveKey);
    }

    inline hknpConvexShape* decodeCustomPrimitive(CompressedMeshDecoder& decoder, int primitiveIndex, const hkVector4f& scale, unsigned char* buffer, int bufferSize) const
    {
        const hkUint16* custom = &decoder.m_sharedVerticesIndex[decoder.getPrimitive(primitiveIndex)->m_indices[0]];
        const hkUint16 data = custom[0];
        float convexRadius;
        if (data & 0xc0)
        {
            convexRadius = decode16((const short&)custom[2]);
        }
        else
        {
            convexRadius = _mm_cvtss_f32(_mm_load_ss(&m_convexRadius)); // Q14: scalar load of the shape's radius
        }

        hkAabb aabb;
        if (((data >> 4) & 3) == hkcdStaticMeshTreeBase::CM_GLOBAL)
        {
            aabb.setEmpty();
        }
        else
        {
            decoder.getPrimitiveAabb(primitiveIndex, aabb);
        }

        const int numVertices = decoder.getCustomPrimitiveNumVertices(primitiveIndex);
        const int primitiveType = decoder.getCustomPrimitiveType(primitiveIndex);
        const int numVerticesPadded = (numVertices + 3) & ~3;

        hkcdVertex vertexBuffer[2];
        hkcdVertex* vertices;
        hknpConvexShape* convexShape;
        if (primitiveType == 2)
        {
            convexShape = hknpConvexShape::createInPlace(numVerticesPadded, convexRadius, buffer, bufferSize, (int)sizeof(hknpConvexShape));
            vertices = convexShape->accessVertices().begin();
        }
        else
        {
            convexRadius *= scale.getComponent<0>();
            convexShape = 0;
            vertices = vertexBuffer;
        }

        decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, vertices, numVertices);

        int numVerticesToTag = numVertices;
        int numPadded = numVerticesPadded;
        if (primitiveType == 0)
        {
            convexShape = hknpSphereShape::createInPlace((const hkVector4f&)vertices[0], convexRadius, buffer, bufferSize);
        }
        else if (primitiveType == 1)
        {
            convexShape = hknpCapsuleShape::createInPlace((const hkVector4f&)vertices[0], (const hkVector4f&)vertices[1], convexRadius, buffer, bufferSize);
            numVerticesToTag = 8;
            numPadded = 8;
        }

        hkcdVertex* verts = convexShape->accessVertices().begin();
        for (int i = 0; i < numVerticesToTag; i++)
        {
            verts[i].mul(scale);
            verts[i].setInt24W(i);
        }
        // Q14: a second counter addresses the padding vertices
        for (int i = numVerticesToTag, offset = 0; i < numPadded; i++, offset++)
        {
            verts[numVerticesToTag + offset] = verts[numVerticesToTag - 1];
        }
        return convexShape;
    }
};

// src: PC_PDB_2019 0x14157b450
int hknpCompressedMeshShape::getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collectorArg) const
{
    hknpShapeCollector* __restrict collector = collectorArg;
    unsigned int primitiveKey = getPrimitiveKey(keys[0]);
    hkVector4f scale = collector->m_scaleOut; // Q14: scale read before the key is split
    hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(primitiveKey);
    CompressedMeshDecoder decoder;
    bool scaleAndFlip;
    int numKeysProcessed;
    int maxKeys;
    int numTrianglesDecoded;
    hkVector4f rawVertices[4];
    unsigned short sharedShapeTag;
    bool nextKeySameQuad;
    unsigned short flags;
    unsigned int nextKeyShifted;
    unsigned char* shapeBuffer;
    decoder.initialize(hknpCompressedMeshShapeInternals::getMesh(this));
    if (expKey.m_sectionIndex != decoder.m_sectionIndex)
    {
        decoder.m_section = &decoder.m_mesh->m_sections[expKey.m_sectionIndex];
        decoder.m_sectionIndex = expKey.m_sectionIndex;
        decoder.m_packedParms.load(decoder.m_section->m_codecParms);
        decoder.m_packedVertices = decoder.m_mesh->m_packedVertices.begin() + decoder.m_section->m_firstPackedVertex;
        decoder.m_sharedVertices = decoder.m_mesh->m_sharedVertices.begin() + ((int)decoder.m_section->m_page << 16);
        decoder.m_sharedVerticesIndex = decoder.m_mesh->m_sharedVerticesIndex.begin() + decoder.m_section->m_sharedVertices.getFirstShared();
        decoder.m_primitiveDataRuns = decoder.m_mesh->m_primitiveDataRuns.begin() + decoder.m_section->m_dataRuns.getFirst();
        decoder.m_firstSharedIndex = (int)decoder.m_section->m_sharedVertices.getFirstLocal();
        decoder.m_primitives = decoder.m_mesh->m_primitives.begin() + decoder.m_section->m_primitives.getFirst();
        decoder.m_sharedVerticesIndex = decoder.m_sharedVerticesIndex - decoder.m_section->m_sharedVertices.getFirstLocal();
    }

    collector->m_flags &= ~8;
    collector->m_convexRadius = m_convexRadius;
    collector->m_parentShape = this;

    typedef hkcdStaticMeshTreeBase::Primitive Primitive;
    const Primitive::Type primitiveType = decoder.getPrimitiveType(expKey.m_primitiveIndex);
    if (primitiveType == Primitive::CUSTOM)
    {
        shapeBuffer = collector->m_shapeBuffer;
        hknpConvexShape* shape;
        {
            const int primitiveIndex = expKey.m_primitiveIndex;
            unsigned char* const buffer = shapeBuffer;
            const int bufferSize = (int)sizeof(collector->m_shapeBuffer);
            const hkUint16* custom = &decoder.m_sharedVerticesIndex[decoder.getPrimitive(primitiveIndex)->m_indices[0]];
            const hkUint16 data = custom[0];
            float convexRadius;
            if (data & 0xc0)
            {
                convexRadius = hknpCompressedMeshShapeInternals::decode16((const short&)custom[2]);
            }
            else
            {
                convexRadius = _mm_cvtss_f32(_mm_load_ss(&m_convexRadius));
            }

            hkAabb aabb;
            if (((data >> 4) & 3) == hkcdStaticMeshTreeBase::CM_GLOBAL)
            {
                aabb.setEmpty();
            }
            else
            {
                decoder.getPrimitiveAabb(primitiveIndex, aabb);
            }

            const int numVertices = decoder.getCustomPrimitiveNumVertices(primitiveIndex);
            const int customType = decoder.getCustomPrimitiveType(primitiveIndex);
            const int numVerticesPadded = (numVertices + 3) & ~3;

            hkcdVertex vertexBuffer[2];
            hkcdVertex* vertices;
            hknpConvexShape* convexShape;
            if (customType == 2)
            {
                (void)bufferSize;
                convexShape = ::new (buffer) hknpConvexShape(numVerticesPadded, convexRadius, (int)sizeof(hknpConvexShape));
                convexShape->setMemorySizeAndFlags(0);
                vertices = convexShape->accessVertices().begin();
            }
            else
            {
                convexRadius *= collector->m_scaleOut.getComponent<0>();
                convexShape = 0;
                vertices = vertexBuffer;
            }

            {
                const int numCustomVerts = hkMath::min2(decoder.getCustomPrimitiveNumVertices(primitiveIndex), numVertices);
                const hkUint16 firstShared = decoder.m_sharedVerticesIndex[decoder.getPrimitive(primitiveIndex)->m_indices[0] + 1];
                hkVector4f* verticesOutBase = vertices;
                switch (decoder.getCustomPrimitiveCompressionMode(primitiveIndex))
                {
                case hkcdStaticMeshTreeBase::CM_GLOBAL:
                {
                    hkVector4f* verticesOut = verticesOutBase;
                    const hkUint64* vdata = decoder.m_sharedVertices + firstShared;
                    int i = 0;
                    for (; i < numCustomVerts - 1; i += 2)
                    {
                        hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, hkcdStaticMeshTreeBase::getPackedData(vdata, i), verticesOut[i]);
                        hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, hkcdStaticMeshTreeBase::getPackedData(vdata, i + 1), verticesOut[i + 1]);
                    }
                    for (; i < numCustomVerts; i++)
                    {
                        hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, hkcdStaticMeshTreeBase::getPackedData(vdata, i), verticesOut[i]);
                    }
                    break;
                }
                case hkcdStaticMeshTreeBase::CM_LOCAL_4:
                {
                    hkVector4f* __restrict verticesOut = verticesOutBase;
                    hkcdStaticMeshTreeBase::CodecParameters codecParameters;
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::setupParameters(aabb, codecParameters);
                    const hkUint32* vdata = (const hkUint32*)(decoder.m_sharedVertices + firstShared);
                    int i = 0;
                    for (; i < numCustomVerts - 1; i += 2)
                    {
                        hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(aabb.m_min, codecParameters.m_scale, hkcdStaticMeshTreeBase::getPackedData(vdata, i), verticesOut[i]);
                        hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(aabb.m_min, codecParameters.m_scale, hkcdStaticMeshTreeBase::getPackedData(vdata, i + 1), verticesOut[i + 1]);
                    }
                    for (; i < numCustomVerts; i++)
                    {
                        hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(aabb.m_min, codecParameters.m_scale, hkcdStaticMeshTreeBase::getPackedData(vdata, i), verticesOut[i]);
                    }
                    break;
                }
                case hkcdStaticMeshTreeBase::CM_LOCAL_2:
                {
                    hkVector4f* verticesOut = verticesOutBase;
                    hkcdStaticMeshTreeBase::CodecParameters codecParameters;
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, codecParameters);
                    const __m128 l2Origin = aabb.m_min.m_quad;
                    const __m128 l2Scale = codecParameters.m_scale.m_quad;
                    const hkUint16* vdata = (const hkUint16*)(decoder.m_sharedVertices + firstShared);
                    int i = 0;
                    for (; i < numCustomVerts - 1; i += 2)
                    {
                        {
                            const hkUint32 value = hkcdStaticMeshTreeBase::getPackedData(vdata, i);
                            hkIntVector xyz; xyz.set((int)(value & 0x1f), (int)((value >> 5) & 0x1f), (int)(value >> 10), 0);
                            hkVector4f rv; xyz.convertS32ToF32(rv);
                            rv.m_quad = _mm_add_ps(l2Origin, _mm_mul_ps(rv.m_quad, l2Scale));
                            verticesOut[i] = rv;
                        }
                        {
                            const hkUint32 value = hkcdStaticMeshTreeBase::getPackedData(vdata, i + 1);
                            hkIntVector xyz; xyz.set((int)(value & 0x1f), (int)((value >> 5) & 0x1f), (int)(value >> 10), 0);
                            hkVector4f rv; xyz.convertS32ToF32(rv);
                            rv.m_quad = _mm_add_ps(l2Origin, _mm_mul_ps(rv.m_quad, l2Scale));
                            verticesOut[i + 1] = rv;
                        }
                    }
                    for (; i < numCustomVerts; i++)
                    {
                        const hkUint32 value = hkcdStaticMeshTreeBase::getPackedData(vdata, i);
                        hkIntVector xyz; xyz.set((int)(value & 0x1f), (int)((value >> 5) & 0x1f), (int)(value >> 10), 0);
                        hkVector4f rv; xyz.convertS32ToF32(rv);
                        rv.m_quad = _mm_add_ps(l2Origin, _mm_mul_ps(rv.m_quad, l2Scale));
                        verticesOut[i] = rv;
                    }
                    break;
                }
                default:
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Compression method #" << decoder.getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
                    if (hkError::messageError(0x902f09ed, assertBuf, str_P_P4_Other_DevRel_Clients_Bethesda_Insti, 0x1f3))
                    {
                        __debugbreak();
                    }
                    break;
                }
                }
            }

            int numVerticesToTag = numVertices;
            int numPadded = numVerticesPadded;
            if (customType == 0)
            {
                (void)bufferSize;
                convexShape = ::new (buffer) hknpSphereShape((const hkVector4f&)vertices[0], convexRadius);
                convexShape->setMemorySizeAndFlags(0);
            }
            else if (customType == 1)
            {
                (void)bufferSize;
                convexShape = ::new (buffer) hknpCapsuleShape((const hkVector4f&)vertices[0], (const hkVector4f&)vertices[1], convexRadius);
                convexShape->setMemorySizeAndFlags(0);
                numVerticesToTag = 8;
                numPadded = 8;
            }

            hkcdVertex* verts = convexShape->accessVertices().begin();
            for (int i = 0; i < numVerticesToTag; i++)
            {
                verts[i].mul(collector->m_scaleOut);
                verts[i].setInt24W(i);
            }
            for (int i = numVerticesToTag, offset = 0; i < numPadded; i++, offset++)
            {
                verts[numVerticesToTag + offset] = verts[numVerticesToTag - 1];
            }
            shape = convexShape;
        }
        collector->m_shapeOut = shape;
        const hknpCompressedMeshShapeTreeDataRun* customRun;
        {
            const hknpCompressedMeshShapeTreeDataRun* runs = decoder.m_primitiveDataRuns;
            const hknpCompressedMeshShapeTreeDataRun* found = 0;
            const int runCount = (int)decoder.m_section->m_dataRuns.getCount();
            int searchBounds[2];
            searchBounds[1] = runCount - 1;
            searchBounds[0] = 0;
            int count = searchBounds[1] - searchBounds[0] + 1;
            while (count > 4)
            {
                const int midPoint = (searchBounds[0] + searchBounds[1]) >> 1;
                const int delta = (expKey.m_primitiveIndex) - runs[midPoint].getIndex();
                if (delta >= 0)
                {
                    if (delta < runs[midPoint].getCount())
                    {
                        found = &runs[midPoint];
                        goto foundRun_1;
                    }
                    searchBounds[0] = midPoint + 1;
                }
                else
                {
                    searchBounds[1] = midPoint;
                }
                count = searchBounds[1] - searchBounds[0] + 1;
            }
            {
                const hknpCompressedMeshShapeTreeDataRun* run = &runs[searchBounds[0]];
                for (int i = 0; i < count; i++, run++)
                {
                    const int delta = (expKey.m_primitiveIndex) - run->getIndex();
                    if (delta >= 0 && delta < run->getCount())
                    {
                        found = run;
                        break;
                    }
                }
            }
        foundRun_1:
            customRun = found;
        }
        collector->m_shapeTags[0] = customRun->getValue();
        collector->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        return 1;
    }
    if (primitiveType == Primitive::INVALID)
    {
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unknown primitive type in compressed mesh";
            if (hkError::messageError(0x3e89bfa8, assertBuf, str_Collide_Shape_Composite_Mesh_Compressed, 0x29e))
            {
                __debugbreak();
            }
        }
        __debugbreak();
        return 0;
    }

    collector->m_flags |= 0x10;
    collector->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();

    scaleAndFlip = false;
    if (scale.notEqual(hkVector4f::getConstant<HK_QUADREAL_1>()).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
    {
        if ((scale.getComponent<0>() * scale.getComponent<1>() * scale.getComponent<2>()).isSignBitSet())
        {
            scaleAndFlip = true;
        }
    }

    numKeysProcessed = 0;
    numTrianglesDecoded = 0;
    maxKeys = hkMath::min2(numKeys, 10);
    nextKeySameQuad = false;

    for (;;)
    {
        const hknpCompressedMeshShapeTreeDataRun* triRun;
        {
            const hknpCompressedMeshShapeTreeDataRun* runs = decoder.m_primitiveDataRuns;
            const hknpCompressedMeshShapeTreeDataRun* found = 0;
            int searchBounds[2] = { 0, (int)decoder.m_section->m_dataRuns.getCount() - 1 };
            int count = searchBounds[1] - searchBounds[0] + 1;
            while (count > 4)
            {
                const int midPoint = (searchBounds[0] + searchBounds[1]) >> 1;
                const int delta = (expKey.m_primitiveIndex) - runs[midPoint].getIndex();
                if (delta >= 0)
                {
                    if (delta < runs[midPoint].getCount())
                    {
                        found = &runs[midPoint];
                        goto foundRun_2;
                    }
                    searchBounds[0] = midPoint + 1;
                }
                else
                {
                    searchBounds[1] = midPoint;
                }
                count = searchBounds[1] - searchBounds[0] + 1;
            }
            {
                const hknpCompressedMeshShapeTreeDataRun* run = &runs[searchBounds[0]];
                for (int i = 0; i < count; i++, run++)
                {
                    const int delta = (expKey.m_primitiveIndex) - run->getIndex();
                    if (delta >= 0 && delta < run->getCount())
                    {
                        found = run;
                        break;
                    }
                }
            }
        foundRun_2:
            triRun = found;
        }
        sharedShapeTag = triRun->getValue();
        {
            const Primitive& primitive = decoder.m_primitives[expKey.m_primitiveIndex];
            {
                const int vIdx = primitive.m_indices[0];
                if (vIdx >= decoder.m_firstSharedIndex)
                {
                    const hkUint16 sharedIndex = decoder.m_sharedVerticesIndex[vIdx];
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, decoder.m_sharedVertices[sharedIndex], rawVertices[0]);
                }
                else
                {
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(decoder.m_packedParms.m_origin, decoder.m_packedParms.m_scale, decoder.m_packedVertices[vIdx], rawVertices[0]);
                }
            }
            {
                const int vIdx = primitive.m_indices[1];
                if (vIdx >= decoder.m_firstSharedIndex)
                {
                    const hkUint16 sharedIndex = decoder.m_sharedVerticesIndex[vIdx];
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, decoder.m_sharedVertices[sharedIndex], rawVertices[1]);
                }
                else
                {
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(decoder.m_packedParms.m_origin, decoder.m_packedParms.m_scale, decoder.m_packedVertices[vIdx], rawVertices[1]);
                }
            }
            {
                const int vIdx = primitive.m_indices[2];
                if (vIdx >= decoder.m_firstSharedIndex)
                {
                    const hkUint16 sharedIndex = decoder.m_sharedVerticesIndex[vIdx];
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, decoder.m_sharedVertices[sharedIndex], rawVertices[2]);
                }
                else
                {
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(decoder.m_packedParms.m_origin, decoder.m_packedParms.m_scale, decoder.m_packedVertices[vIdx], rawVertices[2]);
                }
            }
            {
                const int vIdx = primitive.m_indices[3];
                if (vIdx >= decoder.m_firstSharedIndex)
                {
                    const hkUint16 sharedIndex = decoder.m_sharedVerticesIndex[vIdx];
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>::decode(decoder.m_sharedParms.m_origin, decoder.m_sharedParms.m_scale, decoder.m_sharedVertices[sharedIndex], rawVertices[3]);
                }
                else
                {
                    hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>::decode(decoder.m_packedParms.m_origin, decoder.m_packedParms.m_scale, decoder.m_packedVertices[vIdx], rawVertices[3]);
                }
            }
            numTrianglesDecoded = primitive.m_indices[2] != primitive.m_indices[3] ? 2 : 1;
        }
        rawVertices[0].mul(scale);
        rawVertices[1].mul(scale);
        rawVertices[2].mul(scale);
        rawVertices[3].mul(scale);
        for (;;)
        {
            hkVector4f* triangleVertices = &collector->m_vertices[numKeysProcessed * 4];
            flags = 0;

            const bool isQuad = expKey.m_triangleIndex == 0 && hknpCompressedMeshShapeInternals::isTrianglePartOfQuad(this, primitiveKey);
            if (isQuad)
            {
                flags |= 0x1000;
                triangleVertices[0] = rawVertices[0];
                triangleVertices[2] = rawVertices[2];
                if (!scaleAndFlip)
                {
                    triangleVertices[1] = rawVertices[1];
                    triangleVertices[3] = rawVertices[3];
                }
                else
                {
                    triangleVertices[1] = rawVertices[3];
                    triangleVertices[3] = rawVertices[1];
                }
            }
            else
            {
                triangleVertices[0] = rawVertices[0];
                triangleVertices[3] = rawVertices[0];
                if (!scaleAndFlip)
                {
                    triangleVertices[1] = rawVertices[1 + expKey.m_triangleIndex];
                    triangleVertices[2] = rawVertices[2 + expKey.m_triangleIndex];
                }
                else
                {
                    triangleVertices[1] = rawVertices[2 + expKey.m_triangleIndex];
                    triangleVertices[2] = rawVertices[1 + expKey.m_triangleIndex];
                }
            }

            flags |= 0x9c3;
            if (hknpCompressedMeshShapeInternals::isTriangleInterior(this, primitiveKey))
            {
                flags |= 0x20;
            }
            collector->m_trianglesFlags[numKeysProcessed] = flags;
            collector->m_shapeTags[numKeysProcessed] = sharedShapeTag;
            numKeysProcessed++;
            if (numKeysProcessed == maxKeys)
            {
                return numKeysProcessed;
            }

            nextKeyShifted = getPrimitiveKey(keys[numKeysProcessed]);
            nextKeySameQuad = ((nextKeyShifted ^ primitiveKey) & ~1u) == 0;
            primitiveKey = nextKeyShifted;

            if (numTrianglesDecoded == 1 || !nextKeySameQuad)
            {
                break;
            }
            expKey.m_triangleIndex = 1;
        }

        expKey.setPrimitiveKey(primitiveKey);
        if (expKey.m_sectionIndex != decoder.m_sectionIndex)
        {
            decoder.m_section = &decoder.m_mesh->m_sections[expKey.m_sectionIndex];
            decoder.m_sectionIndex = expKey.m_sectionIndex;
            decoder.m_packedParms.load(decoder.m_section->m_codecParms);
            decoder.m_packedVertices = decoder.m_mesh->m_packedVertices.begin() + decoder.m_section->m_firstPackedVertex;
            decoder.m_sharedVertices = decoder.m_mesh->m_sharedVertices.begin() + ((int)decoder.m_section->m_page << 16);
            decoder.m_sharedVerticesIndex = decoder.m_mesh->m_sharedVerticesIndex.begin() + decoder.m_section->m_sharedVertices.getFirstShared();
            decoder.m_primitiveDataRuns = decoder.m_mesh->m_primitiveDataRuns.begin() + decoder.m_section->m_dataRuns.getFirst();
            decoder.m_firstSharedIndex = (int)decoder.m_section->m_sharedVertices.getFirstLocal();
            decoder.m_primitives = decoder.m_mesh->m_primitives.begin() + decoder.m_section->m_primitives.getFirst();
            decoder.m_sharedVerticesIndex = decoder.m_sharedVerticesIndex - decoder.m_section->m_sharedVertices.getFirstLocal();
        }
        const Primitive::Type nextType = decoder.getPrimitiveType(expKey.m_primitiveIndex);
        if (nextType == Primitive::CUSTOM || nextType == Primitive::INVALID)
        {
            break;
        }
    }

    return numKeysProcessed;
}
