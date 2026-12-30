// Functions of Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hknpCompositeShape.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x1414fe290  Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape.cpp:19
namespace ns_hknpCompressedHeightFieldShape_ctor_hknpHeightFieldShape {
struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
class hknpShapeSignals;
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    enum ScaleMode { Surface, Vertices };
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    struct SdfQuery; struct SdfContactPoint; struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &,hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex *,int) const;
    virtual void getSupportingVertex(hkVector4f const &,hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *,int,hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int,hkVector4f &,int &) const;
    virtual int getFaceVertices(int,hkVector4f &,hkcdVertex * const) const;
    virtual int getSupportingFace(hkVector4f const &,hkVector4f const &,hkcdGsk::Cache const *,bool,unsigned int,hkVector4f &,int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &,SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &,float,int,hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask * createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *,int,unsigned int,GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *,int,struct hknpShapeCollector *) const;

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(class hknpCollisionQueryContext*, const class hknpRayCastQuery&, const class hknpQueryFilterData&, const class hknpShapeQueryInfo&, class hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const class hknpPointQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const class hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<unsigned>*, hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const;
    virtual int selectLevelOfDetail(const class hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, class hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, class hkGeometry*) const;
    virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShapeCinfo;
class hknpHeightFieldShape : public hknpCompositeShape {
public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo&);
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag, hkBool32* flip) const;
};
class hknpCompressedHeightFieldShape : public hknpHeightFieldShape {
public:
    hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo&, const hknpHeightFieldShape*);
    virtual void getQuadInfoAt(int, int, hkVector4f*, hkUint16*, hkBool32*) const;
    hkArray<hkUint16> m_storage, m_shapeTags;
    hkBool m_triangleFlip;
    float m_offset, m_scale;
};

// src: PC_PDB_2019 0x1414fe290
hknpCompressedHeightFieldShape::hknpCompressedHeightFieldShape(
    const hknpHeightFieldShapeCinfo& cinfo, const hknpHeightFieldShape* hf)
    : hknpHeightFieldShape(cinfo), m_triangleFlip(false) {
    m_storage.setSize((m_intSizeX + 1) * (m_intSizeZ + 1));
    float minHeight = 3.40282e38f, maxHeight = -3.40282e38f;
    bool hasShapeTags = false;
    for (int z = 0; z < m_intSizeZ + 1; ++z) {
        for (int x = 0; x < m_intSizeX + 1; ++x) {
            hkVector4f heights;
            hkUint16 shapeTag;
            hkBool32 triangleFlipOut;
            hf->getQuadInfoAt(x, z, &heights, &shapeTag, &triangleFlipOut);
            const float h = heights(0);
            minHeight = hkMath::min2(h, minHeight);
            maxHeight = hkMath::max2(h, maxHeight);
            if (shapeTag != 0xffff) hasShapeTags = true;
        }
    }
    m_offset = minHeight;
    m_scale = (maxHeight - minHeight) * (1.0f / 65535.0f);
    if (hasShapeTags) m_shapeTags.setSize((m_intSizeX + 1) * (m_intSizeZ + 1));
    for (int z = 0; z < m_intSizeZ + 1; ++z) {
        for (int x = 0; x < m_intSizeX + 1; ++x) {
            hkVector4f heights;
            hkUint16 shapeTag;
            hkBool32 triangleFlipOut;
            hf->getQuadInfoAt(x, z, &heights, &shapeTag, &triangleFlipOut);
            m_storage[z * (m_intSizeX + 1) + x] = static_cast<hkUint16>((heights(0) - m_offset) / m_scale);
            if (hasShapeTags) m_shapeTags[z * (m_intSizeX + 1) + x] = shapeTag;
        }
    }
}
}   // namespace ns_hknpCompressedHeightFieldShape_ctor_hknpHeightFieldShape

// @f4 0x1414fe5c0  Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape.cpp:65
namespace ns_hknpCompressedHeightFieldShape_ctor_hkArray_ushort {

class hknpHeightFieldShapeCinfo
{
public:
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    hkVector4f m_scale;
    int m_xRes;
    int m_zRes;
    int m_minMaxTreeCoarseness;
    float m_minHeight;
    float m_maxHeight;
};

class hknpHeightFieldShape : public hkReferencedObject
{
public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo);

    char m_heightFieldShapeData[0xf0 - 0x10];
};

// src: PC_PDB_2019 0x1414fe5c0
class hknpCompressedHeightFieldShape : public hknpHeightFieldShape
{
public:
    hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo, const hkArray<hkUint16, hkContainerHeapAllocator>& samples,
                                   float quantizationOffset, float quantizationScale, hkArray<hkUint16, hkContainerHeapAllocator>* shapeTags);

    hkArray<hkUint16, hkContainerHeapAllocator> m_storage;
    hkArray<hkUint16, hkContainerHeapAllocator> m_shapeTags;
    hkBool m_triangleFlip;
    float m_offset;
    float m_scale;
};

hknpCompressedHeightFieldShape::hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo,
                                                               const hkArray<hkUint16, hkContainerHeapAllocator>& samples,
                                                               float quantizationOffset, float quantizationScale,
                                                               hkArray<hkUint16, hkContainerHeapAllocator>* shapeTags)
    : hknpHeightFieldShape(cinfo), m_triangleFlip(false)
{
    m_storage = samples;
    m_offset = quantizationOffset;
    m_scale = quantizationScale;
    if (shapeTags)
        m_shapeTags = *shapeTags;
}
}   // namespace ns_hknpCompressedHeightFieldShape_ctor_hkArray_ushort

// @f4 0x1414fe7a0  Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape.cpp:81
namespace ns_hknpCompressedHeightFieldShape_ctor_hkArray_float {
struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
class hknpShapeSignals;
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
class hknpHeightFieldShapeCinfo;
class hknpHeightFieldShape : public hknpCompositeShape {
public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo&);
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag, hkBool32* flip) const;
};
class hknpCompressedHeightFieldShape : public hknpHeightFieldShape {
public:
    hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo&, const hkArray<float>&, hkArray<hkUint16>*);
    virtual void getQuadInfoAt(int, int, hkVector4f*, hkUint16*, hkBool32*) const;
    hkArray<hkUint16> m_storage, m_shapeTags;
    hkBool m_triangleFlip;
    float m_offset, m_scale;
};


// src: PC_PDB_2019 0x1414fe7a0
hknpCompressedHeightFieldShape::hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo,
    const hkArray<float>& samples, hkArray<hkUint16>* shapeTags)
    : hknpHeightFieldShape(cinfo), m_triangleFlip(false) {
    int count=(m_intSizeX+1)*(m_intSizeZ+1);
    float minHeight=3.40282e38f, maxHeight=-3.40282e38f;
    for (int i=0;i<count;++i) {
        float h=samples[i];
        minHeight=hkMath::min2(h,minHeight);
        maxHeight=hkMath::max2(samples[i],maxHeight);
    }
    m_offset=minHeight;
    m_scale=(maxHeight-minHeight)*(1.0f/65535.0f);
    m_storage.setSize(count);
    int numSamples=(m_intSizeX+1)*(m_intSizeZ+1);
    for (int i=0;i<numSamples;++i)
        m_storage[i]=static_cast<hkUint16>((samples[i]-m_offset)/m_scale);
    if (shapeTags) m_shapeTags=*shapeTags;
}
}   // namespace ns_hknpCompressedHeightFieldShape_ctor_hkArray_float
